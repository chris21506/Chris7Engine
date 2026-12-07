#pragma once

#include <d3d11.h>
#include <cstdint>

class DepthStencilView final {
public:
    DepthStencilView() noexcept;
    ~DepthStencilView() noexcept;

    // Prevenir copia
    DepthStencilView(const DepthStencilView&) = delete;
    DepthStencilView& operator=(const DepthStencilView&) = delete;

    // Permitir movimiento
    DepthStencilView(DepthStencilView&&) noexcept;
    DepthStencilView& operator=(DepthStencilView&&) noexcept;

    /**
     * @brief Crea la textura de profundidad/stencil (DepthStencil Buffer) y su vista correspondiente (DSV).
     * @param device Dispositivo de Direct3D 11.
     * @param width Ancho del búfer (debe coincidir con el SwapChain).
     * @param height Alto del búfer (debe coincidir con el SwapChain).
     * @param format Formato de profundidad/stencil (por defecto DXGI_FORMAT_D24_UNORM_S8_UINT).
     * @return true si se creó correctamente, false en caso contrario.
     */
    bool Initialize(
        ID3D11Device* device,
        std::uint32_t width,
        std::uint32_t height,
        DXGI_FORMAT format = DXGI_FORMAT_D24_UNORM_S8_UINT
    ) noexcept;

    /**
     * @brief Limpia los valores de profundidad y stencil en el búfer.
     * @param context Contexto de dispositivo Direct3D 11.
     * @param depthValue Valor inicial de profundidad (por defecto 1.0f).
     * @param stencilValue Valor inicial de stencil (por defecto 0).
     */
    void Clear(
        ID3D11DeviceContext* context,
        float depthValue = 1.0f,
        std::uint8_t stencilValue = 0
    ) noexcept;

    /**
     * @brief Redimensiona el búfer de profundidad cuando cambia el tamaño de la ventana.
     * @param device Dispositivo de Direct3D 11.
     * @param width Nuevo ancho.
     * @param height Nuevo alto.
     * @return true si el reajuste fue exitoso.
     */
    bool Resize(
        ID3D11Device* device,
        std::uint32_t width,
        std::uint32_t height
    ) noexcept;

    /**
     * @brief Libera los recursos nativos de Direct3D 11.
     */
    void Shutdown() noexcept;

    // Getters
    [[nodiscard]] ID3D11DepthStencilView* GetDepthStencilView() const noexcept;
    [[nodiscard]] ID3D11Texture2D* GetDepthStencilBuffer() const noexcept;
    [[nodiscard]] std::uint32_t GetWidth() const noexcept;
    [[nodiscard]] std::uint32_t GetHeight() const noexcept;

private:
    struct Implementation;
    Implementation* m_implementation = nullptr;
};
