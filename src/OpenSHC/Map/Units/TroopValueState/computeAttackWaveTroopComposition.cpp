#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00519690
        // FUNCTION: STRONGHOLDCRUSADER 0x00519310
        void TroopValueState::computeAttackWaveTroopComposition()
        {
            if (DAT_TroopValueState.attackInfo.attackTribeCount < AWST_VERY_SMALL) {
                DAT_TroopValueState.attackInfo.maxWallScaleTribes = DAT_TroopValueState.attackInfo.spearmenAndMacemen;
                DAT_TroopValueState.attackInfo.maxTownAttackTribes = 1;
                DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 1;
                DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 1;
                DAT_TroopValueState.attackInfo.maxGateAttackTribes = 1;
                DAT_TroopValueState.attackInfo.maxLadderTribes = 0;
                DAT_TroopValueState.attackInfo.maxTunnelerTribes = 0;
                DAT_TroopValueState.attackInfo.maxEngineerTribes = DAT_TroopValueState.attackInfo.engineers;
            } else if (DAT_TroopValueState.attackInfo.attackTribeCount < AWST_SMALL) {
                if (DAT_TroopValueState.attackInfo.spearmenAndMacemen <= 0) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 0;
                } else if (DAT_TroopValueState.attackInfo.spearmenAndMacemen <= 1) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 1;
                } else if (DAT_TroopValueState.attackInfo.spearmenAndMacemen >= 3) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 2;
                } else {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes
                        = DAT_TroopValueState.attackInfo.spearmenAndMacemen - 1;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore != 0) {
                    DAT_TroopValueState.attackInfo.maxTownAttackTribes = 2;
                } else {
                    DAT_TroopValueState.attackInfo.maxTownAttackTribes = 1;
                }
                if (DAT_TroopValueState.attackInfo.spearmenAndMacemen > 4) {
                    DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 3;
                } else {
                    DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 2;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore != 0) {
                    DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 1;
                } else {
                    DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 0;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 0) {
                    DAT_TroopValueState.attackInfo.maxGateAttackTribes = 1;
                } else {
                    DAT_TroopValueState.attackInfo.maxGateAttackTribes = 0;
                }
                DAT_TroopValueState.attackInfo.maxLadderTribes = 2;
                if (DAT_TroopValueState.attackInfo.laddermen <= 2) {
                    DAT_TroopValueState.attackInfo.maxLadderTribes = DAT_TroopValueState.attackInfo.laddermen;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore != 0) {
                    DAT_TroopValueState.attackInfo.maxTunnelerTribes = 1;
                } else {
                    DAT_TroopValueState.attackInfo.maxTunnelerTribes = 0;
                }
                DAT_TroopValueState.attackInfo.maxEngineerTribes = DAT_TroopValueState.attackInfo.engineers;
            } else if (DAT_TroopValueState.attackInfo.attackTribeCount < AWST_MEDIUM) {
                if (DAT_TroopValueState.attackInfo.spearmenAndMacemen <= 0) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 0;
                } else if (DAT_TroopValueState.attackInfo.spearmenAndMacemen <= 1) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 1;
                } else if (DAT_TroopValueState.attackInfo.spearmenAndMacemen >= 4) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 3;
                } else {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes
                        = DAT_TroopValueState.attackInfo.spearmenAndMacemen - 1;
                }
                DAT_TroopValueState.attackInfo.maxLadderTribes = 4;
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 1) {
                    DAT_TroopValueState.attackInfo.maxTownAttackTribes = 3;
                } else {
                    DAT_TroopValueState.attackInfo.maxTownAttackTribes = 2;
                }
                if (DAT_TroopValueState.attackInfo.spearmenAndMacemen > 6) {
                    DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 4;
                } else {
                    DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 3;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 4) {
                    DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 3;
                } else {
                    DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 2;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 0) {
                    DAT_TroopValueState.attackInfo.maxGateAttackTribes = 2;
                } else {
                    DAT_TroopValueState.attackInfo.maxGateAttackTribes = 1;
                }
                if (DAT_TroopValueState.attackInfo.laddermen <= 4) {
                    DAT_TroopValueState.attackInfo.maxLadderTribes = DAT_TroopValueState.attackInfo.laddermen;
                }
                DAT_TroopValueState.attackInfo.maxTunnelerTribes = 1;
                DAT_TroopValueState.attackInfo.maxEngineerTribes = DAT_TroopValueState.attackInfo.engineers;
            } else if (DAT_TroopValueState.attackInfo.attackTribeCount < AWST_LARGE) {
                if (DAT_TroopValueState.attackInfo.spearmenAndMacemen <= 0) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 0;
                } else if (DAT_TroopValueState.attackInfo.spearmenAndMacemen <= 1) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 1;
                } else if (DAT_TroopValueState.attackInfo.spearmenAndMacemen >= 4) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 3;
                } else {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes
                        = DAT_TroopValueState.attackInfo.spearmenAndMacemen - 1;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 4) {
                    DAT_TroopValueState.attackInfo.maxTownAttackTribes = 4;
                } else {
                    DAT_TroopValueState.attackInfo.maxTownAttackTribes = 2;
                }
                if (DAT_TroopValueState.attackInfo.spearmenAndMacemen <= 10) {
                    if (DAT_TroopValueState.attackInfo.spearmenAndMacemen > 5) {
                        DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 4;
                    } else {
                        DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 2;
                    }
                } else {
                    DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 6;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 8) {
                    DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 5;
                } else if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 4) {
                    DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 4;
                } else {
                    DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 2;
                }
                DAT_TroopValueState.attackInfo.maxGateAttackTribes = 2;
                DAT_TroopValueState.attackInfo.maxLadderTribes = 5;
                if (DAT_TroopValueState.attackInfo.laddermen <= 5) {
                    DAT_TroopValueState.attackInfo.maxLadderTribes = DAT_TroopValueState.attackInfo.laddermen;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 4) {
                    DAT_TroopValueState.attackInfo.maxTunnelerTribes = 2;
                } else {
                    DAT_TroopValueState.attackInfo.maxTunnelerTribes = 1;
                }
                DAT_TroopValueState.attackInfo.maxEngineerTribes = DAT_TroopValueState.attackInfo.engineers;
            } else {
                if (DAT_TroopValueState.attackInfo.spearmenAndMacemen <= 0) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 0;
                } else if (DAT_TroopValueState.attackInfo.spearmenAndMacemen <= 1) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 1;
                } else if (DAT_TroopValueState.attackInfo.spearmenAndMacemen >= 5) {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes = 4;
                } else {
                    DAT_TroopValueState.attackInfo.maxWallScaleTribes
                        = DAT_TroopValueState.attackInfo.spearmenAndMacemen - 1;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 5) {
                    DAT_TroopValueState.attackInfo.maxTownAttackTribes = 5;
                } else {
                    DAT_TroopValueState.attackInfo.maxTownAttackTribes = 2;
                }
                if (DAT_TroopValueState.attackInfo.spearmenAndMacemen > 12) {
                    DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 8;
                } else if (DAT_TroopValueState.attackInfo.spearmenAndMacemen > 6) {
                    DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 5;
                } else {
                    DAT_TroopValueState.attackInfo.maxMoatAttackTribes = 3;
                }
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 10) {
                    DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 6;
                } else if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 8) {
                    DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 5;
                } else {
                    DAT_TroopValueState.attackInfo.maxPeopleAttackTribes = 3;
                }
                DAT_TroopValueState.attackInfo.maxLadderTribes = 6;
                if (DAT_TroopValueState.attackInfo.pikemenSwordsmenAndMore > 0) {
                    DAT_TroopValueState.attackInfo.maxGateAttackTribes = 3;
                } else {
                    DAT_TroopValueState.attackInfo.maxGateAttackTribes = 2;
                }
                if (DAT_TroopValueState.attackInfo.laddermen <= 6) {
                    DAT_TroopValueState.attackInfo.maxLadderTribes = DAT_TroopValueState.attackInfo.laddermen;
                }
                DAT_TroopValueState.attackInfo.maxTunnelerTribes = 2;
                DAT_TroopValueState.attackInfo.maxEngineerTribes = DAT_TroopValueState.attackInfo.engineers;
            }
            if (DAT_TroopValueState.attackInfo.assassinTribeCount
                > DAT_TroopValueState.attackInfo.maxTownAttackTribes) {
                DAT_TroopValueState.attackInfo.maxTownAttackTribes = DAT_TroopValueState.attackInfo.assassinTribeCount;
            }
            DAT_TroopValueState.attackInfo.maxLordAttackTribes = AWRL_LORD_ATTACK_TRIBES;
        }

    }
}
}
