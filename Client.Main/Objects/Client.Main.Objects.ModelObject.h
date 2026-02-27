#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "WorldObject.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <stack>
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <any>

using namespace Client::Data::BMD;
using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Objects::Wings;
using namespace Microsoft::Xna::Framework;

using namespace Client::Data::Texture;
using namespace Client::Main::Graphics;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework::Graphics;

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls;




namespace Client::Main::Objects
{
	/// <summary>
	/// Base class for 3D model objects with skeletal animation support.
	/// Split into partial classes for maintainability:
	/// - ModelObject.cs (this file): Core fields, properties, lifecycle
	/// - ModelObject.Rendering.cs: Draw methods, shader selection, mesh grouping
	/// - ModelObject.Animation.cs: Animation, bone matrix generation, blending
	/// - ModelObject.Buffers.cs: Dynamic buffer management, caching
	/// - ModelObject.Lighting.cs: Dynamic lighting effect preparation
	/// - ModelObject.Shadow.cs: Shadow rendering and matrix calculation
	/// </summary>
	class ModelObject : public WorldObject
	{
	private:
		static ILoggerFactory *AppLoggerFactory;
		float ShadowOpacity = 1.0f;
		Color *Color = getColor()->White;
		ItemDefinition *ItemDefinition;
		std::vector<Matrix*> BoneTransform;
		int CurrentAction = 0;
		int CurrentFrame = 0;
		int ParentBoneLink = -1;
		float BodyHeight = 0;
		BlendState *BlendMeshState = getBlendState()->Additive;
		float AnimationSpeed = 4.0f;
		bool ContinuousAnimation = false;
		bool HoldOnLastFrame = false;
		int ItemLevel = 0;
		bool IsExcellentItem = false;
		bool IsAncientItem = false;
		Vector3 *GlowColor = new Vector3(1.0f, 0.8f, 0.0f);
		float GlowIntensity = 0.0f;
		bool EnableCustomShader = false;
		bool SimpleColorMode = false;
		bool UseSunLight = true;
		int AnimationUpdateStride = 1;

		// Local animation optimization - per object only
	private:
		class LocalAnimationState : public IEquatable<LocalAnimationState>
		{
		public:
			int ActionIndex = 0;
			int Frame0 = 0;
			int Frame1 = 0;
			float InterpolationFactor = 0;

			bool Equals(LocalAnimationState other) override;

			bool Equals(std::any obj);
			int GetHashCode();
		};

	private:
		void Animation(GameTime *gameTime);

	protected:
		void GenerateBoneMatrix(int actionIdx, int frame0, int frame1, float t);

		/// <summary>
		/// Allows derived objects to procedurally adjust the computed bone transforms (in-place).
		/// Return true if any bone was modified.
		/// </summary>
		virtual bool PostProcessBoneTransforms(std::vector<BMDTextureBone*> &bones, std::vector<Matrix*> &boneTransforms);

	private:
		static Quaternion *Nlerp(Quaternion *const q1, Quaternion *const q2, float t);

		void ComputeBoneMatrixTo(int actionIdx, int frame0, int frame1, float t, std::vector<Matrix*> &output);

		/// <summary>
		/// Allows derived objects to provide modified bone transforms for rendering.
		/// Default returns the input bones unchanged.
		/// Useful for lightweight procedural deformations (e.g., cape flutter).
		/// </summary>
	protected:
		virtual std::vector<Matrix*> GetRenderBoneTransforms(std::vector<Matrix*> &bones);

	private:
		bool TryApplyPlayerIdlePose(std::vector<BMDTextureBone*> &bones);

		static Matrix *BuildBoneFromBmd(BMDTextureBone *bone, std::vector<Matrix*> &parentResults);


		// Per-mesh buffer cache
	private:
		class MeshBufferCache
		{
		public:
			DynamicVertexBuffer *VertexBuffer;
			DynamicIndexBuffer *IndexBuffer;
			Vector3 *CachedLight;
			Color *CachedBodyColor;
			unsigned int LastUpdateFrame = 0;
			bool IsValid = false;
			virtual ~MeshBufferCache()
			{
				delete VertexBuffer;
				delete IndexBuffer;
				delete CachedLight;
				delete CachedBodyColor;
			}

		};

		/// <summary>
		/// Allows derived objects to deform vertices procedurally during buffer generation.
		/// Default returns null (no deformation).
		/// </summary>
	protected:
		virtual IVertexDeformer *GetVertexDeformer();

	private:
		void SetDynamicBuffers();

		std::vector<Matrix*> GetCachedBoneTransforms();

		template<typename T>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MethodImpl(MethodImplOptions.AggressiveInlining)] private static void EnsureArraySize<T>(ref T[] array, int size)
		static void EnsureArraySize(std::vector<T> &array, int size)
		{
			if (array is nullptr || array.size() != size)
			{
				array = std::vector<T>(size);
			}
		}

	public:
		void InvalidateBuffers(unsigned int flags = BUFFER_FLAG_ALL);

	private:
		void ReleaseDynamicBuffers();


//		#region Static Fields and Caches

		// Object pooling for Matrix arrays to reduce GC pressure
		// ArrayPool is thread-safe and extremely efficient for temporary arrays
		static ArrayPool<Matrix*> *const _matrixArrayPool;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<string, BlendState> _blendStateCache = new Dictionary<string, BlendState>();
		static std::unordered_map<std::wstring, BlendState*> _blendStateCache;

		// Cached arrays for dynamic lighting to avoid allocations
		static const std::vector<Vector3*> _cachedLightPositions;
		static const std::vector<Vector3*> _cachedLightColors;
		static const std::vector<float> _cachedLightRadii;
		static const std::vector<float> _cachedLightIntensities;
		static const std::vector<float> _cachedLightScores;
		static constexpr float MinLightInfluence = 0.001f;

		// Cache for Environment.TickCount to reduce system calls
		static float _cachedTime;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
