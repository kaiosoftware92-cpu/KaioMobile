//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "PacketBuilder.h"

using namespace Client::Main::Core::Client;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ClientToServer;
using namespace MUnique::OpenMU::Network::Packets::ConnectServer;

namespace Client::Main::Networking::PacketHandling
{

	int PacketBuilder::BuildLoginPacket(IBufferWriter<unsigned char> *writer, const std::wstring &username, const std::wstring &password, std::vector<unsigned char> &clientVersion, std::vector<unsigned char> &clientSerial, std::vector<unsigned char> &xor3Keys)
	{
		int length = LoginLongPassword->Length;
		auto memory = writer->GetMemory(length).Slice(0, length);
		auto packet = new LoginLongPassword(memory);

		// Prepare spans to avoid allocations
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'stackalloc' in C++:
		Span<unsigned char> *userSpan = stackalloc unsigned char[packet->Username->Length];
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'stackalloc' in C++:
		Span<unsigned char> *passSpan = stackalloc unsigned char[packet->Password->Length];

		Encoding::ASCII->GetBytes(username, userSpan);
		Encoding::ASCII->GetBytes(password, passSpan);

		userSpan->CopyTo(packet->Username);
		passSpan->CopyTo(packet->Password);

		// XOR3 encryption in-place
		EncryptXor3(packet->Username, xor3Keys);
		EncryptXor3(packet->Password, xor3Keys);

		packet->TickCount = static_cast<unsigned int>(Environment::TickCount);
		clientVersion.CopyTo(packet->ClientVersion);
		clientSerial.CopyTo(packet->ClientSerial);

		delete packet;
		return length;
	}

	int PacketBuilder::BuildRequestCharacterListPacket(IBufferWriter<unsigned char> *writer)
	{
		int length = RequestCharacterList->Length;
		auto memory = writer->GetMemory(length).Slice(0, length);
		_ = new RequestCharacterList(memory);
		return length;
	}

	int PacketBuilder::BuildPublicChatMessagePacket(IBufferWriter<unsigned char> *writer, const std::wstring &characterName, const std::wstring &message)
	{
		int messageBytes = Encoding::UTF8->GetByteCount(message);
		int length = PublicChatMessage::GetRequiredSize(messageBytes);
		auto memory = writer->GetMemory(length).Slice(0, length);
		auto packet = new PublicChatMessage(memory);

		packet->Character = characterName;
		packet->Message = message;

		delete packet;
		return length;
	}

	int PacketBuilder::BuildWhisperMessagePacket(IBufferWriter<unsigned char> *writer, const std::wstring &receiverName, const std::wstring &message)
	{
		int messageBytes = Encoding::UTF8->GetByteCount(message);
		int length = WhisperMessage::GetRequiredSize(messageBytes);
		auto memory = writer->GetMemory(length).Slice(0, length);
		auto packet = new WhisperMessage(memory);

		packet->ReceiverName = receiverName;
		packet->Message = message;

		delete packet;
		return length;
	}

	int PacketBuilder::BuildSelectCharacterPacket(IBufferWriter<unsigned char> *writer, const std::wstring &characterName)
	{
		int length = SelectCharacter->Length;
		auto memory = writer->GetMemory(length).Slice(0, length);
		auto packet = new SelectCharacter(memory);

		packet->Name = characterName;

		delete packet;
		return length;
	}

	int PacketBuilder::BuildLogoutRequestPacket(IBufferWriter<unsigned char> *writer, LogOutType *type)
	{
		int length = LogOut->Length;
		auto memory = writer->GetMemory(length).Slice(0, length);
		auto packet = new LogOut(memory);

		packet->Type = type;

		delete packet;
		return length;
	}

	int PacketBuilder::BuildClientReadyAfterMapChangePacket(IBufferWriter<unsigned char> *writer)
	{
		int length = ClientReadyAfterMapChange->Length;
		auto memory = writer->GetMemory(length).Slice(0, length);
		_ = new ClientReadyAfterMapChange(memory);
		return length;
	}

	int PacketBuilder::BuildInstantMoveRequestPacket(IBufferWriter<unsigned char> *writer, unsigned char x, unsigned char y)
	{
		int length = InstantMoveRequest->Length;
		auto memory = writer->GetMemory(length).Slice(0, length);
		auto packet = new InstantMoveRequest(memory);

		packet->TargetX = x;
		packet->TargetY = y;

		delete packet;
		return length;
	}

	int PacketBuilder::BuildWalkRequestPacket(IBufferWriter<unsigned char> *writer, unsigned char startX, unsigned char startY, std::vector<unsigned char> &path)
	{
		if (path.empty() || path.empty())
		{
			return 0;
		}

		int stepsBytes = (path.size() + 1) / 2;
		int length = WalkRequest::GetRequiredSize(stepsBytes);
		auto memory = writer->GetMemory(length).Slice(0, length);
		auto packet = new WalkRequest(memory);

		packet->SourceX = startX;
		packet->SourceY = startY;
		packet->StepCount = static_cast<unsigned char>(path.size());
		packet->TargetRotation = path[path.size() - 1];

		auto directions = packet->Directions;
		int idx = 0;
		for (int i = 0; i < stepsBytes; i++)
		{
			unsigned char high = idx < path.size() ? path[idx++] : static_cast<unsigned char>(0x0F);
			unsigned char low = idx < path.size() ? path[idx++] : static_cast<unsigned char>(0x0F);
			directions[i] = static_cast<unsigned char>((high << 4) | (low & 0x0F));
		}

		delete packet;
		return length;
	}

	int PacketBuilder::BuildPickupItemRequestPacket(IBufferWriter<unsigned char> *writer, unsigned short itemId, TargetProtocolVersion version)
	{
		if (version == TargetProtocolVersion::Version097 || version == TargetProtocolVersion::Season6)
		{
			int length = PickupItemRequest->Length;
			auto memory = writer->GetMemory(length).Slice(0, length);
			auto packet = new PickupItemRequest(memory);
			packet->ItemId = itemId;

			delete packet;
			return length;
		}
		else
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
