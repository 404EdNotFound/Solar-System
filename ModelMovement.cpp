#include "ModelMovement.h"

// Inherits from the Model Class but has own attributes and methods
ModelMovement::ModelMovement(float translationX, float translationY, float translationZ)
{
	m_rotationSpeed = 1.0f;
	m_scaleValue = 1.0f;

	// Sets the initial translation value when intialised for initial position
	this->SetTransltaionXValue(translationX);
	this->SetTransltaionYValue(translationY);
	this->SetTransltaionZValue(translationZ);

	m_world_matrix = XMMatrixIdentity(); // Sets the World Matrix
}

ModelMovement::~ModelMovement()
{
}

// Sets the Rotation Speed for the model
void ModelMovement::SetRotationSpeed(float rotationSpeed)
{
	m_rotationSpeed = rotationSpeed;
}

// Sets the Scale value for the model
void ModelMovement::SetScaleValue(float scaleValue)
{
	m_scaleValue = scaleValue;
}

// Sets the X Position and also used for Translation
void ModelMovement::SetTransltaionXValue(float translationX)
{
	m_translation_x = translationX;
}

// Sets the X Position and also used for Translation
void ModelMovement::SetTransltaionYValue(float translationY)
{
	m_translation_y = translationY;
}

// Sets the X Position and also used for Translation
void ModelMovement::SetTransltaionZValue(float translationZ)
{
	m_translation_z = translationZ;
}

// Retrieves its World Matrix
void ModelMovement::GetOwnWorldMatrix(XMMATRIX& worldMatrix)
{
	worldMatrix = m_world_matrix;
	return;
}

// Retrieves the Rotation Speed
float ModelMovement::GetRotationSpeed()
{
	return m_rotationSpeed;
}

// Retrieves the Scale Value
float ModelMovement::GetScaleValue()
{
	return m_scaleValue;
}

// Retrieves the X Position for Translation if needed
float ModelMovement::GetTranslationXValue()
{
	return m_translation_x;
}

// Retrieves the Y Position for Translation if needed
float ModelMovement::GetTranslationYValue()
{
	return m_translation_y;
}

// Retrieves the Z Position for Translation if needed
float ModelMovement::GetTranslationZValue()
{
	return m_translation_z;
}

// Performs a Transformation with Rotation in the X Axis
XMMATRIX ModelMovement::TransformationWithRotationX(float rotationValue)
{

	XMMATRIX scale = XMMatrixScaling(m_scaleValue, m_scaleValue, m_scaleValue); // Sets the Scale
	XMMATRIX rotation = XMMatrixRotationX(rotationValue); // Sets the Rotation
	XMMATRIX translation = XMMatrixTranslation(m_translation_x, m_translation_y, m_translation_z); // Sets the Translation

	return scale * rotation * translation; // Multiplies the Transformation with Scale First then Rotation then Translation
}

// Performs a Transformation with Rotation in the Y Axis
XMMATRIX ModelMovement::TransformationWithRotationY(float rotationValue)
{
	XMMATRIX scale = XMMatrixScaling(m_scaleValue, m_scaleValue, m_scaleValue); // Sets the Scale
	XMMATRIX rotation = XMMatrixRotationY(rotationValue); // Sets the Rotation
	XMMATRIX translation = XMMatrixTranslation(m_translation_x, m_translation_y, m_translation_z); // Sets the Translation

	return scale * rotation * translation; // Multiplies the Transformation with Scale First then Rotation then Translation
}

// Performs a Transformation with Rotation in the Z Axis
XMMATRIX ModelMovement::TransformationWithRotationZ(float rotationValue)
{
	XMMATRIX scale = XMMatrixScaling(m_scaleValue, m_scaleValue, m_scaleValue); // Sets the Scale
	XMMATRIX rotation = XMMatrixRotationZ(rotationValue); // Sets the Rotation
	XMMATRIX translation = XMMatrixTranslation(m_translation_x, m_translation_y, m_translation_z); // Sets the Translation

	return scale * rotation * translation; // Multiplies the Transformation with Scale First then Rotation then Translation
}