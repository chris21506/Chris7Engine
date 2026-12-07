#pragma once

#include <d3d11.h>
#include <cstdint>

class RenderTargetView final {
public:
    RenderTargetView() noexcept;
    ~RenderTargetView() noexcept;

    // Prevenir copia
    RenderTargetView(const RenderTargetView&) = delete;
    RenderTargetView& operator=(const RenderTargetView&) = delete;

    // Permitir movimiento
    RenderTargetView(RenderTargetView&&) noexcept;
    RenderTargetView& operator=(RenderTargetView&&) noexcept;

    /**
     * @brief Crea el Render Target View directamente desde el BackBuffer de una SwapChain.
     * @param device Dispositivo de Direct3D 11.
     * @param swapChain Cadena de intercambio de DXGI.
     * @return true si se creó correctamente, false en caso contrario.
     */
    bool InitializeFromSwapChain(
        ID3D11Device* device,
        IDXGISwapChain* swapChain
    ) noexcept;

    /**
     * @brief Crea el Render Target View a partir de una textura 2D existente (útil para Render-to-Texture).
     * @param device Dispositivo de Direct3D 11.
     * @param texture Textura 2D destino con flag D3D11_BIND_RENDER_TARGET.
     * @param format Formato opcional del RTV (DXGI_FORMAT_UNKNOWN hereda el de la textura).
     * @return true si se creó correctamente, false en caso contrario.
     */
    bool InitializeFromTexture(
        ID3D11Device* device,
        ID3D11Texture2D* texture,
        DXGI_FORMAT format = DXGI_FORMAT_UNKNOWN
    ) noexcept;

    /**
     * @brief Limpia el Render Target con un color RGBA sólido.
     * @param context Contexto de dispositivo Direct3D 11.
     * @param r Componente Rojo (0.0f a 1.0f).
     * @param g Componente Verde (0.0f a 1.0f).
     * @param b Componente Azul (0.0f a 1.0f).
     * @param a Componente Alfa (0.0f a 1.0f).
     */
    void Clear(
        ID3D11DeviceContext* context,
        float r,
        float g,
        float b,
        float a = 1.0f
    ) noexcept;

    /**
     * @brief Vincula este Render Target View (y opcionalmente un DepthStencilView) a la etapa Output Merger (OM).
     * @param context Contexto de dispositivo Direct3D 11.
     * @param depthStencilView Vista de profundidad/stencil opcional.
     */
    void Bind(
        ID3D11DeviceContext* context,
        ID3D11DepthStencilView* depthStencilView = nullptr
    ) noexcept;

    /**
     * @brief Libera el recurso nativo de Direct3D 11.
     */
    void Shutdown() noexcept;

    // Getters
    [[nodiscard]] ID3D11RenderTargetView* GetRenderTargetView() const noexcept;
    [[nodiscard]] std::uint32_t GetWidth() const noexcept;
    [[nodiscard]] std::uint32_t GetHeight() const noexcept;

private:
    struct Implementation;
    Implementation* m_implementation = nullptr;
};
