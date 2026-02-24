#include "DirectX.h"
#include "../../../../../../DirectXToolKit/DirectXTK-main/Inc/WICTextureLoader.h"
using namespace DirectX;

const int Width = 800;
const int Height = 600;
const float framerate = 30;
bool gameover;

ID3D11ShaderResourceView* texture_back;
ID3D11ShaderResourceView* texture_small;

bool Game_Init(HWND hwnd)
{
    gameover = false;
    InitD3D(hwnd);

    CreateWICTextureFromFile(dev, L"background.bmp", NULL, &texture_back);
    if (texture_back == NULL)
    {
        MessageBox(NULL, L"Loading background.bmp error", L"Error",
            MB_OK | MB_ICONERROR);
        return false;
    }

    CreateWICTextureFromFile(dev, L"small.png", NULL, &texture_small);
    if (texture_small == NULL)
    {
        MessageBox(NULL, L"Loading small.png error", L"Error",
            MB_OK | MB_ICONERROR);
        return false;
    }

    return true;
}

void Game_Run()
{
    long static start = 0;
    float frame_interval = 1000.0 / framerate;

    if (GetTickCount() - start >= frame_interval)
    {
        start = GetTickCount();
        ClearScreen();

        spriteBatch->Begin();

        // draw background
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = Width;
        rect.bottom = Height;
        spriteBatch->Draw(texture_back, rect);

        // draw small picture in front
        RECT smallRect;
        smallRect.left = 100;
        smallRect.top = 100;
        smallRect.right = 200;
        smallRect.bottom = 200;
        spriteBatch->Draw(texture_small, smallRect);

        spriteBatch->End();
        swapchain->Present(0, 0);
    }
}

void Game_End()
{
    texture_small->Release();
    texture_back->Release();
    CleanD3D();
}