//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "Client.Editor.FMain.h"
#include "Client.Editor.CTextureEditor.h"

namespace Client::Editor
{

	UserControl *FMain::getEditor() const
	{
		return Editor;
	}

	void FMain::setEditor(UserControl *value)
	{
		Editor = value;
	}

	FMain::FMain()
	{
		InitializeComponent();
	}

	void FMain::FMain_Load(std::any sender, EventArgs *e)
	{
		menuOpenDataFolder->Click += OnOpenDataFolder;
		treeView1->NodeMouseDoubleClick += OnNodeMouseDoubleClick;
	}

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private void OnNodeMouseDoubleClick(Object? sender, TreeNodeMouseClickEventArgs e)
	void FMain::OnNodeMouseDoubleClick(std::any sender, TreeNodeMouseClickEventArgs *e)
	{
		if (e->Node->Nodes->Count > 0)
		{
			return;
		}

		auto filePath = dynamic_cast<std::wstring>(e->Node->Tag);

		if (filePath.empty())
		{
			return;
		}

//C# TO C++ CONVERTER TODO TASK: There is no direct C++ equivalent to this .NET String method:
		auto ext = Path->GetExtension(filePath)->ToLowerInvariant();

//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//		switch (ext)
//ORIGINAL LINE: case ".ozj":
		if (ext == L".ozj" || ext == L".ozt" || ext == L".ozb" || ext == L".ozd" || ext == L".ozp")
		{
					auto editor = new CTextureEditor();
					setEditor(editor);
					editor->Dock = DockStyle::Fill;
					editor->Init(filePath);
					panel1->Controls->Clear();
					panel1->Controls->Add(editor);

//C# TO C++ CONVERTER TODO TASK: A 'delete editor' statement was not added since editor was assigned to another object. Handle memory management manually.
		}
	}

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private void OnOpenDataFolder(Object? sender, EventArgs e)
	void FMain::OnOpenDataFolder(std::any sender, EventArgs *e)
	{
		auto dialog = new FolderBrowserDialog();

		if (dialog->ShowDialog() != System::Windows::Forms::DialogResult::OK)
		{
			delete dialog;
			return;
		}

		auto path = dialog->SelectedPath;

		treeView1->Nodes->Clear();
		LoadDirectory(path, treeView1->Nodes);
		treeView1->Nodes[0].Expand();

		delete dialog;
	}

	void FMain::LoadDirectory(const std::wstring &dir, TreeNodeCollection *nodes)
	{
		auto directoryNode = new TreeNode(FileSystem::getFileName(dir));
		directoryNode->Tag = dir;

		nodes->Add(directoryNode);

		for (auto subDir : Directory->GetDirectories(dir))
		{
			LoadDirectory(subDir, directoryNode->Nodes);
		}

		for (auto file : Directory->GetFiles(dir))
		{
			auto fileNode = new TreeNode(FileSystem::getFileName(file));
			fileNode->Tag = file;
			directoryNode->Nodes->Add(fileNode);

//C# TO C++ CONVERTER TODO TASK: A 'delete fileNode' statement was not added since fileNode was passed to a method or constructor. Handle memory management manually.
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete directoryNode' statement was not added since directoryNode was passed to a method or constructor. Handle memory management manually.
	}

	void FMain::ExportToolStripMenuItem_Click(std::any sender, EventArgs *e)
	{
		CTextureEditor *editor = dynamic_cast<CTextureEditor*>(getEditor());
		if (editor != nullptr)
		{
			editor->Export();
		}
	}

	void FMain::Dispose(bool disposing)
	{
		if (disposing && (components != nullptr))
		{
			delete components;
		}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose(disposing);
	}

	void FMain::InitializeComponent()
	{
		menuStrip1 = new MenuStrip();
		fileToolStripMenuItem = new ToolStripMenuItem();
		menuOpenDataFolder = new ToolStripMenuItem();
		treeView1 = new TreeView();
		panel1 = new Panel();
		splitContainer1 = new SplitContainer();
		exportToolStripMenuItem = new ToolStripMenuItem();
		menuStrip1->SuspendLayout();
		(static_cast<System::ComponentModel::ISupportInitialize*>(splitContainer1))->BeginInit();
		splitContainer1->Panel1.SuspendLayout();
		splitContainer1->Panel2.SuspendLayout();
		splitContainer1->SuspendLayout();
		SuspendLayout();
		// 
		// menuStrip1
		// 
		menuStrip1->Items->AddRange(std::vector<ToolStripItem*> {fileToolStripMenuItem});
		menuStrip1->Location = new Point(0, 0);
		menuStrip1->Name = L"menuStrip1";
		menuStrip1->Size = new Size(800, 24);
		menuStrip1->TabIndex = 0;
		menuStrip1->Text = L"menuStrip1";
		// 
		// fileToolStripMenuItem
		// 
		fileToolStripMenuItem->DropDownItems->AddRange(std::vector<ToolStripItem*> {menuOpenDataFolder, exportToolStripMenuItem});
		fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
		fileToolStripMenuItem->Size = new Size(37, 20);
		fileToolStripMenuItem->Text = L"File";
		// 
		// menuOpenDataFolder
		// 
		menuOpenDataFolder->Name = L"menuOpenDataFolder";
		menuOpenDataFolder->Size = new Size(180, 22);
		menuOpenDataFolder->Text = L"Open data folder";
		// 
		// treeView1
		// 
		treeView1->Dock = DockStyle::Fill;
		treeView1->Location = new Point(0, 0);
		treeView1->Name = L"treeView1";
		treeView1->Size = new Size(266, 426);
		treeView1->TabIndex = 1;
		// 
		// panel1
		// 
		panel1->BackColor = SystemColors::AppWorkspace;
		panel1->Dock = DockStyle::Fill;
		panel1->Location = new Point(0, 0);
		panel1->Name = L"panel1";
		panel1->Size = new Size(530, 426);
		panel1->TabIndex = 2;
		// 
		// splitContainer1
		// 
		splitContainer1->Dock = DockStyle::Fill;
		splitContainer1->Location = new Point(0, 24);
		splitContainer1->Name = L"splitContainer1";
		// 
		// splitContainer1.Panel1
		// 
		splitContainer1->Panel1.Controls->Add(treeView1);
		// 
		// splitContainer1.Panel2
		// 
		splitContainer1->Panel2.Controls->Add(panel1);
		splitContainer1->Size = new Size(800, 426);
		splitContainer1->SplitterDistance = 266;
		splitContainer1->TabIndex = 3;
		// 
		// exportToolStripMenuItem
		// 
		exportToolStripMenuItem->Name = L"exportToolStripMenuItem";
		exportToolStripMenuItem->Size = new Size(180, 22);
		exportToolStripMenuItem->Text = L"Export";

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
