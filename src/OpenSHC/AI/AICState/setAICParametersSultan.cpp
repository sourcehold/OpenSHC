#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIC/AITargetChoice.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AIC::AITargetChoice;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C8780
    // FUNCTION: STRONGHOLDCRUSADER 0x004C8530
    void AICState::setAICParametersSultan(int aicIndex)
    {
        this->aics[aicIndex].flagType = 10;
        this->aics[aicIndex].unknown002 = 0;
        this->aics[aicIndex].unknown001 = 0;
        this->aics[aicIndex].unknown003 = 0;
        this->aics[aicIndex].unknown004 = 0;
        this->aics[aicIndex].unknown005 = 0;
        this->aics[aicIndex].criticalPopularity = 5000;
        this->aics[aicIndex].lowestPopularity = 6000;
        this->aics[aicIndex].highestPopularity = 9000;
        this->aics[aicIndex].taxesMin = 1;
        this->aics[aicIndex].taxesMax = 8;
        this->aics[aicIndex].farm1 = 0;
        this->aics[aicIndex].populationPerFarm = 100;
        this->aics[aicIndex].unknown011 = 20;
        this->aics[aicIndex].maxFood = 500;
        this->aics[aicIndex].minimumApples = 20;
        this->aics[aicIndex].minimumCheese = -1;
        this->aics[aicIndex].minimumBread = -1;
        this->aics[aicIndex].minimumWheat = -1;
        this->aics[aicIndex].minimumHop = -1;
        this->aics[aicIndex].tradeAmountFood = 10;
        this->aics[aicIndex].tradeAmountEquipment = 0;
        this->aics[aicIndex].aiRequestDelay = 30;
        this->aics[aicIndex].minimumGoodsRequiredAfterTrade = 0;
        this->aics[aicIndex].doubleRationsFoodThreshold = 0;
        this->aics[aicIndex].maxWood = 30;
        this->aics[aicIndex].maxStone = 20;
        this->aics[aicIndex].maxResourceOther = 10;
        this->aics[aicIndex].maxEquipment = 5;
        this->aics[aicIndex].maxBeer = 20;
        this->aics[aicIndex].maxResourceVariance = 5;
        this->aics[aicIndex].recruitGoldThreshold = 200;
        this->aics[aicIndex].populationPerWoodcutter = 2;
        this->aics[aicIndex].populationPerQuarry = 5;
        this->aics[aicIndex].populationPerIronmine = 0;
        this->aics[aicIndex].populationPerPitchrig = 0;
        this->aics[aicIndex].maxQuarries = 2;
        this->aics[aicIndex].maxIronmines = 1;
        this->aics[aicIndex].maxWoodcutters = 15;
        this->aics[aicIndex].maxPitchrigs = 1;
        this->aics[aicIndex].maxFarms = 6;
        this->aics[aicIndex].buildInterval = 5;
        this->aics[aicIndex].resourceRebuildDelay = 80;
        this->aics[aicIndex].blacksmithSetting = 22;
        this->aics[aicIndex].fletcherSetting = 17;
        this->aics[aicIndex].poleturnerSetting = 19;
        this->aics[aicIndex].sellResource02 = 3;
        this->aics[aicIndex].sellResource03 = 6;
        this->aics[aicIndex].sellResource04 = 7;
        this->aics[aicIndex].sellResource05 = 9;
        this->aics[aicIndex].sellResource06 = 14;
        this->aics[aicIndex].sellResource07 = 16;
        this->aics[aicIndex].sellResource08 = 17;
        this->aics[aicIndex].sellResource09 = 18;
        this->aics[aicIndex].sellResource10 = 19;
        this->aics[aicIndex].sellResource11 = 20;
        this->aics[aicIndex].sellResource12 = 21;
        this->aics[aicIndex].sellResource13 = 22;
        this->aics[aicIndex].sellResource14 = 23;
        this->aics[aicIndex].sellResource15 = 24;
        this->aics[aicIndex].defWallPatrolRallyTime = 10;
        this->aics[aicIndex].defWallPatrolGroups = 2;
        this->aics[aicIndex].defSiegeEngineGoldThreshold = 200;
        this->aics[aicIndex].defSiegeEngineBuildDelay = 20;
        this->aics[aicIndex].unknown072 = 800;
        this->aics[aicIndex].unknown073 = 80;
        this->aics[aicIndex].recruitProbDefStrong = 30;
        this->aics[aicIndex].recruitProbRaidWeak = 10;
        this->aics[aicIndex].recruitProbRaidStrong = 30;
        this->aics[aicIndex].recruitProbAttackDefault = 30;
        this->aics[aicIndex].DefDiggingUnitMax = 2;
        this->aics[aicIndex].OuterPatrolGroupsCount = 1;
        this->aics[aicIndex].OuterPatrolRallyDelay = 10;
        this->aics[aicIndex].RaidUnitsRandom = 10;
        this->aics[aicIndex].recruitProbDefWeak = 70;
        this->aics[aicIndex].recruitProbDefDefault = 50;
        this->aics[aicIndex].recruitProbRaidDefault = 20;
        this->aics[aicIndex].recruitProbAttackWeak = 20;
        this->aics[aicIndex].recruitProbAttackStrong = 40;
        this->aics[aicIndex].RecruitIntervalWeak = 8;
        this->aics[aicIndex].RecruitInterval = 8;
        this->aics[aicIndex].RecruitIntervalStrong = 4;
        this->aics[aicIndex].SortieUnitRangedMin = 0;
        this->aics[aicIndex].SortieUnitRanged = OpenSHC::Map::Units::UT_A_SLINGER;
        this->aics[aicIndex].SortieUnitMeleeMin = 3;
        this->aics[aicIndex].SortieUnitMelee = OpenSHC::Map::Units::UT_A_SWORDSMAN;
        this->aics[aicIndex].DefDiggingUnit = 71;
        this->aics[aicIndex].DefWalls = 40;
        this->aics[aicIndex].DefTotal = 50;
        this->aics[aicIndex].OuterPatrolGroupsMove = 0;
        this->aics[aicIndex].DefUnit1 = 72;
        this->aics[aicIndex].DefUnit2 = 72;
        this->aics[aicIndex].DefUnit3 = 75;
        this->aics[aicIndex].RaidUnitsBase = 20;
        this->aics[aicIndex].RaidUnit1 = 72;
        this->aics[aicIndex].HarassingSiegeEnginesMax = 0;
        this->aics[aicIndex].HarassingSiegeEngine1 = 190;
        this->aics[aicIndex].RaidRetargetDelay = 3;
        this->aics[aicIndex].AttForceBase = 10;
        this->aics[aicIndex].AttForceRandom = 20;
        this->aics[aicIndex].AttForceSupportAllyThreshold = 5;
        this->aics[aicIndex].AttForceRallyPercentage = 30;
        this->aics[aicIndex].AttMovingTribesThreshold = 100;
        this->aics[aicIndex].AttAssaultDelay = 0;
        this->aics[aicIndex].AttUnitPatrolRecommandDelay = 40;
        this->aics[aicIndex].AttCoordinationPreference = 20;
        this->aics[aicIndex].CowThrowInterval = 10000;
        this->aics[aicIndex].SiegeEngine1 = 0;
        this->aics[aicIndex].AttMaxEngineers = 0;
        this->aics[aicIndex].AttDiggingUnit = 0;
        this->aics[aicIndex].AttDiggingUnitMax = 0;
        this->aics[aicIndex].AttMaxAssassins = 0;
        this->aics[aicIndex].AttUnit2 = 0;
        this->aics[aicIndex].AttUnit2Max = 0;
        this->aics[aicIndex].AttMaxLaddermen = 0;
        this->aics[aicIndex].AttMaxTunnelers = 0;
        this->aics[aicIndex].AttUnitPatrol = 0;
        this->aics[aicIndex].AttUnitPatrolMax = 0;
        this->aics[aicIndex].AttUnitPatrolGroupsCount = 0;
        this->aics[aicIndex].AttUnitBackup = 70;
        this->aics[aicIndex].AttUnitBackupMax = 120;
        this->aics[aicIndex].AttUnitBackupGroupsCount = 1;
        this->aics[aicIndex].AttUnitEngageMax = 0;
        this->aics[aicIndex].AttUnitEngage = 0;
        this->aics[aicIndex].AttUnitSiegeDef = 0;
        this->aics[aicIndex].AttUnitSiegeDefMax = 0;
        this->aics[aicIndex].AttUnitSiegeDefGroupsCount = 0;
        this->aics[aicIndex].AttUnitMain1 = 75;
        this->aics[aicIndex].AttMaxDefault = 200;
        this->aics[aicIndex].AttMainGroupsCount = 1;
        this->aics[aicIndex].TargetChoice = OpenSHC::AI::AIC::AITC_CLOSEST;
    }

}
}
