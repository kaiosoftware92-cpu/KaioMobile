#pragma once

using namespace Client::Main;

#if defined(DEBUG)
Constants::DataPath = LR"(C:\Games\MU_Red_1_20_61_Full\Data)";
#endif

Application::SetHighDpiMode(HighDpiMode::SystemAware);

private:
using *var;
game::Run();
