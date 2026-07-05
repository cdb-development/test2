#include "GClasses.h"

#pragma region UDBDOutlineComponent

void UDBDOutlineComponent::SetTargetColor(FLinearColor Color) {

	if (!UKismetSystemLibrary::IsValid((UObject*)this) || !Objects::SetTargetColor)
		return;

	struct {
		FLinearColor Color;
	} Params = { Color };

	UObject::ProcessEvent(this, Objects::SetTargetColor, &Params);
}

#pragma endregion


#pragma region AGenerator

float AGenerator::NativePercentComplete() {

	if (!UKismetSystemLibrary::IsValid((UObject*)this))
		return 0.f;

	return MemUtils::read<float>(this + Offsets::NativePercentComplete);
}

#pragma endregion


#pragma region APallet

EPalletState APallet::PalletState() {

	if (!UKismetSystemLibrary::IsValid((UObject*)this))
		return EPalletState::Up;

	return MemUtils::read<EPalletState>(this + Offsets::PalletState);
}

#pragma endregion

#pragma region UDBDCharacterMovementComponent


#pragma endregion

#pragma region ADBDGameState

bool ADBDGameState::IsLevelReadyToPlay() {

	if (!UKismetSystemLibrary::IsValid((UObject*)this) || !Objects::IsLevelReadyToPlay)
		return false;

	struct {
		bool ReturnValue;
	} Params = {};

	UObject::ProcessEvent(this, Objects::IsLevelReadyToPlay, &Params);
	return Params.ReturnValue;
}

bool ADBDGameState::GetIsGameEnded() {

	if (!UKismetSystemLibrary::IsValid((UObject*)this) || !Objects::GetIsGameEnded)
		return false;

	struct {
		bool ReturnValue;
	} Params = {};

	UObject::ProcessEvent(this, Objects::GetIsGameEnded, &Params);
	return Params.ReturnValue;
}

#pragma endregion

#pragma region AWindow

bool AWindow::IsWindowVaultBlockedFor(AActor* Player) {

	if (!UKismetSystemLibrary::IsValid((UObject*)this) || !Objects::IsWindowVaultBlockedFor || !UKismetSystemLibrary::IsValid(Player))
		return false;

	struct {
		AActor* Player;
		bool ReturnValue;
	} Params = { Player };

	UObject::ProcessEvent(this, Objects::IsWindowVaultBlockedFor, &Params);
	return Params.ReturnValue;
}

#pragma endregion

#pragma region ACollectable


#pragma endregion


#pragma region UCharacterInventoryComponent

EngineUtils::TArray<ACollectable*> UCharacterInventoryComponent::_inventory() {

	if (!UKismetSystemLibrary::IsValid((UObject*)this))
		return EngineUtils::TArray<ACollectable*>();

	return MemUtils::read<EngineUtils::TArray<ACollectable*>>(this + Offsets::_inventory);
}
 
#pragma endregion
 
#pragma region UHealthComponent

bool UHealthComponent::IsDead() {

	if (!UKismetSystemLibrary::IsValid((UObject*)this) || !Objects::IsDead)
		return false;

	struct {
		bool ReturnValue;
	} Params = {};

	UObject::ProcessEvent(this, Objects::IsDead, &Params);
	return Params.ReturnValue;
}

#pragma endregion


#pragma region ADBDPlayerState

#pragma endregion

#pragma region ADBDPlayer

UCharacterInventoryComponent* ADBDPlayer::GetCharacterInventoryComponent() {

	if (!UKismetSystemLibrary::IsValid((UObject*)this) || !Objects::GetCharacterInventoryComponent)
		return nullptr;

	struct {
		UCharacterInventoryComponent* ReturnValue;
	} Params = {};

	UObject::ProcessEvent(this, Objects::GetCharacterInventoryComponent, &Params);
	return Params.ReturnValue;
}

#pragma endregion

#pragma region ASurvivor

UHealthComponent* ASurvivor::GetHealthComponent() {

	if (!UKismetSystemLibrary::IsValid((UObject*)this) || !Objects::GetHealthComponent)
		return nullptr;

	struct {
		UHealthComponent* ReturnValue;
	} Params = {};
	
	UObject::ProcessEvent(this, Objects::GetHealthComponent, &Params);
	return Params.ReturnValue;
}

bool ASurvivor::IsEscaped() {

	if (!UKismetSystemLibrary::IsValid((UObject*)this) || !Objects::IsEscaped)
		return false;

	struct {
		bool ReturnValue;
	} Params = {};

	UObject::ProcessEvent(this, Objects::IsEscaped, &Params);
	return Params.ReturnValue;

}

#pragma endregion

#pragma region AKiller


#pragma endregion


