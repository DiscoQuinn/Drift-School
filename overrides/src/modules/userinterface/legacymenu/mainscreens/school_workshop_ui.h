#pragma once
#include <string>
#include <SDL.h>
#ifdef _WIN32
#include <windows.h>
#include <cstdint>
#endif
inline void schoolWorkshopProblem(const std::string& message){
 GfLogWarning("Workshop: %s\n",message.c_str());
 SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Car Workshop",message.c_str(),nullptr);
}
#ifdef _WIN32
inline std::wstring schoolWorkshopWide(const std::string& text){
 const int size=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,text.c_str(),-1,nullptr,0);
 if(!size)return std::wstring();
 std::wstring result(size,L'\0');MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,text.c_str(),-1,&result[0],size);
 result.resize(size-1);return result;
}
inline std::wstring schoolWorkshopArg(const std::wstring& value){
 std::wstring out=L"\"";unsigned slashes=0;
 for(wchar_t c:value){if(c==L'\\'){++slashes;continue;}if(c==L'"'){out.append(slashes*2+1,L'\\');out+=c;}else{out.append(slashes,L'\\');out+=c;}slashes=0;}
 out.append(slashes*2,L'\\');return out+L"\"";
}
inline bool schoolWorkshopLaunch(const std::wstring& path,const std::wstring& args){
 HMODULE shell=LoadLibraryW(L"shell32.dll");
 using OpenFn=HINSTANCE (WINAPI*)(HWND,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,INT);
 const auto open=shell?reinterpret_cast<OpenFn>(GetProcAddress(shell,"ShellExecuteW")):nullptr;
 std::intptr_t result=0;if(open&&!path.empty())result=reinterpret_cast<std::intptr_t>(open(nullptr,L"open",path.c_str(),args.empty()?nullptr:args.c_str(),nullptr,SW_SHOWNORMAL));
 if(shell)FreeLibrary(shell);
 if(result<=32){schoolWorkshopProblem("Windows could not launch the Workshop or profile folder. Error code: "+std::to_string(result)+". Keep Drift-School-Workshop.exe beside the game executable in the new package.");return false;}
 SDL_Window* window=SDL_GetKeyboardFocus();if(!window)window=SDL_GetMouseFocus();if(window)SDL_MinimizeWindow(window);return true;
}
#endif
static void schoolOpenWorkshop(void*){
#ifdef _WIN32
 wchar_t buffer[32768];const DWORD size=GetModuleFileNameW(nullptr,buffer,32768);
 if(!size||size>=32768){schoolWorkshopProblem("Could not locate the game executable folder.");return;}
 std::wstring exe(buffer,size);const auto slash=exe.find_last_of(L"\\/");
 if(slash==std::wstring::npos){schoolWorkshopProblem("Invalid game executable path.");return;}
 exe.resize(slash+1);exe+=L"Drift-School-Workshop.exe";
 const std::wstring args=L"--car "+schoolWorkshopArg(schoolWorkshopWide(std::string(GfDataDir())+"cars/models/sc-kanagawa-z35gts/sc-kanagawa-z35gts.xml"))+L" --profile "+schoolWorkshopArg(schoolWorkshopWide(GfLocalDir()));
 schoolWorkshopLaunch(exe,args);
#else
 schoolWorkshopProblem("The native desktop Workshop executable is provided in the Windows package.");
#endif
}
static void schoolOpenWorkshopFolder(void*){
#ifdef _WIN32
 schoolWorkshopLaunch(schoolWorkshopWide(GfLocalDir()),L"");
#else
 schoolWorkshopProblem("Open the game's local profile folder in your file manager.");
#endif
}


// Recording is stopped by the caller before launching this read-only viewer.
static void schoolOpenReplay(void*){
#ifdef _WIN32
 wchar_t buffer[32768];const DWORD size=GetModuleFileNameW(nullptr,buffer,32768);
 if(!size||size>=32768){schoolWorkshopProblem("Could not locate the game executable folder.");return;}
 std::wstring exe(buffer,size);const auto slash=exe.find_last_of(L"\\/");
 if(slash==std::wstring::npos){schoolWorkshopProblem("Invalid game executable path.");return;}
 exe.resize(slash+1);exe+=L"Drift-School-Workshop.exe";
 schoolWorkshopLaunch(exe,L"--replay --profile "+schoolWorkshopArg(schoolWorkshopWide(GfLocalDir())));
#else
 schoolWorkshopProblem("The native telemetry replay viewer is provided in the Windows package.");
#endif
}

static void schoolOpenSkills(void*){
#ifdef _WIN32
 wchar_t buffer[32768];const DWORD size=GetModuleFileNameW(nullptr,buffer,32768);
 if(!size||size>=32768){schoolWorkshopProblem("Could not locate the game executable folder.");return;}
 std::wstring exe(buffer,size);const auto slash=exe.find_last_of(L"\\/");
 if(slash==std::wstring::npos){schoolWorkshopProblem("Invalid game executable path.");return;}
 exe.resize(slash+1);exe+=L"Drift-School-Workshop.exe";
 schoolWorkshopLaunch(exe,L"--skills --profile "+schoolWorkshopArg(schoolWorkshopWide(GfLocalDir())));
#else
 schoolWorkshopProblem("The Skills Tree viewer is provided in the Windows package.");
#endif
}
