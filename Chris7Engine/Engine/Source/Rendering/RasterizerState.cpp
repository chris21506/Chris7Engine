#include "RasterizerState.h"
#include <new>

#define SAFE_RELEASE(x) if ((x) != nullptr) { (x)->Release(); (x) = nullptr; }

// ============================================================================
// FUNCIONES AUXILIARES DE CONVERSIÓN
// ============================================================================
namespace {

    D3D11_FILL_MODE ToD3D11FillMode(FillMode mode) noexcept {
        switch (mode) {
        case FillMode::Wireframe: return D3D11_FILL_WIREFRAME;
        case FillMode::Solid:
        default:                  return D3D11_FILL_SOLID;
        }
    }

    D3D11_CULL_MODE ToD3D11CullMode(CullMode mode) noexcept {
        switch (mode) {
        case CullMode::None:  return D3D11_CULL_NONE;
        case CullMode::Front: return D3D11_CULL_FRONT;
        case CullMode::Back:
        default:              return D3D11_CULL_BACK;
        }
    }

} // namespace

// ============================================================================
// ESTRUCTURA DE IMPLEMENTACIÓN PRIVADA (PIMPL)
// ============================================================================
struct RasterizerState::Implementation {
    ID3D11RasterizerState* state = nullptr;
    FillMode fillMode = FillMode::Solid;
    CullMode cullMode = CullMode::Back;

    ~Implementation() {
        SAFE_RELEASE(state);
    }
};

// ============================================================================
// CONSTRUCTORES Y DESTRUCTOR
// ============================================================================
RasterizerState::RasterizerState() noexcept
    : m_implementation(new(std::nothrow) Implementation()) {
}

RasterizerState::~RasterizerState() noexcept {
    Shutdown();
    delete m_implementation;
    m_implementation = nullptr;
}

RasterizerState::RasterizerState(RasterizerState&& other) noexcept
    : m_implementation(other.m_implementation) {
    other.m_implementation = nullptr;
}

RasterizerState& RasterizerState::operator=(RasterizerState&& other) noexcept {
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
bool RasterizerState::Initialize(
    ID3D11Device* device,
    FillMode fillMode,
    CullMode cullMode,
    bool frontCounterClockwise,
    bool depthClipEnable
) noexcept {
    if (!m_implementation || !device) {
        return false;
    }

    Shutdown();

    m_implementation->fillMode = fillMode;
    m_implementation->cullMode = cullMode;

    D3D11_RASTERIZER_DESC desc{};
    desc.FillMode = ToD3D11FillMode(fillMode);
    desc.CullMode = ToD3D11CullMode(cullMode);
    desc.FrontCounterClockwise = frontCounterClockwise ? TRUE : FALSE;
    desc.DepthBias = 0;
    desc.DepthBiasClamp = 0.0f;
    desc.SlopeScaledDepthBias = 0.0f;
    desc.DepthClipEnable = depthClipEnable ? TRUE : FALSE;
    desc.ScissorEnable = FALSE;
    desc.MultisampleEnable = FALSE;
    desc.AntialiasedLineEnable = FALSE;

    HRESULT hr = device->CreateRasterizerState(&desc, &m_implementation->state);
    return SUCCEEDED(hr);
}

void RasterizerState::Bind(ID3D11DeviceContext* context) noexcept {
    if (m_implementation && m_implementation->state && context) {
        context->RSSetState(m_implementation->state);
    }
}

void RasterizerState::Shutdown() noexcept {
    if (m_implementation) {
        SAFE_RELEASE(m_implementation->state);
    }
}

// ============================================================================
// GETTERS
// ============================================================================
ID3D11RasterizerState* RasterizerState::GetNativeState() const noexcept {
    return m_implementation ? m_implementation->state : nullptr;
}

FillMode RasterizerState::GetFillMode() const noexcept {
    return m_implementation ? m_implementation->fillMode : FillMode::Solid;
}

CullMode RasterizerState::GetCullMode() const noexcept {
    return m_implementation ? m_implementation->cullMode : CullMode::Back;
}