#include "../FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046A270
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046A270
    FontSizeClass::~FontSizeClass()
    {
        if (this->hgdiobj != NULL) {
            DeleteObject(this->hgdiobj);
        }
    }
#endif

}
}
