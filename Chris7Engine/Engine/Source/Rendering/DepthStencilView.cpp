#include "DepthStencilView.h"
#include <new>

#define SAFE_RELEASE(x) if ((x) != nullptr) { (x)->Release(); (x) = nullptr; }

// ============================================================================
// ESTRUCTURA DE IMPLEMENTACIÓN PRIVADA (PIMPL)
// ============================================================================
struct DepthStencilView::Implementation {
    ID3D11Texture2D* depthStencilBuffer = nullptr;
    ID3D11DepthStencilView* depthStencilView = nullptr;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    DXGI_FORMAT format = DXGI_FORMAT_D24_UNORM_S8_UINT;

    ~Implementation() {
        SAFE_RELEASE(depthStencilView);
        SAFE_RELEASE(depthStencilBuffer);
    }
};

// ============================================================================
// CONSTRUCTORES Y DESTRUCTOR
// ============================================================================
DepthStencilView::DepthStencilView() noexcept
    : m_implementation(new(std::nothrow) Implementation()) {
}

DepthStencilView::~DepthStencilView() noexcept {
    Shutdown();
    delete m_implementation;
    m_implementation = nullptr;
}

DepthStencilView::DepthStencilView(DepthStencilView&& other) noexcept
    : m_implementation(other.m_implementation) {
    other.m_implementation = nullptr;
}

DepthStencilView& DepthStencilView::operator=(DepthStencilView&& other) noexcept {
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
bool DepthStencilView::Initialize(
    ID3D11Device* device,
    std::uint32_t width,
    std::uint32_t height,
    DXGI_FORMAT format
) noexcept {
    if (!m_implementation || !device || width == 0 || height == 0) {
        return false;
    }

    Shutdown();

    m_implementation->width = width;
    m_implementation->height = height;
    m_implementation->format = format;

    // 1. Configurar la descripción de la textura 2D para profundidad
    D3D11_TEXTURE2D_DESC depthBufferDesc{};
    depthBufferDesc.Width = width;
    depthBufferDesc.Height = height;
    depthBufferDesc.MipLevels = 1;
    depthBufferDesc.ArraySize = 1;
    depthBufferDesc.Format = format;
    depthBufferDesc.SampleDesc.Count = 1;
    depthBufferDesc.SampleDesc.Quality = 0;
    depthBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    depthBufferDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    depthBufferDesc.CPUAccessFlags = 0;
    depthBufferDesc.MiscFlags = 0;

    HRESULT hr = device->CreateTexture2D(&depthBufferDesc, nullptr, &m_implementation->depthStencilBuffer);
    if (FAILED(hr)) {
        return false;
    }

    // 2. Configurar y crear el Depth Stencil View (DSV)
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc{};
    dsvDesc.Format = format;
    dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    dsvDesc.Texture2D.MipSlice = 0;

    hr = device->CreateDepthStencilView(
        m_implementation->depthStencilBuffer,
        &dsvDesc,
        &m_implementation->depthStencilView
    );

    if (FAILED(hr)) {
        Shutdown();
        return false;
    }

    return true;
}

void DepthStencilView::Clear(
    ID3D11DeviceContext* context,
    float depthValue,
    std::uint8_t stencilValue
) noexcept {
    if (!m_implementation || !m_implementation->depthStencilView || !context) {
        return;
    }

    context->ClearDepthStencilView(
        m_implementation->depthStencilView,
        D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
        depthValue,
        stencilValue
    );
}

bool DepthStencilView::Resize(
    ID3D11Device* device,
    std::uint32_t width,
    std::uint32_t height
) noexcept {
    if (!m_implementation || !device || width == 0 || height == 0) {
        return false;
    }

    const DXGI_FORMAT currentFormat = m_implementation->format;
    return Initialize(device, width, height, currentFormat);
}

void DepthStencilView::Shutdown() noexcept {
    if (m_implementation) {
        SAFE_RELEASE(m_implementation->depthStencilView);
        SAFE_RELEASE(m_implementation->depthStencilBuffer);
        m_implementation->width = 0;
        m_implementation->height = 0;
    }
}

// ============================================================================
// GETTERS
// ============================================================================
ID3D11DepthStencilView* DepthStencilView::GetDepthStencilView() const noexcept {
    return m_implementation ? m_implementation->depthStencilView : nullptr;
}

ID3D11Texture2D* DepthStencilView::GetDepthStencilBuffer() const noexcept {
    return m_implementation ? m_implementation->depthStencilBuffer : nullptr;
}

std::uint32_t DepthStencilView::GetWidth() const noexcept {
    return m_implementation ? m_implementation->width : 0;
}

std::uint32_t DepthStencilView::GetHeight() const noexcept {
    return m_implementation ? m_implementation->height : 0;
}