#include "Objects.h"


void Objects::Init() {

	//Engine
	KismetMathLibrary = UObject::FindObject(_(L"Engine.Default__KismetMathLibrary"));
	K2_DrawLine = UObject::FindObject(_(L"Canvas.K2_DrawLine"));
	K2_DrawText = UObject::FindObject(_(L"Canvas.K2_DrawText"));
	Cos = UObject::FindObject(_(L"KismetMathLibrary.Cos"));
	Sin = UObject::FindObject(_(L"KismetMathLibrary.Sin"));
	Acos = UObject::FindObject(_(L"KismetMathLibrary.Acos"));
	Asin = UObject::FindObject(_(L"KismetMathLibrary.Asin"));
	Atan = UObject::FindObject(_(L"KismetMathLibrary.Atan"));
	KismetStringLibrary = UObject::FindObject(_(L"Engine.Default__KismetStringLibrary"));
	Conv_StringToName = UObject::FindObject(_(L"KismetStringLibrary.Conv_StringToName"));
	BuildString_Int = UObject::FindObject(_(L"KismetStringLibrary.BuildString_Int"));
	GetMousePosition = UObject::FindObject(_(L"PlayerController.GetMousePosition"));
	GetPawn = UObject::FindObject(_(L"PlayerState.GetPawn"));
	GetPlayerName = UObject::FindObject(_(L"PlayerState.GetPlayerName"));
	K2_GetActorLocation = UObject::FindObject(_(L"Actor.K2_GetActorLocation"));
 	K2_SetActorLocation = UObject::FindObject(_(L"Actor.K2_SetActorLocation"));
	GameplayStatics = UObject::FindObject(_(L"Engine.Default__GameplayStatics"));
	GetTimeSeconds = UObject::FindObject(_(L"GameplayStatics.GetTimeSeconds"));
	GetCurrentLevelName = UObject::FindObject(_(L"GameplayStatics.GetCurrentLevelName"));
	Contains = UObject::FindObject(_(L"KismetStringLibrary.Contains"));
	GetBoneMatrix = MemUtils::resolve_call(MemUtils::SignatureScan(GameModuleAddr, _("E8 ? ? ? ? F2 0F 10 4B ? 0F 57 F6")));
 	KismetSystemLibrary = UObject::FindObject(_(L"Engine.Default__KismetSystemLibrary"));
	GetDisplayName = UObject::FindObject(_(L"KismetSystemLibrary.GetDisplayName"));
 	BuildString_Double = UObject::FindObject(_(L"KismetStringLibrary.BuildString_Double"));
	GetInstigator = UObject::FindObject(_(L"Actor.GetInstigator"));
	GetVelocity = UObject::FindObject(_(L"Actor.GetVelocity"));
 	Conv_NameToString = UObject::FindObject(_(L"KismetStringLibrary.Conv_NameToString"));
 	IsValid = UObject::FindObject(_(L"KismetSystemLibrary.IsValid"));
	GetAllActorsOfClass = UObject::FindObject(_(L"GameplayStatics.GetAllActorsOfClass"));
	K2_SetActorRotation = UObject::FindObject(_(L"Actor.K2_SetActorRotation"));
	K2_GetActorRotation = UObject::FindObject(_(L"Actor.K2_GetActorRotation"));
	ObjectIsA = UObject::FindObject(_(L"GameplayStatics.ObjectIsA"));
 	//

	//Game
	IsLevelReadyToPlay = UObject::FindObject(_(L"DBDGameState.IsLevelReadyToPlay"));
 	SetTargetColor = UObject::FindObject(_(L"DBDOutlineComponent.SetTargetColor"));
	GetCharacterInventoryComponent = UObject::FindObject(_(L"DBDPlayer.GetCharacterInventoryComponent"));
	IsWindowVaultBlockedFor = UObject::FindObject(_(L"Window.IsWindowVaultBlockedFor"));
	SurvivorClass = UObject::FindObject(_(L"DeadByDaylight.Survivor"));
	KillerClass = UObject::FindObject(_(L"DeadByDaylight.Killer"));
  	PalletClass = UObject::FindObject(_(L"DeadByDaylight.Pallet"));
	GeneratorClass = UObject::FindObject(_(L"DeadByDaylight.Generator"));
	WidnowClass = UObject::FindObject(_(L"DeadByDaylight.Window"));
	EscapeDoorClass = UObject::FindObject(_(L"DeadByDaylight.EscapeDoor"));
	MeatHookClass = UObject::FindObject(_(L"DeadByDaylight.MeatHook"));
	ChestClass = UObject::FindObject(_(L"BP_Chest.BP_Chest_C"));
	HatchClass = UObject::FindObject(_(L"DeadByDaylight.Hatch"));
	BearTrapClass = UObject::FindObject(_(L"TheTrapper.BearTrap"));
	HatchetProjectileClass = UObject::FindObject(_(L"TheHuntress.HatchetProjectile"));
	KnifeProjectileClass = UObject::FindObject(_(L"TheK23.KnifeProjectile"));
	GetIsGameEnded = UObject::FindObject(_(L"DBDGameState.GetIsGameEnded"));
	GetHealthComponent = UObject::FindObject(_(L"Survivor.GetHealthComponent"));
	IsDead = UObject::FindObject(_(L"HealthComponent.IsDead"));
	IsEscaped = UObject::FindObject(_(L"Survivor.IsEscaped"));
	//

}