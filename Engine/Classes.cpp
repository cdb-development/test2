#include "Classes.h"

#pragma region UObject

void UObject::Init(UObject* _StaticFindObjectAddr) {
	StaticFindObjectAddr = _StaticFindObjectAddr;
}

UObject* UObject::StaticFindObject(UClass* clazz, UObject* outer, const wchar_t* name, bool ExactClass) {

	if (!StaticFindObjectAddr)
		return nullptr;

	auto Method = reinterpret_cast<UObject * (*)(UClass*, UObject*, const wchar_t*, bool)>(StaticFindObjectAddr);
	return Method(clazz, outer, name, ExactClass);
}

UObject* UObject::FindObject(const wchar_t* Name, UObject* Outer)
{
	return StaticFindObject(nullptr, Outer, Name, false);
}

void UObject::ProcessEvent(void* object, void* UFunction, void* Params)
{

	if (!MemUtils::IsValidCheck(object) || !MemUtils::IsValidCheck(UFunction))
		return;

	auto vtable = *reinterpret_cast<void***>(object);
	reinterpret_cast<void(*)(void*, void*, void*)>(vtable[Offsets::ProcessEventIdx])(object, UFunction, Params);
}

#pragma endregion


#pragma region UEngine 

void UEngine::Init(UEngine* GEngineAddr) {
	GEngine = GEngineAddr;
}

UEngine* UEngine::GetEngine() {

	if (!GEngine)
		return nullptr;

	return MemUtils::read<UEngine*>(GEngine);
}

#pragma endregion


#pragma region UFont

void UFont::InitFonts() {

	auto GEngine = UEngine::GetEngine();
	if (!UKismetSystemLibrary::IsValid(GEngine))
		return;

	UFont::TinyFont = MemUtils::read<UFont*>(GEngine + Offsets::TinyFont);
	UFont::SmallFont = MemUtils::read<UFont*>(GEngine + Offsets::SmallFont);
	UFont::MediumFont = MemUtils::read<UFont*>(GEngine + Offsets::MediumFont);
	UFont::LargeFont = MemUtils::read<UFont*>(GEngine + Offsets::LargeFont);
	UFont::SubtitleFont = MemUtils::read<UFont*>(GEngine + Offsets::SubtitleFont);

}

#pragma endregion

#pragma region UCanvas

void UCanvas::K2_DrawLine(Vector2 ScreenPositionA, Vector2 ScreenPositionB, float Thickness, const FLinearColor RenderColor) {

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::K2_DrawLine)
		return;

	struct {
		Vector2 start;
		Vector2 end;
		float thick;
		FLinearColor col;
	} params{};

	params.start = ScreenPositionA;
	params.end = ScreenPositionB;
	params.thick = Thickness;
	params.col = RenderColor;

	UObject::ProcessEvent(this, Objects::K2_DrawLine, &params);
}

void UCanvas::K2_DrawText(UFont* RenderFont, EngineUtils::FString RenderText, Vector2 ScreenPosition, Vector2 Scale, FLinearColor RenderColor, float Kerning, bool bCentreX, bool bCentreY, bool bOutlined) {

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::K2_DrawText || !UKismetSystemLibrary::IsValid(RenderFont) || !RenderText.IsValid())
		return;

	struct {
		UFont* font;
		EngineUtils::FString text;
		Vector2 screenPos;
		Vector2 Scale;
		FLinearColor col;
		float kerning;
		FLinearColor shadowCol;
		Vector2 shadowOff;
		bool centerX;
		bool centerY;
		bool outline;
		FLinearColor outlineCol;
	} params{};

	params.font = RenderFont;
	params.text = RenderText;
	params.screenPos = ScreenPosition;
	params.Scale = Scale;
	params.col = RenderColor;
	params.kerning = Kerning;
	params.shadowCol = FLinearColor();
	params.shadowOff = Vector2();
	params.centerX = bCentreX;
	params.centerY = bCentreY;
	params.outline = bOutlined;
	params.outlineCol = FLinearColor(0.f, 0.f, 0.f, 1.f);

	UObject::ProcessEvent(this, Objects::K2_DrawText, &params);
}

float UCanvas::ClipX() {

	if (!UKismetSystemLibrary::IsValid(this))
		return 0.f;

	return MemUtils::read<float>(this + Offsets::ClipX);
}

float UCanvas::ClipY() {

	if (!UKismetSystemLibrary::IsValid(this))
		return 0.f;

	return MemUtils::read<float>(this + Offsets::ClipY);
}

#pragma endregion

#pragma region UKismetMathLibrary

double UKismetMathLibrary::Sin(double A) {

	if (!Objects::KismetMathLibrary || !Objects::Sin)
		return 0.0;

	struct {
		double A;
		double ReturnValue;
	} Params = { A };

	UObject::ProcessEvent(Objects::KismetMathLibrary, Objects::Sin, &Params);
	return Params.ReturnValue;
}

double UKismetMathLibrary::Cos(double A) {
	
	if (!Objects::KismetMathLibrary || !Objects::Cos)
		return 0.0;

	struct {
		double A;
		double ReturnValue;
	} Params = { A };

	UObject::ProcessEvent(Objects::KismetMathLibrary, Objects::Cos, &Params);
	return Params.ReturnValue;
}

double UKismetMathLibrary::Asin(double A) {

	if (!Objects::KismetMathLibrary || !Objects::Asin)
		return 0.0;

	struct {
		double A;
		double ReturnValue;
	} Params = { A };

	UObject::ProcessEvent(Objects::KismetMathLibrary, Objects::Asin, &Params);
	return Params.ReturnValue;
}

double UKismetMathLibrary::Acos(double A) {

	if (!Objects::KismetMathLibrary || !Objects::Acos)
		return 0.0;

	struct {
		double A;
		double ReturnValue;
	} Params = { A };

	UObject::ProcessEvent(Objects::KismetMathLibrary, Objects::Acos, &Params);
	return Params.ReturnValue;
}

double UKismetMathLibrary::Atan(double A) {

	if (!Objects::KismetMathLibrary || !Objects::Atan)
		return 0.0;

	struct {
		double A;
		double ReturnValue;
	} Params = { A };

	UObject::ProcessEvent(Objects::KismetMathLibrary, Objects::Atan, &Params);
	return Params.ReturnValue;
}


#pragma endregion

#pragma region UKismetStringLibrary

EngineUtils::FName UKismetStringLibrary::Conv_StringToName(EngineUtils::FString InString)
{
	if (!Objects::KismetStringLibrary || !Objects::Conv_StringToName || !InString.IsValid())
		return EngineUtils::FName();

	struct {
		EngineUtils::FString InString;
		EngineUtils::FName ReturnValue;
	} Params = { InString };

	UObject::ProcessEvent(Objects::KismetStringLibrary, Objects::Conv_StringToName, &Params);
	return Params.ReturnValue;
}

EngineUtils::FString UKismetStringLibrary::Conv_NameToString(EngineUtils::FName InName)
{
	if (!Objects::KismetStringLibrary || !Objects::Conv_NameToString)
		return EngineUtils::FString(_(L""));

	struct {
		EngineUtils::FName InName;
		EngineUtils::FString ReturnValue;
	} Params = { InName };

	UObject::ProcessEvent(Objects::KismetStringLibrary, Objects::Conv_NameToString, &Params);
	return Params.ReturnValue;
}

EngineUtils::FString UKismetStringLibrary::BuildString_Double(EngineUtils::FString AppendTo, EngineUtils::FString Prefix, double InDouble, EngineUtils::FString Suffix)
{
	if (!Objects::KismetStringLibrary || !Objects::BuildString_Double || !AppendTo.IsValid() || !Prefix.IsValid() || !Suffix.IsValid())
		return EngineUtils::FString(_(L""));

	struct {
		EngineUtils::FString AppendTo;
		EngineUtils::FString Prefix;
		double InDouble;
		EngineUtils::FString Suffix;
		EngineUtils::FString ReturnValue;
	} Params = { AppendTo, Prefix, InDouble, Suffix };

	UObject::ProcessEvent(Objects::KismetStringLibrary, Objects::BuildString_Double, &Params);
	return Params.ReturnValue;
}

EngineUtils::FString UKismetStringLibrary::BuildString_Int(EngineUtils::FString AppendTo, EngineUtils::FString Prefix, int InInt, EngineUtils::FString Suffix)
{
	if (!Objects::KismetStringLibrary || !Objects::BuildString_Int || !AppendTo.IsValid() || !Prefix.IsValid() || !Suffix.IsValid())
		return EngineUtils::FString(_(L""));

	struct {
		EngineUtils::FString AppendTo;
		EngineUtils::FString Prefix;
		int InInt;
		EngineUtils::FString Suffix;
		EngineUtils::FString ReturnValue;
	} Params = { AppendTo, Prefix, InInt, Suffix };

	UObject::ProcessEvent(Objects::KismetStringLibrary, Objects::BuildString_Int, &Params);
	return Params.ReturnValue;
}

bool UKismetStringLibrary::Contains(EngineUtils::FString SearchIn, EngineUtils::FString Substring, bool bUseCase, bool bSearchFromEnd)
{
	if (!Objects::KismetStringLibrary || !Objects::Contains || !SearchIn.IsValid() || !Substring.IsValid())
		return false;

	struct {
		EngineUtils::FString SearchIn;
		EngineUtils::FString Substring;
		bool bUseCase;
		bool bSearchFromEnd;
		bool ReturnValue;
	} Params = { SearchIn, Substring, bUseCase, bSearchFromEnd };

	UObject::ProcessEvent(Objects::KismetStringLibrary, Objects::Contains, &Params);
	return Params.ReturnValue;
}

#pragma endregion

#pragma region UKismetSystemLibrary

bool UKismetSystemLibrary::IsValid(UObject* Object) {

	if (!Objects::KismetSystemLibrary || !Objects::IsValid)
		return false;

	struct {
		UObject* Object;
		bool ReturnValue;
	} Params = { Object };

	UObject::ProcessEvent(Objects::KismetSystemLibrary, Objects::IsValid, &Params);
	return Params.ReturnValue;
}

EngineUtils::FString UKismetSystemLibrary::GetDisplayName(UObject* Object) {

	if (!Objects::KismetSystemLibrary || !Objects::GetDisplayName || !IsValid(Object))
		return EngineUtils::FString(_(L""));

	struct {
		UObject* Object;
		EngineUtils::FString ReturnValue;
	} Params = {Object};

	UObject::ProcessEvent(Objects::KismetSystemLibrary, Objects::GetDisplayName, &Params);
	return Params.ReturnValue;
}

#pragma endregion


#pragma region USkinnedMeshComponent


FMatrix USkinnedMeshComponent::GetBoneMatrix(int BoneIndex)
{

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::GetBoneMatrix)
		return FMatrix();

	FMatrix OutMatrix;
	auto Method = reinterpret_cast<FMatrix(*)(USkinnedMeshComponent*, FMatrix*, int)>(Objects::GetBoneMatrix);
	Method(this, &OutMatrix, BoneIndex);
	return OutMatrix;
}

Vector3 USkinnedMeshComponent::GetBoneLocation(int BoneIndex)
{
	if (!UKismetSystemLibrary::IsValid(this))
		return Vector3();

	FMatrix BoneMatrix = GetBoneMatrix(BoneIndex);
	return Vector3(BoneMatrix.WPlane.x, BoneMatrix.WPlane.y, BoneMatrix.WPlane.z);
}

#pragma endregion


#pragma region USkeletalMeshComponent


#pragma endregion


#pragma region APlayerCameraManager

void APlayerCameraManager::UpdateCamera(APawn* Pawn, Vector2 ScreenCenter) {

	if (!UKismetSystemLibrary::IsValid(this) || !UKismetSystemLibrary::IsValid(Pawn))
		return;

	auto CameraCachePrivate = (uintptr_t)(this + Offsets::CameraCachePrivate);
	auto POV = CameraCachePrivate + Offsets::POV;

	winCenter = ScreenCenter;
	Location = MemUtils::read<Vector3>(POV + Offsets::CameraLocation);
	Rotation = MemUtils::read<Vector3>(POV + Offsets::CameraRotation);

  	MemUtils::write<float>(POV + Offsets::AspectRatio, 1.333f);
 	Fov = MemUtils::read<float>(POV + Offsets::FOV);
}

bool APlayerCameraManager::WorldToScreen(const Vector3& worldLoc, Vector2& screenPos)
{

	if (!UKismetSystemLibrary::IsValid(this))
		return false;

	Matrix tempMatrix = Rotation;
	Vector3 vDelta = worldLoc - Location;

	Vector3 vTransformed = {
		vDelta.Dot({ tempMatrix.m[1][0], tempMatrix.m[1][1], tempMatrix.m[1][2] }),
		vDelta.Dot({ tempMatrix.m[2][0], tempMatrix.m[2][1], tempMatrix.m[2][2] }),
		vDelta.Dot({ tempMatrix.m[0][0], tempMatrix.m[0][1], tempMatrix.m[0][2] })
	};

	if (vTransformed.z < 1.f)
		vTransformed.z = 1.f;

	screenPos.x = winCenter.x + vTransformed.x * (winCenter.x / Math::my_tanf(Fov * PI / 360)) / vTransformed.z;
	screenPos.y = winCenter.y - vTransformed.y * (winCenter.x / Math::my_tanf(Fov * PI / 360)) / vTransformed.z;

	if (screenPos.x < 0.f || screenPos.y < 0.f)
		return false;

	return true;
}

#pragma endregion


#pragma region APlayerController

APawn* APlayerController::AcknowledgedPawn() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<APawn*>(this + Offsets::AcknowledgedPawn);
}

Vector2 APlayerController::GetMousePosition()
{
	if (!UKismetSystemLibrary::IsValid(this) || !Objects::GetMousePosition)
		return Vector2();

	struct
	{
		float LocationX;
		float LocationY;
		bool ReturnValue;
	} params = { };

	UObject::ProcessEvent(this, Objects::GetMousePosition, &params);

	return Vector2(double(params.LocationX), double(params.LocationY));
}

APlayerCameraManager* APlayerController::PlayerCameraManager() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<APlayerCameraManager*>(this + Offsets::PlayerCameraManager);
}

#pragma endregion


#pragma region UPlayer

APlayerController* UPlayer::PlayerController() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<APlayerController*>(this + Offsets::PlayerController);
}

#pragma endregion


#pragma region ULocalPlayer

UGameViewportClient* ULocalPlayer::ViewportClient() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<UGameViewportClient*>((uintptr_t)this + Offsets::ViewportClient);
}

#pragma endregion


#pragma region UGameInstance

EngineUtils::TArray<ULocalPlayer*> UGameInstance::LocalPlayers() {

	if (!UKismetSystemLibrary::IsValid(this))
		return EngineUtils::TArray<ULocalPlayer*>();

	return MemUtils::read<EngineUtils::TArray<ULocalPlayer*>>((uintptr_t)this + Offsets::LocalPlayers);
}

#pragma endregion


#pragma region USceneComponent

Vector3 USceneComponent::RelativeLocation() {

	if (!UKismetSystemLibrary::IsValid(this))
		return Vector3();

	return MemUtils::read<Vector3>(this + Offsets::RelativeLocation);
}

#pragma endregion


#pragma region AActor

USceneComponent* AActor::RootComponent() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<USceneComponent*>(this + Offsets::RootComponent);
}

APawn* AActor::GetInstigator() {

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::GetInstigator)
		return nullptr;

	struct {
		APawn* ReturnValue;
	} Params = {};

	UObject::ProcessEvent(this, Objects::GetInstigator, &Params);
	return Params.ReturnValue;
}

bool AActor::K2_SetActorLocation(Vector3 NewLocation, bool bSweep, uintptr_t* SweepHitResult, bool bTeleport) {

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::K2_SetActorLocation)
		return false;

	struct {
		Vector3 Location; 
		bool Sweep;
		uintptr_t* HitResult; 
		bool Teleport;
		bool ReturnValue;
	}Params = { NewLocation, bSweep, SweepHitResult, bTeleport };

	UObject::ProcessEvent(this, Objects::K2_SetActorLocation, &Params);
	return Params.ReturnValue;
}

bool AActor::K2_SetActorRotation(Vector3 NewRotation, bool bTeleportPhysics) {

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::K2_SetActorRotation)
		return false;

	struct {
		Vector3 NewRotation;
		bool bTeleportPhysics;
		bool ReturnValue;
	}Params = { NewRotation, bTeleportPhysics };

	UObject::ProcessEvent(this, Objects::K2_SetActorRotation, &Params);
	return Params.ReturnValue;
}

Vector3 AActor::K2_GetActorLocation() {

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::K2_GetActorLocation)
		return Vector3();

	struct {
		Vector3 ReturnValue;
	}Params = { };

	UObject::ProcessEvent(this, Objects::K2_GetActorLocation, &Params);
	return Params.ReturnValue;
}

Vector3 AActor::K2_GetActorRotation() {

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::K2_GetActorRotation)
		return Vector3();

	struct {
		Vector3 ReturnValue;
	}Params = { };

	UObject::ProcessEvent(this, Objects::K2_GetActorRotation, &Params);
	return Params.ReturnValue;
}

Vector3 AActor::GetVelocity() {

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::GetVelocity)
		return Vector3();

	struct {
		Vector3 ReturnValue;
	}Params = { };

	UObject::ProcessEvent(this, Objects::GetVelocity, &Params);
	return Params.ReturnValue;
}

AActor* AActor::GetTarget() {
	return Target;
}

void AActor::UpdateTarget(AActor* newTarget) {
	Target = newTarget;
}

#pragma endregion

#pragma region APawn

APlayerState* APawn::PlayerState() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<APlayerState*>(this + Offsets::PlayerState);
}

#pragma endregion


#pragma region ACharacter

USkeletalMeshComponent* ACharacter::GetMesh() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<USkeletalMeshComponent*>(this + Offsets::mesh);
}

UCharacterMovementComponent* ACharacter::CharacterMovement() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<UCharacterMovementComponent*>(this + Offsets::CharacterMovement);
}

#pragma endregion


#pragma region APlayerState

APawn* APlayerState::GetPawn() {

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::GetPawn)
		return nullptr;

	struct {
		APawn* ReturnValue;
	}Params = {};

	UObject::ProcessEvent(this, Objects::GetPawn, &Params);
	return Params.ReturnValue;
}

APawn* APlayerState::PawnPrivate() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<APawn*>(this + Offsets::PawnPrivate);
}

EngineUtils::FString APlayerState::GetPlayerName() {

	if (!UKismetSystemLibrary::IsValid(this) || !Objects::GetPlayerName)
		return EngineUtils::FString(_(L""));

	struct {
		EngineUtils::FString ReturnValue;
	}Params = {};

	UObject::ProcessEvent(this, Objects::GetPlayerName, &Params);
	return Params.ReturnValue;
}

#pragma endregion


#pragma region AGameStateBase

EngineUtils::TArray<APlayerState*> AGameStateBase::PlayerArray() {

	if (!UKismetSystemLibrary::IsValid(this))
		return EngineUtils::TArray<APlayerState*>();

	return MemUtils::read<EngineUtils::TArray<APlayerState*>>((uintptr_t)this + Offsets::PlayerArray);
}

#pragma endregion


#pragma region ULevel

EngineUtils::TArray<AActor*> ULevel::Actors() {

	if (!UKismetSystemLibrary::IsValid(this))
		return EngineUtils::TArray<AActor*>();

	return MemUtils::read<EngineUtils::TArray<AActor*>>((uintptr_t)this + Offsets::Actors);
}

#pragma endregion


#pragma region UGameplayStatics

double UGameplayStatics::GetTimeSeconds(UObject* WorldContextObject) {

	if (!Objects::GameplayStatics || !Objects::GetTimeSeconds || !UKismetSystemLibrary::IsValid(WorldContextObject))
		return 0.0;

	struct {
		UObject* WorldContextObject;
		double ReturnValue;
	} Params = { WorldContextObject };

	UObject::ProcessEvent(Objects::GameplayStatics, Objects::GetTimeSeconds, &Params);
	return Params.ReturnValue;
}

EngineUtils::FString UGameplayStatics::GetCurrentLevelName(UObject* WorldContextObject, bool bRemovePrefixString) {

	if (!Objects::GameplayStatics || !Objects::GetCurrentLevelName || !UKismetSystemLibrary::IsValid(WorldContextObject))
		return EngineUtils::FString(_(L""));

	struct {
		UObject* WorldContextObject;
		bool bRemovePrefixString;
		EngineUtils::FString ReturnValue;
	} Params = { WorldContextObject, bRemovePrefixString };

	UObject::ProcessEvent(Objects::GameplayStatics, Objects::GetCurrentLevelName, &Params);
	return Params.ReturnValue;
}

EngineUtils::TArray<AActor*> UGameplayStatics::GetAllActorsOfClass(UObject* WorldContextObject, void* ActorClass) {

	if (!Objects::GameplayStatics || !Objects::GetAllActorsOfClass || !UKismetSystemLibrary::IsValid(WorldContextObject) || !ActorClass)
		return EngineUtils::TArray<AActor*>();

	struct {
		UObject* WorldContextObject;
		void* ActorClass;
		EngineUtils::TArray<AActor*> OutActors;
	} Params = { WorldContextObject, ActorClass };

	UObject::ProcessEvent(Objects::GameplayStatics, Objects::GetAllActorsOfClass, &Params);
	return Params.OutActors;
}

bool UGameplayStatics::ObjectIsA(UObject* Object, void* ObjectClass)
{

	if (!Objects::GameplayStatics || !Objects::ObjectIsA || !UKismetSystemLibrary::IsValid(Object) || !ObjectClass)
		return false;

	struct {
		UObject* Object;
		void* ObjectClass;
		bool ReturnValue;
	} Params = { Object, ObjectClass };

	UObject::ProcessEvent(Objects::GameplayStatics, Objects::ObjectIsA, &Params);
	return Params.ReturnValue;
}

#pragma endregion

#pragma region UWorld

void UWorld::Init(UWorld* GWorldAddr) {
	GWorld = GWorldAddr;
}

UWorld* UWorld::GetWorld() {

	if (!GWorld)
		return nullptr;

	return MemUtils::read<UWorld*>(GWorld);
}

UGameInstance* UWorld::OwningGameInstance() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<UGameInstance*>((uintptr_t)this + Offsets::OwningGameInstance);
}

AGameStateBase* UWorld::GameState() {

	if (!UKismetSystemLibrary::IsValid(this))
		return nullptr;

	return MemUtils::read<AGameStateBase*>((uintptr_t)this + Offsets::GameState);
}

EngineUtils::TArray<ULevel*> UWorld::Levels() {

	if (!UKismetSystemLibrary::IsValid(this))
		return EngineUtils::TArray<ULevel*>();

	return MemUtils::read<EngineUtils::TArray<ULevel*>>((uintptr_t)this + Offsets::Levels);
}

#pragma endregion
 
