#include "../ResourceManager.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"

#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004722E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004720C0
    BOOLEnum ResourceManager::showOpenHelpFileDialog(LPCSTR param_1)
    {
#ifdef UNICODE
        // the language versions have no file dialogs
        return FALSE;
#else
        this->resetOpenFileNameStruct();
        this->setHelpFileFilter();
        this->openFileNameA.lpstrTitle = param_1;
        DAT_MouseState.resetMouseButtonStates();
        return GetOpenFileNameA((LPOPENFILENAMEA) & this->openFileNameA) != NULL;
#endif
    }

} // namespace IO
} // namespace OpenSHC
