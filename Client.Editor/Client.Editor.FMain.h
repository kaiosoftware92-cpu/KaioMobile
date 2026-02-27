#pragma once

#include <string>
#include <vector>
#include <any>
#include "tangible_filesystem.h"

namespace Client::Editor
{
	class FMain : public Form
	{
	private:
		UserControl *Editor;

	public:
		virtual ~FMain()
		{
			this->Dispose(true);

			delete components;
			delete menuStrip1;
			delete fileToolStripMenuItem;
			delete menuOpenDataFolder;
			delete treeView1;
			delete panel1;
			delete splitContainer1;
			delete exportToolStripMenuItem;
		}

		UserControl *getEditor() const;
		void setEditor(UserControl *value);

		FMain();

	private:
		void FMain_Load(std::any sender, EventArgs *e);

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private void OnNodeMouseDoubleClick(Object? sender, TreeNodeMouseClickEventArgs e)
		void OnNodeMouseDoubleClick(std::any sender, TreeNodeMouseClickEventArgs *e);

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private void OnOpenDataFolder(Object? sender, EventArgs e)
		void OnOpenDataFolder(std::any sender, EventArgs *e);

		void LoadDirectory(const std::wstring &dir, TreeNodeCollection *nodes);

		void ExportToolStripMenuItem_Click(std::any sender, EventArgs *e);


		/// <summary>
		///  Required designer variable.
		/// </summary>
		System::ComponentModel::IContainer *components = nullptr;

		/// <summary>
		///  Clean up any resources being used.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		void Dispose(bool disposing);

//		#region Windows Form Designer generated code

		/// <summary>
		///  Required method for Designer support - do not modify
		///  the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent();

//		#endregion

		MenuStrip *menuStrip1;
		ToolStripMenuItem *fileToolStripMenuItem;
		ToolStripMenuItem *menuOpenDataFolder;
		TreeView *treeView1;
		Panel *panel1;
		SplitContainer *splitContainer1;
		ToolStripMenuItem *exportToolStripMenuItem;
	};
}
