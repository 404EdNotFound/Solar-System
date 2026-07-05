////////////////////////////////////////////////////////////////////////////////
// Filename: cameraclass.h
////////////////////////////////////////////////////////////////////////////////
#ifndef _CAMERACLASS_H_
#define _CAMERACLASS_H_


//////////////
// INCLUDES //
//////////////
#include <DirectXMath.h> 
using namespace DirectX;

////////////////////////////////////////////////////////////////////////////////
// Class name: CameraClass
////////////////////////////////////////////////////////////////////////////////
class CameraClass
{
public:
	CameraClass();
	~CameraClass();

	// Sets the Camera Rotation and Position for the Camera
	void SetPosition(float, float, float);
	void SetRotation(float, float, float);

	// Retrives the XYZ Position and Rotation for the Camera
	XMFLOAT3 GetPosition();
	XMFLOAT3 GetRotation();

	// Renders the Camera
	void Render();

	// Gets the View Matrix and Controls Render Reflection for the Camera
	void GetViewMatrix(XMMATRIX&);

	void GetBaseViewMatrix(XMMATRIX&);

	void RenderReflection(float);
	void GetReflectionViewMatrix(XMMATRIX&);

// Private Attrbiutes only accessible to this class for Position, Rotation and View Matrix
private:
	float m_positionX, m_positionY, m_positionZ;
	float m_rotationX, m_rotationY, m_rotationZ;
	XMMATRIX m_viewMatrix, m_baseViewMatrix, m_reflectionViewMatrix;
};

#endif