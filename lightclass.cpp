////////////////////////////////////////////////////////////////////////////////
// Filename: lightclass.cpp
////////////////////////////////////////////////////////////////////////////////
#include "lightclass.h"

LightClass::LightClass()
{
}

LightClass::~LightClass()
{
}

// Sets the Ambient Colour from the Ambient Lighting
void LightClass::SetAmbientColour(float red, float green, float blue, float alpha)
{
	m_ambientColour = XMFLOAT4(red, green, blue, alpha);
	return;
}

// Sets the Diffuse Colour from the Diffuse Lighting
void LightClass::SetDiffuseColour(float red, float green, float blue, float alpha)
{
	m_diffuseColour = XMFLOAT4(red, green, blue, alpha);
	return;
}

// Sets the Light Direction
void LightClass::SetDirection(float x, float y, float z)
{
	m_direction = XMFLOAT3(x, y, z);
	return;
}

// Sets the Specular Power for Specular Lighting
void LightClass::SetSpecularPower(float specularPower)
{
	m_SpecularPower = specularPower;
	return;
}

// Sets the Specular Colour for Specular Lighting
void LightClass::SetSpecularColour(float red, float green, float blue, float alpha)
{
	m_SpecularColour = XMFLOAT4(red, green, blue, alpha);
}

XMFLOAT4 LightClass::GetAmbientColour()
{
	return m_ambientColour;
}


XMFLOAT4 LightClass::GetDiffuseColour()
{
	return m_diffuseColour;
}

XMFLOAT3 LightClass::GetDirection()
{
	return m_direction;
}

XMFLOAT4 LightClass::GetSpecularColour()
{
	return m_SpecularColour;
}

float LightClass::GetSpecularPower()
{
	return m_SpecularPower;
}
