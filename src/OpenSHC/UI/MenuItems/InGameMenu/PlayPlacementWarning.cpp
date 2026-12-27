#include "../InGameMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00438320
        // FUNCTION: STRONGHOLDCRUSADER 0x004380E0
        void InGameMenu::PlayPlacementWarning(BuildingFailReasonEnum reason)
        {
            switch (reason) {
            case Map::Buildings::BFRE_NOT_ADJ_STOCKPILE:
                DAT_SFXState.playWAVSFX(SFX_NeedsToBePlacedAdjacentToStockpile);
                return;
            case Map::Buildings::BFRE_NOT_ADJ_ARMORY:
                DAT_SFXState.playWAVSFX(SFX_NeedsToBePlacedAdjacentToArmory);
                return;
            case Map::Buildings::BFRE_NOT_IRON_ORE:
                DAT_SFXState.playWAVSFX(SFX_IronMineMustBeBuiltOnIronOre);
                return;
            case Map::Buildings::BFRE_NOT_OIL_MARSH:
                DAT_SFXState.playWAVSFX(SFX_PitchrigMustBeBuiltOnOilInTheMarsh);
                return;
            case Map::Buildings::BFRE_NOT_ADJ_GRANARY:
                DAT_SFXState.playWAVSFX(SFX_NeedsToBePlacedAdjacentToGranary);
                return;
            case Map::Buildings::BFRE_MISSING2:
                // "placement_warning21.wav"
                DAT_SFXState.playWAVSFX(s_placement_warning21_wav_005a2650);
                return;
            case Map::Buildings::BFRE_MISSING4:
                // "placement_warning19.wav"
                DAT_SFXState.playWAVSFX(s_placement_warning19_wav_005a2638);
                return;
            case Map::Buildings::BFRE_MUST_BE_PLACED_ON_OASES:
                DAT_SFXState.playWAVSFX(SFX_FarmsMustBePlacedOnOases);
                return;
            case Map::Buildings::BFRE_MISSING5:
                // "placement_warning20.wav"
                DAT_SFXState.playWAVSFX(s_placement_warning20_wav_005a2608);
                return;
            default:
                DAT_SFXState.playWAVSFX(SFX_CantPlaceThatThereMyLord);
            }
        }

    }
}
}
