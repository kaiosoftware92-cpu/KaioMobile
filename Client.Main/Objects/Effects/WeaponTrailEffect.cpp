//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "WeaponTrailEffect.h"
#include "../Client.Main.Objects.ModelObject.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::function<Vector3*()> WeaponTrailEffect::getSamplePoint() const
	{
		return SamplePoint;
	}

	void WeaponTrailEffect::setSamplePoint(const std::function<Vector3*()> &value)
	{
		SamplePoint = value;
	}

	WeaponTrailEffect::WeaponTrailEffect()
	{
		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);
		BoundingBox tempVar(Vector3::Zero, Vector3::Zero);
		setBoundingBoxLocal(&tempVar);
	}

	void WeaponTrailEffect::SetTrailColor(Color *baseColor)
	{
		auto vec = baseColor->ToVector4();
		_startColor = new Vector4(vec->X, vec->Y, vec->Z, 0.16f);
		_endColor = new Vector4(vec->X, vec->Y, vec->Z, 0.0f);
	}

	void WeaponTrailEffect::ResetTrail()
	{
		_samples.clear();
		_hasLast = false;
		_timeSinceLastSample = 0.0f;
		_lastPosition = Vector3::Zero;
	}

	void WeaponTrailEffect::ConfigureStyle(std::optional<float> &duration, std::optional<float> &minDistance, std::optional<float> &maxSampleInterval, std::optional<float> &baseWidth, std::optional<float> &maxWidth, std::optional<float> &widthFromSpeed, std::optional<float> &alphaFromSpeed, std::optional<float> &startAlpha, std::optional<float> &endAlpha)
	{
		if (duration)
		{
			_trailDuration = MathF::Max(0.02f, duration.value());
		}
		if (minDistance)
		{
			_minDistance = MathF::Max(0.5f, minDistance.value());
			_minDistanceSq = _minDistance * _minDistance;
		}
		if (maxSampleInterval)
		{
			_maxSampleInterval = MathF::Max(0.001f, maxSampleInterval.value());
		}
		if (baseWidth)
		{
			_baseWidth = MathF::Max(0.25f, baseWidth.value());
		}
		if (maxWidth)
		{
			_maxWidth = MathF::Max(_baseWidth + 0.5f, maxWidth.value());
		}
		if (widthFromSpeed)
		{
			_widthFromSpeed = MathF::Max(0.0f, widthFromSpeed.value());
		}
		if (alphaFromSpeed)
		{
			_alphaFromSpeed = MathF::Max(0.0f, alphaFromSpeed.value());
		}
		if (startAlpha)
		{
			_startColor->W = MathHelper::Clamp(startAlpha.value(), 0.0f, 1.0f);
		}
		if (endAlpha)
		{
			_endColor->W = MathHelper::Clamp(endAlpha.value(), 0.0f, 1.0f);
		}
	}

	void WeaponTrailEffect::SetTipFromModel(BMD *model)
	{
		if (model == nullptr ? nullptr : model->getMeshes().empty())
		{
			_localTipOffset = Vector3::Zero;
			return;
		}

		Vector3 *farthest = Vector3::Zero;
		float maxLenSq = 0.0f;

		for (auto mesh : *model->getMeshes())
		{
			auto vertices = mesh->getVertices();
			if (vertices.empty())
			{
				continue;
			}

			for (int i = 0; i < vertices.size(); i++)
			{
				auto pos = vertices[i].Position;
				float lenSq = pos->X * pos->X + pos->Y * pos->Y + pos->Z * pos->Z;
				if (lenSq > maxLenSq)
				{
					maxLenSq = lenSq;
					farthest = new Vector3(pos->X, pos->Y, pos->Z);
				}
			}
		}

		_localTipOffset = maxLenSq > 0 ? farthest : Vector3::Zero;

		if (maxLenSq > 0)
		{
			float length = MathF::Sqrt(maxLenSq);
			_baseWidth = MathHelper::Clamp(length * 0.03f, 2.0f, 8.0f);
			_maxWidth = MathHelper::Clamp(length * 0.06f, _baseWidth + 1.0f, 12.0f);
			_minDistance = MathHelper::Clamp(length * 0.04f, 2.5f, 10.0f);
		}

		delete farthest;
	}

	void WeaponTrailEffect::Update(GameTime *gameTime)
	{
		auto parentModel = dynamic_cast<ModelObject*>(getParent());

		// Keep visibility in sync with the weapon to avoid trailing after it is hidden.
		if (parentModel != nullptr)
		{
			setHidden(parentModel->getHidden() || parentModel->getModel() == nullptr);
			if (parentModel->getLowQuality())
			{
				_samples.clear();
				_hasLast = false;
				EffectObject::Update(gameTime);
				return;
			}
		}

		if (getHidden())
		{
			_samples.clear();
			_hasLast = false;
			EffectObject::Update(gameTime);
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		if (dt <= 0.0f)
		{
			EffectObject::Update(gameTime);
			return;
		}

		for (int i = _samples.size() - 1; i >= 0; i--)
		{
			auto sample = _samples[i];
			sample.Age += dt;
			if (sample.Age >= _trailDuration)
			{
				_samples.erase(_samples.begin() + i);
				continue;
			}
			_samples[i] = sample;
		}

		Vector3 *current = SampleCurrent();

		if (!_hasLast)
		{
			AddSample(current, 0.0f);
			_lastPosition = current;
			_hasLast = true;
		}
		else
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
