#include "DirectX.h"

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    LPSTR lpCmdLine, int nCmdShow)
{
    WNDCLASSEX wc;
    ZeroMemory(&wc, sizeof(WNDCLASSEX));

    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = L"GameWindow";

    RegisterClassEx(&wc);

    HWND hWnd = CreateWindowEx(NULL,
        L"GameWindow",
        L"DirectX 11",
        WS_OVERLAPPEDWINDOW,
        300, 300,
        Width, Height,
        NULL, NULL,
        hInstance, NULL);

    ShowWindow(hWnd, nCmdShow);

    Game_Init(hWnd);

    MSG msg;
    while (!gameover)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                gameover = true;

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        Game_Run();
    }

    Game_End();
    return msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hWnd, message, wParam, lParam);
}