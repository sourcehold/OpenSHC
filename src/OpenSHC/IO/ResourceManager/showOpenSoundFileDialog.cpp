#include "../ResourceManager.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472360
    // FUNCTION: STRONGHOLDCRUSADER 0x00472140
    BOOLEnum ResourceManager::showOpenSoundFileDialog()
    {
        this->resetOpenFileNameStruct();
        this->setSoundFileFilter();
        this->openFileNameA.lpstrTitle = S_SELECT_SOUND_FILE_TO_IMPORT_005A62A0;
        DAT_MouseState.resetMouseButtonStates();
        return GetOpenFileNameA((LPOPENFILENAMEA) & this->openFileNameA) != NULL;
    }

} // namespace IO
} // namespace OpenSHC
