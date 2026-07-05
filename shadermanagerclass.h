////////////////////////////////////////////////////////////////////////////////
// Filename: shadermanagerclass.h
////////////////////////////////////////////////////////////////////////////////
#ifndef _SHADERMANAGERCLASS_H_
#define _SHADERMANAGERCLASS_H_


///////////////////////
// MY CLASS INCLUDES //
///////////////////////
#include "d3dclass.h"
#include "textureshaderclass.h"
#include "lightshaderclass.h"

////////////////////////////////////////////////////////////////////////////////
// Class name: ShaderManagerClass
////////////////////////////////////////////////////////////////////////////////
class ShaderManagerClass
{
public:
	ShaderManagerClass(); // Creates the Constructor for Shader Manager
	~ShaderManagerClass(); // Creates the Destructor for Shader Manager

	bool Initialize(ID3D11Device*, HWND); // Creates and Initialises the Shader Buffers
	void Shutdown(); // Releases the Shader Buffers

	bool RenderTextureShader(ID3D11DeviceContext*, int, const XMMATRIX&, const XMMATRIX&, const XMMATRIX&, ID3D11ShaderResourceView*); // Renders Texture Shader with specific Parameters (rendered in Texture Shader Class)
	bool RenderLightShader(ID3D11DeviceContext*, int, const XMMATRIX&, const XMMATRIX&, const XMMATRIX&, ID3D11ShaderResourceView*, XMFLOAT3, XMFLOAT4, XMFLOAT4, XMFLOAT3, XMFLOAT4, float); // Renders Light Shader with specific Parameters (rendered in Light Shader Class)

// Creates Private Variables that are only accessible to this class for Light and Texture Shader
private:
	TextureShaderClass* m_TextureShader;
	LightShaderClass* m_LightShader;
};

#endif