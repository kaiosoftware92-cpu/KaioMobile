#include "Program.h"
#include "Client.Editor.FMain.h"

namespace Client::Editor
{

	void Program::Main()
	{
		// To customize application configuration such as set high DPI settings or default font,
		// see https://aka.ms/applicationconfiguration.
		ApplicationConfiguration->Initialize();
		FMain tempVar();
		Application->Run(&tempVar);
	}
}
