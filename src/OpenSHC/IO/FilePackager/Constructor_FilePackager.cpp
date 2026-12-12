#include "../FilePackager.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046D070
    FilePackager::FilePackager()
    {
        this->packagerMapVersionNumUnk = 172;
        this->tempMem = NULL;
        this->CRASHES_saveUncompressedUnk = FALSE;
        this->loadAndSaveBarFunc = NULL;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    FilePackager::~FilePackager() {}

}
}
