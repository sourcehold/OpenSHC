#include "../Entities.func.hpp"

#include "OpenSHC/AI/AIRecruitUnitChoice.hpp"
#include "OpenSHC/AI/AIRecruitUnitChoiceInt.hpp"
#include "OpenSHC/Game/GameMode.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00402900
    void Entities::UpdateFlag_1_2_4_Entity()
    {
        int nextTracker = DAT_EntityState.entityArray[DAT_CurrentEntityID].someTracker;
        int const owner = DAT_EntityState.entityArray[DAT_CurrentEntityID].owner;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset;
        if ((DAT_EntityState.entityArray[DAT_CurrentEntityID].yPosition & 0x1f) >= DAT_LandscapeState.wind.countdown) {
            nextTracker = DAT_LandscapeState.wind.value;
        }
        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
            && DAT_GameSynchronyState.currentPlayerFullIDArray[owner] == -1
            && DAT_GameSynchronyState.currentAIArray[owner] != 0) {
            if (DAT_GameState.playerDataArray[owner].aiBuildingDestroyChoiceTracker != 0) {
                nextTracker = 3;
            } else if (DAT_GameState.playerDataArray[owner].aiNervousActionsTracker != 0) {
                nextTracker = 3;
            } else {
                AI::AIRecruitUnitChoiceInt const recruitChoice
                    = DAT_GameState.playerDataArray[owner].aiRecruitUnitChoiceState;
                nextTracker = 0;
                if (recruitChoice != AI::AIRUC_DEFENSIVE) {
                    nextTracker = (recruitChoice != AI::AIRUC_RAIDING) + 1;
                }
            }
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].unkOne_1 = 3;
        switch (DAT_EntityState.entityArray[DAT_CurrentEntityID].someTracker) {
        case 0: {
            int const frame
                = DAT_EntityDefinedData.FlagAnimationFrames1[DAT_EntityState.entityArray[DAT_CurrentEntityID]
                        .unknownAnimationFrameRelated];
            if (frame <= 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 0;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].someTracker = nextTracker;
            } else {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 += frame - 1;
            }
            break;
        }
        case 1: {
            int const frame
                = DAT_EntityDefinedData.FlagAnimationFrames2[DAT_EntityState.entityArray[DAT_CurrentEntityID]
                        .unknownAnimationFrameRelated];
            if (frame <= 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 0;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].someTracker = nextTracker;
            } else {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 += frame - 1;
            }
            break;
        }
        case 2: {
            int const frame
                = DAT_EntityDefinedData.FlagAnimationFrames3[DAT_EntityState.entityArray[DAT_CurrentEntityID]
                        .unknownAnimationFrameRelated];
            if (frame <= 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 0;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].someTracker = nextTracker;
            } else {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 += frame - 1;
            }
            break;
        }
        case 3: {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].unkOne_1 = 1;
            int const frame
                = DAT_EntityDefinedData.FlagAnimationFrames3[DAT_EntityState.entityArray[DAT_CurrentEntityID]
                        .unknownAnimationFrameRelated];
            if (frame <= 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 0;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].someTracker = nextTracker;
            } else {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 += frame - 1;
            }
            break;
        }
        }
    }

}
}
