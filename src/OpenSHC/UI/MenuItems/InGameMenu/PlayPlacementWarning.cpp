#include "../InGameMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/string-macros.hpp"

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
                DAT_SFXState.playWAVSFX(SFX_NEEDSTOBEPLACEDADJACENTTOSTOCKPILE);
                return;
            case Map::Buildings::BFRE_NOT_ADJ_ARMORY:
                DAT_SFXState.playWAVSFX(SFX_NEEDSTOBEPLACEDADJACENTTOARMORY);
                return;
            case Map::Buildings::BFRE_NOT_IRON_ORE:
                DAT_SFXState.playWAVSFX(SFX_IRONMINEMUSTBEBUILTONIRONORE);
                return;
            case Map::Buildings::BFRE_NOT_OIL_MARSH:
                DAT_SFXState.playWAVSFX(SFX_PITCHRIGMUSTBEBUILTONOILINTHEMARSH);
                return;
            case Map::Buildings::BFRE_NOT_ADJ_GRANARY:
                DAT_SFXState.playWAVSFX(SFX_NEEDSTOBEPLACEDADJACENTTOGRANARY);
                return;
            case Map::Buildings::BFRE_MISSING2:
                // "placement_warning21.wav"
                DAT_SFXState.playWAVSFX(S_PLACEMENT_WARNING21_WAV_005A2650);
                return;
            case Map::Buildings::BFRE_MISSING4:
                // "placement_warning19.wav"
                DAT_SFXState.playWAVSFX(S_PLACEMENT_WARNING19_WAV_005A2638);
                return;
            case Map::Buildings::BFRE_MUST_BE_PLACED_ON_OASES:
                DAT_SFXState.playWAVSFX(SFX_FARMSMUSTBEPLACEDONOASES);
                return;
            case Map::Buildings::BFRE_MISSING5:
                // "placement_warning20.wav"
                DAT_SFXState.playWAVSFX(S_PLACEMENT_WARNING20_WAV_005A2608);
                return;
            default:
                DAT_SFXState.playWAVSFX(SFX_CANTPLACETHATTHEREMYLORD);
            }
        }

    }
}
}
