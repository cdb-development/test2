#include "PostRender.h"
#include "Draw.h"
#include "Utils/Canvas.h"

GUI Framework;
void Render::PostRenderhk(uintptr_t viewport, uintptr_t canvas) {
    auto PostRenderOrig = reinterpret_cast<void(*)(UGameViewportClient*, UCanvas*)>(PostRenderOrigHK);

    static int MenuTab = 0;
    static bool ShowMenu = false;
    static bool LoadObjects = false;

    if (!UKismetSystemLibrary::IsValid((UObject*)viewport) || !UKismetSystemLibrary::IsValid((UObject*)canvas))
        return PostRenderOrig((UGameViewportClient*)viewport, (UCanvas*)canvas);

    UGameViewportClient* ViewPort = (UGameViewportClient*)viewport;
    UCanvas* Canvas = (UCanvas*)canvas;

    auto World = UWorld::GetWorld();
    if (!UKismetSystemLibrary::IsValid(World))
        return PostRenderOrig((UGameViewportClient*)viewport, (UCanvas*)canvas);

    auto OwningGameInstance = World->OwningGameInstance();
    if (!UKismetSystemLibrary::IsValid(OwningGameInstance))
        return PostRenderOrig((UGameViewportClient*)viewport, (UCanvas*)canvas);

    auto LocalPlayers = OwningGameInstance->LocalPlayers();
    if (!LocalPlayers.IsValid() || !LocalPlayers.IsValidIndex(0))
        return PostRenderOrig((UGameViewportClient*)viewport, (UCanvas*)canvas);

    auto LocalPlayer = LocalPlayers[0];
    if (!UKismetSystemLibrary::IsValid(LocalPlayer))
        return PostRenderOrig((UGameViewportClient*)viewport, (UCanvas*)canvas);

    auto PlayerController = LocalPlayer->PlayerController();
    if (!UKismetSystemLibrary::IsValid(PlayerController))
        return PostRenderOrig((UGameViewportClient*)viewport, (UCanvas*)canvas);

    auto PlayerCameraManager = PlayerController->PlayerCameraManager();
    auto LocalPawn = PlayerController->AcknowledgedPawn();

    ScreenSize = Vector2(double(Canvas->ClipX()), double(Canvas->ClipY()));
    ScreenCenter = Vector2(ScreenSize.x / 2.0, ScreenSize.y / 2.0);
    PlayerCameraManager->UpdateCamera(LocalPawn, ScreenCenter);

    auto GameState = World->GameState();
    auto DBDGameState = (ADBDGameState*)GameState;
    auto TimeSeconds = UGameplayStatics::GetTimeSeconds(World);
    auto LevelName = UGameplayStatics::GetCurrentLevelName(World, true);
    bool IsLobby = UKismetStringLibrary::Contains(LevelName, EngineUtils::FString(_(L"Lobby")), true, false);
    bool IsLevelReadyToPlay = DBDGameState->IsLevelReadyToPlay();
    bool GetIsGameEnded = DBDGameState->GetIsGameEnded();

    if (IsLobby) {

        auto PlayerArray = GameState->PlayerArray();
        if (PlayerArray.IsValid()) {

            double offset = 0.0;
            if (PlayerArray.Num() > 1) {
                Wrapper::RectFilled(ScreenCenter - Vector2(65.0, 500.0), Vector2(130.0, 80.0), FLinearColor(0.01f, 0.01f, 0.01f, 1.f));
                Wrapper::Rect(ScreenCenter - Vector2(65.0, 500.0), Vector2(130.0, 80.0), FLinearColor(1.f, 0.f, 0.f, 1.f), 1.f);
            }

            for (int i = 0; i < PlayerArray.Num(); i++) {

                if (!PlayerArray.IsValidIndex(i))
                    continue;

                auto _ADBDPlayerState = (ADBDPlayerState*)PlayerArray[i];
                if (!UKismetSystemLibrary::IsValid((UObject*)_ADBDPlayerState))
                    continue;

                auto Pawn = ((APlayerState*)_ADBDPlayerState)->GetPawn();
                if (Pawn == LocalPawn) {
                  

                }

                auto GameRole = MemUtils::read<EPlayerRole>(_ADBDPlayerState + Offsets::GameRole);
                if (GameRole == EPlayerRole::VE_Slasher) {
                    auto KillerClassIdx = MemUtils::read<uint32_t>(_ADBDPlayerState + Offsets::_selectedKillerIndex);
                    auto KillerClassName = EngineUtils::FString(_(L""));
                    switch (KillerClassIdx) {
                    case 268435456: KillerClassName = EngineUtils::FString(_(L"Trapper")); break;
                    case 268435457: KillerClassName = EngineUtils::FString(_(L"Wraith")); break;
                    case 268435458: KillerClassName = EngineUtils::FString(_(L"Hillbilly")); break;
                    case 268435459: KillerClassName = EngineUtils::FString(_(L"Nurse")); break;
                    case 268435460: KillerClassName = EngineUtils::FString(_(L"Hag")); break;
                    case 268435461: KillerClassName = EngineUtils::FString(_(L"Shape")); break;
                    case 268435462: KillerClassName = EngineUtils::FString(_(L"Doctor")); break;
                    case 268435463: KillerClassName = EngineUtils::FString(_(L"Huntress")); break;
                    case 268435464: KillerClassName = EngineUtils::FString(_(L"Cannibal")); break;
                    case 268435465: KillerClassName = EngineUtils::FString(_(L"Nightmare")); break;
                    case 268435466: KillerClassName = EngineUtils::FString(_(L"Pig")); break;
                    case 268435467: KillerClassName = EngineUtils::FString(_(L"Clown")); break;
                    case 268435468: KillerClassName = EngineUtils::FString(_(L"Spirit")); break;
                    case 268435469: KillerClassName = EngineUtils::FString(_(L"Legion")); break;
                    case 268435470: KillerClassName = EngineUtils::FString(_(L"Plague")); break;
                    case 268435471: KillerClassName = EngineUtils::FString(_(L"Ghost Face")); break;
                    case 268435472: KillerClassName = EngineUtils::FString(_(L"Demogorgon")); break;
                    case 268435473: KillerClassName = EngineUtils::FString(_(L"Oni")); break;
                    case 268435474: KillerClassName = EngineUtils::FString(_(L"Deathslinger")); break;
                    case 268435475: KillerClassName = EngineUtils::FString(_(L"Executioner")); break;
                    case 268435476: KillerClassName = EngineUtils::FString(_(L"Blight")); break;
                    case 268435477: KillerClassName = EngineUtils::FString(_(L"Twins")); break;
                    case 268435478: KillerClassName = EngineUtils::FString(_(L"Trickster")); break;
                    case 268435479: KillerClassName = EngineUtils::FString(_(L"Nemesis")); break;
                    case 268435480: KillerClassName = EngineUtils::FString(_(L"Cenobite")); break;
                    case 268435481: KillerClassName = EngineUtils::FString(_(L"Artist")); break;
                    case 268435482: KillerClassName = EngineUtils::FString(_(L"Onryo")); break;
                    case 268435483: KillerClassName = EngineUtils::FString(_(L"Dredge")); break;
                    case 268435484: KillerClassName = EngineUtils::FString(_(L"Mastermind")); break;
                    case 268435485: KillerClassName = EngineUtils::FString(_(L"Knight")); break;
                    case 268435486: KillerClassName = EngineUtils::FString(_(L"Skull Merchant")); break;
                    case 268435487: KillerClassName = EngineUtils::FString(_(L"Singularity")); break;
                    case 268435488: KillerClassName = EngineUtils::FString(_(L"Xenomorph")); break;
                    case 268435489: KillerClassName = EngineUtils::FString(_(L"Good Guy")); break;
                    case 268435490: KillerClassName = EngineUtils::FString(_(L"The Unknown")); break;
                    case 268435491: KillerClassName = EngineUtils::FString(_(L"The Lich")); break;
                    case 268435492: KillerClassName = EngineUtils::FString(_(L"Dracula")); break;
                    case 268435493: KillerClassName = EngineUtils::FString(_(L"Houndmaster")); break;
                    default: KillerClassName = EngineUtils::FString(_(L""));
                    }
                    if (PlayerArray.Num() > 1) {
                        Wrapper::Text(KillerClassName, ScreenCenter - Vector2(0.0, 498.0 - offset), FLinearColor(1.f, 0.f, 0.f, 1.f), true, true);
                        offset += 13.5;
                    }
                }

                if (GameRole == EPlayerRole::VE_Camper) {
                    auto SurvivorClassIdx = MemUtils::read<uint32_t>(_ADBDPlayerState + Offsets::_selectedSurvivorIndex);
                    auto SurvivorClassName = EngineUtils::FString(_(L""));
                    switch (SurvivorClassIdx) {
                    case 0: SurvivorClassName = EngineUtils::FString(_(L"Dwight Fairfield")); break;
                    case 1: SurvivorClassName = EngineUtils::FString(_(L"Meg Thomas")); break;
                    case 2: SurvivorClassName = EngineUtils::FString(_(L"Claudette Morel")); break;
                    case 3: SurvivorClassName = EngineUtils::FString(_(L"Jake Park")); break;
                    case 4: SurvivorClassName = EngineUtils::FString(_(L"Nea Karlsson")); break;
                    case 5: SurvivorClassName = EngineUtils::FString(_(L"Laurie Strode")); break;
                    case 6: SurvivorClassName = EngineUtils::FString(_(L"Ace Visconti")); break;
                    case 7: SurvivorClassName = EngineUtils::FString(_(L"William Bill")); break;
                    case 8: SurvivorClassName = EngineUtils::FString(_(L"Feng Min")); break;
                    case 9: SurvivorClassName = EngineUtils::FString(_(L"David King")); break;
                    case 10: SurvivorClassName = EngineUtils::FString(_(L"Kate Denson")); break;
                    case 11: SurvivorClassName = EngineUtils::FString(_(L"Quentin Smith")); break;
                    case 12: SurvivorClassName = EngineUtils::FString(_(L"Detective Tapp")); break;
                    case 13: SurvivorClassName = EngineUtils::FString(_(L"Adam Francis")); break;
                    case 14: SurvivorClassName = EngineUtils::FString(_(L"Jeff")); break;
                    case 15: SurvivorClassName = EngineUtils::FString(_(L"Jane Romero")); break;
                    case 16: SurvivorClassName = EngineUtils::FString(_(L"Ash Williams")); break;
                    case 17: SurvivorClassName = EngineUtils::FString(_(L"Nancy Wheeler")); break;
                    case 18: SurvivorClassName = EngineUtils::FString(_(L"Steve Harrington")); break;
                    case 19: SurvivorClassName = EngineUtils::FString(_(L"Yui Kimura")); break;
                    case 20: SurvivorClassName = EngineUtils::FString(_(L"Zarina Kassir")); break;
                    case 21: SurvivorClassName = EngineUtils::FString(_(L"Cheryl Mason")); break;
                    case 22: SurvivorClassName = EngineUtils::FString(_(L"Felix Richter")); break;
                    case 23: SurvivorClassName = EngineUtils::FString(_(L"Élodie Rakoto")); break;
                    case 24: SurvivorClassName = EngineUtils::FString(_(L"Yun-Jin Lee")); break;
                    case 25: SurvivorClassName = EngineUtils::FString(_(L"Jill Valentine")); break;
                    case 26: SurvivorClassName = EngineUtils::FString(_(L"Leon Kennedy")); break;
                    case 27: SurvivorClassName = EngineUtils::FString(_(L"Mikaela Reid")); break;
                    case 28: SurvivorClassName = EngineUtils::FString(_(L"Jonah Vasquez")); break;
                    case 29: SurvivorClassName = EngineUtils::FString(_(L"Yoichi Asakawa")); break;
                    case 30: SurvivorClassName = EngineUtils::FString(_(L"Haddie Kaur")); break;
                    case 31: SurvivorClassName = EngineUtils::FString(_(L"Ada Wong")); break;
                    case 32: SurvivorClassName = EngineUtils::FString(_(L"Rebecca Chambers")); break;
                    case 33: SurvivorClassName = EngineUtils::FString(_(L"Vittorio Toscano")); break;
                    case 34: SurvivorClassName = EngineUtils::FString(_(L"Thalita Lyra")); break;
                    case 35: SurvivorClassName = EngineUtils::FString(_(L"Renato Lyra")); break;
                    case 36: SurvivorClassName = EngineUtils::FString(_(L"Gabriel Soma")); break;
                    case 37: SurvivorClassName = EngineUtils::FString(_(L"Nicolas Cage")); break;
                    case 38: SurvivorClassName = EngineUtils::FString(_(L"Ellen Ripley")); break;
                    case 39: SurvivorClassName = EngineUtils::FString(_(L"Alan Wake")); break;
                    case 40: SurvivorClassName = EngineUtils::FString(_(L"Sable Ward")); break;
                    case 41: SurvivorClassName = EngineUtils::FString(_(L"Aestri Yazar")); break;
                    case 42: SurvivorClassName = EngineUtils::FString(_(L"Lara Croft")); break;
                    case 43: SurvivorClassName = EngineUtils::FString(_(L"Trevor Belmonnt")); break;
                    case 44: SurvivorClassName = EngineUtils::FString(_(L"Taurie Cain")); break;
                    default: SurvivorClassName = EngineUtils::FString(_(L""));
                    }
                    if (PlayerArray.Num() > 1) {
                        Wrapper::Text(SurvivorClassName, ScreenCenter - Vector2(0.0, 498.0 - offset), FLinearColor(1.f, 1.f, 1.f, 1.f), true, true);
                        offset += 13.5;
                    }
                }

            }

        }

    }
    

    if (!IsLobby && IsLevelReadyToPlay && !GetIsGameEnded && TimeSeconds > 5.0 && (UGameplayStatics::ObjectIsA(LocalPawn, Objects::SurvivorClass) || UGameplayStatics::ObjectIsA(LocalPawn, Objects::KillerClass))) {

        if (!LoadObjects) {
            Pallets = UGameplayStatics::GetAllActorsOfClass(World, Objects::PalletClass);
            Windows = UGameplayStatics::GetAllActorsOfClass(World, Objects::WidnowClass);
            EscapeDoors = UGameplayStatics::GetAllActorsOfClass(World, Objects::EscapeDoorClass);
            MeatHooks = UGameplayStatics::GetAllActorsOfClass(World, Objects::MeatHookClass);
            Chests = UGameplayStatics::GetAllActorsOfClass(World, Objects::ChestClass);
            Generators = UGameplayStatics::GetAllActorsOfClass(World, Objects::GeneratorClass);
            Hatches = UGameplayStatics::GetAllActorsOfClass(World, Objects::HatchClass);
            BearTraps = UGameplayStatics::GetAllActorsOfClass(World, Objects::BearTrapClass);
            LoadObjects = true;
        }

        auto LocalCharacter = (ACharacter*)LocalPawn;
        auto _ADBDPlayerState = (ADBDPlayerState*)LocalPawn->PlayerState();

        Hooks::Loop(LocalCharacter->CharacterMovement());

        auto DbdCamera = MemUtils::read<UObject*>(LocalPawn + Offsets::Camera);
        if (UKismetSystemLibrary::IsValid(DbdCamera))
            MemUtils::write<float>((uintptr_t)DbdCamera + Offsets::FieldOfView, float(Vars::Misc::Fov));

        if (UKismetSystemLibrary::IsValid((UObject*)_ADBDPlayerState)) {
            auto GameRole = MemUtils::read<EPlayerRole>(_ADBDPlayerState + Offsets::GameRole);
            if (GameRole == EPlayerRole::VE_Slasher) {

                AActor::UpdateTarget(Aimbot::GetTarget(PlayerCameraManager, LocalPawn, ScreenCenter));
                auto AimTarget = AActor::GetTarget();

                auto MyKillerClassIdx = MemUtils::read<uint32_t>(_ADBDPlayerState + Offsets::_selectedKillerIndex);
                if (Vars::Exploits::MagicProjectiles && (MyKillerClassIdx == 268435463 || MyKillerClassIdx == 268435478)) {
                    Aimbot::ProjectileUpdate(World);
                    Wrapper::Circle(ScreenCenter, AimTarget ? FLinearColor(1.f, 0.f, 0.f, 1.f) : FLinearColor(1.f, 1.f, 1.f, 1.f), Vars::Exploits::AimFov, 128.0);
                }
            }
        }

        Survivors = UGameplayStatics::GetAllActorsOfClass(World, Objects::SurvivorClass);
        if (Survivors.IsValid()) {

            for (int i = 0; i < Survivors.Num(); i++) {

                if (!Survivors.IsValidIndex(i))
                    continue;

                auto Survivor = (ASurvivor*)Survivors[i];
                if (!UKismetSystemLibrary::IsValid((UObject*)Survivor) || !UGameplayStatics::ObjectIsA((UObject*)Survivor, Objects::SurvivorClass) || (AActor*)Survivor == LocalPawn)
                    continue;

                if (Survivor->IsEscaped() || Survivor->GetHealthComponent()->IsDead())
                    continue;

                auto Pawn = ((ACharacter*)Survivor)->GetInstigator();
                auto PlayerState = Pawn->PlayerState();
                auto Name = PlayerState->GetPlayerName();

                if (Vars::Visuals::Survivors)
                    Render::Draw(Canvas, (AActor*)Survivor, PlayerCameraManager, Name);

                if (Vars::Visuals::SurvivorsAura)
                    Render::Aura((AActor*)Survivor, Offsets::SurvivorDBDOutline);

            }

        }

        Killers = UGameplayStatics::GetAllActorsOfClass(World, Objects::KillerClass);
        if (Killers.IsValid()) {

            for (int i = 0; i < Killers.Num(); i++) {

                if (!Killers.IsValidIndex(i))
                    continue;

                auto Killer = Killers[i];
                if (!UKismetSystemLibrary::IsValid(Killer) || !UGameplayStatics::ObjectIsA(Killer, Objects::KillerClass) || Killer == LocalPawn)
                    continue;

                auto Pawn = Killer->GetInstigator();
                auto PlayerState = Pawn->PlayerState();
                auto Name = PlayerState->GetPlayerName();

                if (Vars::Visuals::Killer)
                    Render::Draw(Canvas, Killer, PlayerCameraManager, Name);

                if (Vars::Visuals::KillerAura)
                    Render::Aura(Killer, Offsets::KillerDBDOutline, FLinearColor(1.f, 0.f, 0.f, 1.f));

            }

        }

        if (Pallets.IsValid()) {

            for (int i = 0; i < Pallets.Num(); i++) {

                if (!Pallets.IsValidIndex(i))
                    continue;

                auto Pallet = (APallet*)Pallets[i];
                if (!UKismetSystemLibrary::IsValid((UObject*)Pallet) || !UGameplayStatics::ObjectIsA((UObject*)Pallet, Objects::PalletClass))
                    continue;

                auto PalletState = Pallet->PalletState();
                EngineUtils::FString PalletText = EngineUtils::FString(_(L"Pallet"));

                if (PalletState == EPalletState::Fallen)
                    PalletText = EngineUtils::FString(_(L"Dropped Pallet"));;

                if (PalletState == EPalletState::Destroyed)
                    PalletText = EngineUtils::FString(_(L"Destroyed Pallet"));;

                if (Vars::Visuals::Pallets)
                    Render::Draw(Canvas, (AActor*)Pallet, PlayerCameraManager, PalletText);

                if (Vars::Visuals::PalletsAura)
                    Render::Aura((AActor*)Pallet, Offsets::PalletDBDOutline, PalletState == EPalletState::Destroyed ? FLinearColor(1.f, 0.f, 0.f, 1.f) : FLinearColor(125.f, 114.f, 84.f, 255.f).RGBTOLINEAR());

            }

        }


        if (Windows.IsValid()) {

            for (int i = 0; i < Windows.Num(); i++) {

                if (!Windows.IsValidIndex(i))
                    continue;

                auto Window = (AWindow*)Windows[i];
                if (!UKismetSystemLibrary::IsValid((UObject*)Window) || !UGameplayStatics::ObjectIsA((UObject*)Window, Objects::WidnowClass))
                    continue;

                bool IsWindowBlocked = Window->IsWindowVaultBlockedFor(LocalPawn);
                EngineUtils::FString WindowText = EngineUtils::FString(_(L"Window"));
                if (IsWindowBlocked)
                    WindowText = EngineUtils::FString(_(L"Window Blocked"));

                if (Vars::Visuals::Windows)
                    Render::Draw(Canvas, (AActor*)Window, PlayerCameraManager, WindowText);

                if (Vars::Visuals::WindowsAura)
                    Render::Aura((AActor*)Window, Offsets::WindowDBDOutline, IsWindowBlocked ? FLinearColor(1.f, 0.f, 0.f, 1.f) : FLinearColor(250.f, 157.f, 7.f, 255.f).RGBTOLINEAR());

            }

        }

        if (EscapeDoors.IsValid()) {

            for (int i = 0; i < EscapeDoors.Num(); i++) {

                if (!EscapeDoors.IsValidIndex(i))
                    continue;

                auto EscapeDoor = EscapeDoors[i];
                if (!UKismetSystemLibrary::IsValid(EscapeDoor) || !UGameplayStatics::ObjectIsA(EscapeDoor, Objects::EscapeDoorClass))
                    continue;


                if (Vars::Visuals::EscapeDoors)
                    Render::Draw(Canvas, EscapeDoor, PlayerCameraManager, EngineUtils::FString(_(L"Escape Door")));

            }

        }

        if (MeatHooks.IsValid()) {

            for (int i = 0; i < MeatHooks.Num(); i++) {

                if (!MeatHooks.IsValidIndex(i))
                    continue;

                auto MeatHook = MeatHooks[i];
                if (!UKismetSystemLibrary::IsValid(MeatHook) || !UGameplayStatics::ObjectIsA(MeatHook, Objects::MeatHookClass))
                    continue;


                if (Vars::Visuals::MeatHooks)
                    Render::Draw(Canvas, MeatHook, PlayerCameraManager, EngineUtils::FString(_(L"MeatHook")));

                if (Vars::Visuals::MeatHooksAura)
                    Render::Aura(MeatHook, Offsets::MeatHookDBDOutline, FLinearColor(1.f, 1.f, 1.f, 1.f));

            }

        }

        if (Chests.IsValid()) {

            for (int i = 0; i < Chests.Num(); i++) {

                if (!Chests.IsValidIndex(i))
                    continue;

                auto Chest = Chests[i];
                if (!UKismetSystemLibrary::IsValid(Chest) || !UGameplayStatics::ObjectIsA(Chest, Objects::ChestClass))
                    continue;


                if (Vars::Visuals::Chests)
                    Render::Draw(Canvas, Chest, PlayerCameraManager, EngineUtils::FString(_(L"Chest")));

                if (Vars::Visuals::ChestsAura)
                    Render::Aura(Chest, Offsets::ChestDBDOutline, FLinearColor(33.f, 77.f, 191.f, 255.f).RGBTOLINEAR());

            }

        }

        if (Generators.IsValid()) {

            for (int i = 0; i < Generators.Num(); i++) {

                if (!Generators.IsValidIndex(i))
                    continue;

                auto Generator = (AGenerator*)Generators[i];
                if (!UKismetSystemLibrary::IsValid((UObject*)Generator) || !UGameplayStatics::ObjectIsA((UObject*)Generator, Objects::GeneratorClass))
                    continue;

                auto NativePercentComplete = Generator->NativePercentComplete() * 100.f;
                EngineUtils::FString GeneratorText = UKismetStringLibrary::BuildString_Int(EngineUtils::FString(_(L"Generator")), EngineUtils::FString(_(L" ")), int(NativePercentComplete), EngineUtils::FString(_(L"%")));

                if (Vars::Visuals::Generators)
                    Render::Draw(Canvas, (AActor*)Generator, PlayerCameraManager, GeneratorText);

                if (Vars::Visuals::GeneratorsAura)
                    Render::Aura((AActor*)Generator, Offsets::GeneratorDBDOutline, FLinearColor(1.f, 0.f, 0.f, 1.f));

            }

        }

        if (Hatches.IsValid()) {

            for (int i = 0; i < Hatches.Num(); i++) {

                if (!Hatches.IsValidIndex(i))
                    continue;

                auto Hatch = Hatches[i];
                if (!UKismetSystemLibrary::IsValid(Hatch) || !UGameplayStatics::ObjectIsA(Hatch, Objects::HatchClass))
                    continue;

                if (Vars::Visuals::Hatches)
                    Render::Draw(Canvas, Hatch, PlayerCameraManager, EngineUtils::FString(_(L"Hatch")));

            }

        }

        if (BearTraps.IsValid()) {

            for (int i = 0; i < BearTraps.Num(); i++) {

                if (!BearTraps.IsValidIndex(i))
                    continue;

                auto BearTrap = BearTraps[i];
                if (!UKismetSystemLibrary::IsValid(BearTrap) || !UGameplayStatics::ObjectIsA(BearTrap, Objects::BearTrapClass))
                    continue;

                if (Vars::Visuals::Traps)
                    Render::Draw(Canvas, BearTrap, PlayerCameraManager, EngineUtils::FString(_(L"BearTrap")));

                if (Vars::Visuals::TrapsAura)
                    Render::Aura((AActor*)BearTrap, Offsets::BearTrapsDBDOutline, FLinearColor(1.f, 1.f, 1.f, 1.f));

            }

        }

    }
    else {
        AActor::UpdateTarget(nullptr);
        LoadObjects = false;
        Survivors = EngineUtils::TArray<AActor*>();
        Killers = EngineUtils::TArray<AActor*>();
        Pallets = EngineUtils::TArray<AActor*>();
        Windows = EngineUtils::TArray<AActor*>();
        EscapeDoors = EngineUtils::TArray<AActor*>();
        MeatHooks = EngineUtils::TArray<AActor*>();
        Chests = EngineUtils::TArray<AActor*>();
        Generators = EngineUtils::TArray<AActor*>();
        Hatches = EngineUtils::TArray<AActor*>();
        BearTraps = EngineUtils::TArray<AActor*>();
    }
    

    if (_GetAsyncKeyState(VK_INSERT) & 1)
        ShowMenu = !ShowMenu;

    if (ShowMenu) {

        Framework.CreateMenu(EngineUtils::FString(_(L"KING VON HACK")), PlayerController);
        Framework.Space(20, 40);
        Framework.Checkbox(EngineUtils::FString(_(L"Survivor ESP")), &Vars::Visuals::Survivors);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Killer ESP")), &Vars::Visuals::Killer);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Pallets ESP")), &Vars::Visuals::Pallets);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Genarators ESP")), &Vars::Visuals::Generators);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Windows ESP")), &Vars::Visuals::Windows);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"EscapeDoors ESP")), &Vars::Visuals::EscapeDoors);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"MeatHooks ESP")), &Vars::Visuals::MeatHooks);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Chests ESP")), &Vars::Visuals::Chests);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Hatches ESP")), &Vars::Visuals::Hatches);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Traps ESP")), &Vars::Visuals::Traps);

        Framework.PushX(200);
        Framework.PushY(40);

        Framework.Checkbox(EngineUtils::FString(_(L"Survivor Aura")), &Vars::Visuals::SurvivorsAura);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Killer Aura")), &Vars::Visuals::KillerAura);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Pallets Aura")), &Vars::Visuals::PalletsAura);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Genarators Aura")), &Vars::Visuals::GeneratorsAura);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Windows Aura")), &Vars::Visuals::WindowsAura);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"MeatHooks Aura")), &Vars::Visuals::MeatHooksAura);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Chests Aura")), &Vars::Visuals::ChestsAura);
        Framework.Space(0, 15);
        Framework.Checkbox(EngineUtils::FString(_(L"Traps Aura")), &Vars::Visuals::TrapsAura);
        Framework.Space(0, 20);
        Framework.Slider(EngineUtils::FString(_(L"Custom Fov")), &Vars::Misc::Fov, 70.0, 120.0);

        Framework.PushX(400);
        Framework.PushY(40);
        Framework.Checkbox(EngineUtils::FString(_(L"Magic Projectiles")), &Vars::Exploits::MagicProjectiles);
        Framework.Space(0, 15);
        Framework.Slider(EngineUtils::FString(_(L"Aim Fov")), &Vars::Exploits::AimFov, 10.0, 600.0);
        Framework.Space(0, 20);
        Framework.Slider(EngineUtils::FString(_(L"HitBox Radius")), &Vars::Exploits::HitBoxRaidus, 0.1, 100.0);
        Framework.Space(0, 20);
        Framework.Slider(EngineUtils::FString(_(L"Font Size")), &Vars::Visuals::FontSize, 0.1, 2.0);


    }

    Wrapper::Render(Canvas);
    Wrapper::ClearTargets();

    PostRenderOrig((UGameViewportClient*)viewport, (UCanvas*)canvas);
}