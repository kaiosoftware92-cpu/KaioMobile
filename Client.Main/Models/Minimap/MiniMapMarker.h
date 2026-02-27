#pragma once

#include <string>

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Models
{
	enum class MiniMapMarkerKind
	{
		None = 0,
		NPC = 1,
		Portal = 2
		// Add other kinds if needed
	};

	class MiniMapMarker
	{
	private:
		MiniMapMarkerKind Kind = static_cast<MiniMapMarkerKind>(0);
		Vector2 *Location;
		float Rotation = 0;
		std::wstring Name;
		int ID = 0;

	public:
		MiniMapMarkerKind getKind() const;
		void setKind(MiniMapMarkerKind value);
		Vector2 *getLocation() const;
		void setLocation(Vector2 *value);
		float getRotation() const;
		void setRotation(float value);
		std::wstring getName() const;
		void setName(const std::wstring &value);
		int getID() const;
		void setID(int value);
	};
}
