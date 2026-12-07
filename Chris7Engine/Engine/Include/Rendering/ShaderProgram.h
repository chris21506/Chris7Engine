#pragma once

#include <d3d11.h>
#include <cstdint>

class ShaderProgram final {
public:
    ShaderProgram() noexcept;
    ~ShaderProgram() noexcept;

    // Prevenir copia
    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;

    // Permitir movimiento
    ShaderProgram(ShaderProgram&&) noexcept;
    ShaderProgram& operator=(ShaderProgram&&) noexcept;

    /**
     * @brief Compila y crea tanto el Vertex Shader como el Pixel Shader desde un archivo HLSL.
     * @param device Dispositivo de Direct3D 11.
     * @param filePath Ruta al archivo HLSL (ej. L"shaders\\Triangle.hlsl").
     * @param vsEntryPoint Nombre de la función de entrada del Vertex Shader (por defecto "VSMain").
     * @param psEntryPoint Nombre de la función de entrada del Pixel Shader (por defecto "PSMain").
     * @return true si ambos shaders se compilaron y crearon correctamente, false en caso contrario.
     */
    bool InitializeFromFile(
        ID3D11Device* device,
        const wchar_t* filePath,
        const char* vsEntryPoint = "VSMain",
        const char* psEntryPoint = "PSMain"
    ) noexcept;

    /**
     * @brief Compila y crea ambos shaders directamente desde código fuente HLSL en memoria.
     * @param device Dispositivo de Direct3D 11.
     * @param hlslSource Código fuente HLSL en texto plano.
     * @param sourceLength Longitud del código fuente en bytes.
     * @param vsEntryPoint Nombre de la función de entrada del Vertex Shader.
     * @param psEntryPoint Nombre de la función de entrada del Pixel Shader.
     * @return true si ambos shaders se crearon correctamente, false en caso contrario.
     */
    bool InitializeFromMemory(
        ID3D11Device* device,
        const char* hlslSource,
        std::size_t sourceLength,
        const char* vsEntryPoint = "VSMain",
        const char* psEntryPoint = "PSMain"
    ) noexcept;

    /**
     * @brief Vincula el Vertex Shader y el Pixel Shader activos en el pipeline de renderizado.
     * @param context Contexto de dispositivo de Direct3D 11.
     */
    void Bind(ID3D11DeviceContext* context) noexcept;

    /**
     * @brief Libera los recursos nativos y los blobs compilados de Direct3D 11.
     */
    void Shutdown() noexcept;

    // Getters
    [[nodiscard]] ID3D11VertexShader* GetVertexShader() const noexcept;
    [[nodiscard]] ID3D11PixelShader* GetPixelShader() const noexcept;
    [[nodiscard]] ID3DBlob* GetVertexShaderBlob() const noexcept; // Útil para inicializar InputLayout

private:
    struct Implementation;
    Implementation* m_implementation = nullptr;
};
