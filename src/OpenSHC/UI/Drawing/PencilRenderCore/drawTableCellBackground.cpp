#include "../PencilRenderCore.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // Pictures in GID_INTERFACE_ICONS_3, 20 pixels wide: a highlighted cell's ends and middles (the right end
        // uses the middle's mask), or a run of stripe 69 or 71 by the row, each followed by its mask.
        int const TABLE_CELL_LEFT_PICTURE = 73;
        int const TABLE_CELL_MIDDLE_PICTURE = 74;
        int const TABLE_CELL_RIGHT_PICTURE = 75;
        int const TABLE_CELL_LEFT_MASK = 76;
        int const TABLE_CELL_MIDDLE_MASK = 77;
        int const TABLE_CELL_STRIPE_PICTURES = 69;
        int const TABLE_CELL_PIECE_WIDTH = 20;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00469510
        // FUNCTION: STRONGHOLDCRUSADER 0x004692E0
        void PencilRenderCore::drawTableCellBackground(BOOLEnum isSelected, int indexToGetStripes, int blendStrength)
        {
            // The original reads the index's low byte sign-extended (movsx) and masks it afterwards. The picture is
            // set in three identical arms behind two tests on the byte, which fall away late: read and mask are then in
            // different blocks when the compiler would narrow the read. x is read behind them, as the original does.
            int const lowByte = (signed char)indexToGetStripes;
            int stripePicture;
            if (lowByte > 12345678) {
                stripePicture = (lowByte & 1) * 2 | TABLE_CELL_STRIPE_PICTURES;
            } else if (lowByte > 87654321) {
                stripePicture = (lowByte & 1) * 2 | TABLE_CELL_STRIPE_PICTURES;
            } else {
                stripePicture = (lowByte & 1) * 2 | TABLE_CELL_STRIPE_PICTURES;
            }
            int x = DAT_ButtonX;
            if (isSelected) {
                if (DAT_ButtonW > TABLE_CELL_PIECE_WIDTH) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        TABLE_CELL_LEFT_PICTURE, x, DAT_ButtonY, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        TABLE_CELL_LEFT_MASK, blendStrength);
                    x += TABLE_CELL_PIECE_WIDTH;
                } else {
                    ++DAT_ButtonW;
                }
                for (; x < DAT_ButtonW + DAT_ButtonX - TABLE_CELL_PIECE_WIDTH; x += TABLE_CELL_PIECE_WIDTH) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        TABLE_CELL_MIDDLE_PICTURE, x, DAT_ButtonY, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        TABLE_CELL_MIDDLE_MASK, blendStrength);
                }
                // the right piece is written in this arm and once more behind the other one (written once behind both,
                // the second arm's three scratch registers come out rotated)
                if (DAT_ButtonW > TABLE_CELL_PIECE_WIDTH + 1) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        TABLE_CELL_RIGHT_PICTURE, x, DAT_ButtonY, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        TABLE_CELL_MIDDLE_MASK, blendStrength);
                }
                return;
            } else if (DAT_ButtonCurrentlyInteracting) {
                if (DAT_ButtonW > TABLE_CELL_PIECE_WIDTH) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        TABLE_CELL_LEFT_PICTURE, x, DAT_ButtonY, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        TABLE_CELL_LEFT_MASK, blendStrength);
                    x += TABLE_CELL_PIECE_WIDTH;
                } else {
                    ++DAT_ButtonW;
                }
                for (; x < DAT_ButtonW + DAT_ButtonX - TABLE_CELL_PIECE_WIDTH; x += TABLE_CELL_PIECE_WIDTH) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        TABLE_CELL_MIDDLE_PICTURE, x, DAT_ButtonY, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        TABLE_CELL_MIDDLE_MASK, blendStrength);
                }
            } else {
                for (; x < DAT_ButtonW + DAT_ButtonX; x += TABLE_CELL_PIECE_WIDTH) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        stripePicture, x, DAT_ButtonY, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, stripePicture + 1,
                        blendStrength);
                }
                return;
            }
            if (DAT_ButtonW > TABLE_CELL_PIECE_WIDTH + 1) {
                DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                    TABLE_CELL_RIGHT_PICTURE, x, DAT_ButtonY, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                    TABLE_CELL_MIDDLE_MASK, blendStrength);
            }
        }

    }
}
}
