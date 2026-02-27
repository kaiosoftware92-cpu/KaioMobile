#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <vector>
#include <algorithm>
#include <stdexcept>
#include <any>
#include <mutex>
#include "exceptionhelper.h"
#include <type_traits>
#include "stringhelper.h"
#include "tangible_event.h"

namespace Client::Main::Helpers
{
	template<typename T>
	class IChildItem
	{
		static_assert(std::is_class<T>::value, L"T must be a class");

	public:
		virtual T getParent() const = 0;
		virtual void setParent(T value) = 0;
	};

	template<typename T>
	class ChildrenEventArgs
	{
		static_assert(std::is_class<T>::value && std::is_base_of<IChildItem<T>, T>::value, L"T must be a class and must inherit from IChildItem<T>");

	private:
		T Control;

	public:
		T getControl() const
		{
			return Control;
		}

		ChildrenEventArgs(T control)
		{
			Control = control;
		}
	};

	template<typename T>
	class ChildrenCollection : public ICollection<T>
	{
		static_assert(std::is_class<T>::value && std::is_base_of<IChildItem<T>, T>::value, L"T must be a class and must inherit from IChildItem<T>");

	private:
		T Parent;

		std::vector<T> _controls = std::vector<T>();
//C# TO C++ CONVERTER TODO TASK: 'volatile' has a different meaning in C++:
//ORIGINAL LINE: private volatile bool _snapshotDirty = true;
		bool _snapshotDirty = true;
		IReadOnlyList<T> *_snapshot = Array::Empty<T>();
		std::mutex _lock;

	public:
		virtual ~ChildrenCollection()
		{
			delete _snapshot;
		}

		T getParent() const
		{
			return Parent;
		}
		void setParent(T value)
		{
			Parent = value;
		}
		int getCount() const override
		{
			{
				std::scoped_lock<std::mutex> lock(_lock);
				return _controls.size();
			}
		}
		bool getIsReadOnly() const override
		{
			return false;
		}

		TangibleEvent<EventHandler<ChildrenEventArgs<T>>> *ControlAdded = new TangibleEvent<EventHandler<ChildrenEventArgs<T>>>();
		TangibleEvent<EventHandler<ChildrenEventArgs<T>>> *ControlRemoved = new TangibleEvent<EventHandler<ChildrenEventArgs<T>>>();

		ChildrenCollection(T parent)
		{
			setParent(parent);
		}

		/// <summary>
		/// Returns a snapshot of the collection without taking a lock during iteration.
		/// Snapshot is refreshed only when the collection changes.
		/// </summary>
		IReadOnlyList<T> *GetSnapshot()
		{
			return GetSnapshotArray();
		}

//C# TO C++ CONVERTER TODO TASK: You cannot specify separate 'set' logic for indexers in C++:
		T &operator [](int index)
		{
			{
				std::scoped_lock<std::mutex> lock(_lock);
				return _controls[index];
			}
//			set
//			{
//				throw NotImplementedException("Not implemented set index in ChildrenCollection");
//			}
		}

		int IndexOf(T control)
		{
			{
				std::scoped_lock<std::mutex> lock(_lock);
				return _controls.find(control);
			}
		}

		// Add a strongly-typed Add for IChildItem<T> controls
		void Add(T control) override
		{
			{
				std::scoped_lock<std::mutex> lock(_lock);
				control.Parent = getParent();
				_controls.push_back(control);
				InvalidateSnapshot();
			}
			ChildrenEventArgs<T> tempVar(control);
			ControlAdded +== nullptr ? nullptr : ControlAdded::Invoke(this, &tempVar);
		}

		void Add(std::any value)
		{
			T control = dynamic_cast<T>(value);
			if (control != nullptr)
			{
				Add(control);
			}
			else
			{
				throw std::invalid_argument(StringHelper::formatSimple(L"Value must be of type {0}", typeid(T)->Name));
			}
		}

		bool Detach(T control)
		{
			bool removed;
			{
				std::scoped_lock<std::mutex> lock(_lock);
				removed = _controls.Remove(control);
				if (removed)
				{
					InvalidateSnapshot();
				}
			}

			if (removed)
			{
				control.Parent = nullptr;
				ChildrenEventArgs<T> tempVar(control);
				ControlRemoved +== nullptr ? nullptr : ControlRemoved::Invoke(this, &tempVar);
			}
			return removed;
		}

		void Insert(int index, T control)
		{
			{
				std::scoped_lock<std::mutex> lock(_lock);
				control.Parent = getParent();
				_controls.Insert(index, control);
				InvalidateSnapshot();
			}

			ChildrenEventArgs<T> tempVar(control);
			ControlAdded +== nullptr ? nullptr : ControlAdded::Invoke(this, &tempVar);
		}

		std::vector<T> ToArray()
		{
			{
				std::scoped_lock<std::mutex> lock(_lock);
				return _controls.ToArray();
			}
		}

		IEnumerator<T> *GetEnumerator() override
		{
			return EnumerateSnapshot().begin();
		}

		System::Collections::IEnumerator *System_Collections_IEnumerable_GetEnumerator() override
		{
			return GetEnumerator();
		}

	private:
		std::vector<T> EnumerateSnapshot()
		{
			auto snapshot = GetSnapshotArray();
			for (int i = 0; i < snapshot->Count; i++)
			{
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
				yield return snapshot[i];
			}
		}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
