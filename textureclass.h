////////////////////////////////////////////////////////////////////////////////
// Filename: textureclass.h
////////////////////////////////////////////////////////////////////////////////
#ifndef _TEXTURECLASS_H_
#define _TEXTURECLASS_H_


//////////////
// INCLUDES //
//////////////
#include <d3d11_1.h>
#include "DDSTextureLoader.h"

using namespace DirectX;

////////////////////////////////////////////////////////////////////////////////
// Class name: TextureClass
////////////////////////////////////////////////////////////////////////////////
class TextureClass
{
public:
	TextureClass(); // Creates the Constructor for Texture
	~TextureClass(); // Creates the Destructor for Texture

	bool Initialize(ID3D11Device*, WCHAR*); // Initialises the texture
	void Shutdown(); // Releases the Texture
	 
	// Retrieves the Texture
	ID3D11ShaderResourceView* GetTexture();

	// Variable that is only accessible to this class to set the texture
private:
	ID3D11ShaderResourceView* m_texture;
};

#endif