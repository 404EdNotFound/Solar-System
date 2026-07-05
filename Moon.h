#pragma once
#include "ModelMovement.h"
class Moon : public ModelMovement
{
public:
	Moon() : ModelMovement(50.0f, 0.0f, 0.0f) {} // Sets the Initial Position for Translation
};

