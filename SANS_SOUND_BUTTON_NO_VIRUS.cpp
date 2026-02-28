#include <windows.h>
#include <shellapi.h>

#define ID_EDIT 101
#define MAX_WINDOWS 70

bool prankStarted = false;
HWND hEdit;
HINSTANCE hInst;

LRESULT CALLBACK PopupProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_DESTROY) {
        return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

void SpawnPopups() {
    int screenX = GetSystemMetrics(SM_CXSCREEN);
    int screenY = GetSystemMetrics(SM_CYSCREEN);

    for (int i = 0; i < MAX_WINDOWS; i++) {
        int x = rand() % (screenX - 260);
        int y = rand() % (screenY - 140);

        HWND w = CreateWindowExA(
            WS_EX_TOPMOST,
            "SansPopup",
            "LOLLLLLL I GOT YOUR INFO",
            WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
            x, y, 260, 140,
            NULL, NULL, hInst, NULL
        );

        CreateWindowA(
            "STATIC",
            "Selling data...",
            WS_CHILD | WS_VISIBLE,
            20, 40, 220, 40,
            w, NULL, hInst, NULL
        );

        ShowWindow(w, SW_SHOW);
    }
}

LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {

    case WM_CREATE:
        MessageBoxA(
            hwnd,
            "THIS IS A JOKE APP.\n\n"
            "This app does NOT collect, store, send, upload,\n"
            "or analyze any information.\n\n"
            "Typing anything will spawn a prank.",
            "PLEASE RELAX",
            MB_OK | MB_ICONINFORMATION
        );

        CreateWindowA(
            "STATIC",
            "Please type your social security number in to continue:",
            WS_CHILD | WS_VISIBLE,
            20, 20, 360, 20,
            hwnd, NULL, hInst, NULL
        );

        hEdit = CreateWindowA(
            "EDIT",
            "",
            WS_CHILD | WS_VISIBLE | WS_BORDER,
            20, 50, 360, 25,
            hwnd, (HMENU)ID_EDIT, hInst, NULL
        );
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == ID_EDIT && !prankStarted) {
            prankStarted = true;
            EnableWindow(hEdit, FALSE);
            SpawnPopups();
            ShellExecuteA(NULL, "open", "https://youtu.be/-btnaX1A22w", NULL, NULL, SW_SHOWNORMAL);
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    hInst = hInstance;

    WNDCLASSA wc = {};
    wc.lpfnWndProc = MainProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "SansMain";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    WNDCLASSA pc = {};
    pc.lpfnWndProc = PopupProc;
    pc.hInstance = hInstance;
    pc.lpszClassName = "SansPopup";
    pc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&pc);

    HWND hwnd = CreateWindowA(
        "SansMain",
        "Sans Sound Button (Not Malware)",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT,
        420, 150,
        NULL, NULL, hInstance, NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}