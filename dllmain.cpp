#pragma comment(linker, "/MERGE:.CRT=INIT")
#include "Imports.h"

bool InitCheat()
{
    static bool flag = false;

    if (!flag) {

        GameModuleAddr = (DWORD64)MemUtils::ModuleBase(_("DeadByDaylight-EGS-Shipping.exe"));
        if (!GameModuleAddr)
            return false;

        GetCRT = (strstrf___)MemUtils::GetExport((DWORD64)MemUtils::ModuleBase(_("ucrtbase.dll")), _("strstr"));
        GetSwprintf = (_swprintf___)MemUtils::GetExport((DWORD64)MemUtils::ModuleBase(_("msvcrt.dll")), _("swprintf"));
        GetSprintf = (_sprintf___)MemUtils::GetExport((DWORD64)MemUtils::ModuleBase(_("msvcrt.dll")), _("sprintf"));
        _malloc = (_malloc___)MemUtils::GetExport((DWORD64)MemUtils::ModuleBase(_("msvcrt.dll")), _("malloc"));
        _memset = (_memset___)MemUtils::GetExport((DWORD64)MemUtils::ModuleBase(_("msvcrt.dll")), _("memset"));
        _GetAsyncKeyState = (_GetAsyncKeyState___)MemUtils::GetExport((DWORD64)MemUtils::ModuleBase(_("user32.dll")), _("GetAsyncKeyState"));

        auto GWorldAddr = GameModuleAddr + (MemUtils::static_resolve_mov(MemUtils::SignatureScan(GameModuleAddr, _("48 8B 1D ? ? ? ? 48 85 DB 74 ? 41 B0")), GameModuleAddr));
        UWorld::Init((UWorld*)GWorldAddr);

        auto GNameAddr = GameModuleAddr + MemUtils::static_resolve_lea(MemUtils::SignatureScan(GameModuleAddr, _("48 8D 3D ? ? ? ? 74 ? 48 8B C7 EB ? 48 8B CF E8 ? ? ? ? C6 05 ? ? ? ? ? 0F 28 45 ? 4C 8D 45 ? 48 8D 55 ? 66 0F 7F 45 ? 48 8B C8 E8 ? ? ? ? 8B 5D ? 85 DB 75 ? 89 5D")), GameModuleAddr); //VirtualizationSystem
        EngineUtils::FName::InitManually((EngineUtils::FNamePool*)GNameAddr);

        auto StaticFindObjectAddr = GameModuleAddr + (MemUtils::static_resolve_call(MemUtils::SignatureScan(GameModuleAddr, _("E8 ? ? ? ? 48 85 C0 0F 85 ? ? ? ? 4C 8B 36")), GameModuleAddr)); //ResolveName
        UObject::Init((UObject*)StaticFindObjectAddr);

        auto GEngineAddr = GameModuleAddr + (MemUtils::static_resolve_mov(MemUtils::SignatureScan(GameModuleAddr, _("48 8B 0D ? ? ? ? 48 8B 89 ? ? ? ? E8 ? ? ? ? 48 85 C0")), GameModuleAddr));
        UEngine::Init((UEngine*)GEngineAddr);

        //SSLBypassAddr = GameModuleAddr + (MemUtils::static_resolve_mov(MemUtils::SignatureScan(GameModuleAddr, _("88 05 ? ? ? ? 48 8D 15 ? ? ? ? 44 88 74 24")), GameModuleAddr)); //r8, aNVerifypeer ; "n.VerifyPeer"

        Objects::Init();
        Hooks::Init();
        UFont::InitFonts();

        flag = true;
    }

    return flag;
}

bool DllMain(uintptr_t hmodule)
{ 
    return InitCheat();
}