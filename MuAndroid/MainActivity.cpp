//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MainActivity.h"
#include "../Client.Main/MuGame.h"
#include "AndroidTextFieldControl.h"
#include "KeyboardAndroid.h"
#include "../Client.Main/Constants.h"

using namespace Android;
using namespace Android::App;
using namespace Android::Content;
using namespace Android::Content::PM;
using namespace Android::OS;
using namespace Android::Provider;
using namespace Android::Util;
using namespace Android::Views;
using namespace Client::Data::Texture;
using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI;
namespace AndroidGameActivity = Microsoft::Xna::Framework::AndroidGameActivity;

namespace MuAndroid
{

MainActivity *MainActivity::Instance;
int MainActivity::ScreenWidth = 0;
int MainActivity::ScreenHeight = 0;

	MainActivity *MainActivity::getInstance()
	{
		return Instance;
	}

	void MainActivity::setInstance(MainActivity *value)
	{
		Instance = value;
	}

	int MainActivity::getScreenWidth()
	{
		return ScreenWidth;
	}

	void MainActivity::setScreenWidth(int value)
	{
		ScreenWidth = value;
	}

	int MainActivity::getScreenHeight()
	{
		return ScreenHeight;
	}

	void MainActivity::setScreenHeight(int value)
	{
		ScreenHeight = value;
	}

	void MainActivity::RequestLegacyWritePermission()
	{
		if (Build::VERSION::SdkInt >= BuildVersionCodes::M && Build::VERSION::SdkInt <= BuildVersionCodes::P && CheckSelfPermission(Manifest::Permission::WriteExternalStorage) != Permission::Granted)
		{
			RequestPermissions({Manifest::Permission::WriteExternalStorage}, RequestWrite);
		}
	}

	void MainActivity::DetermineScreenSize()
	{
		try
		{
			if (Build::VERSION::SdkInt >= BuildVersionCodes::R) // Android 11+
			{
				auto windowMetrics = WindowManager::CurrentWindowMetrics;
				auto bounds = windowMetrics->Bounds;
				setScreenWidth(bounds->Width());
				setScreenHeight(bounds->Height());
			}
			else
			{
				auto displayMetrics = new DisplayMetrics();

				// Try to get real metrics (includes nav bar, status bar areas)
				if (Build::VERSION::SdkInt >= BuildVersionCodes::JellyBeanMr1)
				{
					WindowManager::DefaultDisplay::GetRealMetrics(displayMetrics);
				}
				else
				{
					WindowManager::DefaultDisplay::GetMetrics(displayMetrics);
				}

				setScreenWidth(displayMetrics->WidthPixels);
				setScreenHeight(displayMetrics->HeightPixels);

//C# TO C++ CONVERTER TODO TASK: A 'delete displayMetrics' statement was not added since displayMetrics was passed to a method or constructor. Handle memory management manually.
			}

			// Ensure landscape orientation (width > height)
			if (getScreenHeight() > getScreenWidth())
			{
//C# TO C++ CONVERTER TODO TASK: C++ has no equivalent to the C# deconstruction assignments:
				(ScreenWidth, ScreenHeight) = (ScreenHeight, ScreenWidth);
			}

			Android::Util::Log->Info(L"MuAndroid", StringHelper::formatSimple(L"Screen size determined: {0}x{1}", getScreenWidth(), getScreenHeight()));
		}
		catch (const std::runtime_error &ex)
		{
			Android::Util::Log->Error(L"MuAndroid", StringHelper::formatSimple(L"Failed to determine screen size: {0}", ex.what()));
			// Fallback
			setScreenWidth(1920);
			setScreenHeight(1080);
		}
	}

	std::wstring MainActivity::EnsureAndroidConfig()
	{
		auto ctx = Application->Context!;

		// Lấy đường dẫn gốc
		std::wstring rootPath = System::Environment::GetFolderPath(System::Environment::SpecialFolder::Personal);

		// --- BƯỚC SỬA LỖI QUAN TRỌNG ---
		// Kiểm tra xem thư mục gốc có tồn tại không, nếu không thì tạo nó
		if (!FileSystem::directoryExists(rootPath))
		{
			try
			{
				FileSystem::createDirectory(rootPath);
				Android::Util::Log->Info(L"MuGame", L"Da tao thu muc: " + rootPath);
			}
			catch (const std::runtime_error &ex)
			{
				// Nếu không tạo được, dùng thư mục FilesDir mặc định của Android (An toàn nhất)
				rootPath = ctx->FilesDir!.AbsolutePath;
				Android::Util::Log->Warn(L"MuGame", L"Chuyen sang dung FilesDir: " + rootPath);
			}
		}
		// -------------------------------

		auto dst = FileSystem::combine(rootPath, L"appsettings.json");

		try
		{
			// Xóa file cũ để cập nhật mới
			if (FileSystem::fileExists(dst))
			{
				File::Delete(dst);
			}

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var src = ctx.Assets!.Open("appsettings.json");
			{
				auto src = ctx->Assets!.Open(L"appsettings.json");;
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var trg = File.Create(dst);
				{
					auto trg = File::Create(dst);;
					src.CopyTo(trg);
    
					Android::Util::Log->Info(L"MuGame", L"Copy Config THANH CONG ra: " + dst);
				}
			}
		}
		catch (const std::runtime_error &copyEx)
		{
			// Ghi rõ lỗi ra log để dễ sửa
			Android::Util::Log->Error(L"MuGame", L"LOI COPY CONFIG: " + copyEx.what());
			throw; // Ném lỗi ra để app dừng lại, không chạy tiếp với config sai
		}

		return dst;
	}

	std::wstring MainActivity::SaveCrashLog(const std::wstring &text)
	{
		auto ctx = Application->Context!;
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
		auto stamp = DateTime::Now.ToString(L"yyyyMMdd_HHmmss");
		auto name = StringHelper::formatSimple(L"MuAndroid_crash_{0}.txt", stamp);
		auto dirPath = Android::OS::Environment::GetExternalStoragePublicDirectory(Android::OS::Environment::DirectoryDownloads).AbsolutePath;
		auto filePath = FileSystem::combine(dirPath, name);

		try
		{
			FileSystem::createDirectory(dirPath);
			File::AppendAllText(filePath, text + L"\r\n");
			return filePath;
		}
		catch (...)
		{
			if (!OperatingSystem::IsAndroidVersionAtLeast(29))
			{
				return L"FAILED";
			}

			auto values = new ContentValues();
			values->Put(MediaStore::IMediaColumns::DisplayName, name);
			values->Put(MediaStore::IMediaColumns::MimeType, L"text/plain");
			values->Put(MediaStore::IMediaColumns::RelativePath, Android::OS::Environment::DirectoryDownloads);

			auto uri = ctx->ContentResolver!.Insert(MediaStore::Downloads::ExternalContentUri, values);

			if (uri == nullptr)
			{
//C# TO C++ CONVERTER TODO TASK: A 'delete values' statement was not added since values was passed to a method or constructor. Handle memory management manually.
				return L"FAILED";
			}

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var stream = ctx.ContentResolver.OpenOutputStream(uri)!;
			{
				auto stream = ctx->ContentResolver.OpenOutputStream(uri)!;;
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var sw = new StreamWriter(stream);
				{
					auto sw = StreamWriter(stream);;
					sw.Write(text);
    

//C# TO C++ CONVERTER TODO TASK: A 'delete values' statement was not added since values was passed to a method or constructor. Handle memory management manually.
					return StringHelper::formatSimple(L"/storage/emulated/0/Download/{0}", name);
				}
			}

//C# TO C++ CONVERTER TODO TASK: A 'delete values' statement was not added since values was passed to a method or constructor. Handle memory management manually.
		}
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
