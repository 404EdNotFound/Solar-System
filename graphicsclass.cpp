////////////////////////////////////////////////////////////////////////////////
// Filename: graphicsclass.cpp
////////////////////////////////////////////////////////////////////////////////
#include "graphicsclass.h"
#include <iostream>
using namespace std;


GraphicsClass::GraphicsClass()
{
	m_Input = 0; // Defines the Input
	m_D3D = 0; // Defines the Direct 3
	m_Timer = 0; // Defines the Timer for the Frame
	m_ShaderManager = 0; // Defines Shader Manager
	m_Position = 0; // Defines the Position
	m_Camera = 0; // Defines the Camera Position
	m_Light = 0; // Defines the Light
	
	// Defines the Models
	m_sunModel = 0;
	m_moonModel = 0;
	m_earthModel = 0;
}

GraphicsClass::~GraphicsClass()
{
}

bool GraphicsClass::Initialize(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight)
{
	bool result;

	// Create the input object.  The input object will be used to handle reading the keyboard and mouse input from the user.
	m_Input = new InputClass;
	if (!m_Input)
	{
		return false;
	}

	// Initialize the input object.
	result = m_Input->Initialize(hinstance, hwnd, screenWidth, screenHeight);
	if (!result)
	{
		MessageBox(hwnd, L"Could not initialize the input object.", L"Error", MB_OK);
		return false;
	}

	// Create the Direct3D object.
	m_D3D = new D3DClass;
	if(!m_D3D)
	{
		return false;
	}

	// Initialize the Direct3D object.
	result = m_D3D->Initialize(screenWidth, screenHeight, VSYNC_ENABLED, hwnd, FULL_SCREEN, SCREEN_DEPTH, SCREEN_NEAR);
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize Direct3D.", L"Error", MB_OK);
		return false;
	}

	// Create the shader manager object.
	m_ShaderManager = new ShaderManagerClass;
	if(!m_ShaderManager)
	{
		return false;
	}

	// Initialize the shader manager object.
	result = m_ShaderManager->Initialize(m_D3D->GetDevice(), hwnd);
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize the shader manager object.", L"Error", MB_OK);
		return false;
	}

	// Create the timer object.
	m_Timer = new TimerClass;
	if (!m_Timer)
	{
		return false;
	}

	// Initialize the timer object.
	result = m_Timer->Initialize();
	if (!result)
	{
		MessageBox(hwnd, L"Could not initialize the timer object.", L"Error", MB_OK);
		return false;
	}

	// Create the position object.
	m_Position = new PositionClass;
	if (!m_Position)
	{
		return false;
	}

	// Set the initial position and rotation of the viewer (useful for the Camera).
	m_Position->SetPosition(0.0f, 0.0f, 0.0f);
	m_Position->SetRotation(0.0f, 0.0f, 0.0f);

	// Create the camera object.
	m_Camera = new CameraClass;
	if(!m_Camera)
	{
		return false;
	}

	// Creates the Sun Object
	m_sunModel = new Sun;
	if (!m_sunModel) {
		return false;
	}

	m_sunModel->SetScaleValue(3.0f); // Sets the Sun's Initial Scale Value

	// Creates the Earth Object
	m_earthModel = new Earth;
	if (!m_earthModel)
	{
		return false;
	}

	m_earthModel->SetScaleValue(0.5f); // Sets the Earth's Iniitial Scale Value

	// Creates the Moon Object
	m_moonModel = new Moon;
	if (!m_moonModel)
	{
		return false;
	}

	m_moonModel->SetScaleValue(0.25f); // Sets the Moon's Initial Scale Value
	m_moonModel->SetRotationSpeed(7.5f); // Sets the Moons rotation speed

	// Initialize the Sun model object and returns an error message if the model cannot be loaded.
	result = m_sunModel->Initialize(m_D3D->GetDevice(), "../Engine/data/MySphere.txt", L"../Engine/data/sun.dds");
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize the Sun model object.", L"Error", MB_OK);
		return false;
	}

	// Initialize the Earth model object and returns an error message if the model cannot be loaded.
	result = m_earthModel->Initialize(m_D3D->GetDevice(), "../Engine/data/MySphere.txt", L"../Engine/data/earth.dds");
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize the Earth model object.", L"Error", MB_OK);
		return false;
	}

	// Initialize the Moon model object and returns an error message if the model cannot be loaded.
	result = m_moonModel->Initialize(m_D3D->GetDevice(), "../Engine/data/MySphere.txt", L"../Engine/data/moon.dds");
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize the Moon model object.", L"Error", MB_OK);
		return false;
	}

	// Create and initialize the light object.
	m_Light = new LightClass;

	m_Light->SetAmbientColour(0.5f, 0.5f, 0.5f, 1.0f);
	m_Light->SetDiffuseColour(0.5f, 0.5f, 0.5f, 1.0f);
	m_Light->SetDirection(0.0f, 0.0f, 1.0f);
	m_Light->SetSpecularColour(1.0f, 1.0f, 1.0f, 1.0f);
	m_Light->SetSpecularPower(100.0f);

	return true;
}

void GraphicsClass::Shutdown()
{
	// Release the shader manager object.
	if (m_ShaderManager)
	{
		m_ShaderManager->Shutdown();
		delete m_ShaderManager;
		m_ShaderManager = 0;
	}

	// Release the model objects.
	if(m_sunModel)
	{
		m_sunModel->Shutdown();
		delete m_sunModel;
		m_sunModel = 0;
	}

	// Release the model objects.
	if(m_earthModel)
	{
		m_earthModel->Shutdown();
		delete m_earthModel;
		m_earthModel = 0;
	}
	// Release the model objects.
	if(m_moonModel)
	{
		m_moonModel->Shutdown();
		delete m_moonModel;
		m_moonModel = 0;
	}

	// Release the light object.
	if (m_Light)
	{
		delete m_Light;
		m_Light = 0;
	}

	// Release the camera object.
	if(m_Camera)
	{
		delete m_Camera;
		m_Camera = 0;
	}

	// Release the position object.
	if (m_Position)
	{
		delete m_Position;
		m_Position = 0;
	}

	// Release the timer object.
	if (m_Timer)
	{
		delete m_Timer;
		m_Timer = 0;
	}

	// Release the D3D object.
	if(m_D3D)
	{
		m_D3D->Shutdown();
		delete m_D3D;
		m_D3D = 0;
	}

	// Release the input object.
	if (m_Input)
	{
		m_Input->Shutdown();
		delete m_Input;
		m_Input = 0;
	}

	return;
}

// Frame Method defined for updating each frame
bool GraphicsClass::Frame()
{
	bool result;

	// Update the system stats.
	m_Timer->Frame();

	// Read the user input.
	result = m_Input->Frame();
	if (!result)
	{
		return false;
	}

	// Check if the user pressed escape and wants to exit the application.
	if (m_Input->IsEscapePressed() == true)
	{
		return false;
	}

	// Do the frame input processing.
	result = HandleMovementInput(m_Timer->GetTime());
	if (!result)
	{
		return false;
	}

	// Render the graphics.
	result = Render();
	if (!result)
	{
		return false;
	}

	return true;
}

// Used for Hangling the Movement input and uses Position and Input Class (also based on whatever key is pessed)
bool GraphicsClass::HandleMovementInput(float frameTime)
{
	bool keyDown;
	float posX, posY, posZ, rotX, rotY, rotZ;

	// Set the frame time for calculating the updated position.
	m_Position->SetFrameTime(frameTime);

	// Takes in the input of what key is pressed and performs each action based on any key pressed

	// Used for Rotation (Looking at specific Locations and controlling Yaw and Pitch)
	keyDown = m_Input->IsWPressed();
	m_Position->LookUpward(keyDown);

	keyDown = m_Input->IsAPressed();
	m_Position->TurnLeft(keyDown);

	keyDown = m_Input->IsSPressed();
	m_Position->LookDownward(keyDown);

	keyDown = m_Input->IsDPressed();
	m_Position->TurnRight(keyDown);


	// Used for Position (Moving within X, Y and Z Axis)
	keyDown = m_Input->IsLeftPressed();
	m_Position->StrafeLeft(keyDown);

	keyDown = m_Input->IsRightPressed();
	m_Position->StrafeRight(keyDown);

	keyDown = m_Input->IsUpPressed();
	m_Position->MoveForward(keyDown);

	keyDown = m_Input->IsDownPressed();
	m_Position->MoveBackward(keyDown);

	keyDown = m_Input->IsPgUpPressed();
	m_Position->MoveUpward(keyDown);

	keyDown = m_Input->IsPgDownPressed();
	m_Position->MoveDownward(keyDown);

	// Get the view point position/rotation.
	m_Position->GetPosition(posX, posY, posZ);
	m_Position->GetRotation(rotX, rotY, rotZ);

	// Set the position of the camera.
	m_Camera->SetPosition(posX, posY, posZ);
	m_Camera->SetRotation(rotX, rotY, rotZ);

	// Follows the Camera based on the direction of the light by following the Camera Rotation
	FollowLightDirection();

	return true;
}
 // Needed Help with the calculations for following the camera based on rotation
void GraphicsClass::FollowLightDirection()
{
	// Retrieves the Position and Rotation Values from the Camera
	XMFLOAT3 rotationValue;
	XMFLOAT3 positionValue;

	rotationValue = m_Camera->GetRotation();
	positionValue = m_Camera->GetPosition();

	// Since Rotation is used, Yaw and Pitch are converted into Radians for the Graphics Renderer
	float yaw = XMConvertToRadians(rotationValue.y);
	float pitch = XMConvertToRadians(rotationValue.x);

	// Retriving the Horizontal and Vertical for Yaw and Pitch
	float pitch_horizontal = cos(pitch);
	float pitch_vertical = sin(pitch);

	float yaw_horizontal = sin(yaw);
	float yaw_forward = cos(yaw);

	// Updating the Rotation when rotation around X, Y and Z axis whilst controlling Yaw and Pitch as it rotates between X and Y
	rotationValue.x = pitch_horizontal * yaw_horizontal;
	rotationValue.y = pitch_vertical;
	rotationValue.z = pitch_horizontal * yaw_forward;

	// Sets the Rotation values as a vector to be normalized
	XMVECTOR RotationVector = XMVectorSet(rotationValue.x, rotationValue.y, rotationValue.z, 0);
	XMVECTOR normalize = XMVector3Normalize(RotationVector);

	// Retrieves the Vector Values to set the light direction
	float normalizeX = XMVectorGetX(normalize);
	float normalizeY = XMVectorGetY(normalize);
	float normalizeZ = XMVectorGetZ(normalize);

	// Sets the Light Direction based on rotation
	m_Light->SetDirection(normalizeX, normalizeY, normalizeZ);
	// m_Light->SetLightPosition(positionValue.x, positionValue.y, positionValue.z);
	return;
}

// Renders the Graphics
bool GraphicsClass::Render()
{
	// Defines World, Projection and View Matrix
	XMMATRIX worldMatrix, viewMatrix, projectionMatrix;
	bool result;

	static float rotation = 0.0f; // Initial Static Rotation Value

	// Update the rotation variable each frame.
	rotation += (float)XM_PI * 0.0005f * m_Timer->GetTime();

	// Clear the buffers to begin the scene.
	m_D3D->BeginScene(0.0f, 0.0f, 0.0f, 1.0f);

	// Generate the view matrix based on the camera's position.
	m_Camera->Render();

	// Get the world, view, and projection matrices from the camera and d3d objects.
	m_D3D->GetWorldMatrix(worldMatrix);
	m_Camera->GetViewMatrix(viewMatrix);
	m_D3D->GetProjectionMatrix(projectionMatrix);

	// Sets the World Matrix
	worldMatrix = m_sunModel->TransformationWithRotationY(rotation);
	m_sunModel->Render(m_D3D->GetDeviceContext()); // Renders the Sun Model

	// Shader Manager Renders with Light Shader which contains Light Attributes and retrieves the texture and Index count for each model
	result = m_ShaderManager->RenderLightShader(m_D3D->GetDeviceContext(), m_sunModel->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, m_sunModel->GetTexture(),
		m_Light->GetDirection(), m_Light->GetAmbientColour(), m_Light->GetDiffuseColour(), m_Camera->GetPosition(), m_Light->GetSpecularColour(), m_Light->GetSpecularPower());

	// Sets the World Matrix and creates a hierarchy between Sun and Earth
	worldMatrix = m_earthModel->TransformationWithRotationY(rotation) * worldMatrix;

	m_earthModel->Render(m_D3D->GetDeviceContext()); // Renders the Earth Model

	// Shader Manager Renders with Light Shader which contains Light Attributes and retrieves the texture and Index count for each model
	result = m_ShaderManager->RenderLightShader(m_D3D->GetDeviceContext(), m_earthModel->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, m_earthModel->GetTexture(),
		m_Light->GetDirection(), m_Light->GetAmbientColour(), m_Light->GetDiffuseColour(), m_Camera->GetPosition(), m_Light->GetSpecularColour(), m_Light->GetSpecularPower());

	// Sets the World Matrix and creates a hierarchy between Sun, Earth and Moon
	worldMatrix = m_moonModel->TransformationWithRotationY(rotation * m_moonModel->GetRotationSpeed()) * XMMatrixRotationY(rotation * 2.5f) * worldMatrix;

	m_moonModel->Render(m_D3D->GetDeviceContext()); // Renders the Moon Model

	// Shader Manager Renders with Light Shader which contains Light Attributes and retrieves the texture and Index count for each model
	result = m_ShaderManager->RenderLightShader(m_D3D->GetDeviceContext(), m_moonModel->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, m_moonModel->GetTexture(),
		m_Light->GetDirection(), m_Light->GetAmbientColour(), m_Light->GetDiffuseColour(), m_Camera->GetPosition(), m_Light->GetSpecularColour(), m_Light->GetSpecularPower());
	if(!result)
	{
		return false;
	}

	// Present the rendered scene to the screen.
	m_D3D->EndScene();

	return true;
}