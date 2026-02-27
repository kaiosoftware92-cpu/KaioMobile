#pragma once

namespace Client::Main::Core::Utilities
{
	/// <summary>
	///  Attribute to mark methods as handlers for specific network packets, identified by their main and sub codes.
	///  This attribute is used to route incoming packets to the appropriate handling methods.
	/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [AttributeUsage(AttributeTargets.Method, Inherited = false, AllowMultiple = false)] public sealed class PacketHandlerAttribute : Attribute
	class PacketHandlerAttribute final : public Attribute
	{
	private:
		unsigned char MainCode = 0;
		unsigned char SubCode = 0;

		/// <summary>
		/// Gets the main operation code of the packet that this handler is designed to process.
		/// </summary>
	public:
		unsigned char getMainCode() const;

		/// <summary>
		/// Gets the sub-operation code of the packet that this handler is designed to process.
		/// </summary>
		unsigned char getSubCode() const;

		/// <summary>
		/// Initializes a new instance of the <see cref="PacketHandlerAttribute"/> class.
		/// </summary>
		/// <param name="mainCode">The main operation code of the packet.</param>
		/// <param name="subCode">The sub-operation code of the packet. Use 0xFF if the packet does not have a sub-code.</param>
		PacketHandlerAttribute(unsigned char mainCode, unsigned char subCode);
	};
}
