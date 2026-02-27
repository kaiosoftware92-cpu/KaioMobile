//----------------------------------------------------------------------------------------
//	Copyright © 2004 - 2019 Tangible Software Solutions, Inc.
//	This class can be used by anyone provided that the copyright notice remains intact.
//
//	This class includes methods to convert multidimensional arrays to C++ vectors.
//----------------------------------------------------------------------------------------
class RectangularVectors
{
public:
    template<typename T>
    static std::vector<std::vector<std::vector<T>*>> RectangularStdvectorVector(int size1, int size2)
    {
        std::vector<std::vector<std::vector<T>*>> newVector(size1);
        for (int vector1 = 0; vector1 < size1; vector1++)
        {
            newVector[vector1] = std::vector<std::vector<T>*>(size2);
        }

        return newVector;
    }

    static std::vector<std::vector<int>> RectangularIntVector(int size1, int size2)
    {
        std::vector<std::vector<int>> newVector(size1);
        for (int vector1 = 0; vector1 < size1; vector1++)
        {
            newVector[vector1] = std::vector<int>(size2);
        }

        return newVector;
    }

    static std::vector<std::vector<TerrainBlock*>> RectangularTerrainBlockVector(int size1, int size2)
    {
        std::vector<std::vector<TerrainBlock*>> newVector(size1);
        for (int vector1 = 0; vector1 < size1; vector1++)
        {
            newVector[vector1] = std::vector<TerrainBlock*>(size2);
        }

        return newVector;
    }

    static std::vector<std::vector<InventoryItem*>> RectangularInventoryItemVector(int size1, int size2)
    {
        std::vector<std::vector<InventoryItem*>> newVector(size1);
        for (int vector1 = 0; vector1 < size1; vector1++)
        {
            newVector[vector1] = std::vector<InventoryItem*>(size2);
        }

        return newVector;
    }

    static std::vector<std::vector<Vector3*>> RectangularVector3Vector(int size1, int size2)
    {
        std::vector<std::vector<Vector3*>> newVector(size1);
        for (int vector1 = 0; vector1 < size1; vector1++)
        {
            newVector[vector1] = std::vector<Vector3*>(size2);
        }

        return newVector;
    }
};