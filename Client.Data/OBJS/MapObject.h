#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

namespace Client::Data::OBJS
{
	class IMapObject
	{
	public:
		virtual short getType() const = 0;
		virtual Vector3 getPosition() const = 0;
		virtual Vector3 getAngle() const = 0;
		virtual float getScale() const = 0;
	};

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 1)] public struct MapObjectV0 : IMapObject
	class MapObjectV0 : public IMapObject
	{
	private:
		short Type = 0;
		Vector3 Position;
		Vector3 Angle;
		float Scale = 0;

	public:
		short getType() const override;
		void setType(short value) override;
		Vector3 getPosition() const override;
		void setPosition(Vector3 value) override;
		Vector3 getAngle() const override;
		void setAngle(Vector3 value) override;
		float getScale() const override;
		void setScale(float value) override;
	};


//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 1)] public struct MapObjectV1 : IMapObject
	class MapObjectV1 : public IMapObject
	{
	private:
		short Type = 0;
		Vector3 Position;
		Vector3 Angle;
		float Scale = 0;
		unsigned char UnknownX = 0;
		unsigned char UnknownY = 0;

	public:
		short getType() const override;
		void setType(short value) override;
		Vector3 getPosition() const override;
		void setPosition(Vector3 value) override;
		Vector3 getAngle() const override;
		void setAngle(Vector3 value) override;
		float getScale() const override;
		void setScale(float value) override;

		unsigned char getUnknownX() const;
		void setUnknownX(unsigned char value);
		unsigned char getUnknownY() const;
		void setUnknownY(unsigned char value);
	};

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 1)] public struct MapObjectV2 : IMapObject
	class MapObjectV2 : public IMapObject
	{
	private:
		short Type = 0;
		Vector3 Position;
		Vector3 Angle;
		float Scale = 0;
		unsigned char UnknownX = 0;
		unsigned char UnknownY = 0;
		unsigned char UnknownZ = 0;

	public:
		short getType() const override;
		void setType(short value) override;
		Vector3 getPosition() const override;
		void setPosition(Vector3 value) override;
		Vector3 getAngle() const override;
		void setAngle(Vector3 value) override;
		float getScale() const override;
		void setScale(float value) override;

		unsigned char getUnknownX() const;
		void setUnknownX(unsigned char value);
		unsigned char getUnknownY() const;
		void setUnknownY(unsigned char value);
		unsigned char getUnknownZ() const;
		void setUnknownZ(unsigned char value);
	};

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 1)] public struct MapObjectV3 : IMapObject
	class MapObjectV3 : public IMapObject
	{
	private:
		short Type = 0;
		Vector3 Position;
		Vector3 Angle;
		float Scale = 0;
		unsigned char UnknownX = 0;
		unsigned char UnknownY = 0;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
