#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Game {

    using namespace Map::LogicHelpers;

    // FUNCTION: STRONGHOLDCRUSADER 0x00459A20
    void GameStateStructures::spawnPoisonCloudsAroundBuilding(int buildingID)
    {
        // The decrement sits in each failure branch rather than in the loop header: that is what makes MSVC emit the
        // original's read-modify-write on the stack slot.
        for (int attemptsLeft = 20; attemptsLeft > 0;) {
            uint xPosition
                = SEC_RNG::instance.currentNumber2 % 30 - 15 + DAT_BuildingsState::instance.buildings[buildingID].x;
            uint yPosition = (SEC_RNG::instance.currentNumber2 >> 8) % 30 - 15
                + DAT_BuildingsState::instance.buildings[buildingID].y;
            MACRO_CALL_MEMBER(Random::RNG_Func::nextRandomNumber2, SEC_RNG::ptr)();
            if (xPosition > 399 || yPosition > 399
                || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[yPosition * 400 + xPosition] == 0) {
                attemptsLeft--;
                continue;
            }
            int const tile = DAT_ViewportRenderState::instance.translationMatrix[yPosition].addXgetTile + xPosition;
            if ((DAT_TileMapState::instance.LogicLayer[tile]
                    & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                        | L_CRENEL_VARIATIONUnk | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT))
                != 0) {
                attemptsLeft--;
                continue;
            }
            for (int cloudIndex = SEC_RNG::instance.currentNumber2 % 5 - 2; cloudIndex < 8; ++cloudIndex) {
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, DAT_EntityState::ptr)(0, 0, 0,
                    xPosition * 8, yPosition * 8, DAT_TileMapState::instance.HeightLayer[tile], 0, 0, 0,
                    Map::Entities::ET_COW_POISON_CLOUD, 0);
            }
            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                xPosition, yPosition, DE::SHCDE::FX_FLIES);
            MACRO_CALL_MEMBER(UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                xPosition, yPosition);
            return;
        }
    }

} // namespace Game
} // namespace OpenSHC
