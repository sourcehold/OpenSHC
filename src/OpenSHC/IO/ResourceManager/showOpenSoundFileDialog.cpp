#include "../ResourceManager.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER 0x00472140
    BOOLEnum ResourceManager::showOpenSoundFileDialog()
    {
#ifdef UNICODE
        // the language versions have no file dialogs
        return FALSE;
#else
        this->resetOpenFileNameStruct();
        this->setSoundFileFilter();
        this->openFileNameA.lpstrTitle = S_SELECT_SOUND_FILE_TO_IMPORT_005A62A0;
        DAT_MouseState.resetMouseButtonStates();
        return GetOpenFileNameA((LPOPENFILENAMEA) & this->openFileNameA) != NULL;
#endif
    }

} // namespace IO
} // namespace OpenSHC
