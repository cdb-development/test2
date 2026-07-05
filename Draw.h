#pragma once

#ifndef DRAW_H
#define DRAW_H

#include "../Imports.h"

namespace Render {
	void Aura(AActor* actor, uint32_t addr, FLinearColor Color = FLinearColor(0.f, 1.f, 0.f, 1.f));
	void Draw(UCanvas* canvas, AActor* actor, APlayerCameraManager* PlayerCameraManager, EngineUtils::FString Name, FLinearColor color = FLinearColor(1.f, 1.f, 1.f, 1.f));
}

#endif // !DRAW_H

