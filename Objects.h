#pragma once

#ifndef OBJECTS_H
#define OBJECTS_H

#include "../Imports.h"

namespace Objects {

	//Engine
	inline void* KismetMathLibrary = nullptr;
	inline void* K2_DrawLine = nullptr;
	inline void* K2_DrawText = nullptr;
	inline void* Cos = nullptr;
	inline void* Sin = nullptr;
	inline void* Asin = nullptr;
	inline void* Acos = nullptr;
	inline void* Atan = nullptr;
	inline void* KismetStringLibrary = nullptr;
	inline void* Conv_StringToName = nullptr;
	inline void* BuildString_Int = nullptr;
	inline void* GetMousePosition = nullptr;
	inline void* GetPawn = nullptr;
	inline void* GetPlayerName = nullptr;
	inline void* K2_GetActorLocation = nullptr;
 	inline void* K2_SetActorLocation = nullptr;
	inline void* GameplayStatics = nullptr;
	inline void* GetTimeSeconds = nullptr;
	inline void* GetCurrentLevelName = nullptr;
	inline void* Contains = nullptr;
	inline __int64 GetBoneMatrix = 0;
 	inline void* KismetSystemLibrary = nullptr;
	inline void* GetDisplayName = nullptr;
 	inline void* BuildString_Double = nullptr;
   	inline void* GetVelocity = nullptr;
 	inline void* Conv_NameToString = nullptr;
 	inline void* IsValid = nullptr;
 	inline void* GetInstigator = nullptr;
	inline void* GetAllActorsOfClass = nullptr;
	inline void* K2_SetActorRotation = nullptr;
	inline void* K2_GetActorRotation = nullptr;
	inline void* ObjectIsA = nullptr;
 	//

	//Game
	inline void* IsLevelReadyToPlay = nullptr;
	inline void* SetTargetColor = nullptr;
	inline void* GetCharacterInventoryComponent = nullptr;
	inline void* IsWindowVaultBlockedFor = nullptr;
	inline void* SurvivorClass = nullptr;
	inline void* KillerClass = nullptr;
	inline void* PalletClass = nullptr;
	inline void* GeneratorClass = nullptr;
	inline void* WidnowClass = nullptr;
	inline void* EscapeDoorClass = nullptr;
	inline void* MeatHookClass = nullptr;
	inline void* ChestClass = nullptr;
	inline void* HatchClass = nullptr;
	inline void* BearTrapClass = nullptr;
	inline void* HatchetProjectileClass = nullptr;
	inline void* KnifeProjectileClass = nullptr;
	inline void* GetIsGameEnded = nullptr;
	inline void* GetHealthComponent = nullptr;
	inline void* IsDead = nullptr;
	inline void* IsEscaped = nullptr;
	//

	void Init();
}


#endif // !OBJECTS_H 