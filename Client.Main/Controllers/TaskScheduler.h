#pragma once

#include <unordered_map>
#include <stdexcept>
#include <functional>
#include <mutex>
#include <type_traits>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controllers { class TaskItem; }
namespace Client::Main::Controllers { template<typename T>class ConcurrentPriorityQueue; }

using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controllers
{
	/// <summary>
	/// Intelligent task scheduler for main thread actions with priority management and backpressure control
	/// to prevent micro-freezing during network packet processing and UI updates.
	/// </summary>
	class TaskScheduler
	{
	private:
		ILogger<TaskScheduler*> *const _logger;
		ConcurrentPriorityQueue<TaskItem*> *const _taskQueue;
		CancellationTokenSource *const _cts = new CancellationTokenSource();

		// Configuration
		// Lower per-frame budget to smooth out spikes when many spawn/load tasks enqueue at once
		const int _maxTasksPerFrame = 4;
		const int _maxTotalQueuedTasks = 150;
		const TimeSpan _maxProcessingTimePerFrame = TimeSpan::FromMilliseconds(8); // tighter per-frame slice

		// Statistics
		long long _processedTasks = 0;
		Stopwatch *const _uptimeStopwatch = new Stopwatch();
		Stopwatch *const _frameStopwatch = new Stopwatch();

		// Priority levels
	public:
		enum class Priority
		{
			Critical = 0, // Immediate processing (damage notifications, critical updates)
			High = 1, // High priority (player movements, NPC spawns in view)
			Normal = 2, // Standard tasks (UI updates, equipment changes)
			Low = 3 // Background tasks (model loading, texture caching)
		};

	private:
		class TaskItem : public IComparable<TaskItem*>
		{
		private:
			std::function<void()> Action;
			Priority TaskPriority = static_cast<Priority>(0);
			DateTime Created = DateTime::UtcNow;

		public:
			std::function<void()> getAction() const;
			Priority getTaskPriority() const;
			DateTime getCreated() const;

			TaskItem(std::function<void()> action, Priority priority);

			int CompareTo(TaskItem *other) override;
		};

	public:
		TaskScheduler(ILoggerFactory *loggerFactory);

		/// <summary>
		/// Queues a task for main thread execution with specified priority
		/// </summary>
		bool QueueTask(std::function<void()> action, Priority priority = Priority::Normal);

		/// <summary>
		/// Processes queued tasks on the main thread. Should be called each frame.
		/// </summary>
		void ProcessFrame();

		/// <summary>
		/// Gets the number of currently queued tasks
		/// </summary>
		int getQueuedTaskCount() const;

		/// <summary>
		/// Gets statistics about task processing
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		public (long ProcessedTasks, int QueuedTasks, double QueueProcessingRate) GetStatistics()
//		{
//			var elapsedSec = Math.Max(_uptimeStopwatch.Elapsed.TotalSeconds, 0.001);
//			var rate = _processedTasks / elapsedSec;
//			return (_processedTasks, _taskQueue.Count, rate);
//		}

		/// <summary>
		/// Clears all queued tasks
		/// </summary>
		void ClearQueue();

		/// <summary>
		/// Disposes resources
		/// </summary>
		~TaskScheduler();

		// Simple concurrent priority queue implementation
	private:
		template<typename T>
		class ConcurrentPriorityQueue
		{
			static_assert(std::is_base_of<TaskItem, T>::value, L"T must inherit from TaskItem");

		private:
			std::mutex _lock;
			readonly std::unordered_map<Priority, ConcurrentQueue<T>*> _queues = new()
			{
				{
					Priority::Critical, new ConcurrentQueue<T>()
				}
			   ,
			   {
					Priority::High, new ConcurrentQueue<T>()
			   }
			   ,
			   {
					Priority::Normal, new ConcurrentQueue<T>()
			   }
			   ,
			   {
					Priority::Low, new ConcurrentQueue<T>()
			   }
			   ,
			}

//C# TO C++ CONVERTER TODO TASK: 'volatile' has a different meaning in C++:
//ORIGINAL LINE: private volatile int _count;
			int _count = 0;

		public:
			void Enqueue(T item)
			{
				{
					std::scoped_lock<std::mutex> lock(_lock);
					_queues[item->getTaskPriority()].Enqueue(item);
					_count++;
				}
			}

			bool TryDequeue(T &item)
			{
				{
					std::scoped_lock<std::mutex> lock(_lock);
					// Fast-path: empty
					if (_count == 0)
					{
						item = nullptr;
						return false;
					}

					// Check queues by priority order
					if (_queues[Priority::Critical].TryDequeue(item) || _queues[Priority::High].TryDequeue(item) || _queues[Priority::Normal].TryDequeue(item) || _queues[Priority::Low].TryDequeue(item))
					{
						_count--;
						return true;
					}

					item = nullptr;
					return false;
				}
			}

			void Clear()
			{
				{
					std::scoped_lock<std::mutex> lock(_lock);
					for (auto q : _queues->Values)
					{
						while (q->TryDequeue(_))
						{
						}
					}
					_count = 0;
				}
			}

			int getCount() const
			{
				{
					std::scoped_lock<std::mutex> lock(_lock);
					return _count;
				}
			}
		};
	};
}
