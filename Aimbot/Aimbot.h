#pragma once

#ifndef AIMBOT_H
#define AIMBOT_H

#include "../../Imports.h"

namespace Aimbot {

	AActor* GetTarget(class APlayerCameraManager* PlayerCameraManager, class APawn* LocalPawn, Vector2 ScreenCenter);
	void ProjectileUpdate(class UWorld* World);
}

#endif // !AIMBOT_H

