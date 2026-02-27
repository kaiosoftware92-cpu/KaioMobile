#pragma once

#include <string>

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [AttributeUsage(AttributeTargets.Class, AllowMultiple = false)] public class NpcInfoAttribute : Attribute
class NpcInfoAttribute : public Attribute
{
private:
	unsigned short TypeId = 0;
	std::wstring DisplayName;

public:
	unsigned short getTypeId() const;
	std::wstring getDisplayName() const;

	NpcInfoAttribute(unsigned short typeId, const std::wstring &displayName);
};
