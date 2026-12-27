#include "../AICState.func.hpp"

#include "OpenSHC/AI/AITypeA.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D1B00
    // FUNCTION: STRONGHOLDCRUSADER 0x004D18B0
    void AICState::setInitialAIC()
    {
        this->wipeAICMemory();

        this->setAICParametersRat(OpenSHC::AI::AITA_RAT);

        this->setAICParametersSnake(OpenSHC::AI::AITA_SNAKE);

        this->setAICParametersPig(OpenSHC::AI::AITA_PIG);

        this->setAICParametersWolf(OpenSHC::AI::AITA_WOLF);

        this->setAICParametersSaladin(OpenSHC::AI::AITA_SALADIN);

        this->setAICParametersCaliph(OpenSHC::AI::AITA_CALIPH);

        this->setAICParametersSultan(OpenSHC::AI::AITA_SULTAN);

        this->setAICParametersRichard(OpenSHC::AI::AITA_RICHARD);

        this->setAICParametersFrederick(OpenSHC::AI::AITA_FREDERICK);

        this->setAICParametersPhilipp(OpenSHC::AI::AITA_PHILIPP);

        this->setAICParametersWazir(OpenSHC::AI::AITA_WAZIR);

        this->setAICParametersEmir(OpenSHC::AI::AITA_EMIR);

        this->setAICParametersNizar(OpenSHC::AI::AITA_NIZAR);

        this->setAICParametersSheriff(OpenSHC::AI::AITA_SHERIFF);

        this->setAICParametersMarshal(OpenSHC::AI::AITA_MARSHAL);

        this->setAICParametersAbbot(OpenSHC::AI::AITA_ABBOT);
    }

}
}
