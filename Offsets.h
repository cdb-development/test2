#pragma once

namespace Offsets {

	inline constexpr uint32_t OwningGameInstance = 0x1C8;
	inline constexpr uint32_t LocalPlayers = 0x40;
	inline constexpr uint32_t PlayerController = 0x38;
	inline constexpr uint32_t ViewportClient = 0x80;
	inline constexpr uint32_t PostRenderIdx = 0x70;
	inline constexpr uint32_t ProcessEventIdx = 0x4D;
	inline constexpr uint32_t TinyFont = 0x38;
	inline constexpr uint32_t SmallFont = 0x68;
	inline constexpr uint32_t MediumFont = 0x98;
	inline constexpr uint32_t LargeFont = 0xC8;
	inline constexpr uint32_t SubtitleFont = 0xF8;
	inline constexpr uint32_t ClipX = 0x38;
	inline constexpr uint32_t ClipY = 0x3C;
	inline constexpr uint32_t GameState = 0x168;
	inline constexpr uint32_t PlayerArray = 0x2B8;
	inline constexpr uint32_t Actors = 0xA0;
 	inline constexpr uint32_t Levels = 0x180;
	inline constexpr uint32_t mesh = 0x328;
	inline constexpr uint32_t PlayerCameraManager = 0x360;
	inline constexpr uint32_t CameraCachePrivate = 0x22D0;
	inline constexpr uint32_t POV = 0x10;
	inline constexpr uint32_t FOV = 0x30;
	inline constexpr uint32_t CameraLocation = 0x0;
	inline constexpr uint32_t CameraRotation = 0x18;
	inline constexpr uint32_t AspectRatio = 0x48;
	inline constexpr uint32_t FieldOfView = 0x02C0;
	inline constexpr uint32_t PalletState = 0x3E0;
	inline constexpr uint32_t RootComponent = 0x1A8;
	inline constexpr uint32_t RelativeLocation = 0x140;
	inline constexpr uint32_t PawnPrivate = 0x320;
	inline constexpr uint32_t NativePercentComplete = 0x3C0;
	inline constexpr uint32_t PlayerState = 0x2C0;
	inline constexpr uint32_t AcknowledgedPawn = 0x350;
	inline constexpr uint32_t CharacterMovement = 0x330;
	inline constexpr uint32_t SurvivorDBDOutline = 0x1C98;
	inline constexpr uint32_t KillerDBDOutline = 0x1C18;
	inline constexpr uint32_t PalletDBDOutline = 0x05D0;
	inline constexpr uint32_t GeneratorDBDOutline = 0x830;
	inline constexpr uint32_t WindowDBDOutline = 0x04C8;
	inline constexpr uint32_t MeatHookDBDOutline = 0x0790;
	inline constexpr uint32_t ChestDBDOutline = 0x530;
	inline constexpr uint32_t BearTrapsDBDOutline = 0x0578;

	inline constexpr uint32_t Camera = 0x0A98;
	inline constexpr uint32_t _interactable = 0x0BB0;
 	inline constexpr uint32_t _inventory = 0x0110;
	inline constexpr uint32_t _selectedKillerIndex = 0x063C;
	inline constexpr uint32_t _selectedSurvivorIndex = 0x0638;
	inline constexpr uint32_t GameRole = 0x03FA;
	inline constexpr uint32_t _shouldUseCooldowns = 0x0610;
	inline constexpr uint32_t NativeFuncAddr = 0x00E0;

}