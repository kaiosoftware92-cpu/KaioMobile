#pragma once

#include "UIControl.h"
#include <string>
#include "stringhelper.h"
#include "stringbuilder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main::Controllers;
using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI
{
	class DebugPanel : public UIControl
	{
	private:
		LabelControl *_fpsLabel;
		LabelControl *_mousePosLabel;
		LabelControl *_playerCordsLabel;
		LabelControl *_mapTileLabel;
		LabelControl *_effectsStatusLabel;
		LabelControl *_objectCursorLabel;
		LabelControl *_tileFlagsLabel;
		LabelControl *_performanceMetricsLabel;
		LabelControl *_bmdMetricsLabel; // New label for BMD buffer metrics
		LabelControl *_batchSortingLabel; // NEW: Batch sorting status
		LabelControl *_lightingStatusLabel; // NEW: Lighting mode status
		double _updateTimer = 0;
		static constexpr double UPDATE_INTERVAL_MS = 100; // 100ms
		StringBuilder *_sb = new StringBuilder(350); // Increased capacity for new metrics

	public:
		virtual ~DebugPanel()
		{
			delete _fpsLabel;
			delete _mousePosLabel;
			delete _playerCordsLabel;
			delete _mapTileLabel;
			delete _effectsStatusLabel;
			delete _objectCursorLabel;
			delete _tileFlagsLabel;
			delete _performanceMetricsLabel;
			delete _bmdMetricsLabel;
			delete _batchSortingLabel;
			delete _lightingStatusLabel;
			delete _sb;
		}

		DebugPanel();

		void Update(GameTime *gameTime) override;
	};
}
