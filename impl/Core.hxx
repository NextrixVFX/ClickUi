#pragma once

enum WINDOWCOMPOSITIONATTRIB {
    WCA_ACCENT_POLICY = 19
};

enum ACCENT_STATE {
    ACCENT_DISABLED = 0,
    ACCENT_ENABLE_GRADIENT = 1,
    ACCENT_ENABLE_TRANSPARENTGRADIENT = 2,
    ACCENT_ENABLE_BLURBEHIND = 3,
    ACCENT_ENABLE_ACRYLICBLURBEHIND = 4
};

struct ACCENT_POLICY {
    ACCENT_STATE AccentState;
    int AccentFlags;
    int GradientColor;
    int AnimationId;
};

struct WINDOWCOMPOSITIONATTRIBDATA {
    WINDOWCOMPOSITIONATTRIB Attrib;
    PVOID pvData;
    SIZE_T cbData;
};

typedef BOOL(WINAPI* pSetWindowCompositionAttribute)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);

inline void EnableBlur(HWND hwnd, int intensity = 32)
{
    HMODULE hUser = GetModuleHandleW(L"user32.dll");
    if (hUser)
    {
        pSetWindowCompositionAttribute SetWindowCompositionAttribute =
            (pSetWindowCompositionAttribute)GetProcAddress(hUser, "SetWindowCompositionAttribute");

        if (SetWindowCompositionAttribute)
        {
            ACCENT_POLICY accent = {
                ACCENT_ENABLE_ACRYLICBLURBEHIND,
                0,
                (intensity << 24) | 0x00000000,
                0
            };

            WINDOWCOMPOSITIONATTRIBDATA data = {
                WCA_ACCENT_POLICY,
                &accent,
                sizeof(accent)
            };

            SetWindowCompositionAttribute(hwnd, &data);
        }
    }
}

class ClickUI
{
private:
    HWND hwnd = nullptr;
    WNDPROC originalWndProc = nullptr;
    std::vector<SDL_FRect> clickableRegions;
    float frameRate;

    static ClickUI* instance;

    static LRESULT CALLBACK CustomWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
    {
        return CallWindowProc(instance->originalWndProc, hWnd, msg, wParam, lParam);
    }

public:
    SDL_Window* window = nullptr;
    SDL_GPUDevice* gpu_device = nullptr;
    SDL_Renderer* renderer = nullptr;

    TTF_Font* font_24 = nullptr;
    TTF_Font* font_20 = nullptr;
    TTF_Font* font_18 = nullptr;
    TTF_Font* font_16 = nullptr;
    TTF_Font* font_14 = nullptr;
    TTF_Font* font_12 = nullptr;
    TTF_Font* font_10 = nullptr;

    float mouseX = 0.0f;
    float mouseY = 0.0f;

	int windowWidth, windowHeight;

    uint8_t isWindowVisible = 1;

    ClickUI(float targetFrameRate = 360.0f) : frameRate(targetFrameRate) {}
    ~ClickUI() = default;

    inline void Initialize(const std::string& WindowName)
    {
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) == 0) {
            std::cerr << "SDL initialization failed: " << SDL_GetError() << "\n";
            return;
        }

        SDL_SetHint(SDL_HINT_RENDER_DRIVER, "direct3d11");

        gpu_device = SDL_CreateGPUDevice(
            SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL,
            true,
            NULL
        );

        if (!gpu_device)
        {
            std::cerr << "Failed to create SDL_GPUDevice: " << SDL_GetError() << "\n";
            SDL_Quit();
            return;
        }

        const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay());
        if (!mode) {
            std::cerr << "Failed to get display mode: " << SDL_GetError() << "\n";
            SDL_Quit();
            return;
        }

        Uint64 flags = SDL_WINDOW_TRANSPARENT | SDL_WINDOW_BORDERLESS | SDL_WINDOW_ALWAYS_ON_TOP;
        window = SDL_CreateWindow(WindowName.c_str(), mode->w, mode->h, flags);

		windowWidth = mode->w;
		windowHeight = mode->h;

        if (!window) {
            std::cerr << "Window creation failed: " << SDL_GetError() << "\n";
            SDL_Quit();
            return;
        }

        SDL_SetWindowPosition(window, 0, 0);

        renderer = SDL_CreateRenderer(window, nullptr);
        if (!renderer) {
            std::cerr << "Renderer creation failed: " << SDL_GetError() << "\n";
            SDL_DestroyWindow(window);
            SDL_Quit();
            return;
        }

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

        hwnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(window),
            SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);

        if (hwnd) {
            instance = this;
            originalWndProc = (WNDPROC)SetWindowLongPtrW(hwnd, GWLP_WNDPROC, (LONG_PTR)CustomWndProc);

            LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
            exStyle |= WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW;
            SetWindowLongW(hwnd, GWL_EXSTYLE, exStyle);

            // EnableBlur(hwnd, 0);
        }

        TTF_Init();
		std::string fontPath = "C:\\Users\\johndoe\\AppData\\Local\\Microsoft\\Windows\\Fonts\\poppins.light.ttf";
        font_24 = TTF_OpenFont(fontPath.c_str(), 24);
        font_20 = TTF_OpenFont(fontPath.c_str(), 20);
		font_18 = TTF_OpenFont(fontPath.c_str(), 18);
        font_16 = TTF_OpenFont(fontPath.c_str(), 16);
        font_14 = TTF_OpenFont(fontPath.c_str(), 14);
		font_12 = TTF_OpenFont(fontPath.c_str(), 12);
        font_10 = TTF_OpenFont(fontPath.c_str(), 10);

    }

    inline void AddClickableRegion(const SDL_FRect& rect)
    {
        clickableRegions.push_back(rect);
    }

    inline void ClearClickableRegions()
    {
        
        clickableRegions.clear();
    }

    inline bool IsMouseOverUI(int mx, int my) const noexcept
    {
        for (const auto& rect : clickableRegions) {
            if (mx >= rect.x && mx <= rect.x + rect.w &&
                my >= rect.y && my <= rect.y + rect.h) {
                return true;
            }
        }
        return false;
    }

    inline void UpdateClickThrough() const
    {
        if (!hwnd) return;

        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hwnd, &pt);

        LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);

        if (IsMouseOverUI(pt.x, pt.y)) {
            if (exStyle & WS_EX_TRANSPARENT)
                SetWindowLongW(hwnd, GWL_EXSTYLE, exStyle & ~WS_EX_TRANSPARENT);
        }
        else {
            if (!(exStyle & WS_EX_TRANSPARENT))
                SetWindowLongW(hwnd, GWL_EXSTYLE, exStyle | WS_EX_TRANSPARENT);
        }
    }

    inline void PollEvents(bool& isRunning)
    {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                isRunning = false;

            if (e.type == SDL_EVENT_MOUSE_MOTION) {
                mouseX = e.motion.x;
                mouseY = e.motion.y;
            }

            if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_F4) {
                isWindowVisible = !isWindowVisible;
            }
        }
        
        UpdateClickThrough();
    }

    inline void ClearScreen()
    {
        ClearClickableRegions();
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        SDL_RenderClear(renderer);
        
    }

    inline void RenderScreen() const
    {
        SDL_RenderPresent(renderer);
        SDL_Delay(1000.0f / frameRate);
    }

    inline void Finalize()
    {
        if (hwnd && originalWndProc)
            SetWindowLongPtrW(hwnd, GWLP_WNDPROC, (LONG_PTR)originalWndProc);

        if (renderer) {
            SDL_DestroyRenderer(renderer);
            renderer = nullptr;
        }

        if (window) {
            SDL_DestroyWindow(window);
            window = nullptr;
        }

        ClearClickableRegions();
        SDL_Quit();
    }
};

ClickUI* ClickUI::instance = nullptr;
