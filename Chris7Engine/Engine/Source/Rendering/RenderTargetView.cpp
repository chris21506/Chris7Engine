#include "RenderTargetView.h"
#include <new>

#define SAFE_RELEASE(x) if ((x) != nullptr) { (x)->Release(); (x) = nullptr; }

// ============================================================================
// ESTRUCTURA DE IMPLEMENTACIÓN PRIVADA (PIMPL)
// ============================================================================
struct RenderTargetView::Implementation {
    ID3D11RenderTargetView* rtv = nullptr;
    std::uint32_t width = 0;
    std::uint32_t height = 0;

    ~Implementation() {
        SAFE_RELEASE(rtv);
    }
};

// ============================================================================
// CONSTRUCTORES Y DESTRUCTOR
// ============================================================================
RenderTargetView::RenderTargetView() noexcept
    : m_implementation(new(std::nothrow) Implementation()) {
}

RenderTargetView::~RenderTargetView() noexcept {
    Shutdown();
    delete m_implementation;
    m_implementation = nullptr;
}

RenderTargetView::RenderTargetView(RenderTargetView&& other) noexcept
    : m_implementation(other.m_implementation) {
    other.m_implementation = nullptr;
}

RenderTargetView& RenderTargetView::operator=(RenderTargetView&& other) noexcept {
    if (this != &other) {
        Shutdown();
        delete m_implementation;

        m_implementation = other.m_implementation;
        other.m_implementation = nullptr;
    }
    return *this;
}

// ============================================================================
// INICIALIZACIÓN Y GESTIÓN
// ============================================================================
bool RenderTargetView::InitializeFromSwapChain(
    ID3D11Device* device,
    IDXGISwapChain* swapChain
) noexcept {
    if (!m_implementation || !device || !swapChain) {
        return false;
    }

    Shutdown();

    ID3D11Texture2D* backBuffer = nullptr;
    HRESULT hr = swapChain->GetBuffer(
        0,
        __uuidof(ID3D11Texture2D),
        reinterpret_cast<void**>(&backBuffer)
    );

    if (FAILED(hr) || !backBuffer) {
        return false;
    }

    // Obtener dimensiones de la textura del BackBuffer
    D3D11_TEXTURE2D_DESC texDesc{};
    backBuffer->GetDesc(&texDesc);
    m_implementation->width = texDesc.Width;
    m_implementation->height = texDesc.Height;

    hr = device->CreateRenderTargetView(backBuffer, nullptr, &m_implementation->rtv);
    SAFE_RELEASE(backBuffer);

    if (FAILED(hr)) {
        m_implementation->width = 0;
        m_implementation->height = 0;
        return false;
    }

    return true;
}

bool RenderTargetView::InitializeFromTexture(
    ID3D11Device* device,
    ID3D11Texture2D* texture,
    DXGI_FORMAT format
) noexcept {
    if (!m_implementation || !device || !texture) {
        return false;
    }

    Shutdown();

    D3D11_TEXTURE2D_DESC texDesc{};
    texture->GetDesc(&texDesc);
    m_implementation->width = texDesc.Width;
    m_implementation->height = texDesc.Height;

    D3D11_RENDER_TARGET_VIEW_DESC rtvDesc{};
    D3D11_RENDER_TARGET_VIEW_DESC* pDesc = nullptr;

    if (format != DXGI_FORMAT_UNKNOWN) {
        rtvDesc.Format = format;
        rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
        rtvDesc.Texture2D.MipSlice = 0;
        pDesc = &rtvDesc;
    }

    HRESULT hr = device->CreateRenderTargetView(texture, pDesc, &m_implementation->rtv);
    if (FAILED(hr)) {
        m_implementation->width = 0;
        m_implementation->height = 0;
        return false;
    }

    return true;
}

void RenderTargetView::Clear(
    ID3D11DeviceContext* context,
    float r,
    float g,
    float b,
    float a
) noexcept {
    if (!m_implementation || !m_implementation->rtv || !context) {
        return;
    }

    const float clearColor[4] = { r, g, b, a };
    context->ClearRenderTargetView(m_implementation->rtv, clearColor);
}

void RenderTargetView::Bind(
    ID3D11DeviceContext* context,
    ID3D11DepthStencilView* depthStencilView
) noexcept {
    if (!m_implementation || !m_implementation->rtv || !context) {
        return;
    }

    context->OMSetRenderTargets(1, &m_implementation->rtv, depthStencilView);
}

void RenderTargetView::Shutdown() noexcept {
    if (m_implementation) {
        SAFE_RELEASE(m_implementation->rtv);
        m_implementation->width = 0;
        m_implementation->height = 0;
    }
}

// ============================================================================
// GETTERS
// ============================================================================
ID3D11RenderTargetView* RenderTargetView::GetRenderTargetView() const noexcept {
    return m_implementation ? m_implementation->rtv : nullptr;
}

std::uint32_t RenderTargetView::GetWidth() const noexcept {
    return m_implementation ? m_implementation->width : 0;
}

std::uint32_t RenderTargetView::GetHeight() const noexcept {
    return m_implementation ? m_implementation->height : 0;
}