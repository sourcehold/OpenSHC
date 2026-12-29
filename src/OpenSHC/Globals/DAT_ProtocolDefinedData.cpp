#include "OpenSHC/Globals/DAT_ProtocolDefinedData.hpp"

#include "OpenSHC/Global.hpp"
#include "OpenSHC/Synchrony/Commands.hpp"

namespace OpenSHC {

// The original's initial values, taken from its .data.
__declspec(selectany) __declspec(align(4)) OpenSHC::Synchrony::ProtocolDefinedData DAT_ProtocolDefinedData = {
    { 0 }, // padding_0x0
    { { -5, 2 }, { -7, 3 }, { -10, 4 }, { -15, 5 }, { -24, 6 }, { -40, 10 }, { -100, 20 }, { -200, 30 }, { -500, 50 },
        { -800, 80 }, { -1200, 120 }, { -1000000000, 500 } }, // field_0x4
    { { 5, 9, 1 }, { 15, 8, 2 }, { 20, 7, 3 }, { 25, 6, 4 }, { 30, 5, 5 }, { 35, 4, 6 }, { 40, 3, 7 }, { 45, 2, 8 },
        { 50, 1, 9 }, { 55, 1, 11 }, { 65, 1, 12 }, { 70, 1, 13 }, { 75, 1, 14 }, { 80, 1, 15 }, { 85, 1, 16 },
        { 90, 1, 17 }, { 95, 1, 18 }, { 100, 1, 19 }, { 110, 1, 22 }, { 115, 1, 24 }, { 120, 1, 26 }, { 125, 1, 28 },
        { 130, 1, 30 }, { 135, 1, 32 }, { 140, 1, 34 }, { 145, 1, 36 }, { 150, 1, 38 }, { 155, 1, 45 }, { 165, 1, 50 },
        { 170, 1, 55 }, { 175, 1, 60 }, { 180, 1, 70 }, { 185, 1, 80 }, { 190, 1, 100 }, { 195, 1, 200 },
        { 1000000000, 0, 2000000 } }, // field_0x64
    { 0 }, // padding_0x238
    { 0, "insult1.wav", "insult2.wav", "insult3.wav", "insult4.wav", "insult5.wav", "insult6.wav", "insult7.wav",
        "insult8.wav", "insult9.wav", "insult10.wav", "insult11.wav", "insult12.wav", "insult13.wav", "insult14.wav",
        "insult15.wav", "insult16.wav", "insult17.wav", "insult18.wav", "insult19.wav",
        "insult20.wav" }, // insultWavFiles
    { &OpenSHC::Global::DoNothing, &OpenSHC::Global::DoNothing, &OpenSHC::Synchrony::Commands::InitialAnnounceToHost,
        &OpenSHC::Synchrony::Commands::InitialAnnounceReply, &OpenSHC::Synchrony::Commands::AskForPlayerSlotAssignment,
        &OpenSHC::Synchrony::Commands::AssignPlayerIDToPlayerSlot, &OpenSHC::Synchrony::Commands::HostShareLobbyState,
        &OpenSHC::Synchrony::Commands::AnnounceGameVersion, &OpenSHC::Synchrony::Commands::_REMOVED_COMMAND1_,
        &OpenSHC::Synchrony::Commands::TriggerLobbyPlayerInformationRefresh,
        &OpenSHC::Synchrony::Commands::AnnouncePlayerInformationSuchAsNameLordTypeAndAvailableAIVS,
        &OpenSHC::Synchrony::Commands::ShareGameSeedAndMultiplayerSettingsAndStartGame,
        &OpenSHC::Synchrony::Commands::CommandCheckSync, &OpenSHC::Synchrony::Commands::AnnounceTeamsAndPositions,
        &OpenSHC::Synchrony::Commands::ClickTauntOrChat, &OpenSHC::Synchrony::Commands::ClickNavigateMenuOrEscape,
        &OpenSHC::Synchrony::Commands::MakeUnitSelection, &OpenSHC::Synchrony::Commands::ClickMoveUnit,
        &OpenSHC::Synchrony::Commands::ClickErase, &OpenSHC::Synchrony::Commands::ClickSetLand,
        &OpenSHC::Synchrony::Commands::ClickRaiseLand, &OpenSHC::Synchrony::Commands::ClickSetTerrain,
        &OpenSHC::Synchrony::Commands::ClickHeightEqualize, &OpenSHC::Synchrony::Commands::ClickTerrainHeightMinOrMax,
        &OpenSHC::Synchrony::Commands::ClickCreatePlateau, &OpenSHC::Synchrony::Commands::ClickPlaceWall,
        &OpenSHC::Synchrony::Commands::ClickPlaceRockOrTree, &OpenSHC::Synchrony::Commands::ClickRaiseHillOrMountain,
        &OpenSHC::Synchrony::Commands::ClickPlaceBuilding, &OpenSHC::Synchrony::Commands::ClickDestroyBuilding,
        &OpenSHC::Synchrony::Commands::_REMOVED_COMMAND1_, &OpenSHC::Synchrony::Commands::ClickRecruitUnit,
        &OpenSHC::Synchrony::Commands::_REMOVED_COMMAND1_,
        &OpenSHC::Synchrony::Commands::ClickSetBuildingProductionType, &OpenSHC::Synchrony::Commands::ClickChangeTaxes,
        &OpenSHC::Synchrony::Commands::ClickChangeRations, &OpenSHC::Synchrony::Commands::ClickGiveUnitsInstruction,
        &OpenSHC::Synchrony::Commands::ClickOpenOrCloseDrawbridge, &OpenSHC::Synchrony::Commands::ClickBuyOrSell,
        &OpenSHC::Synchrony::Commands::AutoSaveTriggered, &OpenSHC::Synchrony::Commands::ShareMultiplayerSaveToLoad,
        &OpenSHC::Synchrony::Commands::ClickDestroy, &OpenSHC::Synchrony::Commands::ClickPlaceSiegeTent,
        &OpenSHC::Synchrony::Commands::ClickBuildingSleep, &OpenSHC::Synchrony::Commands::ClickCreateAnimal,
        &OpenSHC::Synchrony::Commands::ClickOpenOrCloseGate, &OpenSHC::Synchrony::Commands::ShareDesyncedHashes,
        &OpenSHC::Synchrony::Commands::CommandChangeMapSelection, &OpenSHC::Synchrony::Commands::CommandLoadMapHeader,
        &OpenSHC::Synchrony::Commands::AcknowledgeMapExistence,
        &OpenSHC::Synchrony::Commands::SubmitMSVMapIndexAndProperties, &OpenSHC::Synchrony::Commands::ShareMSVMapIndex,
        &OpenSHC::Synchrony::Commands::ClickInitOrChangeGameIntensityAndBalance,
        &OpenSHC::Synchrony::Commands::SharePlayerName, &OpenSHC::Synchrony::Commands::ResyncStartCS_CS_Sub,
        &OpenSHC::Synchrony::Commands::ResyncResumeCS, &OpenSHC::Synchrony::Commands::ResyncChimp,
        &OpenSHC::Synchrony::Commands::SendResyncBuilding, &OpenSHC::Synchrony::Commands::SendResyncVeg,
        &OpenSHC::Synchrony::Commands::SendResyncTribe, &OpenSHC::Synchrony::Commands::SendResyncPlayerData,
        &OpenSHC::Synchrony::Commands::SendResyncMapAndTimeState, &OpenSHC::Synchrony::Commands::SendResyncEntity,
        &OpenSHC::Synchrony::Commands::SendResyncCharLayer, &OpenSHC::Synchrony::Commands::ResyncShortLayer,
        &OpenSHC::Synchrony::Commands::SendResyncIntLayer, &OpenSHC::Synchrony::Commands::ReportResyncFinished,
        &OpenSHC::Synchrony::Commands::ResetSyncStatus, &OpenSHC::Synchrony::Commands::ClickRepairTower,
        &OpenSHC::Synchrony::Commands::CommandSpawnEntity, &OpenSHC::Synchrony::Commands::ClickUnitStance,
        &OpenSHC::Synchrony::Commands::ClickExtendRallyPoint, &OpenSHC::Synchrony::Commands::ClickSelectSiegeEngine,
        &OpenSHC::Synchrony::Commands::SelectTribeUnits, &OpenSHC::Synchrony::Commands::ReleaseDogs,
        &OpenSHC::Synchrony::Commands::RemoveTowerSiegeEngine, &OpenSHC::Synchrony::Commands::DestroyWallOrPitch,
        &OpenSHC::Synchrony::Commands::DestroyPlayer, &OpenSHC::Synchrony::Commands::DeselectUnit,
        &OpenSHC::Synchrony::Commands::TriggerRecalculationOfUnitSameTileLinkage,
        &OpenSHC::Synchrony::Commands::ResyncMoat, &OpenSHC::Synchrony::Commands::ResyncTeleClimb,
        &OpenSHC::Synchrony::Commands::ResyncPitch, &OpenSHC::Synchrony::Commands::CommandSwitchTeams,
        &OpenSHC::Synchrony::Commands::ResyncZone, &OpenSHC::Synchrony::Commands::KickPlayer,
        &OpenSHC::Synchrony::Commands::CommandSelectionReplenishAmmo,
        &OpenSHC::Synchrony::Commands::AnnounceResyncBatch, &OpenSHC::Synchrony::Commands::AcknowledgeResyncBatch,
        &OpenSHC::Synchrony::Commands::VoteKick_K_D_B_G_J, &OpenSHC::Synchrony::Commands::SyncPacketSizeAnnouncement,
        &OpenSHC::Synchrony::Commands::SendQuitGameQuestion, &OpenSHC::Synchrony::Commands::ShareQuitGameVote,
        &OpenSHC::Synchrony::Commands::ShareAnnouncementWithHost,
        &OpenSHC::Synchrony::Commands::CloseModalDialogForEveryone,
        &OpenSHC::Synchrony::Commands::VoteKick_SEND_L_E_C_A_F_H_ZAP,
        &OpenSHC::Synchrony::Commands::SharePlayerNameChange,
        &OpenSHC::Synchrony::Commands::ClickRemoveFlagsAndBraziers, &OpenSHC::Synchrony::Commands::NotifyLaggingPlayer,
        &OpenSHC::Synchrony::Commands::ShareLagNotification, &OpenSHC::Synchrony::Commands::ShareGameStatePartialHashes,
        &OpenSHC::Synchrony::Commands::ResyncStatusStart, &OpenSHC::Synchrony::Commands::SetUnitAssemblyPoint,
        &OpenSHC::Synchrony::Commands::ShareMapHashForMapName, &OpenSHC::Synchrony::Commands::StartSendingMapFile,
        &OpenSHC::Synchrony::Commands::StartReceivingMapFile, &OpenSHC::Synchrony::Commands::ShareMapPart,
        &OpenSHC::Synchrony::Commands::AcknowledgeOrCancelMapPart, &OpenSHC::Global::DoNothing,
        &OpenSHC::Global::DoNothing, &OpenSHC::Synchrony::Commands::HostAnnounceRoundTable, &OpenSHC::Global::DoNothing,
        &OpenSHC::Synchrony::Commands::AddAIPlayer, &OpenSHC::Synchrony::Commands::SendPlayerToPlayerRequestOrResponse,
        &OpenSHC::Synchrony::Commands::ResyncVillage, &OpenSHC::Synchrony::Commands::ResyncAIZone,
        &OpenSHC::Synchrony::Commands::ShareAIVHash, &OpenSHC::Synchrony::Commands::UpdateSkirmishGameMenuFaceBitmap,
        &OpenSHC::Synchrony::Commands::HostRemoveAIPlayerBySlotID,
        &OpenSHC::Synchrony::Commands::ActiveTacticalPowers }, // commandFunctions
    { 0, 1, 2, 3, 4, 5, 6, 7, 7, 7, 6, 5, 4, 3, 2, 1, 8, 9, 10, 11, 12, 13, 14, 15, 15, 15, 14, 13, 12, 11, 10,
        9 }, // field_0x474
#ifndef UNICODE
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+$", // field_0x4f4
#endif
};

} // namespace OpenSHC
