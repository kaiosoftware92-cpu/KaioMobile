#include "BMDReader.h"
#include "BMD.h"
#include "../BinaryReaderExtensions.h"
#include "../FileCryptor.h"
#include "../LEACrypto.h"
#include "BMDTextureMesh.h"
#include "BMDTextureVertex.h"
#include "BMDTextureNormal.h"
#include "BMDTexCoord.h"
#include "BMDTriangle.h"
#include "BMDTextureAction.h"
#include "BMDTextureBone.h"
#include "BMDBoneMatrix.h"
#include "../MathUtils.h"

namespace Client::Data::BMD
{

const std::wstring BMDReader::EXPECTED_FILE_TYPE = L"BMD";

	BMD *BMDReader::ReadFromBuffer(std::vector<unsigned char> &buffer)
	{
		return Read(buffer);
	}

	BMD *BMDReader::Read(std::vector<unsigned char> &buffer)
	{
		ValidateBuffer(buffer);

		auto version = buffer[3];
		DecryptBufferIfNeeded(buffer, version);

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(new MemoryStream(buffer));
		{
			MemoryStream tempVar(buffer);
			auto br = BinaryReader(&tempVar);;
			br.BaseStream->Seek(4, SeekOrigin::Begin);
        
			auto name = Client::Data::BinaryReaderExtensions::ReadString(br, STRING_LENGTH);
			auto meshCount = br.ReadUInt16();
			auto boneCount = br.ReadUInt16();
			auto actionCount = br.ReadUInt16();
        
			auto meshes = ReadMeshes(br, meshCount);
			auto actions = ReadActions(br, actionCount);
			auto bones = ReadBones(br, boneCount, actions);
        
			BMD *tempVar2 = new BMD();
			tempVar2->setVersion(version);
			tempVar2->setName(name);
			tempVar2->setMeshes(meshes);
			tempVar2->setActions(actions);
			tempVar2->setBones(bones);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was used in a 'return' or 'throw' statement.
			return tempVar2;
		}
	}

	void BMDReader::ValidateBuffer(std::vector<unsigned char> &buffer)
	{
		if (buffer.size() < MINIMAL_BUFFER_SIZE)
		{
			throw FileLoadException("Invalid size.");
		}

		auto fileType = Encoding::ASCII->GetString(buffer, 0, 3);
		if (fileType != EXPECTED_FILE_TYPE)
		{
			throw FileLoadException(StringHelper::formatSimple(L"Invalid file type. Expected {0} and Received {1}.", EXPECTED_FILE_TYPE, fileType));
		}
	}

	void BMDReader::DecryptBufferIfNeeded(std::vector<unsigned char> &buffer, unsigned char version)
	{
		not_Keyword 12 and_Keyword = dynamic_cast<not_Keyword 12*>(version);
		if (and_Keyword != nullptr not_Keyword 15)
		{
			return;
		}

		auto size = BitConverter::ToInt32(buffer, 4);
		auto enc = std::vector<unsigned char>(size);
		std::copy_n(buffer.begin() + 8, size, enc.begin());

		auto dec = version == 12 ? FileCryptor::Decrypt(enc) : LEACrypto::Decrypt(enc);

		std::copy_n(dec.begin(), size, buffer.begin() + 4);
	}

	std::vector<BMDTextureMesh*> BMDReader::ReadMeshes(BinaryReader *br, int meshCount)
	{
		auto meshes = std::vector<BMDTextureMesh*>(meshCount);

		for (auto i = 0; i < meshes.size(); i++)
		{
			auto numVertices = br->ReadInt16();
			auto numNormals = br->ReadInt16();
			auto numTexCoords = br->ReadInt16();
			auto numTriangles = br->ReadInt16();
			auto texture = br->ReadInt16();

			auto vertices = br->ReadStructArray<BMDTextureVertex>(numVertices);
			auto normals = br->ReadStructArray<BMDTextureNormal>(numNormals);
			auto textCoords = br->ReadStructArray<BMDTexCoord>(numTexCoords);
			auto triangles = br->ReadStructArray<BMDTriangle>(numTriangles);
			auto texturePath = Client::Data::BinaryReaderExtensions::ReadString(br, STRING_LENGTH);

			BMDTextureMesh *tempVar = new BMDTextureMesh();
			tempVar->setTexture(texture);
			tempVar->setVertices(vertices);
			tempVar->setNormals(normals);
			tempVar->setTexCoords(textCoords);
			tempVar->setTriangles(triangles);
			tempVar->setTexturePath(texturePath);
			meshes[i] = tempVar;

			delete tempVar;
		}

		return meshes;
	}

	std::vector<BMDTextureAction*> BMDReader::ReadActions(BinaryReader *br, int actionCount)
	{
		auto actions = std::vector<BMDTextureAction*>(actionCount);

		for (auto i = 0; i < actions.size(); i++)
		{
			BMDTextureAction *tempVar = new BMDTextureAction();
			tempVar->setNumAnimationKeys(br->ReadInt16());
			tempVar->setLockPositions(br->ReadBoolean());
			actions[i] = tempVar;

			if (actions[i]->getLockPositions())
			{
				actions[i]->setPositions(br->ReadStructArray<Vector3>(actions[i]->getNumAnimationKeys()));
			}

			delete tempVar;
		}

		return actions;
	}

	std::vector<BMDTextureBone*> BMDReader::ReadBones(BinaryReader *br, int boneCount, std::vector<BMDTextureAction*> &actions)
	{
		auto bones = std::vector<BMDTextureBone*>(boneCount);

		for (auto i = 0; i < bones.size(); i++)
		{
			if (br->ReadBoolean())
			{
				bones[i] = BMDTextureBone::Dummy;
			}
			else
			{
				BMDTextureBone *tempVar = new BMDTextureBone();
				tempVar->setName(Client::Data::BinaryReaderExtensions::ReadString(br, STRING_LENGTH));
				tempVar->setParent(br->ReadInt16());
				tempVar->setMatrixes(std::vector<BMDBoneMatrix>(actions.size()));
				bones[i] = tempVar;

				for (auto m = 0; m < actions.size(); m++)
				{
					auto matrix = BMDBoneMatrix();
					matrix.Position = br->ReadStructArray<Vector3>(actions[m]->getNumAnimationKeys());
					matrix.Rotation = br->ReadStructArray<Vector3>(actions[m]->getNumAnimationKeys());
					matrix.Quaternion = std::vector<Quaternion>(actions[m]->getNumAnimationKeys());

					for (auto r = 0; r < actions[m]->getNumAnimationKeys(); r++)
					{
						matrix.Quaternion[r] = MathUtils::AngleQuaternion(matrix.Rotation[r]);
					}

					bones[i]->getMatrixes()[m] = matrix;
				}

				delete tempVar;
			}
		}

		return bones;
	}
}
