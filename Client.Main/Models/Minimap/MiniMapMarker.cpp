#include "MiniMapMarker.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Models
{

	MiniMapMarkerKind MiniMapMarker::getKind() const
	{
		return Kind;
	}

	void MiniMapMarker::setKind(MiniMapMarkerKind value)
	{
		Kind = value;
	}

	Vector2 *MiniMapMarker::getLocation() const
	{
		return Location;
	}

	void MiniMapMarker::setLocation(Vector2 *value)
	{
		Location = value;
	}

	float MiniMapMarker::getRotation() const
	{
		return Rotation;
	}

	void MiniMapMarker::setRotation(float value)
	{
		Rotation = value;
	}

	std::wstring MiniMapMarker::getName() const
	{
		return Name;
	}

	void MiniMapMarker::setName(const std::wstring &value)
	{
		Name = value;
	}

	int MiniMapMarker::getID() const
	{
		return ID;
	}

	void MiniMapMarker::setID(int value)
	{
		ID = value;
	}
}
