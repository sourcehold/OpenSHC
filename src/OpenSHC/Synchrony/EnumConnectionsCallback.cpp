// disable deprecation warnings for wcscpy
#pragma warning(disable : 4996)

#include "../Synchrony.func.hpp"

#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_IPX.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_MODEM.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_TCPIP.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047D780
    // FUNCTION: STRONGHOLDCRUSADER 0x0047D5B0
    BOOLEnum __stdcall EnumConnectionsCallback(LPCGUID lpguidSP, LPVOID lpConnection, DWORD dwConnectionSize,
        LPCDPNAME lpName, DWORD dwFlags, LPVOID lpContext)
    {
        if (DAT_GameSynchronyState.scrollBarItemCount >= countof(DAT_GameSynchronyState.guids)) {
            return FALSE;
        }
        // TCP/IP, IPX and modem keep the first three slots; any other provider is added after them.
        int slot = DAT_GameSynchronyState.scrollBarItemCount;
        if (OS::isEqualGUID((GUID*)lpguidSP, &GUID_DPSPGUID_TCPIP)) {
            slot = 0;
        } else if (OS::isEqualGUID((GUID*)lpguidSP, &GUID_DPSPGUID_IPX)) {
            slot = 1;
        } else if (OS::isEqualGUID((GUID*)lpguidSP, &GUID_DPSPGUID_MODEM)) {
            slot = 2;
        } else {
            ++DAT_GameSynchronyState.scrollBarItemCount;
        }
        WCHAR* const name = (WCHAR*)OS::_malloc((wcslen(lpName->lpszShortName) + 2) * sizeof(WCHAR));
        DAT_GameSynchronyState.providerNames[slot] = name;
        wcscpy(name, lpName->lpszShortName);
        DAT_GameSynchronyState.guids[slot] = (GUID*)GlobalLock(GlobalAlloc(GHND, sizeof(GUID)));
        if (DAT_GameSynchronyState.guids[slot] != NULL) {
            *DAT_GameSynchronyState.guids[slot] = *lpguidSP;
        }
        return TRUE;
    }

}
}
