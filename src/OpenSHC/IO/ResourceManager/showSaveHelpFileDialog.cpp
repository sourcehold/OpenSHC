#include "../ResourceManager.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472320
    // FUNCTION: STRONGHOLDCRUSADER 0x00472100
    BOOLEnum ResourceManager::showSaveHelpFileDialog()
    {
#ifdef UNICODE
        // the language versions have no file dialogs
        return FALSE;
#else
        this->resetOpenFileNameStruct();
        this->setHelpFileFilter();
        this->openFileNameA.lpstrTitle = s_Select_help_file_to_save_005a6284;
        DAT_MouseState.resetMouseButtonStates();
        return GetSaveFileNameA((LPOPENFILENAMEA) & this->openFileNameA) != NULL;
#endif
    }

} // namespace IO
} // namespace OpenSHC
