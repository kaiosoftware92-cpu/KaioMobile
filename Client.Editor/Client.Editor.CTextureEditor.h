#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include "stringhelper.h"

using namespace Client::Data::OZB;
using namespace Client::Data::Texture;

namespace Client::Editor
{
	class CTextureEditor : public UserControl
	{
	private:
		TextureData *Data;

	public:
		virtual ~CTextureEditor()
		{
			this->Dispose(true);

			delete components;
			delete pictureBox1;
		}

		TextureData *getData() const;
		void setData(TextureData *value);

		CTextureEditor();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async void Init(string filePath)
		void Init(const std::wstring &filePath);

		void SetData();

	private:
		static std::vector<unsigned char> DecompressDxt3(std::vector<unsigned char> &data, int width, int height);

		static std::vector<Color*> DecodeColors(unsigned short c0, unsigned short c1);

		static Color *Rgb565ToColor(unsigned short value);

	public:
		void Export();


		/// <summary> 
		/// Variable del diseñador necesaria.
		/// </summary>
	private:
		System::ComponentModel::IContainer *components = nullptr;

		/// <summary> 
		/// Limpiar los recursos que se estén usando.
		/// </summary>
		/// <param name="disposing">true si los recursos administrados se deben desechar; false en caso contrario.</param>
		void Dispose(bool disposing);

//		#region Código generado por el Diseñador de componentes

		/// <summary> 
		/// Método necesario para admitir el Diseñador. No se puede modificar
		/// el contenido de este método con el editor de código.
		/// </summary>
		void InitializeComponent();

//		#endregion

		PictureBox *pictureBox1;
	};
}
