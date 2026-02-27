#include "TaskScheduler.h"

using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controllers
{

	std::function<void()> TaskScheduler::TaskItem::getAction() const
	{
		return Action;
	}

	Priority TaskScheduler::TaskItem::getTaskPriority() const
	{
		return TaskPriority;
	}

	DateTime TaskScheduler::TaskItem::getCreated() const
	{
		return Created;
	}

	TaskScheduler::TaskItem::TaskItem(std::function<void()> action, Priority priority)
	{
		Action = action;
		TaskPriority = priority;
	}

	int TaskScheduler::TaskItem::CompareTo(TaskItem *other)
	{
		if (getTaskPriority() != other->getTaskPriority())
		{
			return getTaskPriority().CompareTo(other->getTaskPriority());
		}
		return getCreated().CompareTo(other->getCreated()); // FIFO within priority
	}

	TaskScheduler::TaskScheduler(ILoggerFactory *loggerFactory) : _logger(loggerFactory == nullptr ? nullptr : ((loggerFactory->CreateLogger<TaskScheduler*>()) != nullptr) ? loggerFactory->CreateLogger<TaskScheduler*>() : LoggerFactory::Create([&] (std::any builder)
	{
			builder::AddConsole();
	})->CreateLogger<TaskScheduler*>()), _taskQueue(new ConcurrentPriorityQueue<TaskItem*>())
	{
		_uptimeStopwatch->Start();
	}

	bool TaskScheduler::QueueTask(std::function<void()> action, Priority priority)
	{
		if (action == nullptr)
		{
			return false;
		}

		if (_taskQueue->getCount() >= _maxTotalQueuedTasks)
		{
			_logger->LogWarning(L"Task queue is full ({Count}). Dropping task with priority {Priority}", _taskQueue->getCount(), priority);
			return false;
		}

		auto taskItem = new TaskItem(action, priority);
		_taskQueue->Enqueue(taskItem);

		// _logger.LogDebug("Queued task with priority {Priority}. Queue size: {Count}",
		//                 priority, _taskQueue.Count);

//C# TO C++ CONVERTER TODO TASK: A 'delete taskItem' statement was not added since taskItem was passed to a method or constructor. Handle memory management manually.
		return true;
	}

	void TaskScheduler::ProcessFrame()
	{
		if (_cts->IsCancellationRequested)
		{
			return;
		}

		_frameStopwatch->Restart();
		auto processedThisFrame = 0;

		while (_taskQueue->getCount() > 0 && processedThisFrame < _maxTasksPerFrame)
		{
			if (_frameStopwatch->Elapsed >= _maxProcessingTimePerFrame)
			{
				_logger->LogDebug(L"Frame processing time limit reached ({ElapsedMs}ms). Remaining tasks: {Count}", _frameStopwatch->Elapsed.TotalMilliseconds, _taskQueue->getCount());
				break;
			}

			T taskItem;
			if (!_taskQueue->TryDequeue(taskItem))
			{
				continue;
			}

			try
			{
				auto taskStartTime = Stopwatch::GetTimestamp();
				taskItem::Action();
				auto processingTime = Stopwatch::GetElapsedTime(taskStartTime).TotalMilliseconds;

				processedThisFrame++;
				Interlocked::Increment(_processedTasks);

				if (processingTime > 1.0) // Log slow tasks
				{
					_logger->LogInformation(L"Slow task execution ({ProcessingTime:F2}ms) - Priority: {Priority}", processingTime, taskItem::TaskPriority);
				}
			}
			catch (const std::runtime_error &ex)
			{
				_logger->LogError(ex, L"Error executing scheduled task - Priority: {Priority}", taskItem::TaskPriority);
			}
		}

		if (_taskQueue->getCount() > 50) // Warn about buildup
		{
			_logger->LogWarning(L"Task queue is backing up. Current count: {Count}", _taskQueue->getCount());
		}
	}

	int TaskScheduler::getQueuedTaskCount() const
	{
		return _taskQueue->getCount();
	}

	void TaskScheduler::ClearQueue()
	{
		_taskQueue->Clear();
		_logger->LogInformation(L"Task queue cleared");
	}

	TaskScheduler::~TaskScheduler()
	{
		delete _logger;
		delete _taskQueue;
		delete _cts;
		delete _uptimeStopwatch;
		delete _frameStopwatch;
		_cts->Cancel();
		ClearQueue();
	}
}
