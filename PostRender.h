#pragma once

#ifndef POSTRENDER_H
#define POSTRENDER_H

#include "../Imports.h"

inline EngineUtils::TArray<AActor*> Survivors;
inline EngineUtils::TArray<AActor*> Killers;
inline EngineUtils::TArray<AActor*> Pallets;
inline EngineUtils::TArray<AActor*> Windows;
inline EngineUtils::TArray<AActor*> EscapeDoors;
inline EngineUtils::TArray<AActor*> MeatHooks;
inline EngineUtils::TArray<AActor*> Chests;
inline EngineUtils::TArray<AActor*> Generators;
inline EngineUtils::TArray<AActor*> Hatches;
inline EngineUtils::TArray<AActor*> BearTraps;
namespace Render {
	void PostRenderhk(uintptr_t viewport, uintptr_t canvas);
}

#endif // !POSTRENDER_H
