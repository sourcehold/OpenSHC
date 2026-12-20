#include "../FilePackager.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046D070
    FilePackager::FilePackager()
    {
        this->currentFileVersion = 172;
        this->tempMem = NULL;
        this->isCompressionDisabled = FALSE;
        this->loadAndSaveBarFunc = NULL;
    }

}
}
