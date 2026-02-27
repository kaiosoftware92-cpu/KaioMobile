#pragma once

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controllers
{
	enum class ScaleMode
	{
		/// <summary>
		/// Uniform scaling with letterboxing/pillarboxing.
		/// Maintains aspect ratio, adds black bars if needed.
		/// </summary>
		Uniform,

		/// <summary>
		/// Stretches to fill entire screen.
		/// May distort aspect ratio but no black bars.
		/// </summary>
		Stretch
	};

	/// <summary>
	/// Centralizes UI scaling between the virtual layout resolution and the physical back buffer.
	/// </summary>
	class UiScaler final
	{
	private:
		static Point *VirtualSize;
		static Point *ActualSize;
		static float ScaleX;
		static float ScaleY;
		static float Scale;
		static float InverseScaleX;
		static float InverseScaleY;
		static float InverseScale;
		static Vector2 *Offset;
		static Matrix *SpriteTransform;
		static ScaleMode Mode;
		static bool IsConfigured;

		static constexpr float MinScale = 0.0001f;

	public:
		static Point *getVirtualSize();
		static void setVirtualSize(Point *value);
		static Point *getActualSize();
		static void setActualSize(Point *value);

		/// <summary>
		/// Scale factor X (virtual to actual). In Uniform mode, ScaleX == ScaleY.
		/// </summary>
		static float getScaleX();
		static void setScaleX(float value);

		/// <summary>
		/// Scale factor Y (virtual to actual). In Uniform mode, ScaleX == ScaleY.
		/// </summary>
		static float getScaleY();
		static void setScaleY(float value);

		/// <summary>
		/// Uniform scale (min of ScaleX, ScaleY). For backward compatibility.
		/// </summary>
		static float getScale();
		static void setScale(float value);

		/// <summary>
		/// Inverse scale X (actual to virtual).
		/// </summary>
		static float getInverseScaleX();
		static void setInverseScaleX(float value);

		/// <summary>
		/// Inverse scale Y (actual to virtual).
		/// </summary>
		static float getInverseScaleY();
		static void setInverseScaleY(float value);

		/// <summary>
		/// Inverse uniform scale. For backward compatibility.
		/// </summary>
		static float getInverseScale();
		static void setInverseScale(float value);

		static Vector2 *getOffset();
		static void setOffset(Vector2 *value);
		static Matrix *getSpriteTransform();
		static void setSpriteTransform(Matrix *value);
		static ScaleMode getMode();
		static void setMode(ScaleMode value);

		/// <summary>
		/// Indicates if UiScaler has been properly configured with valid screen dimensions.
		/// </summary>
		static bool getIsConfigured();
		static void setIsConfigured(bool value);

		static void Configure(int actualWidth, int actualHeight, int virtualWidth, int virtualHeight, ScaleMode mode = ScaleMode::Uniform);

	private:
		static void ConfigureUniform();

		static void ConfigureStretch();

		/// <summary>
		/// Converts actual screen coordinates to virtual coordinates.
		/// </summary>
	public:
		static Point *ToVirtual(Point *actual);

		/// <summary>
		/// Converts virtual coordinates to actual screen coordinates.
		/// </summary>
		static Point *ToActual(Point *virtualPoint);

		/// <summary>
		/// Converts a virtual rectangle to actual screen rectangle.
		/// </summary>
		static Rectangle *ToActual(Rectangle *virtualRect);

		/// <summary>
		/// Converts a virtual Vector2 to actual screen Vector2.
		/// </summary>
		static Vector2 *ToActual(Vector2 *virtualPos);

		/// <summary>
		/// Converts actual screen Vector2 to virtual Vector2.
		/// </summary>
		static Vector2 *ToVirtual(Vector2 *actual);
	};
}
