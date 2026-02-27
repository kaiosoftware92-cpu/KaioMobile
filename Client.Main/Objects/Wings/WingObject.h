#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../Client.Main.Objects.ModelObject.h"
#include <string>
#include <vector>
#include <cmath>
#include <limits>
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class SpriteObject; }

using namespace Client::Main::Content;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Effects;
using namespace Client::Data::BMD;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controls::UI::Game::Inventory;

namespace Client::Main::Objects::Wings
{
	class CustomEffect
	{
	private:
		int BoneID = 0;
		EffectType EffectID = static_cast<EffectType>(0);
		Vector3 *Angle;
		Vector3 *Position;
		float Scale = 0;
		Vector3 *Color;
		SpriteObject *Effect;

	public:
		int getBoneID() const;
		void setBoneID(int value);
		EffectType getEffectID() const;
		void setEffectID(EffectType value);
		Vector3 *getAngle() const;
		void setAngle(Vector3 *value);
		Vector3 *getPosition() const;
		void setPosition(Vector3 *value);
		float getScale() const;
		void setScale(float value);
		Vector3 *getColor() const;
		void setColor(Vector3 *value);
		SpriteObject *getEffect() const;
		void setEffect(SpriteObject *value);
	};

	class WingObject : public ModelObject, public IVertexDeformer
	{
	private:
		std::vector<CustomEffect*> _effects = std::vector<CustomEffect*>();

	public:
		virtual ~WingObject()
		{
			delete _savedPosition;
			delete _savedAngle;
		}

		std::vector<CustomEffect*> getEffects() const;
		void setEffects(const std::vector<CustomEffect*> &value);

	private:
		static constexpr int DefaultWingBoneLink = 47;
		// Strength is a fraction of cape height used as lateral offset.
		static constexpr float CapeFlutterStrength = 0.1f;
		static constexpr float CapeFlutterFrequency = 2.5f; // radians/sec multiplier
		static constexpr float TwoPi = MathF::PI * 2.0f;
		// Manual tuning for cape placement/orientation (local space, radians).
		// Adjust these if the robe needs to sit closer/further or rotated.
		static Vector3 *const CapePositionOffset;
		static Vector3 *const CapeAngleOffset;

		bool _isCapeLike = false;
		bool _savedBaseTransform = false;
		Vector3 *_savedPosition;
		Vector3 *_savedAngle;
		float _capeTimeSeconds = 0;
		const float _flutterSeed1;
		const float _flutterSeed2;
		const float _flutterSeed3;
		int _capeVerticalAxis = 2; // 0=X, 1=Y, 2=Z
		float _capeMinAxis = 0;
		float _capeMaxAxis = 0;
		bool _capeHasExtents = false;

		short _type = 0;
	public:
		short getType() const;
		void setType(short value);

	private:
		short itemIndex = -1;
	public:
		short getItemIndex() const;
		void setItemIndex(short value);

		WingObject();

	protected:
		float GetDepthBias() override;

	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangeType()
		Task *OnChangeType();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangeIndex()
		Task *OnChangeIndex();

		void ApplyCapeState(bool isCape);

	protected:
		IVertexDeformer *GetVertexDeformer() override;

	public:
		Vector3 *DeformVertex(BMDTextureVertex const vertex, Vector3 *const transformedPosition) override;

	private:
		void UpdateCapeExtents();

		static float GetAxisComponent(System::Numerics::Vector3 v, int axis);

		static void GetLateralAxes(int verticalAxis, int &axisA, int &axisB);

		static Vector3 *AddAxisOffset(Vector3 *v, int axis, float delta);

		static float Hash01(System::Numerics::Vector3 p, short node);

		static float Fract(float v);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
