#include "display.h"
#include <stdexcept>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <array>
#include <algorithm>

namespace VirtualEngine {
struct Display::Impl {
    HWND window = nullptr;
    std::array<uint32_t, 320 * 200> pixels{};
    std::array<char, 40 * 25> characters{};
    unsigned column = 0, row = 0;
    static LRESULT CALLBACK procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
        auto* self = reinterpret_cast<Impl*>(GetWindowLongPtr(window, GWLP_USERDATA));
        if (message == WM_NCCREATE) {
            self = static_cast<Impl*>(reinterpret_cast<CREATESTRUCT*>(lparam)->lpCreateParams);
            SetWindowLongPtr(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        }
        if (message == WM_PAINT && self) {
            PAINTSTRUCT paint{};
            HDC dc = BeginPaint(window, &paint);
            RECT rect{}; GetClientRect(window, &rect);
            BITMAPINFO info{};
            info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            info.bmiHeader.biWidth = 320; info.bmiHeader.biHeight = -200;
            info.bmiHeader.biPlanes = 1; info.bmiHeader.biBitCount = 32;
            info.bmiHeader.biCompression = BI_RGB;
            StretchDIBits(dc, 0, 0, rect.right, rect.bottom, 0, 0, 320, 200,
                          self->pixels.data(), &info, DIB_RGB_COLORS, SRCCOPY);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            HFONT font = CreateFontA(-((rect.bottom > 0 ? rect.bottom : 200) / 25), 0, 0, 0,
                                     FW_NORMAL, FALSE, FALSE, FALSE, OEM_CHARSET,
                                     OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, NONANTIALIASED_QUALITY,
                                     FIXED_PITCH | FF_MODERN, "Consolas");
            HGDIOBJ oldFont = font ? SelectObject(dc, font) : nullptr;
            for (unsigned y = 0; y < 25; ++y) {
                for (unsigned x = 0; x < 40; ++x) {
                    const char ch = self->characters[y * 40 + x];
                    if (ch) TextOutA(dc, x * rect.right / 40, y * rect.bottom / 25, &ch, 1);
                }
            }
            if (font) { SelectObject(dc, oldFont); DeleteObject(font); }
            EndPaint(window, &paint);
            return 0;
        }
        if (message == WM_CLOSE) { DestroyWindow(window); return 0; }
        if (message == WM_DESTROY && self) { self->window = nullptr; return 0; }
        return DefWindowProc(window, message, wparam, lparam);
    }
};
Display::Display() : impl(new Impl) {
    WNDCLASS wc{}; wc.lpfnWndProc = Impl::procedure; wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = "VirtualEngineDisplay"; wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    if (!RegisterClass(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        throw std::runtime_error("cannot register display window");
    impl->window = CreateWindow(wc.lpszClassName, "Virtual Engine - 320x200", WS_OVERLAPPEDWINDOW,
                                CW_USEDEFAULT, CW_USEDEFAULT, 656, 439, nullptr, nullptr, wc.hInstance, impl.get());
    if (!impl->window) throw std::runtime_error("cannot create display window");
    ShowWindow(impl->window, SW_SHOW);
}
Display::~Display() { if (impl->window) DestroyWindow(impl->window); }
void Display::setPixel(unsigned x, unsigned y, uint8_t color) {
    if (x >= 320 || y >= 200 || !impl->window) return;
    // A simple RGB332 palette, not the programmable VGA DAC palette.
    unsigned r = ((color >> 5) & 7) * 255 / 7;
    unsigned g = ((color >> 2) & 7) * 255 / 7;
    unsigned b = (color & 3) * 255 / 3;
    impl->pixels[y * 320 + x] = (r << 16) | (g << 8) | b;
    InvalidateRect(impl->window, nullptr, FALSE);
}
void Display::putCharacter(uint8_t character) {
    if (character == '\r') impl->column = 0;
    else if (character == '\n') ++impl->row;
    else if (character == '\b') { if (impl->column) --impl->column; }
    else if (character >= 0x20) {
        impl->characters[impl->row * 40 + impl->column] = static_cast<char>(character);
        if (++impl->column == 40) { impl->column = 0; ++impl->row; }
    }
    if (impl->row >= 25) {
        std::move(impl->characters.begin() + 40, impl->characters.end(), impl->characters.begin());
        std::fill(impl->characters.end() - 40, impl->characters.end(), 0);
        impl->row = 24;
    }
    if (impl->window) InvalidateRect(impl->window, nullptr, FALSE);
}
bool Display::pump() {
    MSG message{};
    while (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE)) { TranslateMessage(&message); DispatchMessage(&message); }
    return impl->window != nullptr;
}
void Display::waitUntilClosed() {
    MSG message{};
    while (impl->window && GetMessage(&message, nullptr, 0, 0) > 0) { TranslateMessage(&message); DispatchMessage(&message); }
}
}
#else
namespace VirtualEngine {
struct Display::Impl {};
Display::Display() { throw std::runtime_error("graphics display currently requires Windows"); }
Display::~Display() = default;
void Display::setPixel(unsigned, unsigned, uint8_t) {}
void Display::putCharacter(uint8_t) {}
bool Display::pump() { return false; }
void Display::waitUntilClosed() {}
}
#endif
