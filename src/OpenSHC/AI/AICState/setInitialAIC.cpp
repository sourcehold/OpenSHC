#include "../AICState.func.hpp"

#include "OpenSHC/AI/AITypeA.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004D18B0
    void AICState::setInitialAIC()
    {
        this->wipeAICMemory();

        this->setAICParameters_01(OpenSHC::AI::AITA_RAT);

        this->setAICParameters_02(OpenSHC::AI::AITA_SNAKE);

        this->setAICParameters_03(OpenSHC::AI::AITA_PIG);

        this->setAICParameters_04(OpenSHC::AI::AITA_WOLF);

        this->setAICParameters_05(OpenSHC::AI::AITA_SALADIN);

        this->setAICParameters_06(OpenSHC::AI::AITA_CALIPH);

        this->setAICParameters_07(OpenSHC::AI::AITA_SULTAN);

        this->setAICParameters_08(OpenSHC::AI::AITA_RICHARD);

        this->setAICParameters_09(OpenSHC::AI::AITA_FREDERICK);

        this->setAICParameters_10(OpenSHC::AI::AITA_PHILIPP);

        this->setAICParameters_11(OpenSHC::AI::AITA_WAZIR);

        this->setAICParameters_12(OpenSHC::AI::AITA_EMIR);

        this->setAICParameters_13(OpenSHC::AI::AITA_NIZAR);

        this->setAICParameters_14(OpenSHC::AI::AITA_SHERIFF);

        this->setAICParameters_15(OpenSHC::AI::AITA_MARSHAL);

        this->setAICParameters_16(OpenSHC::AI::AITA_ABBOT);
    }

}
}
