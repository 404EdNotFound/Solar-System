#pragma once
#include "ModelMovement.h"
class Earth : public ModelMovement
{
public:
	Earth() : ModelMovement(100.0f, 0.0f, 0.0f) {} // Sets the Initial Position for Translation
};

