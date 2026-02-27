#include "TerrainPhysics.h"
#include "TerrainData.h"
#include "TerrainLightManager.h"
#include "../../../Client.Data/ATT/TWFlags.h"
#include "../../Constants.h"

using namespace Client::Data::ATT;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::Terrain
{

	TerrainPhysics::TerrainPhysics(TerrainData *data, TerrainLightManager *lightManager) : _data(data), _lightManager(lightManager)
	{
	}

	TWFlags TerrainPhysics::RequestTerrainFlag(int x, int y)
	{
		if (_data->getAttributes() == nullptr)
		{
			return static_cast<Client::Data::ATT::TWFlags>(0);
		}

		return _data->getAttributes()->getTerrainWall()[GetTerrainIndex(x, y)];
	}

	float TerrainPhysics::RequestTerrainHeight(float xf, float yf)
	{
		if (_data->getAttributes() == nullptr ? nullptr : _data->getAttributes()->getTerrainWall().empty() || xf < 0 || yf < 0 || _data->getHeightMap().empty() || std::isnan(xf) || std::isnan(yf))
		{
			return 0.0f;
		}

		xf /= Constants::TERRAIN_SCALE;
		yf /= Constants::TERRAIN_SCALE;

		int xi = static_cast<int>(xf), yi = static_cast<int>(yf);
		int index = GetTerrainIndex(xi, yi);

		if (index < _data->getAttributes()->getTerrainWall().size() && _data->getAttributes()->getTerrainWall()[index]::HasFlag(TWFlags::Height))
		{
			return SpecialHeight;
		}

		float xd = xf - xi, yd = yf - yi;
		int x1 = xi & Constants::TERRAIN_SIZE_MASK, y1 = yi & Constants::TERRAIN_SIZE_MASK;
		int x2 = (xi + 1) & Constants::TERRAIN_SIZE_MASK, y2 = (yi + 1) & Constants::TERRAIN_SIZE_MASK;

		int i1 = y1 * Constants::TERRAIN_SIZE + x1;
		int i2 = y1 * Constants::TERRAIN_SIZE + x2;
		int i3 = y2 * Constants::TERRAIN_SIZE + x2;
		int i4 = y2 * Constants::TERRAIN_SIZE + x1;

		float h1 = _data->getHeightMap()[i1]->R;
		float h2 = _data->getHeightMap()[i2]->R;
		float h3 = _data->getHeightMap()[i3]->R;
		float h4 = _data->getHeightMap()[i4]->R;

		return (1 - xd) * (1 - yd) * h1 + xd * (1 - yd) * h2 + xd * yd * h3 + (1 - xd) * yd * h4;
	}

	Vector3 *TerrainPhysics::RequestTerrainLight(float xf, float yf, float ambientLight)
	{
		if (_data->getAttributes() == nullptr ? nullptr : _data->getAttributes()->getTerrainWall().empty() || xf < 0 || yf < 0 || _data->getFinalLightMap().empty())
		{
			return Vector3::One;
		}

		xf /= Constants::TERRAIN_SCALE;
		yf /= Constants::TERRAIN_SCALE;

		int xi = static_cast<int>(xf), yi = static_cast<int>(yf);
		float xd = xf - xi, yd = yf - yi;

		int i1 = xi + yi * Constants::TERRAIN_SIZE;
		int i2 = (xi + 1) + yi * Constants::TERRAIN_SIZE;
		int i3 = (xi + 1) + (yi + 1) * Constants::TERRAIN_SIZE;
		int i4 = xi + (yi + 1) * Constants::TERRAIN_SIZE;

		if (static_cast<unsigned int>(i1) >= static_cast<unsigned int>(_data->getFinalLightMap().size()) || static_cast<unsigned int>(i2) >= static_cast<unsigned int>(_data->getFinalLightMap().size()) || static_cast<unsigned int>(i3) >= static_cast<unsigned int>(_data->getFinalLightMap().size()) || static_cast<unsigned int>(i4) >= static_cast<unsigned int>(_data->getFinalLightMap().size()))
		{
			return Vector3::Zero;
		}

		// Avoid array allocation - calculate channels directly
		float r = MathHelper::Lerp(MathHelper::Lerp(GetChannel(_data->getFinalLightMap()[i1], 0), GetChannel(_data->getFinalLightMap()[i4], 0), yd), MathHelper::Lerp(GetChannel(_data->getFinalLightMap()[i2], 0), GetChannel(_data->getFinalLightMap()[i3], 0), yd), xd);

		float g = MathHelper::Lerp(MathHelper::Lerp(GetChannel(_data->getFinalLightMap()[i1], 1), GetChannel(_data->getFinalLightMap()[i4], 1), yd), MathHelper::Lerp(GetChannel(_data->getFinalLightMap()[i2], 1), GetChannel(_data->getFinalLightMap()[i3], 1), yd), xd);

		float b = MathHelper::Lerp(MathHelper::Lerp(GetChannel(_data->getFinalLightMap()[i1], 2), GetChannel(_data->getFinalLightMap()[i4], 2), yd), MathHelper::Lerp(GetChannel(_data->getFinalLightMap()[i2], 2), GetChannel(_data->getFinalLightMap()[i3], 2), yd), xd);

		Vector2 tempVar(xf * Constants::TERRAIN_SCALE, yf * Constants::TERRAIN_SCALE);
		auto result = new Vector3(r, g, b) + new Vector3(ambientLight * 255.0f) + _lightManager->EvaluateDynamicLight(&tempVar);
		Vector3 tempVar2(255.0f);
		result = Vector3::Clamp(result, Vector3::Zero, &tempVar2);

//C# TO C++ CONVERTER TODO TASK: A 'delete result' statement was not added since result was passed to a method or constructor. Handle memory management manually.
		return result / 255.0f;
	}

	unsigned char TerrainPhysics::GetBaseTextureIndexAt(int x, int y)
	{
		if (_data->getMapping().Layer1.empty() || _data->getMapping().Layer2.empty() || _data->getMapping().Alpha.empty())
		{
			return 0;
		}

		x = Math::Clamp(x, 0, Constants::TERRAIN_SIZE - 1);
		y = Math::Clamp(y, 0, Constants::TERRAIN_SIZE - 1);
		int idx = GetTerrainIndex(x, y);
		unsigned char alpha = _data->getMapping().Alpha[idx];
		return alpha == 255 ? _data->getMapping().Layer2[idx] : _data->getMapping().Layer1[idx];
	}

	unsigned char TerrainPhysics::GetChannel(Color *c, int index)
	{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			return index switch
	//			{
	//				0 => c.R,
	//				1 => c.G,
	//				2 => c.B,
	//				_ => throw new ArgumentOutOfRangeException(),
	//			};
	}

	int TerrainPhysics::GetTerrainIndex(float xf, float yf)
	{
		xf /= Constants::TERRAIN_SCALE;
		yf /= Constants::TERRAIN_SCALE;

		int xi = static_cast<int>(xf), yi = static_cast<int>(yf);
		int index = GetTerrainIndex(xi, yi);

		return index;
	}

	int TerrainPhysics::GetTerrainIndex(int x, int y)
	{
		return y * Constants::TERRAIN_SIZE + x;
	}
}
