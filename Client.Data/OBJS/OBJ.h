#pragma once

#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::OBJS { class IMapObject; }

namespace Client::Data::OBJS
{
	class OBJ
	{
	private:
		unsigned char Version = 0;
		int MapNumber = 0;
		std::vector<IMapObject*> Objects = [];

	public:
		unsigned char getVersion() const;
		void setVersion(unsigned char value);
		int getMapNumber() const;
		void setMapNumber(int value);
		std::vector<IMapObject*> getObjects() const;
		void setObjects(const std::vector<IMapObject*> &value);
	};
}
