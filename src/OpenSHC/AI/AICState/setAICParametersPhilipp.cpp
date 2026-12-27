#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIC/AITargetChoice.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AIC::AITargetChoice;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C9370
    // FUNCTION: STRONGHOLDCRUSADER 0x004C9120
    void AICState::setAICParametersPhilipp(int aicIndex)
    {
        this->aics[aicIndex].flagType = 13;
        this->aics[aicIndex].unknown002 = 0;
        this->aics[aicIndex].unknown001 = 0;
        this->aics[aicIndex].unknown003 = 0;
        this->aics[aicIndex].unknown004 = 1;
        this->aics[aicIndex].unknown005 = 1;
        this->aics[aicIndex].criticalPopularity = 4000;
        this->aics[aicIndex].lowestPopularity = 5000;
        this->aics[aicIndex].highestPopularity = 8000;
        this->aics[aicIndex].taxesMin = 2;
        this->aics[aicIndex].taxesMax = 10;
        this->aics[aicIndex].farm1 = 32;
        this->aics[aicIndex].farm2 = 32;
        this->aics[aicIndex].populationPerFarm = 5;
        this->aics[aicIndex].unknown011 = 10;
        this->aics[aicIndex].maxFood = 100;
        this->aics[aicIndex].minimumApples = 10;
        this->aics[aicIndex].minimumCheese = 10;
        this->aics[aicIndex].minimumBread = 10;
        this->aics[aicIndex].minimumWheat = -1;
        this->aics[aicIndex].minimumHop = -1;
        this->aics[aicIndex].tradeAmountFood = 20;
        this->aics[aicIndex].tradeAmountEquipment = 2;
        this->aics[aicIndex].aiRequestDelay = 12;
        this->aics[aicIndex].minimumGoodsRequiredAfterTrade = 10;
        this->aics[aicIndex].doubleRationsFoodThreshold = 50;
        this->aics[aicIndex].maxWood = 60;
        this->aics[aicIndex].maxStone = 60;
        this->aics[aicIndex].maxResourceOther = 15;
        this->aics[aicIndex].maxEquipment = 6;
        this->aics[aicIndex].maxBeer = 10;
        this->aics[aicIndex].maxResourceVariance = 4;
        this->aics[aicIndex].recruitGoldThreshold = 200;
        this->aics[aicIndex].populationPerWoodcutter = 7;
        this->aics[aicIndex].populationPerQuarry = 0;
        this->aics[aicIndex].populationPerIronmine = 7;
        this->aics[aicIndex].populationPerPitchrig = 0;
        this->aics[aicIndex].maxQuarries = 1;
        this->aics[aicIndex].maxIronmines = 3;
        this->aics[aicIndex].maxWoodcutters = 10;
        this->aics[aicIndex].maxPitchrigs = 1;
        this->aics[aicIndex].maxFarms = 8;
        this->aics[aicIndex].buildInterval = 4;
        this->aics[aicIndex].resourceRebuildDelay = 60;
        this->aics[aicIndex].blacksmithSetting = 22;
        this->aics[aicIndex].fletcherSetting = 17;
        this->aics[aicIndex].poleturnerSetting = 19;
        this->aics[aicIndex].sellResource02 = 3;
        this->aics[aicIndex].sellResource04 = 7;
        this->aics[aicIndex].sellResource05 = 9;
        this->aics[aicIndex].sellResource06 = 14;
        this->aics[aicIndex].sellResource07 = 16;
        this->aics[aicIndex].sellResource09 = 18;
        this->aics[aicIndex].sellResource11 = 20;
        this->aics[aicIndex].sellResource12 = 21;
        this->aics[aicIndex].sellResource14 = 23;
        this->aics[aicIndex].defWallPatrolRallyTime = 2;
        this->aics[aicIndex].defWallPatrolGroups = 3;
        this->aics[aicIndex].defSiegeEngineGoldThreshold = 100;
        this->aics[aicIndex].defSiegeEngineBuildDelay = 4;
        this->aics[aicIndex].unknown072 = 200;
        this->aics[aicIndex].unknown073 = 20;
        this->aics[aicIndex].recruitProbDefWeak = 70;
        this->aics[aicIndex].recruitProbDefDefault = 40;
        this->aics[aicIndex].recruitProbDefStrong = 20;
        this->aics[aicIndex].recruitProbRaidWeak = 20;
        this->aics[aicIndex].recruitProbRaidDefault = 40;
        this->aics[aicIndex].recruitProbRaidStrong = 20;
        this->aics[aicIndex].recruitProbAttackWeak = 10;
        this->aics[aicIndex].recruitProbAttackDefault = 20;
        this->aics[aicIndex].recruitProbAttackStrong = 60;
        this->aics[aicIndex].RecruitIntervalWeak = 4;
        this->aics[aicIndex].RecruitInterval = 4;
        this->aics[aicIndex].RecruitIntervalStrong = 4;
        this->aics[aicIndex].SortieUnitRangedMin = 2;
        this->aics[aicIndex].SortieUnitRanged = OpenSHC::Map::Units::UT_E_ARCHER;
        this->aics[aicIndex].SortieUnitMeleeMin = 20;
        this->aics[aicIndex].SortieUnitMelee = OpenSHC::Map::Units::UT_E_SPEAR;
        this->aics[aicIndex].DefDiggingUnitMax = 4;
        this->aics[aicIndex].DefDiggingUnit = 24;
        this->aics[aicIndex].DefWalls = 4;
        this->aics[aicIndex].DefTotal = 20;
        this->aics[aicIndex].OuterPatrolGroupsCount = 4;
        this->aics[aicIndex].OuterPatrolGroupsMove = 1;
        this->aics[aicIndex].OuterPatrolRallyDelay = 2;
        this->aics[aicIndex].DefUnit1 = 28;
        this->aics[aicIndex].DefUnit2 = 22;
        this->aics[aicIndex].RaidUnitsBase = 4;
        this->aics[aicIndex].RaidUnitsRandom = 4;
        this->aics[aicIndex].DefUnit3 = 22;
        this->aics[aicIndex].DefUnit4 = 22;
        this->aics[aicIndex].DefUnit5 = 22;
        this->aics[aicIndex].DefUnit6 = 22;
        this->aics[aicIndex].RaidUnit1 = 28;
        this->aics[aicIndex].HarassingSiegeEnginesMax = 1;
        this->aics[aicIndex].HarassingSiegeEngine1 = 190;
        this->aics[aicIndex].RaidRetargetDelay = 4;
        this->aics[aicIndex].AttForceBase = 10;
        this->aics[aicIndex].AttForceRandom = 20;
        this->aics[aicIndex].AttForceSupportAllyThreshold = 40;
        this->aics[aicIndex].AttForceRallyPercentage = 40;
        this->aics[aicIndex].AttMovingTribesThreshold = 100;
        this->aics[aicIndex].AttAssaultDelay = 0;
        this->aics[aicIndex].AttUnitPatrolRecommandDelay = 5;
        this->aics[aicIndex].AttCoordinationPreference = 70;
        this->aics[aicIndex].CowThrowInterval = 10000;
        this->aics[aicIndex].SiegeEngine1 = 0;
        this->aics[aicIndex].AttMaxEngineers = 0;
        this->aics[aicIndex].AttDiggingUnit = 24;
        this->aics[aicIndex].AttDiggingUnitMax = 60;
        this->aics[aicIndex].AttMaxAssassins = 0;
        this->aics[aicIndex].AttUnit2 = 0;
        this->aics[aicIndex].AttUnit2Max = 24;
        this->aics[aicIndex].AttMaxLaddermen = 0;
        this->aics[aicIndex].AttMaxTunnelers = 0;
        this->aics[aicIndex].AttUnitPatrol = 0;
        this->aics[aicIndex].AttUnitPatrolMax = 0;
        this->aics[aicIndex].AttUnitPatrolGroupsCount = 0;
        this->aics[aicIndex].AttUnitBackup = 0;
        this->aics[aicIndex].AttUnitBackupMax = 0;
        this->aics[aicIndex].AttUnitBackupGroupsCount = 0;
        this->aics[aicIndex].AttUnitEngageMax = 0;
        this->aics[aicIndex].AttUnitEngage = 0;
        this->aics[aicIndex].AttUnitSiegeDef = 0;
        this->aics[aicIndex].AttUnitSiegeDefMax = 0;
        this->aics[aicIndex].AttUnitSiegeDefGroupsCount = 0;
        this->aics[aicIndex].AttUnitMain1 = 24;
        this->aics[aicIndex].AttUnitMain2 = 24;
        this->aics[aicIndex].AttMaxDefault = 200;
        this->aics[aicIndex].AttMainGroupsCount = 2;
        this->aics[aicIndex].TargetChoice = OpenSHC::AI::AIC::AITC_BALANCED;
    }

}
}
