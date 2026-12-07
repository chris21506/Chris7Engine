#pragma once

#include <d3d11.h>
#include <cstdint>
#include <vector>

class InputLayout final {
public:
    InputLayout() noexcept;
    ~InputLayout() noexcept;

    // Prevenir copia
    InputLayout(const InputLayout&) = delete;
    InputLayout& operator=(const InputLayout&) = delete;

    // Permitir movimiento
    InputLayout(InputLayout&&) noexcept;
    InputLayout& operator=(InputLayout&&) noexcept;

    /**
     * @brief Crea el Input Layout a partir de una lista de descriptores de elementos y el bytecode de un Vertex Shader.
     * @param device Dispositivo de Direct3D 11.
     * @param elements Descriptores que definen la estructura de cada vértice (POSITION, COLOR, TEXCOORD, etc.).
     * @param shaderBytecode Puntero al bytecode compilado del Vertex Shader (ej. vsBlob->GetBufferPointer()).
     * @param bytecodeLength Tamaño en bytes del bytecode del Vertex Shader.
     * @return true si se creó correctamente, false en caso contrario.
     */
    bool Initialize(
        ID3D11Device* device,
        const std::vector<D3D11_INPUT_ELEMENT_DESC>& elements,
        const void* shaderBytecode,
        std::size_t bytecodeLength
    ) noexcept;

    /**
     * @brief Sobrecarga conveniente que acepta directamente un ID3DBlob del Vertex Shader compilado.
     * @param device Dispositivo de Direct3D 11.
     * @param elements Descriptores que definen la estructura de cada vértice.
     * @param vertexShaderBlob Blob compilado del Vertex Shader.
     * @return true si se creó correctamente, false en caso contrario.
     */
    bool Initialize(
        ID3D11Device* device,
        const std::vector<D3D11_INPUT_ELEMENT_DESC>& elements,
        ID3DBlob* vertexShaderBlob
    ) noexcept;

    /**
     * @brief Vincula este Input Layout a la etapa Input Assembler (IA) del pipeline.
     * @param context Contexto de dispositivo de Direct3D 11.
     */
    void Bind(ID3D11DeviceContext* context) noexcept;

    /**
     * @brief Libera el recurso nativo de Direct3D 11.
     */
    void Shutdown() noexcept;

    // Getters
    [[nodiscard]] ID3D11InputLayout* GetNativeInputLayout() const noexcept;
    [[nodiscard]] std::uint32_t GetElementCount() const noexcept;

private:
    struct Implementation;
    Implementation* m_implementation = nullptr;
};
