#include "DirectX.h"

ID3D11Device* dev;
ID3D11DeviceContext* devcon;
IDXGISwapChain* swapchain;
ID3D11RenderTargetView* renderview;
std::unique_ptr<SpriteBatch> spriteBatch;

bool InitD3D(HWND hWnd)
{
    DXGI_SWAP_CHAIN_DESC scd;
    ZeroMemory(&scd, sizeof(DXGI_SWAP_CHAIN_DESC));

    scd.BufferCount = 1;
    scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    scd.BufferDesc.Width = Width;
    scd.BufferDesc.Height = Height;
    scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scd.OutputWindow = hWnd;
    scd.SampleDesc.Count = 4;
    scd.Windowed = TRUE;
    scd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

    D3D_FEATURE_LEVEL FeatureLevelsRequested = D3D_FEATURE_LEVEL_11_0;
    UINT numLevelsRequested = 1;
    D3D_FEATURE_LEVEL FeatureLevelsSupported;

    D3D11CreateDeviceAndSwapChain(NULL,
        D3D_DRIVER_TYPE_HARDWARE,
        NULL,
        0,
        &FeatureLevelsRequested,
        numLevelsRequested,
        D3D11_SDK_VERSION,
        &scd,
        &swapchain,
        &dev,
        &FeatureLevelsSupported,
        &devcon);

    ID3D11Texture2D* backbuffer;
    swapchain->GetBuffer(0, __uuidof(ID3D11Texture2D),
        reinterpret_cast<void**>(&backbuffer));

    dev->CreateRenderTargetView(backbuffer, nullptr, &renderview);
    devcon->OMSetRenderTargets(1, &renderview, nullptr);

    D3D11_VIEWPORT vp;
    vp.Width = Width;
    vp.Height = Height;
    vp.MinDepth = 0.0f;
    vp.MaxDepth = 1.0f;
    vp.TopLeftX = 0;
    vp.TopLeftY = 0;
    devcon->RSSetViewports(1, &vp);

    spriteBatch.reset(new SpriteBatch(devcon));
    return true;
}

void ClearScreen()
{
    float background_color[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    devcon->ClearRenderTargetView(renderview, background_color);
}

void CleanD3D()
{
    swapchain->SetFullscreenState(FALSE, NULL);
    spriteBatch.release();
    renderview->Release();
    swapchain->Release();
    devcon->Release();
    dev->Release();
}