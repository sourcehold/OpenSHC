#include "../GreatestLord.func.hpp"

#include "OpenSHC/Audio/SFX.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/GreatestLordTableSort.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_GreatestLordDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace GreatestLord {

            // FUNCTION: STRONGHOLDCRUSADER 0x004AE0F0
            void MenuModalRenderFunction_GreatestLord(int x, int y, int width, int height)
            {
                struct RankEntry {
                    int player;
                    int value;
                    int tieBreaker;
                };

                int const textX = x + 58;
                BOOL isDead[10];
                int ranking[10];
                for (int i = 0; i < countof(ranking); ++i) {
                    ranking[i] = 0;
                }
                for (int i = 0; i < countof(isDead); ++i) {
                    isDead[i] = FALSE;
                }
                int const frameHeight = height - 96;
                int const frameWidth = width - 48;
                for (int row = 0; row < frameHeight; row += 24) {
                    int frame;
                    if (row == 0) {
                        frame = 1;
                    } else if (row == frameHeight - 24) {
                        frame = 13;
                    } else {
                        frame = 7;
                    }
                    for (int column = 0; column < frameWidth; column += 24) {
                        int image = frame;
                        if (column != 0) {
                            if (column == frameWidth - 24) {
                                image = frame + 2;
                            } else if (frame == 7) {
                                continue;
                            } else {
                                image = frame + 1;
                            }
                        }
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, image,
                            column + x + 24, row + y + 24, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, image + 3, 0);
                    }
                }
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawBlendedBlackBox,
                    DAT_PencilRenderCore::ptr)(x + 48, y + 48, x + frameWidth - 1, y + frameHeight - 1, 20);
                RankEntry entries[10];
                for (int i = 0; i < countof(entries); ++i) {
                    entries[i].player = 0;
                }
                // count is stepped as soon as the entry is taken (stepped at the end, the three loops keep a single
                // entry pointer in memory and lose ~6 points)
                // a player without a lord counts as dead only once the game has run 200 ticks past section1127 (the
                // start tick: loadMap and LaunchSkirmishGame set it, every reader compares mapTimeInTicks with it)
                int count;
                if (DAT_GreatestLordDefinedData::instance.tableSortBy == OpenSHC::UI::Enums::GLTS_BY_GOLD) {
                    count = 0;
                    for (int player = 1; player < countof(DAT_GameSynchronyState::instance.finalResults.active);
                        ++player) {
                        if (DAT_GameSynchronyState::instance.finalResults.active[player] == 0) {
                            continue;
                        }
                        RankEntry& entry = entries[count];
                        ++count;
                        entry.player = player;
                        if (MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::getAliveLordForPlayer,
                                DAT_UnitsState::ptr)(player)
                                == 0
                            && (int)DAT_GameCore::instance.mapTimeInTicks
                                > (int)DAT_GameCore::instance.section1127 + 200) {
                            isDead[player] = TRUE;
                            entry.value = 0;
                            entry.tieBreaker = 0;
                        } else {
                            // gold first, the army breaks ties
                            entry.value = DAT_GameState::instance.playerDataArray[player]
                                              .currentResources[OpenSHC::Game::Resources::RT_GOLD];
                            if (entry.value < 0) {
                                entry.value = 0;
                            }
                            entry.tieBreaker = DAT_GameState::instance.playerDataArray[player].armySize;
                        }
                    }
                }
                if (DAT_GreatestLordDefinedData::instance.tableSortBy == OpenSHC::UI::Enums::GLTS_BY_ARMY_SIZE) {
                    count = 0;
                    for (int player = 1; player < countof(DAT_GameSynchronyState::instance.finalResults.active);
                        ++player) {
                        if (DAT_GameSynchronyState::instance.finalResults.active[player] == 0) {
                            continue;
                        }
                        RankEntry& entry = entries[count];
                        ++count;
                        entry.player = player;
                        if (MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::getAliveLordForPlayer,
                                DAT_UnitsState::ptr)(player)
                                == 0
                            && (int)DAT_GameCore::instance.mapTimeInTicks
                                > (int)DAT_GameCore::instance.section1127 + 200) {
                            isDead[player] = TRUE;
                            entry.value = 0;
                            entry.tieBreaker = 0;
                        } else {
                            entry.value = DAT_GameState::instance.playerDataArray[player].armySize;
                            entry.tieBreaker = DAT_GameState::instance.playerDataArray[player]
                                                   .currentResources[OpenSHC::Game::Resources::RT_GOLD];
                            if (entry.tieBreaker < 0) {
                                entry.tieBreaker = 0;
                            }
                        }
                    }
                }
                if (DAT_GreatestLordDefinedData::instance.tableSortBy == OpenSHC::UI::Enums::GLTS_BY_SCORE) {
                    count = 0;
                    for (int player = 1; player < countof(DAT_GameSynchronyState::instance.finalResults.active);
                        ++player) {
                        if (DAT_GameSynchronyState::instance.finalResults.active[player] == 0) {
                            continue;
                        }
                        RankEntry& entry = entries[count];
                        ++count;
                        entry.player = player;
                        if (MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::getAliveLordForPlayer,
                                DAT_UnitsState::ptr)(player)
                                == 0
                            && (int)DAT_GameCore::instance.mapTimeInTicks
                                > (int)DAT_GameCore::instance.section1127 + 200) {
                            isDead[player] = TRUE;
                            entry.value = 0;
                        } else {
                            entry.value = MACRO_CALL(OpenSHC::Audio::SFX_Func::ComputePlayerPoints1)(player);
                        }
                        entry.tieBreaker = 0;
                    }
                }
                for (int rank = 0; rank < count; ++rank) {
                    int bestValue;
                    int bestTieBreaker;
                    int best = -1;
                    for (int i = 0; i < count; ++i) {
                        if (entries[i].player == 0) {
                            continue;
                        }
                        if (best == -1
                            || (entries[i].value >= bestValue
                                && (entries[i].value != bestValue || entries[i].tieBreaker > bestTieBreaker))) {
                            bestTieBreaker = entries[i].tieBreaker;
                            bestValue = entries[i].value;
                            best = i;
                        }
                    }
                    if (best < 0) {
                        break;
                    }
                    ranking[rank + 1] = entries[best].player;
                    entries[best].player = 0;
                }
                // ranking[1] is the first place
                int rowY = y + 126;
                for (int rank = 1; rank < 9; ++rank) {
                    if (rank > 1) {
                        rowY += 24;
                    }
                    int const player = ranking[rank];
                    if (player < 1) {
                        break;
                    }
                    BOOL const playerIsDead = isDead[player];
                    int nameOffsetY = 0;
                    if (playerIsDead) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 665, textX - 20, rowY + 2);
                        nameOffsetY = 6;
                    } else if (DAT_GameState::instance.mapAndTime.playerGroupArray[player] > 0) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                            DAT_GameState::instance.mapAndTime.playerGroupArray[player] * 2 + 492, textX - 20,
                            rowY - 2);
                    }
                    DAT_TextManagerObject::instance.field_0x30 = TRUE;
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderMultilineText6Unk,
                        DAT_TextManagerObject::ptr)(DAT_GameSynchronyState::instance.finalResults.names[player], textX,
                        rowY + nameOffsetY, 260,
                        DAT_RenderingDefinedData::instance
                            .ColorArray[DAT_BlendingDefinedData::instance.PlayerSlotUnitColor[player]],
                        0, 18, 0);
                    if (!playerIsDead) {
                        int gold = DAT_GameState::instance.playerDataArray[player]
                                       .currentResources[OpenSHC::Game::Resources::RT_GOLD];
                        if (gold < 0) {
                            gold = 0;
                        }
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(gold, x + 365, rowY, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(DAT_GameState::instance.playerDataArray[player].armySize,
                            x + 495, rowY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                            0);
                    }
                }
                if (DAT_GreatestLordDefinedData::instance.tableSortBy == OpenSHC::UI::Enums::GLTS_BY_GOLD) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MP_RANK, 2),
                        textX, y + 360, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 730,
                        DAT_TextManagerObject::instance.currentXOffset_0x0 + textX + 10, y + 355);
                }
                if (DAT_GreatestLordDefinedData::instance.tableSortBy == OpenSHC::UI::Enums::GLTS_BY_ARMY_SIZE) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MP_RANK, 3),
                        textX, y + 360, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 664,
                        DAT_TextManagerObject::instance.currentXOffset_0x0 + textX + 10, y + 350);
                }
                if (DAT_GreatestLordDefinedData::instance.tableSortBy == OpenSHC::UI::Enums::GLTS_BY_SCORE) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MP_RANK, 1),
                        textX, y + 360, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                }
            }

        }
    }
}
}
