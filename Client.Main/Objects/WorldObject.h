#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "Client.Main.Objects.ModelObject.h"
#include <string>
#include <vector>
#include <stdexcept>
#include <any>
#include <optional>
#include "exceptionhelper.h"
#include "stringbuilder.h"
#include "tangible_event.h"

// Client.Main/Objects/WorldObject.cs

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Scenes;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace static LEA::Symmetric::Lea;

namespace Client::Main::Objects
{
	class WorldObject : public IChildItem<WorldObject*>, public IDisposable
	{
	private:
		bool AffectedByTransparency = true;
		bool IsTransparent = false;
		int RenderOrder = 0;
		DepthStencilState *DepthState = DepthStencilState::Default;
		static int TotalSkippedUpdates;
		static int TotalUpdatesPerformed;
		bool LinkParentAnimation = false;
		ChildrenCollection<WorldObject*> *Children;
		BoundingBox *BoundingBoxWorld;
		BlendState *BlendState = getBlendState()->Opaque;
		float Alpha = 1.0f;
		Vector3 *Light = new Vector3(0.0f, 0.0f, 0.0f);
		bool LightEnabled = true;
		bool LowQuality = false;
		short Type = 0;
		Color *BoundingBoxColor = Color::GreenYellow;
		bool IsMouseHover = false;
		float DebugFontSize = 12.0f;
		unsigned short NetworkId = 0;

		Vector3 *_position, *_angle;
		float _scale = 1.0f;
		BoundingBox *_boundingBoxLocal = new BoundingBox(new Vector3(-40, -40, 0), new Vector3(40, 40, 80));
		WorldObject *_parent;
		Matrix *_worldPosition;
		WorldControl *_world;
		bool _interactive = false;
		bool _isTransformDirty = true;
		bool _hidden = false;
		GameControlStatus _status = GameControlStatus::NonInitialized;

		ILogger *_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger<WorldObject*>();

	public:
		TangibleEvent<EventHandler> *PositionChanged = new TangibleEvent<EventHandler>();

		virtual float getDepth() const;
		virtual bool getAffectedByTransparency() const;
		virtual void setAffectedByTransparency(bool value);
		virtual bool getIsTransparent() const;
		virtual void setIsTransparent(bool value);
		int getRenderOrder() const;
		void setRenderOrder(int value);
		DepthStencilState *getDepthState() const;
		void setDepthState(DepthStencilState *value);

	private:
		SpriteFont *_font;
		Texture2D *_whiteTexture;

		// PERFORMANCE: Static bbox indices to avoid per-frame allocation
		static const std::vector<int> BoundingBoxIndices;

		// Reusable vertices for 3D bbox (avoid per-frame allocations)
		const std::vector<VertexPositionColor*> _bboxVerts = std::vector<VertexPositionColor*>(8);
		// Reusable bbox corners buffer to avoid allocations in UpdateWorldBoundingBox
		const std::vector<Vector3*> _bboxCorners = std::vector<Vector3*>(8);
		StringBuilder *const _bboxInfoBuilder = new StringBuilder(256);

		// Static frame counter for staggered updates
		static int _globalFrameCounter;
		const int _updateOffset; // Unique offset for each object to stagger updates
		static constexpr int HoverChecksPerFrame = 32;
		static int _hoverFrame;
		static int _hoverChecksThisFrame;

		// Debug counters
	public:
		static int getTotalSkippedUpdates();
		static void setTotalSkippedUpdates(int value);
		static int getTotalUpdatesPerformed();
		static void setTotalUpdatesPerformed(int value);
	private:
		static int _lastResetTime;

	public:
		static std::wstring GetOptimizationStats();

		bool getLinkParentAnimation() const;
		void setLinkParentAnimation(bool value);
		ChildrenCollection<WorldObject*> *getChildren() const;
		void setChildren(ChildrenCollection<WorldObject*> *value);
		WorldObject *getParent() const override;
		void setParent(WorldObject *value) override;

		BoundingBox *getBoundingBoxLocal() const;
		void setBoundingBoxLocal(BoundingBox *value);
		BoundingBox *getBoundingBoxWorld() const;
		void setBoundingBoxWorld(BoundingBox *value);

		TangibleEvent<EventHandler> *StatusChanged = new TangibleEvent<EventHandler>();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
