#include "Hooks.h"
 
Hooks::Hooks() {}

Hook ViewportHook;
Hook MovementHook;

void Hooks::Init() {

    auto World = UWorld::GetWorld();
    if (!World)
        return;

    auto OwningGameInstance = World->OwningGameInstance();
    if (!OwningGameInstance)
        return;

    auto LocalPlayers = OwningGameInstance->LocalPlayers();
    if (!LocalPlayers.IsValid() || !LocalPlayers.IsValidIndex(0))
        return;

    auto LocalPlayer = LocalPlayers[0];
    auto ViewPortClient = LocalPlayer->ViewportClient();

    if (ViewportHook.Initialize(ViewPortClient))
    {
        ViewportHook.Insert(&Render::PostRenderhk, Offsets::PostRenderIdx, &PostRenderOrigHK);
        ViewportHook.SwapContext();
    }
}

void Hooks::Loop(UCharacterMovementComponent* movement) {

}

