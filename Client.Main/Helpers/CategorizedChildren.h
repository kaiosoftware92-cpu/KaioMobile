#pragma once

#include "ChildrenCollection.h"
#include <unordered_map>
#include <vector>
#include <stdexcept>
#include <functional>
#include <type_traits>

#nullable enable
using namespace static MUnique::OpenMU::Network::Packets::ClientToServer::LahapJewelMixRequest;

namespace Client::Main::Helpers
{
	class ActionDisposable final
	{
	private:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private System.Action? _dispose;
		std::function<void()> _dispose;
	public:
		ActionDisposable(std::function<void()> dispose);
		~ActionDisposable();
	};

	template<typename TItem>
	class CategoryRule final
	{
	public:
		Func<TItem, bool> getPredicate() const
			init;
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public System.Func<TItem, System.Action, IDisposable>? Watch
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		public System.Func<TItem, System.Action, IDisposable> Watch
//		{
//			get;
//			init;
//		}
	}


public:
//C# TO C++ CONVERTER TODO TASK: There is no C++ template equivalent to the generic 'struct' constraint:
//ORIGINAL LINE: template<typename TItem, typename TCategory> where TItem : class, IChildItem<TItem> where TCategory : struct, Enum
	template<typename TItem, typename TCategory>
	class CategorizedChildren final
	{
		static_assert(std::is_class<TItem>::value && std::is_base_of<IChildItem<TItem>, TItem>::value, L"TItem must be a class and must inherit from IChildItem<TItem>");
		static_assert(std::is_base_of<Enum, TCategory>::value, L"TCategory must inherit from Enum");

	private:
		ChildrenCollection<TItem> *const _children;
		IReadOnlyDictionary<TCategory, CategoryRule<TItem>*> *const _rules;

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<TCategory, List<TItem>> _cache = new();
		std::unordered_map<TCategory, std::vector<TItem>> _cache = std::unordered_map<TCategory, std::vector<TItem>>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<TItem, List<IDisposable>> _subscriptions = new();
		std::unordered_map<TItem, std::vector<IDisposable*>> _subscriptions = std::unordered_map<TItem, std::vector<IDisposable*>>();
		bool _dirty = true;

	public:
		CategorizedChildren(ChildrenCollection<TItem> *children, IReadOnlyDictionary<TCategory, CategoryRule<TItem>*> *rules)
		{
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _children = children ?? throw new ArgumentNullException(nameof(children));
			_children = (children != nullptr) ? children : throw std::invalid_argument("children");
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _rules = rules ?? throw new ArgumentNullException(nameof(rules));
			_rules = (rules != nullptr) ? rules : throw std::invalid_argument("rules");

			for (auto cat : _rules->Keys)
			{
				_cache::TryAdd(cat, std::vector<TItem>(16));
			}

			_children::ControlAdded += [&] (_, e)
			{
				Hook(e::Control);
				_dirty = true;
			};
			_children::ControlRemoved += [&] (_, e)
			{
				Unhook(e::Control);
				_dirty = true;
			};

			for (int i = 0; i < _children->Count; i++)
			{
				Hook(_children[i]);
			}
		}

		IReadOnlyList<TItem> *Get(TCategory category)
		{
			Ensure();
			std::any list;
			return _cache::TryGetValue(category, list) ? list : Array::Empty<TItem>();
		}

	private:
		void Invalidate()
		{
			_dirty = true;
		}

		void Hook(TItem item)
		{
			if (_subscriptions->ContainsKey(item))
			{
				return;
			}

			auto list = std::vector<IDisposable*>(capacity: _rules->Count);
			for (auto r : _rules->Values)
			{
				auto watch = r->Watch;
				if (watch == nullptr)
				{
					continue;
				}
				list.push_back(watch(item, Invalidate));
			}

			if (list.size() > 0)
			{
				_subscriptions[item] = list;
			}
		}

		void Unhook(TItem item)
		{
			std::any list;
			if (!_subscriptions::TryGetValue(item, list))
			{
				return;
			}
			for (int i = 0; i < list->Count; i++)
			{
				list[i].Dispose();
			}
			_subscriptions->Remove(item);
		}

		void Ensure()
		{
			if (!_dirty)
			{
				return;
			}

			for (auto kv : _cache)
			{
				kv->Value->Clear();
			}

			for (int i = 0; i < _children->Count; i++)
			{
				auto item = _children[i];
				for (auto kv : _rules)
				{
					if (kv->Value->Predicate(item))
					{
						_cache[kv->Key]->Add(item);
					}
				}
			}

			_dirty = false;
		}
	};

};
