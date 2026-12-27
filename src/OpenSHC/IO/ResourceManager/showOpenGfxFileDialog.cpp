#include "../ResourceManager.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004722A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00472080
    BOOLEnum ResourceManager::showOpenGfxFileDialog()
    {
        this->resetOpenFileNameStruct();
        this->setGfxFileFilter();
        this->openFileNameA.lpstrTitle = s_Select_TGX_file_to_import_005a6268;
        DAT_MouseState.resetMouseButtonStates();
        return GetOpenFileNameA((LPOPENFILENAMEA) & this->openFileNameA) != NULL;
    }

} // namespace IO
} // namespace OpenSHC
