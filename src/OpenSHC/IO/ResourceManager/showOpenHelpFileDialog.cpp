#include "../ResourceManager.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"

#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004722E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004720C0
    BOOLEnum ResourceManager::showOpenHelpFileDialog(LPCSTR param_1)
    {
        this->resetOpenFileNameStruct();
        this->setHelpFileFilter();
        this->openFileNameA.lpstrTitle = param_1;
        DAT_MouseState.resetMouseButtonStates();
        return GetOpenFileNameA((LPOPENFILENAMEA) & this->openFileNameA) != NULL;
    }

} // namespace IO
} // namespace OpenSHC
