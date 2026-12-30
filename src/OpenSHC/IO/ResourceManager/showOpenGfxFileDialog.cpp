#include "../ResourceManager.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER 0x00472080
    BOOLEnum ResourceManager::showOpenGfxFileDialog()
    {
#ifdef UNICODE
        // the language versions have no file dialogs
        return FALSE;
#else
        this->resetOpenFileNameStruct();
        this->setGfxFileFilter();
        this->openFileNameA.lpstrTitle = S_SELECT_TGX_FILE_TO_IMPORT_005A6268;
        DAT_MouseState.resetMouseButtonStates();
        return GetOpenFileNameA((LPOPENFILENAMEA) & this->openFileNameA) != NULL;
#endif
    }

} // namespace IO
} // namespace OpenSHC
