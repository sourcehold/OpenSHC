#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/IO/Enums/BitmapConstants.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Synchrony {

    using OpenSHC::IO::Enums::BC_FACE_HEIGHT;
    using OpenSHC::IO::Enums::BC_FACE_SIZE;
    using OpenSHC::IO::Enums::BC_FACE_WIDTH;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004865D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004863A0
    void Commands::UpdateSkirmishGameMenuFaceBitmap()
    {
        int slot;
        int rowIndex;
        byte rowBytes[BC_FACE_WIDTH * 2];
        // one row of the sender's face: the row's number, the sender's slot and the row's 64 pixels, as their 64 low
        // bytes followed by their 64 high bytes
        DAT_GameSynchronyState.DAT_CommandSize = 136;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            // the row comes from the chosen lord's face
            byte* const row = (byte*)(DAT_TextureRenderCoreObject.bitmapsFaces_0x94
                + (DAT_GameSynchronyState.DAT_GameCommandParam0 + (DAT_GameCore.lordIcon - 2) * BC_FACE_HEIGHT)
                    * BC_FACE_WIDTH);
            for (int pixel = 0; pixel < BC_FACE_WIDTH; ++pixel) {
                rowBytes[pixel] = row[pixel * 2];
                rowBytes[pixel + BC_FACE_WIDTH] = row[pixel * 2 + 1];
            }
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(rowBytes, sizeof(rowBytes),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&rowIndex, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&slot, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (slot < 1 || slot > 8) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(rowBytes, sizeof(rowBytes),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        // the row goes into the slot's face (the players' faces follow the 20 lords' faces; the slots start at 1)
        byte* const row = (byte*)(DAT_TextureRenderCoreObject.bitmapsFaces_0x94
            + (rowIndex + (slot + 19) * BC_FACE_HEIGHT) * BC_FACE_WIDTH);
        for (int pixel = 0; pixel < BC_FACE_WIDTH; ++pixel) {
            row[pixel * 2] = rowBytes[pixel];
            row[pixel * 2 + 1] = rowBytes[pixel + BC_FACE_WIDTH];
        }
        DAT_TextureRenderCoreObject.bitmapFaceSizes[slot + 19] = BC_FACE_SIZE;
    }

}
}
