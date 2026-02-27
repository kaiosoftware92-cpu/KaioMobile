#pragma once

#include <vector>

namespace Client::Data::OZB
{
	class OZB
	{
	private:
		unsigned char Version = 0;
		int Width = 0;
		int Height = 0;
		std::vector<Color> Data = [];

	public:
		unsigned char getVersion() const;
		void setVersion(unsigned char value);
		int getWidth() const;
		void setWidth(int value);
		int getHeight() const;
		void setHeight(int value);
		std::vector<Color> getData() const;
		void setData(const std::vector<Color> &value);
	};
}
