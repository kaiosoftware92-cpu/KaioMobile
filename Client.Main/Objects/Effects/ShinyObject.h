#pragma once

#include "../SpriteObject.h"
#include <string>

namespace Client::Main::Objects::Effects
{
	class EffectShiny1 : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;
	};

	class EffectShiny2 : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;
	};

	class EffectShiny3 : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;
	};

	class EffectShiny4 : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;
	};

	class EffectShiny5 : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;
	};

	class EffectEye : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;
	};

	class EffectRing : public SpriteObject
	{
	public:
		std::wstring getTexturePath() const override;
	};
}
