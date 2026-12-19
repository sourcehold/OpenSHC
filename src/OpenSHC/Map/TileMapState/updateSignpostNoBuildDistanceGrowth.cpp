#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00511850
    void TileMapState::updateSignpostNoBuildDistanceGrowth()
    {
        if (DAT_GameState.mapAndTime.gameEventRelatedCountdown == 0) {
            return;
        }

        if (DAT_GameState.mapAndTime.gameEventRelatedCountdown == 40) {
            this->lastSignpostDistance = -1;
        }
        DAT_GameState.mapAndTime.gameEventRelatedCountdown -= 1;
        this->setSignpostDistanceForCampaignMission();
        int signpostDistance = ((40 - DAT_GameState.mapAndTime.gameEventRelatedCountdown)
                                   * DAT_GameState.mapAndTime.signpostNoBuildDistance)
            / 40;
        if (signpostDistance == this->lastSignpostDistance) {
            return;
        }

        this->lastSignpostDistance = signpostDistance;
        DAT_PathFindingState.clearStructuresAroundSignposts(signpostDistance);
    }

}
}
