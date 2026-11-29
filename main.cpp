#define UNICODE
#define _UNICODE
#include <windows.h>
#include <vector>

struct Target { float x, y, vx, vy; int id; };
static std::vector<Target> targets;
static bool visible = true, paused = false, boxes = true, names = true;
static const COLORREF KEY_COLOR = RGB(1, 1, 1);

void InitTargets() {
    for (int i = 0; i < 8; ++i)
        targets.push_back({120.0f + i * 115.0f, 160.0f + (i % 3) * 105.0f,
            (i % 2 ? 1.6f : -1.4f), (i % 3 ? 1.1f : -1.3f), i + 1});
}
void DrawOverlay(HWND hwnd) {
    RECT rc; GetWindowRect(hwnd, &rc);
    int w = rc.right - rc.left, h = rc.bottom - rc.top;
    HDC screen = GetDC(nullptr), mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{}; bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w; bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ old = SelectObject(mem, bmp);
    RECT fill{0, 0, w, h};
    HBRUSH bg = CreateSolidBrush(KEY_COLOR);
    FillRect(mem, &fill, bg); DeleteObject(bg);

    SetBkMode(mem, TRANSPARENT);
    SetTextColor(mem, RGB(230,240,250));
    HFONT font = CreateFontW(18,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,L"Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(mem, font);
    const wchar_t* heading = L"TRAINING OVERLAY | SYNTHETIC TARGETS ONLY";
    TextOutW(mem, 22, 20, heading, lstrlenW(heading));

    HPEN pen = CreatePen(PS_SOLID, 2, RGB(60,230,140));
    HPEN oldPen = (HPEN)SelectObject(mem, pen);
    for (auto& t : targets) {
        if (!paused) { t.x += t.vx; t.y += t.vy; }
        if (t.x < 35 || t.x > w-35) t.vx *= -1;
        if (t.y < 55 || t.y > h-35) t.vy *= -1;
        int x=(int)t.x, y=(int)t.y;
        if (boxes) Rectangle(mem,x-18,y-30,x+18,y+30);
        Ellipse(mem,x-4,y-4,x+4,y+4);
        if (names) {
            wchar_t label[40]; wsprintfW(label,L"BOT_%02d | SIMULATED",t.id);
            TextOutW(mem,x-52,y-50,label,lstrlenW(label));
        }
    }
    SelectObject(mem, oldPen); DeleteObject(pen);
    SelectObject(mem, oldFont); DeleteObject(font);
    POINT src{0,0}, dst{rc.left,rc.top}, size{w,h};
    BLENDFUNCTION blend{AC_SRC_OVER,0,255,0};
    UpdateLayeredWindow(hwnd,screen,&dst,&size,mem,&src,KEY_COLOR,&blend,ULW_COLORKEY);
    SelectObject(mem,old); DeleteObject(bmp); DeleteDC(mem); ReleaseDC(nullptr,screen);
}
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch(msg) {
    case WM_CREATE:
        RegisterHotKey(hwnd,1,MOD_NOREPEAT,VK_F8);
        RegisterHotKey(hwnd,2,MOD_NOREPEAT,VK_F9);
        RegisterHotKey(hwnd,3,MOD_NOREPEAT,VK_F10);
        RegisterHotKey(hwnd,4,MOD_NOREPEAT,VK_F11);
        RegisterHotKey(hwnd,5,MOD_NOREPEAT,VK_ESCAPE);
        SetTimer(hwnd,1,16,nullptr); return 0;
    case WM_HOTKEY:
        if (wp==1) { visible=!visible; ShowWindow(hwnd,visible?SW_SHOW:SW_HIDE); }
        if (wp==2) paused=!paused;
        if (wp==3) boxes=!boxes;
        if (wp==4) names=!names;
        if (wp==5) DestroyWindow(hwnd);
        return 0;
    case WM_TIMER: if (visible) DrawOverlay(hwnd); return 0;
    case WM_DESTROY:
        for(int i=1;i<=5;i++) UnregisterHotKey(hwnd,i);
        KillTimer(hwnd,1); PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
int WINAPI wWinMain(HINSTANCE inst,HINSTANCE, PWSTR,int) {
    InitTargets();
    int sw=GetSystemMetrics(SM_CXSCREEN), sh=GetSystemMetrics(SM_CYSCREEN);
    WNDCLASSW wc{}; wc.lpfnWndProc=WndProc; wc.hInstance=inst;
    wc.lpszClassName=L"PUBGTrainingOverlayWindow";
    RegisterClassW(&wc);
    HWND hwnd=CreateWindowExW(WS_EX_LAYERED|WS_EX_TOPMOST|WS_EX_TOOLWINDOW|WS_EX_TRANSPARENT,
        wc.lpszClassName,L"Training Overlay",WS_POPUP,0,0,sw,sh,nullptr,nullptr,inst,nullptr);
    if(!hwnd) return 1;
    ShowWindow(hwnd,SW_SHOW);
    MSG msg; while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
    return 0;
}
