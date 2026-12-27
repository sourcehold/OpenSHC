#include "../MinimapViewState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Rendering/ColorMode.hpp"

#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B6490
    // FUNCTION: STRONGHOLDCRUSADER 0x004B6320
    void MinimapViewState::convertLoadedMinimapColors()
    {
        // a loaded minimap is a 256-colour RGB555 palette followed by one palette index per tile
        int const tileCount = countof(this->loadedMiniMap) * countof(this->loadedMiniMap[0]);
        ushort palette[256];
        byte* const colorIndices = (byte*)OpenSHC::OS::_malloc(tileCount);
        // the palette copy is inlined, the index copy calls _memcpy, as the original does
        memcpy(palette, this->loadedMiniMap, sizeof(palette));
        OpenSHC::OS::_memcpy(colorIndices, (byte*)this->loadedMiniMap + sizeof(palette), tileCount);
        if (DAT_WindowAndDirectDraw.colorBitMode == OpenSHC::Rendering::RGB_565) {
            for (int i = 0; i < countof(palette); ++i) {
                ushort const color = palette[i];
                palette[i] = (color & ~0x1f) * 2 | color & 0x1f;
            }
        }
        for (int i = 0; i < tileCount; ++i) {
            ((ushort*)this->loadedMiniMap)[i] = palette[colorIndices[i]];
        }
        OpenSHC::OS::_free_base(colorIndices);
    }

}
}
