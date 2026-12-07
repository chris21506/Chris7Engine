#pragma once

#include <d3d11.h>
#include <cstdint>

enum class FillMode {
    Solid,
    Wireframe
};

enum class CullMode {
    None,
    Front,
    Back
};

class RasterizerState final {
public:
    RasterizerState() noexcept;
    ~RasterizerState() noexcept;

    // Prevenir copia
    RasterizerState(const RasterizerState&) = delete;
    RasterizerState& operator=(const RasterizerState&) = delete;

    // Permitir movimiento
    RasterizerState(RasterizerState&&) noexcept;
    RasterizerState& operator=(RasterizerState&&) noexcept;

    /**
     * @brief Crea el estado de rasterización en la GPU.
     * @param device Dispositivo de Direct3D 11.
     * @param fillMode Modo de relleno (Solid o Wireframe).
     * @param cullMode Modo de descarte de caras (None, Front, Back).
     * @param frontCounterClockwise true si el orden frontal de vértices es antihorario (CCW), false para horario (CW).
     * @param depthClipEnable Habilita el recorte por profundidad (Z-clipping).
     * @return true si se creó correctamente, false en caso contrario.
     */
    bool Initialize(
        ID3D11Device* device,
        FillMode fillMode = FillMode::Solid,
        CullMode cullMode = CullMode::Back,
        bool frontCounterClockwise = false,
        bool depthClipEnable = true
    ) noexcept;

    /**
     * @brief Vincula este estado de rasterización a la etapa Rasterizer (RS) del pipeline.
     * @param context Contexto de dispositivo de Direct3D 11.
     */
    void Bind(ID3D11DeviceContext* context) noexcept;

    /**
     * @brief Libera el recurso nativo de Direct3D 11.
     */
    void Shutdown() noexcept;

    // Getters
    [[nodiscard]] ID3D11RasterizerState* GetNativeState() const noexcept;
    [[nodiscard]] FillMode GetFillMode() const noexcept;
    [[nodiscard]] CullMode GetCullMode() const noexcept;

private:
    struct Implementation;
    Implementation* m_implementation = nullptr;
};
