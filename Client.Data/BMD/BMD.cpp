#include "BMD.h"
#include "BMDTextureMesh.h"
#include "BMDTextureBone.h"
#include "BMDTextureAction.h"

namespace Client::Data::BMD
{

	unsigned char BMD::getVersion() const
	{
		return Version;
	}

	void BMD::setVersion(unsigned char value)
	{
		Version = value;
	}

	std::wstring BMD::getName() const
	{
		return Name;
	}

	void BMD::setName(const std::wstring &value)
	{
		Name = value;
	}

	std::vector<BMDTextureMesh*> BMD::getMeshes() const
	{
		return Meshes;
	}

	void BMD::setMeshes(const std::vector<BMDTextureMesh*> &value)
	{
		Meshes = value;
	}

	std::vector<BMDTextureBone*> BMD::getBones() const
	{
		return Bones;
	}

	void BMD::setBones(const std::vector<BMDTextureBone*> &value)
	{
		Bones = value;
	}

	std::vector<BMDTextureAction*> BMD::getActions() const
	{
		return Actions;
	}

	void BMD::setActions(const std::vector<BMDTextureAction*> &value)
	{
		Actions = value;
	}
}
