#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Game {

    using Audio::SFX::SoundEffectID;
    using Map::Units::UnitType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045A070
    // FUNCTION: STRONGHOLDCRUSADER 0x00459E40
    void GameStateStructures::handleActivateTacticalPowers(int playerID, int powerType, int tile)
    {
        int const powerCost = (powerType + 1) * TPWR_COST_PER_LEVEL;
        if (DAT_GameState.playerDataArray[playerID].tacticalPowersBarLevel < powerCost) {
            return;
        }
        switch (powerType) {
        case 2:
        case 3:
        case 4:
        case 6:
        case 13:
        case 16: {
            UnitType unitType = ((UnitType)0);
            int unitCount = TPUC_SPEARMEN_AND_MACEMEN;
            switch (powerType) {
            case 2:
                unitType = Map::Units::UT_E_SPEAR;
                break;
            case 13:
                unitType = Map::Units::UT_E_ARCHER;
                unitCount = TPUC_ARCHERS;
                break;
            case 4:
                unitType = Map::Units::UT_E_MACE;
                break;
            case 16:
                unitType = Map::Units::UT_A_FIRETHROWER;
                unitCount = TPUC_FIRE_THROWERS;
                break;
            case 3:
                unitType = Map::Units::UT_E_ENGINEER;
                unitCount = TPUC_ENGINEERS;
                break;
            case 6:
                unitType = Map::Units::UT_E_KNIGHT;
                unitCount = TPUC_KNIGHTS;
            }
            int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
            dword const tribeID = DAT_TribesState.spawnUnitsAroundLocation(
                (AI::Tribes::AITribeType)1, x, y, playerID, unitType, unitCount);
            if ((int)tribeID > 0) {
                DAT_TribesState.tribes[tribeID].unitStance = Map::Units::Behavior::USE_AGGRESSIVE;
            }
            if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                DAT_SFXState.scheduleSFX(((SoundEffectID)260));
            }
            break;
        }
        case 1:
            DAT_PathFindingState.healUnitsOfPlayerWithinRadius(tile, TPEF_HEAL_RADIUS, playerID, TPEF_HEAL_AMOUNT);
            if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                DAT_SFXState.scheduleSFX(Audio::SFX::SEID_CHAPEL_BELL);
            }
            break;
        case 5:
            DAT_GameState.playerDataArray[playerID].goldDonation
                += SEC_RNG.currentNumber2 % TPEF_GOLD_RANDOM_RANGE + TPEF_GOLD_MINIMUM;
            SEC_RNG.nextRandomNumber2();
            break;
        case 0:
            DAT_PathFindingState.damageEnemyUnitsWithinRadius(
                tile, TPEF_SMALL_STRIKE_RADIUS, playerID, TPEF_SMALL_STRIKE_DAMAGE, 1);
            break;
        case 7:
            DAT_PathFindingState.damageEnemyUnitsWithinRadius(
                tile, TPEF_LARGE_STRIKE_RADIUS, playerID, TPEF_LARGE_STRIKE_DAMAGE, 0);
            if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                DAT_SFXState.scheduleSFX(((SoundEffectID)261));
            }
            break;
        default:
            return;
        }
        DAT_GameState.playerDataArray[playerID].tacticalPowersBarLevel -= powerCost;
    }

}
}
