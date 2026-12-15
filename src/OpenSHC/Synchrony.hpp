/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Synchrony.hpp'
*/

#pragma once

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
#include "dplay.h"
namespace OpenSHC {
namespace Synchrony {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    BOOLEnum __stdcall EnumConnectionsCallback(LPCGUID lpguidSP, LPVOID lpConnection, DWORD dwConnectionSize,
        LPCDPNAME lpName, DWORD dwFlags, LPVOID lpContext);

    BOOLEnum __stdcall EnumSessionsCallback_addSession_async(
        LPCDPSESSIONDESC2 lpThisSD, LPDWORD lpdwTimeOut, DWORD dwFlags, LPVOID lpContext);

    BOOLEnum __stdcall DirectPlayModemRelated_MemoryAllocationCallback(
        GUID* guidDataType, DWORD dataSize, char* data, void* context);

    void __cdecl VersionUpgradeOldSection1124();

    void __cdecl ProgressBarRelated();

    void __cdecl SyncPlayerGroupArrays();

    void __cdecl LoadSkirmishCampaignData(int missionID);

} // namespace Synchrony
} // namespace OpenSHC
