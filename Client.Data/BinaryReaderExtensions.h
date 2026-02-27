#pragma once

#include <string>

namespace Client::Data
{
	class BinaryReaderExtensions final
	{
	public:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public static string ReadString(this BinaryReader br, int length, Encoding? encoding = null)
		static std::wstring ReadString(BinaryReader *br, int length, Encoding *encoding = nullptr);

//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		public static T ReadStruct<[System.Diagnostics.CodeAnalysis.DynamicallyAccessedMembers(System.Diagnostics.CodeAnalysis.DynamicallyAccessedMemberTypes.PublicConstructors | System.Diagnostics.CodeAnalysis.DynamicallyAccessedMemberTypes.NonPublicConstructors)] T>(this BinaryReader br) where T : struct
//		{
//			int size = Marshal.SizeOf<T>();
//			byte[] buffer = br.ReadBytes(size);
//			GCHandle handle = GCHandle.Alloc(buffer, GCHandleType.Pinned);
//
//			try
//			{
//				IntPtr ptr = handle.AddrOfPinnedObject();
//				return Marshal.PtrToStructure<T>(ptr);
//			}
//			finally
//			{
//				handle.Free();
//			}
//		}

//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		public static T[] ReadStructArray<[System.Diagnostics.CodeAnalysis.DynamicallyAccessedMembers(System.Diagnostics.CodeAnalysis.DynamicallyAccessedMemberTypes.PublicConstructors | System.Diagnostics.CodeAnalysis.DynamicallyAccessedMemberTypes.NonPublicConstructors)] T>(this BinaryReader br, int length) where T : struct
//		{
//			var structs = new T[length];
//
//			for (int i = 0; i < length; i++)
//			{
//				structs[i] = br.ReadStruct<T>();
//			}
//
//			return structs;
//		}
	};
}
