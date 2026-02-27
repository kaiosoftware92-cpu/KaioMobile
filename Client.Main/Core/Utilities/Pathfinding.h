#pragma once

#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <stack>
#include <algorithm>
#include <cmath>
#include <limits>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Core::Utilities { class PathfindingContext; }

using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Core::Utilities
{
	class PathNode
	{
	private:
		Vector2 *Position;
		PathNode *Parent;
		float GCost = 0;
		float HCost = 0;

	public:
		Vector2 *getPosition() const;
		void setPosition(Vector2 *value);
		PathNode *getParent() const;
		void setParent(PathNode *value);
		float getGCost() const;
		void setGCost(float value);
		float getHCost() const;
		void setHCost(float value);
		float getFCost() const;

		PathNode(Vector2 *position);

		void Reset(Vector2 *position);
	};

	class Pathfinding final
	{
		// Reused direction offsets to avoid per-call array allocations in GetNeighbors
	private:
		static const std::vector<Vector2*> Directions;

		// Thread-local buffers to avoid per-call allocations in A*
		static ThreadLocal<PathfindingContext*> *const _ctx;

	public:
		static std::vector<Vector2*> FindPath(Vector2 *start, Vector2 *goal, WorldControl *world);

	private:
		static float Heuristic(Vector2 *a, Vector2 *b);

		static float Distance(Vector2 *a, Vector2 *b);

		static std::vector<Vector2*> GetNeighbors(Vector2 *position, WorldControl *world);

		static bool IsWithinMapBounds(Vector2 *position, WorldControl *world);

		static std::vector<Vector2*> RetracePath(PathNode *startNode, PathNode *endNode);

		/// <summary>
		/// Builds a simple straight-line path ignoring obstacles. Used as a
		/// fallback when A* fails but we still need visible movement.
		/// </summary>
	public:
		static std::vector<Vector2*> BuildDirectPath(Vector2 *start, Vector2 *goal);

	private:
		class PathfindingContext final
		{
		private:
			PriorityQueue<PathNode*, float> *OpenSet = new PriorityQueue<PathNode*, float>();
			std::unordered_map<Vector2*, PathNode*> AllNodes = std::unordered_map<Vector2*, PathNode*>();
			std::unordered_set<Vector2*> ClosedSet = std::unordered_set<Vector2*>();

		public:
			PriorityQueue<PathNode*, float> *getOpenSet() const;
			std::unordered_map<Vector2*, PathNode*> getAllNodes() const;
			std::unordered_set<Vector2*> getClosedSet() const;
		private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Stack<PathNode> _nodePool = new();
			std::stack<PathNode*> _nodePool = std::stack<PathNode*>();

		public:
			void Clear();

			PathNode *GetOrCreateNode(Vector2 *position);

			void ReleaseNodes();
		};
	};
}
