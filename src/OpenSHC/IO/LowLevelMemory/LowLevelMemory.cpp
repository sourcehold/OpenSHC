#include "../LowLevelMemory.func.hpp"

namespace OpenSHC {
namespace IO {

    // The original folds this empty constructor with every other one into Init::Constructor_Empty (0x00467F50).
    // FUNCTION: STRONGHOLDCRUSADER 0x00467F50 FOLDED
    LowLevelMemory::LowLevelMemory() {}

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    LowLevelMemory::~LowLevelMemory() {}

}
}
