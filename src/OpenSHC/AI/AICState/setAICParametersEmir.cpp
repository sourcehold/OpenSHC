#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIC/AITargetChoice.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AIC::AITargetChoice;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C9B50
    // FUNCTION: STRONGHOLDCRUSADER 0x004C9900
    void AICState::setAICParametersEmir(int aicIndex)
    {
        this->aics[aicIndex].flagType = 10;
        this->aics[aicIndex].unknown002 = 0;
        this->aics[aicIndex].unknown001 = 0;
        this->aics[aicIndex].unknown003 = 0;
        this->aics[aicIndex].unknown004 = 1;
        this->aics[aicIndex].unknown005 = 1;
        this->aics[aicIndex].criticalPopularity = 4500;
        this->aics[aicIndex].lowestPopularity = 5000;
        this->aics[aicIndex].highestPopularity = 9000;
        this->aics[aicIndex].taxesMin = 2;
        this->aics[aicIndex].taxesMax = 12;
        this->aics[aicIndex].farm1 = 30;
        this->aics[aicIndex].farm2 = 32;
        this->aics[aicIndex].farm3 = 30;
        this->aics[aicIndex].farm4 = 31;
        this->aics[aicIndex].populationPerFarm = 4;
        this->aics[aicIndex].unknown011 = 10;
        this->aics[aicIndex].maxFood = 80;
        this->aics[aicIndex].minimumApples = 10;
        this->aics[aicIndex].minimumCheese = -1;
        this->aics[aicIndex].minimumBread = -1;
        this->aics[aicIndex].minimumWheat = 2;
        this->aics[aicIndex].minimumHop = 2;
        this->aics[aicIndex].tradeAmountFood = 20;
        this->aics[aicIndex].tradeAmountEquipment = 0;
        this->aics[aicIndex].aiRequestDelay = 12;
        this->aics[aicIndex].minimumGoodsRequiredAfterTrade = 10;
        this->aics[aicIndex].doubleRationsFoodThreshold = 40;
        this->aics[aicIndex].maxWood = 60;
        this->aics[aicIndex].maxStone = 60;
        this->aics[aicIndex].maxResourceOther = 10;
        this->aics[aicIndex].maxEquipment = 4;
        this->aics[aicIndex].maxBeer = 10;
        this->aics[aicIndex].maxResourceVariance = 4;
        this->aics[aicIndex].recruitGoldThreshold = 200;
        this->aics[aicIndex].populationPerWoodcutter = 7;
        this->aics[aicIndex].populationPerQuarry = 6;
        this->aics[aicIndex].populationPerIronmine = 10;
        this->aics[aicIndex].populationPerPitchrig = 0;
        this->aics[aicIndex].maxQuarries = 4;
        this->aics[aicIndex].maxIronmines = 3;
        this->aics[aicIndex].maxWoodcutters = 10;
        this->aics[aicIndex].maxPitchrigs = 1;
        this->aics[aicIndex].maxFarms = 16;
        this->aics[aicIndex].buildInterval = 2;
        this->aics[aicIndex].resourceRebuildDelay = 40;
        this->aics[aicIndex].blacksmithSetting = 22;
        this->aics[aicIndex].fletcherSetting = 17;
        this->aics[aicIndex].poleturnerSetting = 19;
        this->aics[aicIndex].sellResource09 = 18;
        this->aics[aicIndex].sellResource10 = 19;
        this->aics[aicIndex].sellResource11 = 20;
        this->aics[aicIndex].sellResource12 = 21;
        this->aics[aicIndex].sellResource13 = 22;
        this->aics[aicIndex].sellResource14 = 23;
        this->aics[aicIndex].sellResource15 = 24;
        this->aics[aicIndex].defWallPatrolRallyTime = 2;
        this->aics[aicIndex].defWallPatrolGroups = 3;
        this->aics[aicIndex].defSiegeEngineGoldThreshold = 100;
        this->aics[aicIndex].defSiegeEngineBuildDelay = 4;
        this->aics[aicIndex].unknown072 = 200;
        this->aics[aicIndex].unknown073 = 20;
        this->aics[aicIndex].recruitProbDefWeak = 80;
        this->aics[aicIndex].recruitProbDefDefault = 40;
        this->aics[aicIndex].recruitProbDefStrong = 20;
        this->aics[aicIndex].recruitProbRaidWeak = 10;
        this->aics[aicIndex].recruitProbRaidDefault = 20;
        this->aics[aicIndex].recruitProbRaidStrong = 30;
        this->aics[aicIndex].recruitProbAttackWeak = 10;
        this->aics[aicIndex].recruitProbAttackDefault = 40;
        this->aics[aicIndex].recruitProbAttackStrong = 50;
        this->aics[aicIndex].RecruitIntervalWeak = 1;
        this->aics[aicIndex].RecruitInterval = 0;
        this->aics[aicIndex].RecruitIntervalStrong = 0;
        this->aics[aicIndex].SortieUnitRangedMin = 4;
        this->aics[aicIndex].SortieUnitRanged = OpenSHC::Map::Units::UT_A_ARCHER;
        this->aics[aicIndex].SortieUnitMeleeMin = 20;
        this->aics[aicIndex].SortieUnitMelee = OpenSHC::Map::Units::UT_A_SWORDSMAN;
        this->aics[aicIndex].DefDiggingUnitMax = 4;
        this->aics[aicIndex].DefDiggingUnit = 22;
        this->aics[aicIndex].DefWalls = 50;
        this->aics[aicIndex].DefTotal = 50;
        this->aics[aicIndex].OuterPatrolGroupsCount = 1;
        this->aics[aicIndex].OuterPatrolGroupsMove = 1;
        this->aics[aicIndex].OuterPatrolRallyDelay = 2;
        this->aics[aicIndex].DefUnit1 = 22;
        this->aics[aicIndex].DefUnit2 = 70;
        this->aics[aicIndex].RaidUnitsBase = 30;
        this->aics[aicIndex].RaidUnitsRandom = 10;
        this->aics[aicIndex].RaidUnit1 = 75;
        this->aics[aicIndex].HarassingSiegeEnginesMax = 3;
        this->aics[aicIndex].HarassingSiegeEngine1 = 190;
        this->aics[aicIndex].HarassingSiegeEngine2 = 190;
        this->aics[aicIndex].RaidRetargetDelay = 4;
        this->aics[aicIndex].HarassingSiegeEngine3 = 358;
        this->aics[aicIndex].AttForceBase = 30;
        this->aics[aicIndex].AttForceRandom = 10;
        this->aics[aicIndex].AttForceSupportAllyThreshold = 20;
        this->aics[aicIndex].AttForceRallyPercentage = 80;
        this->aics[aicIndex].AttMovingTribesThreshold = 100;
        this->aics[aicIndex].AttAssaultDelay = 0;
        this->aics[aicIndex].AttUnitPatrolRecommandDelay = 5;
        this->aics[aicIndex].AttCoordinationPreference = 80;
        this->aics[aicIndex].CowThrowInterval = 10000;
        this->aics[aicIndex].SiegeEngine1 = 39;
        this->aics[aicIndex].SiegeEngine2 = 39;
        this->aics[aicIndex].SiegeEngine3 = 61;
        this->aics[aicIndex].AttMaxEngineers = 6;
        this->aics[aicIndex].AttDiggingUnit = 22;
        this->aics[aicIndex].AttDiggingUnitMax = 15;
        this->aics[aicIndex].AttMaxAssassins = 0;
        this->aics[aicIndex].AttUnit2 = 0;
        this->aics[aicIndex].AttUnit2Max = 0;
        this->aics[aicIndex].AttMaxLaddermen = 0;
        this->aics[aicIndex].AttMaxTunnelers = 0;
        this->aics[aicIndex].AttUnitPatrol = 0;
        this->aics[aicIndex].AttUnitPatrolMax = 0;
        this->aics[aicIndex].AttUnitPatrolGroupsCount = 0;
        this->aics[aicIndex].AttUnitBackup = 74;
        this->aics[aicIndex].AttUnitBackupMax = 80;
        this->aics[aicIndex].AttUnitBackupGroupsCount = 1;
        this->aics[aicIndex].AttUnitEngageMax = 0;
        this->aics[aicIndex].AttUnitEngage = 0;
        this->aics[aicIndex].AttUnitSiegeDef = 0;
        this->aics[aicIndex].AttUnitSiegeDefMax = 0;
        this->aics[aicIndex].AttUnitSiegeDefGroupsCount = 0;
        this->aics[aicIndex].AttUnitMain1 = 75;
        this->aics[aicIndex].AttMaxDefault = 200;
        this->aics[aicIndex].AttMainGroupsCount = 2;
        this->aics[aicIndex].TargetChoice = OpenSHC::AI::AIC::AITC_GOLD;
    }

}
}
