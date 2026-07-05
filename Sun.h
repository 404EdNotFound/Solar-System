#pragma once
#include "ModelMovement.h"
class Sun : public ModelMovement
{
public:
	Sun() : ModelMovement(0.0f, 0.0f, 0.0f) {} // Sets the Initial Position for Translation
};