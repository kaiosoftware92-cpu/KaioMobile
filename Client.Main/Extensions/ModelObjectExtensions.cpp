#include "ModelObjectExtensions.h"

using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Objects;

namespace Client::Main::Extensions
{

	void ModelObjectExtensions::SetGlow(ModelObject *obj, Vector3 *color, float intensity)
	{
		obj->setGlowColor(color);
		obj->setGlowIntensity(intensity);
		obj->setEnableCustomShader(intensity > 0.0f);
	}

	void ModelObjectExtensions::DisableGlow(ModelObject *obj)
	{
		obj->setEnableCustomShader(false);
		obj->setGlowIntensity(0.0f);
	}

	void ModelObjectExtensions::SetGoldGlow(ModelObject *obj, float intensity)
	{
		Vector3 tempVar(1.0f, 0.8f, 0.0f);
		obj->SetGlow(&tempVar, intensity);
	}

	void ModelObjectExtensions::SetRedGlow(ModelObject *obj, float intensity)
	{
		Vector3 tempVar(1.0f, 0.2f, 0.2f);
		obj->SetGlow(&tempVar, intensity);
	}

	void ModelObjectExtensions::SetBlueGlow(ModelObject *obj, float intensity)
	{
		Vector3 tempVar(0.2f, 0.4f, 1.0f);
		obj->SetGlow(&tempVar, intensity);
	}

	void ModelObjectExtensions::SetGreenGlow(ModelObject *obj, float intensity)
	{
		Vector3 tempVar(0.2f, 1.0f, 0.2f);
		obj->SetGlow(&tempVar, intensity);
	}

	void ModelObjectExtensions::SetPurpleGlow(ModelObject *obj, float intensity)
	{
		Vector3 tempVar(0.8f, 0.2f, 1.0f);
		obj->SetGlow(&tempVar, intensity);
	}

	void ModelObjectExtensions::SetWhiteGlow(ModelObject *obj, float intensity)
	{
		Vector3 tempVar(1.0f, 1.0f, 1.0f);
		obj->SetGlow(&tempVar, intensity);
	}

	void ModelObjectExtensions::SetOrangeGlow(ModelObject *obj, float intensity)
	{
		Vector3 tempVar(1.0f, 0.5f, 0.0f);
		obj->SetGlow(&tempVar, intensity);
	}
}
