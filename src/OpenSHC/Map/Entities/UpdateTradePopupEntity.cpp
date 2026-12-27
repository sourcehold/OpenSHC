#include "../Entities.func.hpp"

#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402820
    // FUNCTION: STRONGHOLDCRUSADER 0x00402820
    void Entities::UpdateTradePopupEntity()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].ticksPerAnimationFrame = 2;
        int const animTick = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame;
        if (DAT_EntityDefinedData.SharedEntityAnimationFrames[animTick] <= 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
        } else {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                = DAT_EntityDefinedData.SharedEntityAnimationFrames[animTick] - 1;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 1;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayGmID = OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayOffsetX = 22;
        short tick = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame;
        if (tick > 16) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayOffsetX = 38 - tick;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayOffsetY = 45
            - DAT_GMImageHeaders
                    .imh[GMFirstPictureIndex[(short)DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayGmID]
                        + (short)DAT_EntityState.entityArray[DAT_CurrentEntityID].overlayGmPictureIndex - 1]
                    .height
                / 2;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].displayValueOffsetX = 50;
        tick = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame;
        if (tick > 16) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].displayValueOffsetX = tick + 34;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].displayValueOffsetY = 39;
    }

}
}
