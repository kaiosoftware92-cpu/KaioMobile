#include "Margin.h"

namespace Client::Main::Models
{

Margin Margin::_empty = default;

	Margin Margin::getEmpty()
	{
		return _empty;
	}
}
