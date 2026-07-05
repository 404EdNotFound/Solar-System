////////////////////////////////////////////////////////////////////////////////
// Filename: textureshaderclass.h
////////////////////////////////////////////////////////////////////////////////
#ifndef _TEXTURESHADERCLASS_H_
#define _TEXTURESHADERCLASS_H_


//////////////
// INCLUDES //
//////////////
#include <d3d11_1.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
using namespace DirectX;

#include <fstream>
using namespace std;


////////////////////////////////////////////////////////////////////////////////
// Class name: TextureShaderClass
////////////////////////////////////////////////////////////////////////////////
class TextureShaderClass
{
// Defines the Struct with World, View and Projection Matrix and only accessible with this class
private:
	struct MatrixBufferType
	{
		XMMATRIX world;
		XMMATRIX view;
		XMMATRIX projection;
	};

public:
	TextureShaderClass(); // Creates the Constructor for Texture Shader
	~TextureShaderClass(); // Creates the Destructor for Texture Shader

	// Creates a Texture Shader Buffer
	bool Initialize(ID3D11Device*, HWND);

	// Releases the Texture Shader Buffer
	void Shutdown();

	// Renders the Texture Shader Buffer
	bool Render(ID3D11DeviceContext*, int, const XMMATRIX&, const XMMATRIX&, const XMMATRIX&, ID3D11ShaderResourceView*);

// Only Accessible to this class
private:
	bool InitializeShader(ID3D11Device*, HWND, WCHAR*, WCHAR*); // Creates the Shader
	void ShutdownShader(); // Releases the Shader
	void OutputShaderErrorMessage(ID3D10Blob*, HWND, WCHAR*); // In the event of failing to load or create a shader, error message is defined

	bool SetShaderParameters(ID3D11DeviceContext*, const XMMATRIX&, const XMMATRIX&, const XMMATRIX&, ID3D11ShaderResourceView*); // Shader Paramters used for Rendering a Texture Shader
	void RenderShader(ID3D11DeviceContext*, int); // Renders the Shader

// Sets Shader Attrbiutes, Buffer and a texture sample that is accessible to the user
private:
	ID3D11VertexShader* m_vertexShader;
	ID3D11PixelShader* m_pixelShader;
	ID3D11InputLayout* m_layout;
	ID3D11Buffer* m_matrixBuffer;
	ID3D11SamplerState* m_sampleState;
};

#endif