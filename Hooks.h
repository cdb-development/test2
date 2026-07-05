#pragma once

#ifndef HOOKS_H
#define HOOKS_H

#include "../Imports.h"
#include "../Other/Hook.h"

class Hooks {
public:

	Hooks();
	static void Init();
	static void Loop(class UCharacterMovementComponent* movement);
};

#endif // !HOOKS_H
