#pragma once
#include <string>
#define SDL_MESSAGEBOX_ERROR 16
struct SDL_Window{};
static int testOpenResult=0,testMinimized=0,testMessages=0;
static std::string testOpened;
inline int SDL_OpenURL(const char* path){testOpened=path;return testOpenResult;}
inline const char* SDL_GetError(){return "test launch failed";}
inline int SDL_ShowSimpleMessageBox(unsigned,const char*,const char*,SDL_Window*){++testMessages;return 0;}
inline SDL_Window* SDL_GetKeyboardFocus(){static SDL_Window window;return &window;}
inline SDL_Window* SDL_GetMouseFocus(){return nullptr;}
inline void SDL_MinimizeWindow(SDL_Window*){++testMinimized;}
