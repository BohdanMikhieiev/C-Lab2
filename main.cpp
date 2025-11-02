#include <windows.h>
#include <string>

const int RECTANGLES_COUNT = 4;

HBRUSH g_rectanglesColors[RECTANGLES_COUNT];

LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    SetProcessDPIAware();

    g_rectanglesColors[0] = CreateSolidBrush(RGB(255, 100, 100));
    g_rectanglesColors[1] = CreateSolidBrush(RGB(100, 255, 100));
    g_rectanglesColors[2] = CreateSolidBrush(RGB(100, 100, 255));
    g_rectanglesColors[3] = CreateSolidBrush(RGB(255, 255, 100));

    WNDCLASSW wc = {};
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = L"Bohdan And Sasha";

    if (!RegisterClassW(&wc))
        return -1;

    HWND hwnd = CreateWindowW(
            wc.lpszClassName,
            L"Bohdan And Sasha",
            WS_OVERLAPPEDWINDOW | WS_HSCROLL,
            CW_USEDEFAULT, CW_USEDEFAULT,
            CW_USEDEFAULT, CW_USEDEFAULT,
            nullptr, nullptr, hInstance, nullptr
    );

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    for (int i = 0; i < RECTANGLES_COUNT; i++) {
        DeleteObject(g_rectanglesColors[i]);
    }

    return 0;
}

LRESULT CALLBACK WindowProcedure(HWND hwindow, UINT message, WPARAM wParam, LPARAM lParam) {
    static int windowWidth = 0;
    static int windowHeight = 0;

    switch (message) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwindow, &ps);

            RECT clientRect;
            GetClientRect(hwindow, &clientRect);

            int width = clientRect.right - clientRect.left;
            int height = clientRect.bottom - clientRect.top;

            int halfWidth = width / 2;
            int halfHeight = height / 2;

            RECT rect;

            rect.left = 0;
            rect.top = 0;
            rect.right = halfWidth;
            rect.bottom = halfHeight;
            FillRect(hdc, &rect, g_rectanglesColors[0]);

            rect.left = halfWidth;
            rect.top = 0;
            rect.right = width;
            rect.bottom = halfHeight;
            FillRect(hdc, &rect, g_rectanglesColors[1]);

            rect.left = 0;
            rect.top = halfHeight;
            rect.right = halfWidth;
            rect.bottom = height;
            FillRect(hdc, &rect, g_rectanglesColors[2]);

            rect.left = halfWidth;
            rect.top = halfHeight;
            rect.right = width;
            rect.bottom = height;
            FillRect(hdc, &rect, g_rectanglesColors[3]);

            EndPaint(hwindow, &ps);
            return 0;
        }
        case WM_SIZE: {
            RECT clientRect;
            GetClientRect(hwindow, &clientRect);
            windowWidth = clientRect.right - clientRect.left;
            windowHeight = clientRect.bottom - clientRect.top + GetSystemMetrics(SM_CYHSCROLL);

            SCROLLINFO si = {};
            si.cbSize = sizeof(si);
            si.fMask = SIF_RANGE | SIF_PAGE;
            si.nMin = 0;
            si.nMax = windowWidth;
            si.nPage = windowWidth;
            SetScrollInfo(hwindow, SB_HORZ, &si, TRUE);

            InvalidateRect(hwindow, nullptr, TRUE);
            return 0;
        }
        case WM_MOVE: {
            InvalidateRect(hwindow, nullptr, TRUE);
            return 0;
        }
        case WM_DESTROY: {
            PostQuitMessage(0);
            return 0;
        }
        case WM_KEYDOWN: {
            if (wParam == VK_ESCAPE) {
                PostQuitMessage(0);
            }
            break;
        }
        default: ;
    }

    return DefWindowProcW(hwindow, message, wParam, lParam);
}