#pragma once
#include "modelclass.h"

#include <DirectXMath.h>
using namespace DirectX;

class ModelMovement : public ModelClass
{
public:
	ModelMovement(float translationX, float translationY, float translationZ); // Sets Translation Values and Constructor for Model Movement
	~ModelMovement(); // Creates the Destructor for Model Movement

	void SetRotationSpeed(float rotationSpeed); // Sets the Rotation Speed
	void SetScaleValue(float scaleValue); // Sets the Scale Value

	// Sets Position for XYZ Values
	void SetTransltaionXValue(float translationX);
	void SetTransltaionYValue(float translationY);
	void SetTransltaionZValue(float translationZ);

	void GetOwnWorldMatrix(XMMATRIX&); // Used for Later

	float GetRotationSpeed(); // Gets Rotation Speed
	float GetScaleValue(); // Gets Scale Value

	// Gets the Position for XYZ Values
	float GetTranslationXValue();
	float GetTranslationYValue();
	float GetTranslationZValue();

	// Sets the Transformation with Rotation on X, Y and Z Axis Respectively
	XMMATRIX TransformationWithRotationX(float rotationValue);
	XMMATRIX TransformationWithRotationY(float rotationValue);
	XMMATRIX TransformationWithRotationZ(float rotationValue);

protected:
	float m_scaleValue;
	float m_rotationSpeed;
	float m_translation_x, m_translation_y, m_translation_z;

	XMMATRIX m_world_matrix;
};