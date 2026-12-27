#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044CA10
        // FUNCTION: STRONGHOLDCRUSADER 0x0044C7E0
        TextureRenderCore::~TextureRenderCore()
        {
            if (this->gmProcessedImageData != NULL) {
                OS::_free_base(this->gmProcessedImageData);
            }
            if (this->unknownMemPtr_1_0x80 != NULL) {
                OS::_free_base(this->unknownMemPtr_1_0x80);
            }
            if (this->bitmapBuffer != NULL) {
                OS::_free_base(this->bitmapBuffer);
            }
            if (this->bitmapsFaces_0x94 != NULL) {
                OS::_free_base(this->bitmapsFaces_0x94);
            }
            if (this->gmAndGfxImageDataBuffer != NULL) {
                OS::_free_base(this->gmAndGfxImageDataBuffer);
            }
        }

    }
}
}
