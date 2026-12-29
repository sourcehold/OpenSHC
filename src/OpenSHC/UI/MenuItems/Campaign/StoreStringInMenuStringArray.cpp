// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../Campaign.func.hpp"

#include "OpenSHC/Globals/DAT_ArrayOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_NumberOfStoredMenuStrings.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAAE0
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA750
        void Campaign::StoreStringInMenuStringArray(TCHAR* textToStore)
        {
            int const maxStrings = sizeof(DAT_ArrayOfStoredMenuStrings) / sizeof(DAT_ArrayOfStoredMenuStrings[0]);
            if (DAT_NumberOfStoredMenuStrings >= maxStrings) {
                return;
            }
            if (_tcslen(textToStore) > TCHAR_COUNT(sizeof(DAT_ArrayOfStoredMenuStrings[0])) - 1) {
                return;
            }
            _tcscpy(DAT_ArrayOfStoredMenuStrings[DAT_NumberOfStoredMenuStrings++], textToStore);
        }

    }
}
}
