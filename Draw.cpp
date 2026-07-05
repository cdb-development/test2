#include "Draw.h"
#include "Utils/Canvas.h"

void Render::Aura(AActor* actor, uint32_t addr, FLinearColor Color) {

	if (!UKismetSystemLibrary::IsValid(actor))
		return;

	auto DBDOutlineComponent = MemUtils::read<UDBDOutlineComponent*>(actor + addr);
	DBDOutlineComponent->SetTargetColor(Color);
}

void Render::Draw(UCanvas* canvas, AActor* actor, APlayerCameraManager* PlayerCameraManager, EngineUtils::FString Name, FLinearColor color) {
	
	if (!UKismetSystemLibrary::IsValid(canvas) || !UKismetSystemLibrary::IsValid(actor) || !UKismetSystemLibrary::IsValid(PlayerCameraManager))
		return;

	auto Location = actor->K2_GetActorLocation();
	if (Location.Empty())
		return;

	Vector2 w2s;
	if (!PlayerCameraManager->WorldToScreen(Location, w2s))
		return;

	Render::Text(canvas, Name, w2s, color, true, false, true, Vars::Visuals::FontSize, UFont::TinyFont);
}