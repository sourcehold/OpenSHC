#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::IO::FileResourceType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00454B00
        // FUNCTION: STRONGHOLDCRUSADER 0x004548D0
        BOOLEnum TextureRenderCore::checkGfxResourceExists(char* fileName)
        {
            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_GFX, fileName);
            return DAT_ResourceManager.getCurrentResourceSize() != 0;
        }

    }
}
}
