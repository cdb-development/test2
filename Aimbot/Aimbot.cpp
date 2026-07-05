#include "Aimbot.h"

AActor* Aimbot::GetTarget(APlayerCameraManager* PlayerCameraManager, APawn* LocalPawn, Vector2 ScreenCenter) {

	AActor* tar = nullptr;

	if (!UKismetSystemLibrary::IsValid(PlayerCameraManager)  || !UKismetSystemLibrary::IsValid(LocalPawn)|| !Survivors.IsValid())
		return nullptr;

	for (int i = 0; i < Survivors.Num(); i++) {
		 
		if (!Survivors.IsValidIndex(i))
			continue;

		AActor* player = Survivors[i];
		if (!UKismetSystemLibrary::IsValid(player) || !UGameplayStatics::ObjectIsA(player, Objects::SurvivorClass) || player == LocalPawn)
			continue;

		auto Pos = player->K2_GetActorLocation();
		if (Pos.Empty())
			continue;

 		Vector2 headpoint; PlayerCameraManager->WorldToScreen(Pos, headpoint);
		if (headpoint.x <= 0 || headpoint.y <= 0)
			continue;

		auto screenpoint =  ScreenCenter.Distance(headpoint);
		if (Vars::Exploits::AimFov != 0.0 && screenpoint > Vars::Exploits::AimFov)
			continue;

		if (!tar)
		{
			tar = player;
			continue;
		}

		auto Pos2 = tar->K2_GetActorLocation();
		if (Pos2.Empty())
			continue;

		Vector2 headpoint2;  PlayerCameraManager->WorldToScreen(Pos2, headpoint2);
		auto screenpoint2 = ScreenCenter.Distance(headpoint2);
		if (Vars::Exploits::AimFov != 0 && screenpoint2 > Vars::Exploits::AimFov)
			tar = nullptr;
		if (screenpoint < screenpoint2)
			tar = player;

	}

	return tar;
}

void Aimbot::ProjectileUpdate(UWorld* World) {

	auto Target = AActor::GetTarget();
	if (!UKismetSystemLibrary::IsValid(Target))
		return;

	auto TargetLocation = Target->K2_GetActorLocation();
	auto HatchetProjectiles = UGameplayStatics::GetAllActorsOfClass(World, Objects::HatchetProjectileClass);
	if (HatchetProjectiles.IsValid()) {

		for (int i = 0; i < HatchetProjectiles.Num(); i++) {

			if (!HatchetProjectiles.IsValidIndex(i))
				continue;

			auto Projectile = HatchetProjectiles[i];
			if (!UKismetSystemLibrary::IsValid(Projectile) || !UGameplayStatics::ObjectIsA(Projectile, Objects::HatchetProjectileClass))
				continue;

			auto Location = Projectile->K2_GetActorLocation();
			if ((Location.Distance(TargetLocation) * 0.01) > Vars::Exploits::HitBoxRaidus)
				continue;

			uintptr_t hit;
			Projectile->K2_SetActorLocation(TargetLocation, false, &hit, true);
		}

	}

	auto KnifeProjectileClass = UGameplayStatics::GetAllActorsOfClass(World, Objects::KnifeProjectileClass);
	if (KnifeProjectileClass.IsValid()) {

		for (int i = 0; i < KnifeProjectileClass.Num(); i++) {

			if (!KnifeProjectileClass.IsValidIndex(i))
				continue;

			auto Projectile = KnifeProjectileClass[i];
			if (!UKismetSystemLibrary::IsValid(Projectile) || !UGameplayStatics::ObjectIsA(Projectile, Objects::HatchetProjectileClass))
				continue;

			auto Location = Projectile->K2_GetActorLocation();
			if ((Location.Distance(TargetLocation) * 0.01) > Vars::Exploits::HitBoxRaidus)
				continue;

			uintptr_t hit;
			Projectile->K2_SetActorLocation(TargetLocation, false, &hit, true);
		}

	}

}