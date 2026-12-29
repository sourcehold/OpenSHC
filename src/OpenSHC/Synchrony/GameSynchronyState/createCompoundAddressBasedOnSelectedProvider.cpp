// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"

#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/GUID_DPAID_INet.hpp"
#include "OpenSHC/Globals/GUID_DPAID_Modem.hpp"
#include "OpenSHC/Globals/GUID_DPAID_Phone.hpp"
#include "OpenSHC/Globals/GUID_DPAID_ServiceProvider.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_IPX.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_MODEM.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_TCPIP.hpp"

#include <stdlib.h>
#include <string.h>

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047D870
    // FUNCTION: STRONGHOLDCRUSADER 0x0047D6A0
    int GameSynchronyState::createCompoundAddressBasedOnSelectedProvider(
        LPVOID* pCompoundAddress, SIZE_T* compoundAddressSize)
    {
        DWORD size = 0;
        GUID provider;
        this->getGUIDForSelectedProvider(&provider);
        DPCOMPOUNDADDRESSELEMENT elements[3];
        char texts[3][200];
        // At function scope: elements[2] points at it until CreateCompoundAddress has read it.
        DWORD port;
        DWORD elementCount;
        if (OS::isEqualGUID(&provider, &GUID_DPSPGUID_MODEM)) {
            // Modem: the selected modem, if any, and the phone number.
            elements[0].guidDataType = GUID_DPAID_ServiceProvider;
            elements[0].dwDataSize = sizeof(GUID);
            elements[0].lpData = (LPVOID)&GUID_DPSPGUID_MODEM;
            elementCount = 1;
            strcpy(texts[0], this->stringPointerArray[this->modemScrollbarIndex + this->modemScrollBarOffset]);
            // The original measures the name again for the element's size.
            if (strlen(texts[0]) > 0) {
                elements[1].guidDataType = GUID_DPAID_Modem;
                elements[1].dwDataSize = strlen(texts[0]) + 1;
                elements[1].lpData = texts[0];
                elementCount = 2;
            }
#ifdef UNICODE
            DAT_WideCharMultiByteState.wideCharToMultiByteComplete(
                texts[1], DAT_UserTextHandlerState.getTextArrayPointer(7));
#else
            strcpy(texts[1], DAT_UserTextHandlerState.getTextArrayPointer(7));
#endif
            elements[elementCount].guidDataType = GUID_DPAID_Phone;
            elements[elementCount].dwDataSize = strlen(texts[1]) + 1;
            elements[elementCount].lpData = texts[1];
            ++elementCount;
        } else if (OS::isEqualGUID(&provider, &GUID_DPSPGUID_TCPIP)) {
            // TCP/IP: the address and, when one is given, the port.
            elements[0].guidDataType = GUID_DPAID_ServiceProvider;
            elements[0].dwDataSize = sizeof(GUID);
            elements[0].lpData = (LPVOID)&GUID_DPSPGUID_TCPIP;
#ifdef UNICODE
            DAT_WideCharMultiByteState.wideCharToMultiByteComplete(
                texts[2], DAT_UserTextHandlerState.getTextArrayPointer(5));
#else
            strcpy(texts[2], DAT_UserTextHandlerState.getTextArrayPointer(5));
#endif
            elements[1].guidDataType = GUID_DPAID_INet;
            elements[1].dwDataSize = strlen(texts[2]) + 1;
            elements[1].lpData = texts[2];
            elementCount = 2;
            // Match-driven: two tests that fall away (three identical arms); extra uses at register colouring
            if ((int)pCompoundAddress > 12345678) {
                port = (WORD)_ttoi(DAT_UserTextHandlerState.getTextArrayPointer(6));
            } else if ((int)pCompoundAddress > 87654321) {
                port = (WORD)_ttoi(DAT_UserTextHandlerState.getTextArrayPointer(6));
            } else {
                port = (WORD)_ttoi(DAT_UserTextHandlerState.getTextArrayPointer(6));
            }
            if ((WORD)port > 0) {
                // fixme: the original never sets the port element's GUID (DPAID_INetPort).
                elements[2].dwDataSize = sizeof(WORD);
                elements[2].lpData = &port;
                elementCount = 3;
            }
        } else if (OS::isEqualGUID(&provider, &GUID_DPSPGUID_IPX)) {
            elements[0].guidDataType = GUID_DPAID_ServiceProvider;
            elements[0].dwDataSize = sizeof(GUID);
            elements[0].lpData = (LPVOID)&GUID_DPSPGUID_IPX;
            elementCount = 1;
        } else {
            elements[0].guidDataType = GUID_DPAID_ServiceProvider;
            elements[0].dwDataSize = sizeof(GUID);
            elements[0].lpData = &provider;
            elementCount = 1;
        }
        HRESULT result = this->DPLAYX_LOBBY->CreateCompoundAddress(elements, elementCount, NULL, &size);
        if (result != DPERR_BUFFERTOOSMALL) {
            return result;
        }
        void* const address = GlobalLock(GlobalAlloc(GHND, size));
        if (address == NULL) {
            return DPERR_NOMEMORY;
        }
        result = this->DPLAYX_LOBBY->CreateCompoundAddress(elements, elementCount, address, &size);
        if (FAILED(result)) {
            GlobalUnlock(GlobalHandle(address));
            GlobalFree(GlobalHandle(address));
            return result;
        }
        *pCompoundAddress = address;
        *compoundAddressSize = size;
        return DP_OK;
    }

}
}
