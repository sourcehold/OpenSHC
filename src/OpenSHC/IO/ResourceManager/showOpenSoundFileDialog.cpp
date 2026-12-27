#include "../ResourceManager.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472360
    // FUNCTION: STRONGHOLDCRUSADER 0x00472140
    BOOLEnum ResourceManager::showOpenSoundFileDialog()
    {
        this->resetOpenFileNameStruct();
        this->setSoundFileFilter();
        this->openFileNameA.lpstrTitle = s_Select_sound_file_to_import_005a62a0;
        DAT_MouseState.resetMouseButtonStates();
        return GetOpenFileNameA((LPOPENFILENAMEA) & this->openFileNameA) != NULL;
    }

} // namespace IO
} // namespace OpenSHC
