#include "../DecoderState.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046D140
    DecoderState::DecoderState()
    {
        this->implodingType = 0;
        this->implodingTypeSize = 0x1000; // 4096
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    DecoderState::~DecoderState() {}

}
}
