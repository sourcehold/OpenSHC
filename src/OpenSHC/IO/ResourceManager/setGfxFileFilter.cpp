#include "../ResourceManager.func.hpp"

#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_TextInputDefinedData.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C670
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C450
    void ResourceManager::setGfxFileFilter()
    {
        this->openFileNameA.lpstrFilter = DAT_TextInputDefinedData.tgxFileExtension;
        this->openFileNameA.nFilterIndex = 1;
        this->openFileNameA.lpstrDefExt = DAT_TextInputDefinedData.tgxFileExtension;
        this->openFileNameA.lpstrInitialDir = s_gfx__005a5a1c;
    }

} // namespace IO
} // namespace OpenSHC
