//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "Pathfinding.h"
#include "../../Constants.h"

using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Core::Utilities
{

	Vector2 *PathNode::getPosition() const
	{
		return Position;
	}

	void PathNode::setPosition(Vector2 *value)
	{
		Position = value;
	}

	PathNode *PathNode::getParent() const
	{
		return Parent;
	}

	void PathNode::setParent(PathNode *value)
	{
		Parent = value;
	}

	float PathNode::getGCost() const
	{
		return GCost;
	}

	void PathNode::setGCost(float value)
	{
		GCost = value;
	}

	float PathNode::getHCost() const
	{
		return HCost;
	}

	void PathNode::setHCost(float value)
	{
		HCost = value;
	}

	float PathNode::getFCost() const
	{
		return getGCost() + getHCost();
	}

	PathNode::PathNode(Vector2 *position)
	{
		Reset(position);
	}

	void PathNode::Reset(Vector2 *position)
	{
		setPosition(position);
		setGCost(std::numeric_limits<float>::max());
		setHCost(0);
		setParent(nullptr);
	}

const std::vector<Vector2*> Pathfinding::Directions = std::vector<Vector2*>
{
	new Vector2(0, -1),
	new Vector2(0, 1),
	new Vector2(-1, 0),
	new Vector2(1, 0),
	new Vector2(-1, -1),
	new Vector2(1, -1),
	new Vector2(-1, 1),
	new Vector2(1, 1)
};
ThreadLocal<PathfindingContext*> *const Pathfinding::_ctx = new ThreadLocal<PathfindingContext*>([&] ()
{
			new PathfindingContext();
});

	std::vector<Vector2*> Pathfinding::FindPath(Vector2 *start, Vector2 *goal, WorldControl *world)
	{
		auto ctx = _ctx->Value;
		ctx->Clear();

		PathNode *startNode = ctx->GetOrCreateNode(start);
		PathNode *goalNode = ctx->GetOrCreateNode(goal);

		startNode->setGCost(0);
		startNode->setHCost(Heuristic(start, goal));
		ctx->getOpenSet()->Enqueue(startNode, startNode->getFCost());

		while (ctx->getOpenSet()->Count > 0)
		{
			PathNode *currentNode = ctx->getOpenSet()->Dequeue();

			if (currentNode->getPosition() == goalNode->getPosition())
			{
				auto path = RetracePath(startNode, currentNode);
				ctx->ReleaseNodes();
				return path;
			}

			if (!ctx->getClosedSet().insert(currentNode->getPosition()))
			{
				continue; // Node has already been processed
			}

			for (auto neighborPos : GetNeighbors(currentNode->getPosition(), world))
			{
				if (std::find(ctx->ClosedSet.begin(), ctx->ClosedSet.end(), neighborPos) != ctx->ClosedSet.end())
				{
					continue;
				}

				PathNode *neighborNode = ctx->GetOrCreateNode(neighborPos);
				float tentativeGCost = currentNode->getGCost() + Distance(currentNode->getPosition(), neighborPos);

				if (tentativeGCost < neighborNode->getGCost())
				{
					neighborNode->setGCost(tentativeGCost);
					neighborNode->setHCost(Heuristic(neighborPos, goal));
					neighborNode->setParent(currentNode);

					ctx->getOpenSet()->Enqueue(neighborNode, neighborNode->getFCost());
				}
			}
		}

		ctx->ReleaseNodes();
		return std::vector<Vector2*>(); // Path not found
	}

	float Pathfinding::Heuristic(Vector2 *a, Vector2 *b)
	{
		return Vector2::Distance(a, b);
	}

	float Pathfinding::Distance(Vector2 *a, Vector2 *b)
	{
		return Vector2::Distance(a, b);
	}

	std::vector<Vector2*> Pathfinding::GetNeighbors(Vector2 *position, WorldControl *world)
	{
		for (auto direction : Directions)
		{
			Vector2 *neighbor = position + direction;
			if (IsWithinMapBounds(neighbor, world) && world->IsWalkable(neighbor))
			{
//C# TO C++ CONVERTER TODO TASK: C++ does not have an equivalent to the C# 'yield' keyword:
				yield return neighbor;
			}
		}
	}

	bool Pathfinding::IsWithinMapBounds(Vector2 *position, WorldControl *world)
	{
		return position->X >= 0 && position->X < Constants::TERRAIN_SIZE && position->Y >= 0 && position->Y < Constants::TERRAIN_SIZE;
	}

	std::vector<Vector2*> Pathfinding::RetracePath(PathNode *startNode, PathNode *endNode)
	{
		std::vector<Vector2*> path;
		PathNode *currentNode = endNode;

		while (currentNode != nullptr && currentNode != startNode)
		{
			path.push_back(currentNode->getPosition());
			currentNode = currentNode->getParent();
		}

		std::reverse(path.begin(), path.end()); // Reverse the path to go from start to goal
		return path;
	}

	std::vector<Vector2*> Pathfinding::BuildDirectPath(Vector2 *start, Vector2 *goal)
	{
		std::vector<Vector2*> path;
		Vector2 *current = start;
		while (current != goal)
		{
			if (current->X != goal->X)
			{
				current->X += static_cast<float>(Math::Sign(goal->X - current->X));
			}
			if (current->Y != goal->Y)
			{
				current->Y += static_cast<float>(Math::Sign(goal->Y - current->Y));
			}
			path.push_back(current);
		}

		return path;
	}

	PriorityQueue<PathNode*, float> *Pathfinding::PathfindingContext::getOpenSet() const
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
