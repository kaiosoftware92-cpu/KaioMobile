#pragma once

namespace Client::Main::Models
{
	class Margin
	{
	private:
		static Margin _empty;

	public:
		int Top = 0;
		int Right = 0;
		int Bottom = 0;
		int Left = 0;

		static Margin getEmpty();
	};
}
