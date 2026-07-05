#pragma once

#ifndef CLASSES_H
#define CLASSES_H

#include "../../Imports.h"

class UClass {
public:

};

class UObject {
public:

	static void Init(UObject* _StaticFindObjectAddr);
	static UObject* StaticFindObject(UClass* clazz, UObject* outer, const wchar_t* name, bool ExactClass);
	static UObject* FindObject(const wchar_t* Name, UObject* Outer = nullptr);
	static void ProcessEvent(void* object, void* UFunction, void* Params);

private:
	static inline UObject* StaticFindObjectAddr = nullptr;
};

class UEngine : public UObject {
public:

	static void Init(UEngine* GEngineAddr);
	static UEngine* GetEngine();

private:
	static inline UEngine* GEngine = nullptr;
};


class UFont : public UObject {
public:

	static void InitFonts();
public:
	static inline UFont* TinyFont = nullptr;
	static inline UFont* SmallFont = nullptr;
	static inline UFont* MediumFont = nullptr;
	static inline UFont* LargeFont = nullptr;
	static inline UFont* SubtitleFont = nullptr;
};

class UCanvas : public UObject {
public:

	void K2_DrawLine(Vector2 ScreenPositionA, Vector2 ScreenPositionB, float Thickness, const FLinearColor RenderColor);
	void K2_DrawText(UFont* RenderFont, EngineUtils::FString RenderText, Vector2 ScreenPosition, Vector2 Scale, FLinearColor RenderColor, float Kerning, bool bCentreX, bool bCentreY, bool bOutlined);

	float ClipX();
	float ClipY();
};

class UKismetMathLibrary {
public:

	static double Sin(double A);
	static double Cos(double A);
	static double Asin(double A);
	static double Acos(double A);
	static double Atan(double A);
};

class UKismetStringLibrary {
public:

	static EngineUtils::FName Conv_StringToName(EngineUtils::FString InString);
	static EngineUtils::FString Conv_NameToString(EngineUtils::FName InName);
	static EngineUtils::FString BuildString_Double(EngineUtils::FString AppendTo, EngineUtils::FString Prefix, double InDouble, EngineUtils::FString Suffix);
	static EngineUtils::FString BuildString_Int(EngineUtils::FString AppendTo, EngineUtils::FString Prefix, int InInt, EngineUtils::FString Suffix);
	static bool Contains(EngineUtils::FString SearchIn, EngineUtils::FString Substring, bool bUseCase, bool bSearchFromEnd);
};

class UKismetSystemLibrary {
public:
	static bool IsValid(UObject* Object);
	static EngineUtils::FString GetDisplayName(UObject* Object);
};

class USkinnedMeshComponent : public UObject {
public:

	FMatrix GetBoneMatrix(int BoneIndex);
	Vector3 GetBoneLocation(int BoneIndex);

};

class USkeletalMeshComponent : public USkinnedMeshComponent {
public:

};

class UGameViewportClient {
public:

};

class APawn;

class APlayerCameraManager : public UObject {
public:
	void UpdateCamera(APawn* Pawn, Vector2 ScreenCenter);
	bool WorldToScreen(const Vector3& worldLoc, Vector2& screenPos);

private:
	static inline Vector2 winCenter = Vector2();
	static inline Vector3 Location = Vector3();
	static inline Vector3 Rotation = Vector3();
	static inline float Fov = 0.f;
};

class USceneComponent : public UObject {
public:
	Vector3 RelativeLocation();
};

class AActor : public UObject {
public:
	USceneComponent* RootComponent();
	APawn* GetInstigator();
	bool K2_SetActorLocation(Vector3 NewLocation, bool bSweep, uintptr_t* SweepHitResult, bool bTeleport);
	bool K2_SetActorRotation(Vector3 NewRotation, bool bTeleportPhysics);
	Vector3 K2_GetActorLocation();
	Vector3 K2_GetActorRotation();
	Vector3 GetVelocity();

	static AActor* GetTarget();
	static void UpdateTarget(AActor* newTarget);

private:
	static inline AActor* Target = nullptr;
};

class APlayerController : public AActor {
public:
	APawn* AcknowledgedPawn();
	Vector2 GetMousePosition();
	APlayerCameraManager* PlayerCameraManager();
};

class UPlayer : public UObject {
public:
	APlayerController* PlayerController();
};

class ULocalPlayer : public UPlayer {
public:
	UGameViewportClient* ViewportClient();
};

class UGameInstance : public UObject {
public:
	EngineUtils::TArray<ULocalPlayer*> LocalPlayers();
};

class APlayerState;

class APawn : public AActor {
public:
	APlayerState* PlayerState();
};

class UCharacterMovementComponent {
public:

};


class ACharacter : public APawn {
public:
	USkeletalMeshComponent* GetMesh();
	UCharacterMovementComponent* CharacterMovement();
};

class APlayerState : public AActor {
public:
	APawn* GetPawn();
	APawn* PawnPrivate();
	EngineUtils::FString GetPlayerName();
};


class AGameStateBase : public UObject {
public:
	EngineUtils::TArray<APlayerState*> PlayerArray();
};

class AGameState : public AGameStateBase {
public:

};

class ULevel : public UObject {
public:
	EngineUtils::TArray<AActor*> Actors();
};

class UGameplayStatics {
public:
	static double GetTimeSeconds(UObject* WorldContextObject);
	static EngineUtils::FString GetCurrentLevelName(UObject* WorldContextObject, bool bRemovePrefixString);
	static EngineUtils::TArray<AActor*> GetAllActorsOfClass(UObject* WorldContextObject, void* ActorClass);
	static bool ObjectIsA(UObject* Object, void* ObjectClass);
};

class UWorld : public UObject {
public:
	static void Init(UWorld* GWorldAddr);
	static UWorld* GetWorld();
	UGameInstance* OwningGameInstance();
	AGameStateBase* GameState();
	EngineUtils::TArray<ULevel*> Levels();

private:
	static inline UWorld* GWorld = nullptr;
};

#endif // !CLASSES_H
