#include "CategorizedChildren.h"

using namespace static MUnique::OpenMU::Network::Packets::ClientToServer::LahapJewelMixRequest;

namespace Client::Main::Helpers
{

	ActionDisposable::ActionDisposable(std::function<void()> dispose)
	{
		_dispose = dispose;
	}

	ActionDisposable::~ActionDisposable()
	{
		_dispose == nullptr ? nullptr : _dispose->Invoke();
		_dispose = nullptr;
	}
