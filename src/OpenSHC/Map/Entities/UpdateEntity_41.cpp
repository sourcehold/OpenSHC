#include "../Entities.func.hpp"

#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00402730
    void Entities::UpdateEntity_41()
    {
        int const ownerID = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].owner;
        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unkOne_1 = 2;
        int const animTick
            = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated;
        if (DAT_EntityDefinedData::instance.SharedEntityAnimationFrames[animTick] <= 0) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].logicalState
                = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
            DAT_GameState::instance.playerDataArray[ownerID].someCount33 = 70;
        } else {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength
                = DAT_EntityDefinedData::instance.SharedEntityAnimationFrames[animTick] - 1;
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].graphicType2 = 1;
        }
        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].overlayGmID
            = OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2;
        int const displayValue = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].displayValue;
        if (displayValue < 40) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].overlayGmPictureIndex = 130;
        } else if (displayValue < 60) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].overlayGmPictureIndex = 129;
        } else {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].overlayGmPictureIndex = 128;
        }
        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].overlayOffsetX = 22;
        short tick = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated;
        if (tick > 16) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].overlayOffsetX = 38 - tick;
        }
        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].overlayOffsetY = 34;
        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].displayValueOffsetX = 50;
        tick = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated;
        if (tick > 16) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].displayValueOffsetX = tick + 34;
        }
        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].displayValueOffsetY = 39;
    }

}
}
