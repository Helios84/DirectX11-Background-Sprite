#pragma once

#include <windows.h>
#include <memory>

#include <d3d11.h>
#pragma comment(lib, "d3d11.lib")

#include <SpriteBatch.h>
#include <WICTextureLoader.h>

using namespace DirectX;

// Globals
extern ID3D11Device* dev;
extern ID3D11DeviceContext* devcon;
extern IDXGISwapChain* swapchain;
extern ID3D11RenderTargetView* renderview;
extern std::unique_ptr<SpriteBatch> spriteBatch;

extern const int Width;
extern const int Height;
extern const float framerate;
extern bool gameover;

// Functions
bool InitD3D(HWND hWnd);
void ClearScreen();
void CleanD3D();
bool Game_Init(HWND hwnd);
void Game_Run();
void Game_End();