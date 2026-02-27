#pragma once

#include "../Client.Main.Objects.ModelObject.h"
#include <string>
#include <vector>
#include <limits>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::BMD { class BMDTextureVertex; }

using namespace Client::Data;
using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Client::Data::BMD;

namespace Client::Main::Objects::Player
{
	class WeaponObject : public ModelObject
	{
	private:
		bool IsRightHand = false;
		std::wstring TexturePath;
		unsigned char ItemGroup = 0;

		int _type = 0;
		ILogger *_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger<WeaponObject*>();
		WeaponTrailEffect *const _trail;
		Vector3 *_trailTipLocal;
		int _trailTipBone = -1;
		int _trailLevelCache = -1;
		bool _trailExcellentCache = false;
		bool _trailAncientCache = false;

	public:
		virtual ~WeaponObject()
		{
			delete _logger;
			delete _trail;
			delete _trailTipLocal;
		}

		int getType() const;
		void setType(int value);

		bool getIsRightHand() const;
		void setIsRightHand(bool value);
		std::wstring getTexturePath() const;
		void setTexturePath(const std::wstring &value);
		unsigned char getItemGroup() const;
		void setItemGroup(unsigned char value);

		WeaponObject();

	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangeTypeAsync()
		Task *OnChangeTypeAsync();

		static std::wstring GetWeaponPath(int type);

	public:
		void Update(GameTime *gameTime) override;

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

	private:
		void UpdateTrailFromModel();

		void RefreshTrailColor();

		Color *GetTrailColor();

		Vector3 *SampleWeaponTip();

		void ComputeTrailTip(BMD *model);

		static bool SelectTipVertex(BMD *model, std::vector<Matrix*> &restBones, Vector3 *centroid, Vector3 *axisVec, Vector3 *refPoint, bool preferSkinned, Vector3 *&tipLocal, int &tipBone);

		static std::vector<Matrix*> BuildRestPose(BMD *model);

		static Vector3 *TransformVertex(std::vector<Matrix*> &bones, Client::Data::BMD::BMDTextureVertex vert);

		static Vector3 *ToXna(System::Numerics::Vector3 v);
		static Quaternion *ToXna(System::Numerics::Quaternion q);
	};
}
