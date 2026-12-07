#include <Engine/Engine.h>
#include "Window.h"
#include "Device.h"
#include "DeviceContext.h"
#include "SwapChain.h"
#include "RenderTargetView.h"
#include "DepthStencilView.h"
#include "RasterizerState.h"
#include "ShaderProgram.h"
#include "InputLayout.h"
#include "MeshComponent.h"
#include "Texture2D.h"

#include <d3d11.h>
#include <cstddef>
#include <cstdint>
#include <new>
#include <sstream>
#include <vector>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")

// ============================================================================
// MACROS DE UTILIDAD Y REGISTRO DE ERRORES
// ============================================================================
#define LOG_MESSAGE(classObj, method, state)                          \
{                                                                     \
    std::wostringstream os_;                                          \
    os_ << classObj << L"::" << method << L" : [RESOURCE "            \
       << state << L"]\n";                                            \
    OutputDebugStringW(os_.str().c_str());                            \
}

#define LOG_ERROR(classObj, method, errorMSG)                         \
{                                                                     \
    try {                                                             \
        std::wostringstream os_;                                      \
        os_ << L"ERROR : " << classObj << L"::" << method             \
           << L" : " << errorMSG << L"\n";                            \
        OutputDebugStringW(os_.str().c_str());                        \
    } catch (...) {                                                   \
        OutputDebugStringW(L"Failed to log error message.\n");        \
    }                                                                 \
}

// ============================================================================
// ESTRUCTURA DE IMPLEMENTACIÓN PRIVADA (PIMPL)
// ============================================================================
struct Engine::Implementation {
    HWND window = nullptr;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    bool isInitialized = false;

    // Núcleo y Presentación
    Device device;
    DeviceContext context;
    SwapChain swapChain;

    // Vistas y Estados de Pipeline
    RenderTargetView renderTargetView;
    DepthStencilView depthStencilView;
    RasterizerState rasterizerState;

    // Shaders y Geometría
    ShaderProgram shaderProgram;
    InputLayout inputLayout;
    MeshComponent triangleMesh;
    Texture2D defaultTexture;
};

// Instancia global estática para el C-API Wrapper
static Engine g_engineInstance;

// ============================================================================
// MÉTODOS DE LA CLASE Engine
// ============================================================================
Engine::Engine() noexcept
    : m_implementation(new(std::nothrow) Implementation()) {
}

Engine::~Engine() noexcept {
    Shutdown();
    delete m_implementation;
    m_implementation = nullptr;
}

bool Engine::Initialize(void* nativeWindow, std::uint32_t width, std::uint32_t height) noexcept {
    if (!m_implementation) return false;
    if (m_implementation->isInitialized) return true;

    m_implementation->window = static_cast<HWND>(nativeWindow);
    m_implementation->width = width;
    m_implementation->height = height;

    if (!m_implementation->window) {
        LOG_ERROR(L"Engine", L"Initialize", L"HWND nulo proporcionado.");
        return false;
    }

    // 1. Inicializar Dispositivo (Device) y Contexto (DeviceContext)
    if (!m_implementation->device.Initialize(m_implementation->window, width, height)) {
        LOG_ERROR(L"Engine", L"Initialize", L"Fallo al inicializar Device.");
        return false;
    }

    if (!m_implementation->context.Initialize(m_implementation->device.GetContext())) {
        LOG_ERROR(L"Engine", L"Initialize", L"Fallo al inicializar DeviceContext.");
        Shutdown();
        return false;
    }

    ID3D11Device* d3dDevice = m_implementation->device.GetDevice();

    // 2. Inicializar Cadena de Intercambio (SwapChain)
    if (!m_implementation->swapChain.Initialize(d3dDevice, m_implementation->window, width, height)) {
        LOG_ERROR(L"Engine", L"Initialize", L"Fallo al inicializar SwapChain.");
        Shutdown();
        return false;
    }

    // 3. Inicializar RenderTargetView desde la SwapChain
    if (!m_implementation->renderTargetView.InitializeFromSwapChain(d3dDevice, m_implementation->swapChain.GetNativeSwapChain())) {
        LOG_ERROR(L"Engine", L"Initialize", L"Fallo al inicializar RenderTargetView.");
        Shutdown();
        return false;
    }

    // 4. Inicializar DepthStencilView
    if (!m_implementation->depthStencilView.Initialize(d3dDevice, width, height)) {
        LOG_ERROR(L"Engine", L"Initialize", L"Fallo al inicializar DepthStencilView.");
        Shutdown();
        return false;
    }

    // 5. Inicializar RasterizerState (Relleno sólido, sin descarte de caras para visibilidad 2D/3D)
    if (!m_implementation->rasterizerState.Initialize(d3dDevice, FillMode::Solid, CullMode::None)) {
        LOG_ERROR(L"Engine", L"Initialize", L"Fallo al inicializar RasterizerState.");
        Shutdown();
        return false;
    }

    // 6. Compilar ShaderProgram desde shaders\Triangle.hlsl
    if (!m_implementation->shaderProgram.InitializeFromFile(d3dDevice, L"shaders\\Triangle.hlsl", "VSMain", "PSMain")) {
        LOG_ERROR(L"Engine", L"Initialize", L"Fallo al inicializar ShaderProgram (shaders\\Triangle.hlsl).");
        Shutdown();
        return false;
    }

    // 7. Configurar InputLayout usando el bytecode del Vertex Shader
    std::vector<D3D11_INPUT_ELEMENT_DESC> layoutDesc = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,    0, offsetof(MeshComponent::Vertex, position), D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(MeshComponent::Vertex, color),    D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,       0, offsetof(MeshComponent::Vertex, texCoord), D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT,    0, offsetof(MeshComponent::Vertex, normal),   D3D11_INPUT_PER_VERTEX_DATA, 0 }
    };

    if (!m_implementation->inputLayout.Initialize(d3dDevice, layoutDesc, m_implementation->shaderProgram.GetVertexShaderBlob())) {
        LOG_ERROR(L"Engine", L"Initialize", L"Fallo al inicializar InputLayout.");
        Shutdown();
        return false;
    }

    // 8. Crear geometría del triángulo con MeshComponent
    std::vector<MeshComponent::Vertex> vertices = {
        { {  0.0f,  0.5f, 0.0f }, { 1.0f, 0.0f, 0.0f, 1.0f }, { 0.5f, 0.0f }, { 0.0f, 0.0f, -1.0f } },
        { {  0.5f, -0.5f, 0.0f }, { 0.0f, 1.0f, 0.0f, 1.0f }, { 1.0f, 1.0f }, { 0.0f, 0.0f, -1.0f } },
        { { -0.5f, -0.5f, 0.0f }, { 0.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 1.0f }, { 0.0f, 0.0f, -1.0f } }
    };

    if (!m_implementation->triangleMesh.Initialize(d3dDevice, vertices)) {
        LOG_ERROR(L"Engine", L"Initialize", L"Fallo al inicializar MeshComponent.");
        Shutdown();
        return false;
    }

    m_implementation->isInitialized = true;
    LOG_MESSAGE(L"Engine", L"Initialize", L"EXITOSO");
    return true;
}

void Engine::Render() noexcept {
    if (!m_implementation || !m_implementation->isInitialized) {
        return;
    }

    ID3D11DeviceContext* nativeContext = m_implementation->context.GetNativeContext();
    if (!nativeContext) return;

    // 1. Limpiar RenderTarget y DepthStencil
    m_implementation->renderTargetView.Clear(nativeContext, 0.1f, 0.2f, 0.4f, 1.0f);
    m_implementation->depthStencilView.Clear(nativeContext, 1.0f, 0);

    // 2. Vincular RenderTarget, DepthStencil, Viewport y RasterizerState
    m_implementation->renderTargetView.Bind(nativeContext, m_implementation->depthStencilView.GetDepthStencilView());
    m_implementation->context.SetViewport(
        static_cast<float>(m_implementation->width),
        static_cast<float>(m_implementation->height)
    );
    m_implementation->rasterizerState.Bind(nativeContext);

    // 3. Vincular InputLayout y Shaders
    m_implementation->inputLayout.Bind(nativeContext);
    m_implementation->shaderProgram.Bind(nativeContext);

    // 4. Dibujar malla
    m_implementation->triangleMesh.Render(nativeContext);

    // 5. Presentar el cuadro en pantalla (VSync activado)
    m_implementation->swapChain.Present(true);
}

void Engine::Shutdown() noexcept {
    if (!m_implementation) {
        return;
    }

    // Liberar en orden inverso a la inicialización
    m_implementation->triangleMesh.Shutdown();
    m_implementation->defaultTexture.Release();

    m_implementation->inputLayout.Shutdown();
    m_implementation->shaderProgram.Shutdown();

    m_implementation->rasterizerState.Shutdown();
    m_implementation->depthStencilView.Shutdown();
    m_implementation->renderTargetView.Shutdown();

    m_implementation->swapChain.Shutdown();
    m_implementation->context.Shutdown();
    m_implementation->device.Shutdown();

    m_implementation->window = nullptr;
    m_implementation->width = 0;
    m_implementation->height = 0;
    m_implementation->isInitialized = false;

    LOG_MESSAGE(L"Engine", L"Shutdown", L"EXITOSO");
}

// ============================================================================
// EXPORTACIÓN C-API WRAPPERS
// ============================================================================
extern "C" {

    ENGINE_API bool Engine_Initialize(HWND hwnd, int width, int height) noexcept {
        if (width < 0 || height < 0) return false;
        return g_engineInstance.Initialize(
            static_cast<void*>(hwnd),
            static_cast<std::uint32_t>(width),
            static_cast<std::uint32_t>(height)
        );
    }

    ENGINE_API void Engine_Update() noexcept {
        // Espacio reservado para actualización de lógica, cámara y transformaciones
    }

    ENGINE_API void Engine_Render() noexcept {
        g_engineInstance.Render();
    }

    ENGINE_API void Engine_Shutdown() noexcept {
        g_engineInstance.Shutdown();
    }

} // extern "C"