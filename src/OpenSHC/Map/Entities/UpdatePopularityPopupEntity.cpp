#include "../Entities.func.hpp"

#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402730
    // FUNCTION: STRONGHOLDCRUSADER 0x00402730
    void Entities::UpdatePopularityPopupEntity()
    {
        int const ownerID = DAT_EntityState.entityArray[DAT_CurrentEntityID].owner;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].ticksPerAnimationFrame = 2;
        int const animTick = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame;
        if (DAT_EntityDefinedData.SharedEntityAnimationFrames[animTick] <= 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
            DAT_GameState.playerDataArray[ownerID].popularityPopupCooldown = 70;
        } else {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                = DAT_EntityDefinedData.SharedEntityAnimationFrames[animTick] - 1;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 1;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayGmID = OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2;
        int const displayValue = DAT_EntityState.entityArray[DAT_CurrentEntityID].displayValue;
        if (displayValue < 40) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayGmPictureIndex = 130;
        } else if (displayValue < 60) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayGmPictureIndex = 129;
        } else {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayGmPictureIndex = 128;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayOffsetX = 22;
        short tick = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame;
        if (tick > 16) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayOffsetX = 38 - tick;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayOffsetY = 34;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].displayValueOffsetX = 50;
        tick = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame;
        if (tick > 16) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].displayValueOffsetX = tick + 34;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].displayValueOffsetY = 39;
    }

}
}
