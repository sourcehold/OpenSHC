#include "../Synchrony.func.hpp"

// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/GUID_DPAID_Modem.hpp"

namespace OpenSHC {

using WindowsHelper::Enums::BOOLEnum;

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047E330
// FUNCTION: STRONGHOLDCRUSADER 0x0047E160
BOOLEnum __stdcall Synchrony::EnumModemAddressCallback(GUID* guidDataType, DWORD dataSize, char* data, void* context)
{
    char* entry = data;
    if (OS::isEqualGUID(guidDataType, &GUID_DPAID_Modem)) {
        // A for loop with the step in its header compiles differently (95.6%).
        while (strlen(entry) != 0) {
            if (DAT_GameSynchronyState.modemScrollbarCount >= 30) {
                return FALSE;
            }
            DAT_GameSynchronyState.stringPointerArray[DAT_GameSynchronyState.modemScrollbarCount]
                = (char*)OS::_malloc(strlen(entry) + 2);
            strcpy(DAT_GameSynchronyState.stringPointerArray[DAT_GameSynchronyState.modemScrollbarCount], entry);
            DAT_GameSynchronyState.modemScrollbarCount += 1;
            entry += strlen(entry) + 1;
        }
    }
    return TRUE;
}

}
