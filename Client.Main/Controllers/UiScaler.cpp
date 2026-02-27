//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "UiScaler.h"
#include "../Constants.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controllers
{

Point *UiScaler::VirtualSize = new Point(1280, 720);
Point *UiScaler::ActualSize = new Point(1280, 720);
float UiScaler::ScaleX = 1.0f;
float UiScaler::ScaleY = 1.0f;
float UiScaler::Scale = 1.0f;
float UiScaler::InverseScaleX = 1.0f;
float UiScaler::InverseScaleY = 1.0f;
float UiScaler::InverseScale = 1.0f;
Vector2 *UiScaler::Offset = Vector2::Zero;
Matrix *UiScaler::SpriteTransform = Matrix::Identity;
ScaleMode UiScaler::Mode = ScaleMode::Uniform;
bool UiScaler::IsConfigured = false;

	Point *UiScaler::getVirtualSize()
	{
		return VirtualSize;
	}

	void UiScaler::setVirtualSize(Point *value)
	{
		VirtualSize = value;
	}

	Point *UiScaler::getActualSize()
	{
		return ActualSize;
	}

	void UiScaler::setActualSize(Point *value)
	{
		ActualSize = value;
	}

	float UiScaler::getScaleX()
	{
		return ScaleX;
	}

	void UiScaler::setScaleX(float value)
	{
		ScaleX = value;
	}

	float UiScaler::getScaleY()
	{
		return ScaleY;
	}

	void UiScaler::setScaleY(float value)
	{
		ScaleY = value;
	}

	float UiScaler::getScale()
	{
		return Scale;
	}

	void UiScaler::setScale(float value)
	{
		Scale = value;
	}

	float UiScaler::getInverseScaleX()
	{
		return InverseScaleX;
	}

	void UiScaler::setInverseScaleX(float value)
	{
		InverseScaleX = value;
	}

	float UiScaler::getInverseScaleY()
	{
		return InverseScaleY;
	}

	void UiScaler::setInverseScaleY(float value)
	{
		InverseScaleY = value;
	}

	float UiScaler::getInverseScale()
	{
		return InverseScale;
	}

	void UiScaler::setInverseScale(float value)
	{
		InverseScale = value;
	}

	Vector2 *UiScaler::getOffset()
	{
		return Offset;
	}

	void UiScaler::setOffset(Vector2 *value)
	{
		Offset = value;
	}

	Matrix *UiScaler::getSpriteTransform()
	{
		return SpriteTransform;
	}

	void UiScaler::setSpriteTransform(Matrix *value)
	{
		SpriteTransform = value;
	}

	ScaleMode UiScaler::getMode()
	{
		return Mode;
	}

	void UiScaler::setMode(ScaleMode value)
	{
		Mode = value;
	}

	bool UiScaler::getIsConfigured()
	{
		return IsConfigured;
	}

	void UiScaler::setIsConfigured(bool value)
	{
		IsConfigured = value;
	}

	void UiScaler::Configure(int actualWidth, int actualHeight, int virtualWidth, int virtualHeight, ScaleMode mode)
	{
		// Ignore invalid dimensions (can happen in constructor before window is ready)
		if (actualWidth <= 0 || actualHeight <= 0 || virtualWidth <= 0 || virtualHeight <= 0)
		{
			return;
		}

		Point tempVar(actualWidth, actualHeight);
		setActualSize(&tempVar);
		Point tempVar2(virtualWidth, virtualHeight);
		setVirtualSize(&tempVar2);
		setMode(mode);

		switch (mode)
		{
			case ScaleMode::Uniform:
				ConfigureUniform();
				break;
			case ScaleMode::Stretch:
				ConfigureStretch();
				break;
		}

		setIsConfigured(true);
	}

	void UiScaler::ConfigureUniform()
	{
		float scaleX = static_cast<float>(getActualSize()->X) / getVirtualSize()->X;
		float scaleY = static_cast<float>(getActualSize()->Y) / getVirtualSize()->Y;

		setScale(MathF::Max(std::min(scaleX, scaleY), MinScale));
		setScaleX(getScale());
		setScaleY(getScale());

		setInverseScale(1.0f / getScale());
		setInverseScaleX(getInverseScale());
		setInverseScaleY(getInverseScale());

		float scaledWidth = getVirtualSize()->X * getScale();
		float scaledHeight = getVirtualSize()->Y * getScale();

		Vector2 tempVar(MathF::Max(0.0f, (getActualSize()->X - scaledWidth) * 0.5f), MathF::Max(0.0f, (getActualSize()->Y - scaledHeight) * 0.5f));
		setOffset(&tempVar);

		// Apply render scale to the transform
		float finalScale = getScale() * Constants::RENDER_SCALE;
		auto transform = Matrix::CreateScale(finalScale, finalScale, 1.0f);
		transform->Translation = new Vector3(getOffset() * Constants::RENDER_SCALE, 0.0f);
		setSpriteTransform(transform);
	}

	void UiScaler::ConfigureStretch()
	{
		setScaleX(MathF::Max(static_cast<float>(getActualSize()->X) / getVirtualSize()->X, MinScale));
		setScaleY(MathF::Max(static_cast<float>(getActualSize()->Y) / getVirtualSize()->Y, MinScale));
		setScale(std::min(getScaleX(), getScaleY())); // For backward compatibility

		setInverseScaleX(1.0f / getScaleX());

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
