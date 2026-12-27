#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/SFX.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045CC30
    // FUNCTION: STRONGHOLDCRUSADER 0x0045CA20
    void GameStateStructures::processSingleTimeTick()
    {
        if (this->gameTicksLoadBalancer != 0) {
            if (this->gameTicksLoadBalancer >= 10 && this->gameTicksLoadBalancer < 19) {
                DAT_UnitsState.recomputeTroopValuesForPlayer(this->gameTicksLoadBalancer - 10);
            } else if (this->gameTicksLoadBalancer == 20) {
                // no work scheduled for this tick
            } else if (this->gameTicksLoadBalancer == 25) {
                DAT_LandscapeState.setTreeSpreadInterval();
            } else if (this->gameTicksLoadBalancer == 30) {
                // no work scheduled for this tick
            } else if (this->gameTicksLoadBalancer == 31) {
                this->createStatsPopUpEntities();
            } else if (this->gameTicksLoadBalancer == 34) {
                DAT_TroopValueState.recountTotalTroopValue();
            } else if (this->gameTicksLoadBalancer == 40) {
                DAT_TileMapState.updateMoatCountdownTimers();
            } else if (this->gameTicksLoadBalancer == 50) {
                // no work scheduled for this tick
            } else if (this->gameTicksLoadBalancer >= 60 && this->gameTicksLoadBalancer < 69) {
                DAT_UnitsState.recomputeTroopValuesForPlayer(this->gameTicksLoadBalancer - 60);
            } else if (this->gameTicksLoadBalancer >= 71 && this->gameTicksLoadBalancer < 79) {
                DAT_BuildingsState.updateEnemyBuildings(this->gameTicksLoadBalancer - 70);
            } else if (this->gameTicksLoadBalancer == 80) {
                this->spawnMotherOrChild();
            } else if (this->gameTicksLoadBalancer == 90) {
                // no work scheduled for this tick
            } else if (this->gameTicksLoadBalancer == 93) {
                DAT_TroopValueState.recomputeTotalTroopValueOfTroopsNearKeep();
            } else if (this->gameTicksLoadBalancer == 95) {
                this->processPeasantsForBuildings();
            } else if (this->gameTicksLoadBalancer == 99) {
                this->showPopAndGoldPopup();
            } else if (this->gameTicksLoadBalancer == 100) {
                // no work scheduled for this tick
            } else if (this->gameTicksLoadBalancer >= 100 && this->gameTicksLoadBalancer < 109) {
                DAT_UnitsState.recomputeTroopValuesForPlayer(this->gameTicksLoadBalancer - 100);
            } else if (this->gameTicksLoadBalancer >= 110 && this->gameTicksLoadBalancer < 150) {
                DAT_WildlifeState.updateWildlifeGrid(this->gameTicksLoadBalancer - 110);
            } else if (this->gameTicksLoadBalancer == 150) {
                DAT_WildlifeState.updateWildlife();
            } else if (this->gameTicksLoadBalancer == 151) {
                DAT_WildlifeState.updateSection1034Info();
            } else if (this->gameTicksLoadBalancer == 152) {
                DAT_WildlifeState.updateNofFpoints();
            } else if (this->gameTicksLoadBalancer >= 160 && this->gameTicksLoadBalancer < 169) {
                DAT_UnitsState.recomputeTroopValuesForPlayer(this->gameTicksLoadBalancer - 160);
            } else if (this->gameTicksLoadBalancer == 170) {
                // no work scheduled for this tick
            } else if (this->gameTicksLoadBalancer == 180) {
                this->spawnChicken();
            } else if (this->gameTicksLoadBalancer == 190) {
                this->recountStablesAndHorses();
            }
        }
        if (DAT_GameState.mapAndTime.skirmishNoRushTicks != 0) {
            DAT_GameState.mapAndTime.skirmishNoRushTicks -= 1;
        }
        if (DAT_GameSynchronyState.currentGameMode != GM_SOLITARY
            && DAT_GameSynchronyState.currentGameMode != GM_SKIRMISH_SINGLE_PLAYER) {
            DAT_GameSynchronyState.checkGameSync();
        }
        ++this->gameTicksLoadBalancer;
        if (this->gameTicksLoadBalancer >= 200) {
            this->gameTicksLoadBalancer = 0;
            Audio::SFX::UpdateUnitLossSpeechFeedback();
        }
        if ((int)DAT_GameCore.mapTimeInTicks % 200 == 0 && DAT_GameSynchronyState.currentGameMode != GM_SOLITARY
            && DAT_GameSynchronyState.currentGameMode != GM_SKIRMISH_SINGLE_PLAYER) {
            // check game sync
            DAT_GameSynchronyState.recomputeHashesAndSendResync(0);
        }
        ++this->mapAndTime.totalGameTicks;
        if (DAT_GameCore.gameMode_2 == GM_EDITOR) {
            return;
        }
        if (DAT_GameCore.gameMode_2 == GM_SIEGE_THAT) {
            return;
        }
        if (this->gameTicksLoadBalancer == 0) {
            this->updateDateAndTime(TRUE, this->gameTicksLoadBalancer);
        } else {
            this->updateDateAndTime(FALSE, this->gameTicksLoadBalancer);
        }
        if (this->mapAndTime.weekChanged != 0) {
            DAT_GameSynchronyState.finalResults.tail.tail1.yearEnd = DAT_GameState.mapAndTime.year;
            DAT_GameSynchronyState.finalResults.tail.tail1.monthEnd = DAT_GameState.mapAndTime.month;
            this->updateCrowding();
            this->updateTrader();
            this->updateTaxing();
            this->updateAleRate();
            DAT_BuildingsState.recomputeAllFearFactors();
            this->updateFearFactorProductivity();
        }
        this->updatePopularity();
        this->processPeasantSpawnAndDespawnCycle();
    }

}
}
