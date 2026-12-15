/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Synchrony.func.hpp'
*/

#pragma once

#include "OpenSHC/Synchrony.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
#include "dplay.h"
namespace OpenSHC {
namespace Synchrony_Func {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    MACRO_FUNCTION_RESOLVER(BOOLEnum(__stdcall*)(LPCGUID lpguidSP, LPVOID lpConnection, DWORD dwConnectionSize,
                                LPCDPNAME lpName, DWORD dwFlags, LPVOID lpContext),
        false, Address::SHC_3BB0A8C1_0x0047D5B0, &OpenSHC::Synchrony::EnumConnectionsCallback)
    EnumConnectionsCallback;

    MACRO_FUNCTION_RESOLVER(
        BOOLEnum(__stdcall*)(LPCDPSESSIONDESC2 lpThisSD, LPDWORD lpdwTimeOut, DWORD dwFlags, LPVOID lpContext), false,
        Address::SHC_3BB0A8C1_0x0047DF40, &OpenSHC::Synchrony::EnumSessionsCallback_addSession_async)
    EnumSessionsCallback_addSession_async;

    MACRO_FUNCTION_RESOLVER(BOOLEnum(__stdcall*)(GUID* guidDataType, DWORD dataSize, char* data, void* context), false,
        Address::SHC_3BB0A8C1_0x0047E160, &OpenSHC::Synchrony::DirectPlayModemRelated_MemoryAllocationCallback)
    DirectPlayModemRelated_MemoryAllocationCallback;

    MACRO_FUNCTION_RESOLVER(
        void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00486AD0, &OpenSHC::Synchrony::VersionUpgradeOldSection1124)
    VersionUpgradeOldSection1124;

    MACRO_FUNCTION_RESOLVER(
        void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00495840, &OpenSHC::Synchrony::ProgressBarRelated)
    ProgressBarRelated;

    MACRO_FUNCTION_RESOLVER(
        void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004AEA10, &OpenSHC::Synchrony::SyncPlayerGroupArrays)
    SyncPlayerGroupArrays;

    MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int missionID), false, Address::SHC_3BB0A8C1_0x004C6B20,
        &OpenSHC::Synchrony::LoadSkirmishCampaignData)
    LoadSkirmishCampaignData;

} // namespace Synchrony_Func
} // namespace OpenSHC
