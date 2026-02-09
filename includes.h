#pragma once
#pragma comment(lib, "SDL3.lib")
#pragma comment(lib, "SDL3_ttf.lib")
#pragma comment(lib, "dwmapi.lib")

#include <Windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <chrono>
#include <functional>
#include <algorithm>

#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <impl/Tools/Primitives.hxx>
#include <impl/Tools/Math.hxx>
#include <impl/Core.hxx>

#include <impl/Drawing/Rect.hxx>
#include <impl/Drawing/Label.hxx>
#include <impl/Drawing/Line.hxx>
#include <impl/Drawing/Circle.hxx>

#include <impl/Elements/Base.hxx>
#include <impl/Elements/Image.hxx>
#include <impl/Elements/Module.hxx>
#include <impl/Elements/Divider.hxx>
#include <impl/Elements/Section.hxx>
