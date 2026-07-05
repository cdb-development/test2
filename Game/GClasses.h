#pragma once

#ifndef GCLASSES_H
#define GCLASSES_H

#include "../../Imports.h"

class UDBDOutlineComponent {
public:
    void SetTargetColor(FLinearColor Color);
};

class AGenerator {
public:
	float NativePercentComplete();
};

class APallet {
public:
	EPalletState PalletState();
};

class UDBDCharacterMovementComponent {
public:

};

class ADBDGameState {
public:
	bool IsLevelReadyToPlay();
	bool GetIsGameEnded();
};

class AWindow {
public:
	bool IsWindowVaultBlockedFor(class AActor* Player);
};

class APlayerInteractable {
public:

};

class ACollectable {
public:

};

class UCharacterInventoryComponent {
public:
	EngineUtils::TArray<ACollectable*> _inventory();
};

class UHealthComponent {
public:
	bool IsDead();
};

class ADBDPlayerState {
public:

};

class ADBDPlayer {
public:
	UCharacterInventoryComponent* GetCharacterInventoryComponent();
};

class ASurvivor : public ADBDPlayer {
public:
	UHealthComponent* GetHealthComponent();
	bool IsEscaped();
};

class AKiller : public ADBDPlayer {
public:

};

#endif // !GCLASSES_H
