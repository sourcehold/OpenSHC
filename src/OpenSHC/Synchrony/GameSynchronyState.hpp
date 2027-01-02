/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Synchrony/GameSynchronyState.hpp'
*/

#pragma once

#include "OpenSHC/Game/GameModeInt.hpp"
#include "OpenSHC/Game/Skirmish/SkirmishStatistics.hpp"
#include "OpenSHC/Synchrony/GameCommand.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandSchedulingInt.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/Synchrony/HashContainer.hpp"
#include "OpenSHC/Synchrony/HashDataContainer.hpp"
#include "OpenSHC/Synchrony/Networking/ChatEvent.hpp"
#include "OpenSHC/Synchrony/Networking/ConnectionLagInfo.hpp"
#include "OpenSHC/Synchrony/Networking/PacketUnion.hpp"
#include "OpenSHC/Synchrony/Sync/SplinterTypeInt.hpp"
#include "OpenSHC/UI/Enums/MenuModalTypeInt.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
#include "WinSock.h"
#include "basetsd.h"
#include "crtdefs.h"
#include "dplay.h"
#include "dplobby.h"
#include "guiddef.h"
#include "mbstring.h"
#include "winnt.h"

namespace OpenSHC {
namespace Synchrony {

    using OpenSHC::Game::GameModeInt;
    using OpenSHC::Game::Skirmish::SkirmishStatistics;
    using OpenSHC::Synchrony::GameCommand;
    using OpenSHC::Synchrony::GameCommandParameterLocation;
    using OpenSHC::Synchrony::GameCommandParameterReadWrite;
    using OpenSHC::Synchrony::GameCommandSchedulingInt;
    using OpenSHC::Synchrony::GameCommandType;
    using OpenSHC::Synchrony::HashContainer;
    using OpenSHC::Synchrony::HashDataContainer;
    using OpenSHC::Synchrony::Networking::ChatEvent;
    using OpenSHC::Synchrony::Networking::ConnectionLagInfo;
    using OpenSHC::Synchrony::Networking::PacketUnion;
    using OpenSHC::Synchrony::Sync::SplinterTypeInt;
    using OpenSHC::UI::Enums::MenuModalTypeInt;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

    // SIZE: 0x0010A218 with the original's unit limit (OPENSHC_UNIT_LIMIT_IS_ORIGINAL); the offsets below are that
    // limit's too
    class GameSynchronyState {
    public:
        int scrollBarItemCount; // 0x00000000 length: 4
        int scrollBarItemOffset; // 0x00000004 length: 4
        int selectedProviderIndex; // 0x00000008 length: 4
        GUID* guids[10]; // 0x0000000C length: 40
        LPCWSTR providerNames[10]; // 0x00000034 length: 40
        int modemScrollbarCount; // 0x0000005C length: 4
        int modemScrollBarOffset; // 0x00000060 length: 4
        int modemScrollbarIndex; // 0x00000064 length: 4
        char* stringPointerArray[29]; // 0x00000068 length: 116
        undefined1 padding_0xdc[4]; // 0x000000DC length: 4
        int DPLAY_SessionsCount; // 0x000000E0 length: 4
        int scrollBarIndex; // 0x000000E4 length: 4
        GUID* DPLAY_SessionGUIDs[50]; // 0x000000E8 length: 200
        WCHAR* DPLAY_SessionNames[50]; // 0x000001B0 length: 200
        bool isEnumeratingSessions; // 0x00000278 length: 1
        undefined1 padding_0x279[3]; // 0x00000279 length: 3
        IDirectPlay4* DPLAYX_4A; // 0x0000027C length: 4
        IDirectPlayLobby3* DPLAYX_LOBBY; // 0x00000280 length: 4
        MenuModalTypeInt nextModalDialog; // 0x00000284 length: 4
        int multiplayerJoinStep; // 0x00000288 length: 4
        BOOLEnum useTCPIP; // 0x0000028C length: 4
        char connectTarget[30]; // 0x00000290 length: 30
        undefined1 padding_0x2ae[2]; // 0x000002AE length: 2
        int connectPort; // 0x000002B0 length: 4
        int willHost; // 0x000002B4 length: 4
        char shellExecuteTarget[600]; // 0x000002B8 length: 600
        int gameSpyArcadeAvailable; // 0x00000510 length: 4
        BOOLEnum openOnClose; // 0x00000514 length: 4
        byte connectName[256]; // 0x00000518 length: 256
        GameModeInt currentGameMode; // 0x00000618 length: 4
        GameModeInt currentGameModeCopy_SEC_Section1106; // 0x0000061C length: 4
        byte unused02[104]; // 0x00000620 length: 104
        DPNAME DPLAY_PlayerNameStructure; // 0x00000688 length: 16
        void* DPLAYX_Connection; // 0x00000698 length: 4
        DPID DPLAYX_ReceivedPlayerID; // 0x0000069C length: 4
        DPID DPLAY_ToID; // 0x000006A0 length: 4
        DPID DPLAYX_PlayerHandle; // 0x000006A4 length: 4
        int currentPlayerFullIDArray[9]; // 0x000006A8 length: 36
        int DAT_CurrentPlayerFullIDArray2[9]; // 0x000006CC length: 36
        int isSlotClaimed[9]; // 0x000006F0 length: 36
        int currentAIArray[9]; // 0x00000714 length: 36
        int aiVariationArray[9]; // 0x00000738 length: 36
        int field_0x75c[9]; // 0x0000075C length: 36
        BOOLEnum hasHostAddress[2]; // 0x00000780 length: 8
        IN_ADDR hostAddress[2]; // 0x00000788 length: 8
        BOOLEnum isHost; // 0x00000790 length: 4
        int DAT_HostPlayerSlotID; // 0x00000794 length: 4
        int DAT_HostAnnounced; // 0x00000798 length: 4
        byte field_0x79c[254]; // 0x0000079C length: 254
        WCHAR DPLAYX_SessionName[250]; // 0x0000089A length: 500
        WCHAR DPLAY_PlayerShortName[125]; // 0x00000A8E length: 250
        int packetsReceived; // 0x00000B88 length: 4
        int packetsTransmitted; // 0x00000B8C length: 4
        undefined4 lateCommandPenalty; // 0x00000B90 length: 4
        undefined4 DAT_GameHalted; // 0x00000B94 length: 4
        int syncStatus; // 0x00000B98 length: 4
        undefined4 field_0xb9c; // 0x00000B9C length: 4
        undefined4 field_0xba0; // 0x00000BA0 length: 4
        undefined4 field_0xba4; // 0x00000BA4 length: 4
        int resyncPacketBudget; // 0x00000BA8 length: 4
        undefined4 resyncResumeCategory; // 0x00000BAC length: 4
        undefined4 resyncResumeOuterIndex; // 0x00000BB0 length: 4
        undefined4 resyncResumeInnerIndex; // 0x00000BB4 length: 4
        int syncRelatedStatusArray[9]; // 0x00000BB8 length: 36
        undefined4 resyncTransferTotalSize; // 0x00000BDC length: 4
        undefined4 currentPacketTotalSize; // 0x00000BE0 length: 4
        undefined4 lastAutoSaveTime; // 0x00000BE4 length: 4
        undefined4 syncCheckStartTime; // 0x00000BE8 length: 4
        undefined4 isDesyncDetected; // 0x00000BEC length: 4
        undefined4 field_0xbf0; // 0x00000BF0 length: 4
        SplinterTypeInt splinterType; // 0x00000BF4 length: 4
        int totalSplitDataItems; // 0x00000BF8 length: 4
        int totalSplitChimps; // 0x00000BFC length: 4
        int totalSplitStructures; // 0x00000C00 length: 4
        int totalSplitVeg; // 0x00000C04 length: 4
        int totalSplitTribes; // 0x00000C08 length: 4
        int totalSplitPlayers; // 0x00000C0C length: 4
        int totalSplitElements; // 0x00000C10 length: 4
        int totalSplitLayers; // 0x00000C14 length: 4
        int totalSplitFlies; // 0x00000C18 length: 4
        int totalSplitMoats; // 0x00000C1C length: 4
        int totalSplitTeleports; // 0x00000C20 length: 4
        int totalSplitPitchDitches; // 0x00000C24 length: 4
        int totalSplitZones; // 0x00000C28 length: 4
        undefined1 padding_0xc2c[8]; // 0x00000C2C length: 8
        int firstSplitChimps; // 0x00000C34 length: 4
        int firstSplitStructures; // 0x00000C38 length: 4
        int firstSplitVeg; // 0x00000C3C length: 4
        int firstSplitTribe; // 0x00000C40 length: 4
        int firstSplitPlayer; // 0x00000C44 length: 4
        int firstSplitElement; // 0x00000C48 length: 4
        int firstSplitLayer; // 0x00000C4C length: 4
        int firstSplitFly; // 0x00000C50 length: 4
        int firstSplitMoat; // 0x00000C54 length: 4
        int firstSplitTeleports; // 0x00000C58 length: 4
        int firstSplitPitchDitch; // 0x00000C5C length: 4
        int firstSplitZone; // 0x00000C60 length: 4
        undefined1 padding_0xc64[8]; // 0x00000C64 length: 8
        undefined4 quitGameVoteState; // 0x00000C6C length: 4
        int quitGameVoteArray[9]; // 0x00000C70 length: 36
        int quitGameVoteRequestTime; // 0x00000C94 length: 4
        int announcementReceivedByPlayer[9]; // 0x00000C98 length: 36
        undefined4 isSaveInProgress; // 0x00000CBC length: 4
        undefined4 isAnnouncementPending; // 0x00000CC0 length: 4
        BOOLEnum announcementReceivedBool; // 0x00000CC4 length: 4
        undefined4 announcementReceiveTime; // 0x00000CC8 length: 4
        undefined4 laggingPlayerID; // 0x00000CCC length: 4
        undefined4 lagNotificationTime; // 0x00000CD0 length: 4
        undefined4 lagNotificationCode; // 0x00000CD4 length: 4
        PacketUnion DPLAY_ReceiveData; // 0x00000CD8 length: 61000
        byte DAT_PacketDecodingDestination[61100]; // 0x0000FB20 length: 61100
        PacketUnion DAT_Packet; // 0x0001E9CC length: 61000
        undefined1 syncPacket2Type; // 0x0002D814 length: 1
        undefined3 mapTimeInTicksLower3Bytes; // 0x0002D815 length: 3
        undefined1 syncParamTimeDiff; // 0x0002D818 length: 1
        undefined1 padding_0x2d819[3]; // 0x0002D819 length: 3
        DWORD DPLAY_ReceiveDataSize; // 0x0002D81C length: 4
        undefined4 DAT_CurrentTransmitCommandPacketSize; // 0x0002D820 length: 4
        undefined4 DAT_CurrentGameCommandID; // 0x0002D824 length: 4
        GameCommandSchedulingInt DAT_CommandActionPlan; // 0x0002D828 length: 4
        undefined4 DAT_PlayerIDReceiver; // 0x0002D82C length: 4
        int DAT_CommandSize; // 0x0002D830 length: 4
        byte DAT_GameCommandFixedParameterLocation[OPENSHC_COMMAND_BUFFER_SIZE]; // 0x0002D834 length: 61000
        GameCommand DAT_GameCommandArray[200]; // 0x0003C67C length: 254400
        short DAT_LagIndicatorPerPlayer[9]; // 0x0007A83C length: 18
        undefined1 padding_0x7a84e[2]; // 0x0007A84E length: 2
        int DAT_GameCommandParam0; // 0x0007A850 length: 4
        undefined4 DAT_GameCommandParam1; // 0x0007A854 length: 4
        undefined4 DAT_GameCommandParam2; // 0x0007A858 length: 4
        undefined4 DAT_GameCommandParam3; // 0x0007A85C length: 4
        undefined4 DAT_GameCommandParam4; // 0x0007A860 length: 4
        undefined4 DAT_GameCommandParam5; // 0x0007A864 length: 4
        int commandDelayDecayCounter; // 0x0007A868 length: 4
        int clTimeDiff; // 0x0007A86C length: 4
        int syncRelatedCountdown; // 0x0007A870 length: 4
        int matchTimes[9]; // 0x0007A874 length: 36
        int HASH_HashTotal[9]; // 0x0007A898 length: 36
        int DAT_PlayerMatchTimes[9]; // 0x0007A8BC length: 36
        HashContainer HASH_PartialHashPerPlayer; // 0x0007A8E0 length: 432
        int DAT_MultiplayerGameVersions[9]; // 0x0007AA90 length: 36
        BOOLEnum isIncludedPlayer[9]; // 0x0007AAB4 length: 36
        BOOLEnum gameVersionsMatch; // 0x0007AAD8 length: 4
        byte sharedDesyncFlags[14]; // 0x0007AADC length: 14
        undefined1 padding_0x7aaea[2]; // 0x0007AAEA length: 2
        ConnectionLagInfo connectionLagInfoArray[9]; // 0x0007AAEC length: 324
        undefined1 syncPacketType; // 0x0007AC30 length: 1
        undefined1 syncPacketPingCounter; // 0x0007AC31 length: 1
        undefined1 pingCounter; // 0x0007AC32 length: 1
        undefined1 padding_0x7ac33[1]; // 0x0007AC33 length: 1
        int historicalLagInfoPerPlayer[9][100][2]; // 0x0007AC34 length: 7200
        int latencyHistoryIndex; // 0x0007C854 length: 4
        int latencyHistoryLength; // 0x0007C858 length: 4
        int HASH_Units[9][OPENSHC_MAX_UNITS]; // 0x0007C85C length: 90000
        int HASH_Buildings[9][2000]; // 0x000927EC length: 72000
        int HASH_Trees[9][2000]; // 0x000A412C length: 72000
        int HASH_Tribes[9][OPENSHC_MAX_TRIBES]; // 0x000B5A6C length: 45000
        int HASH_PlayerDatas[9][9]; // 0x000C0A34 length: 324
        int HASH_Section1023[9][OPENSHC_MAP_AND_TIME_SYNC_PARTS + 2]; // 0x000C0B78 length: 720
        int HASH_Entities[9][OPENSHC_MAX_ENTITIES]; // 0x000C0E48 length: 108000
        HashDataContainer HASH_LogicalTileMap[9]; // 0x000DB428 length: 138240
        int HASH_Moats[9][160]; // 0x000FD028 length: 5760
        int HASH_ClimbData[9][200]; // 0x000FE6A8 length: 7200
        int HASH_PitchDitches[9][40]; // 0x001002C8 length: 1440
        int HASH_Unknown2[9][40]; // 0x00100868 length: 1440
        int HASH_AIVS[9][9]; // 0x00100E08 length: 324
        int HASH_HeatMaps[9][80]; // 0x00100F4C length: 2880
        int resyncStagePerPlayer[9]; // 0x00101A8C length: 36
        int partialHashesReceived[9]; // 0x00101AB0 length: 36
        int relativeTickTime; // 0x00101AD4 length: 4
        // the language versions (UNICODE) keep the chat, the names and the map names wide, which moves everything
        // behind them
        TCHAR receivedChatMessage[250]; // 0x00101AD8 length: 250
        TCHAR DAT_ChatMessageArray[20][250]; // 0x00101BD2 length: 5000
        TCHAR DAT_ChatMessageSubjectPlayerNameArray[20][250]; // 0x00102F5A length: 5000
        TCHAR DAT_ChatMessageObjectPlayerNameArray[20][250]; // 0x001042E2 length: 5000
#ifndef UNICODE
        undefined1 padding_0x10566a[2]; // 0x0010566A length: 2
#endif
        int DAT_ChatMessageArrayIndex; // 0x0010566C length: 4
        int chatMessageRenderIndex; // 0x00105670 length: 4
        int DAT_InsultTextIndex; // 0x00105674 length: 4
        ChatEvent DAT_ChatEventArray[20]; // 0x00105678 length: 320
        TCHAR shortMapName[120]; // 0x001057B8 length: 120
        int skirmishRelated1; // 0x00105830 length: 4
        TCHAR mapName[1000]; // 0x00105834 length: 1000
        TCHAR DAT_PlayerNames[9][250]; // 0x00105C1C length: 2250
        TCHAR playerNames2[9][250]; // 0x001064E6 length: 2250
        int isPlayerReady[9]; // 0x00106DB0 length: 36
        int isSnapshotSlotClaimed[9]; // 0x00106DD4 length: 36
        int isLeavingGame[9]; // 0x00106DF8 length: 36
        int lobbyStateReceived; // 0x00106E1C length: 4
        int skirmishUnknownSetting1[4]; // 0x00106E20 length: 16
        int skirmishStartGold; // 0x00106E30 length: 4
        int skirmishDefaultPopularity; // 0x00106E34 length: 4
        int skirmishGameSpeedLevel; // 0x00106E38 length: 4
        int skirmishGameIntensityType; // 0x00106E3C length: 4
        int skirmishIntensityRelatedArray[20]; // 0x00106E40 length: 80
        undefined4 skirmishGameIntensityType2; // 0x00106E90 length: 4
        int skirmishBalanceRelatedArrayUnk1[10]; // 0x00106E94 length: 40
        byte unused03[40]; // 0x00106EBC length: 40
        int field_0x106ee4; // 0x00106EE4 length: 4
        int skirmishTechLevel; // 0x00106EE8 length: 4
        undefined1 padding_0x106eec[4]; // 0x00106EEC length: 4
        undefined4 skirmishWinCondition; // 0x00106EF0 length: 4
        undefined4 skirmishTroopsCostGold; // 0x00106EF4 length: 4
        // a name's 1001 characters and the alignment of the int behind them, as the class is packed
#ifdef UNICODE
        TCHAR mapNameToReceive[1002]; // 0x00106EF8 length: 1004
#else
        char mapNameToReceive[1004]; // 0x00106EF8 length: 1004
#endif
        undefined4 skirmishCurrentAdvantageBalance; // 0x001072E4 length: 4
        int field_0x1072e8; // 0x001072E8 length: 4
        int field_0x1072ec; // 0x001072EC length: 4
        int chatScrollOffset; // 0x001072F0 length: 4
        BOOLEnum reparseMaps; // 0x001072F4 length: 4
        int mapExistenceAckCountdown; // 0x001072F8 length: 4
        int DAT_MapSelectionScrollOffset; // 0x001072FC length: 4
        int DAT_MapSelectionTotalNumber; // 0x00107300 length: 4
        int DAT_MapSelectionRelativeSelected; // 0x00107304 length: 4
        byte unused04[8]; // 0x00107308 length: 8
        int mapAvailabilityArray[500]; // 0x00107310 length: 2000
        int mapPlayerCountArray[500]; // 0x00107AE0 length: 2000
        int mapBalanceArray[500]; // 0x001082B0 length: 2000
        int mapU4Int0_2Array[500]; // 0x00108A80 length: 2000
        undefined4 lobbyMapSortOrder; // 0x00109250 length: 4
        undefined4 savedMapTimeInTicks; // 0x00109254 length: 4
        undefined4 savedUnitsCRC32Hash; // 0x00109258 length: 4
        undefined1 padding_0x10925c[4]; // 0x0010925C length: 4
        undefined4 farAheadGameSpeed; // 0x00109260 length: 4
        int DAT_ChatMessageReceiverArray[9]; // 0x00109264 length: 36
        undefined4 DAT_ChatTauntOrMessage; // 0x00109288 length: 4
        undefined4 skirmishPoints; // 0x0010928C length: 4
        dword resyncStartTime; // 0x00109290 length: 4
        int kickedAtTime; // 0x00109294 length: 4
        undefined4 connectionNoticeShown; // 0x00109298 length: 4
        undefined4 leaveReason; // 0x0010929C length: 4
        int skirmishAutoSaveEveryMinutes; // 0x001092A0 length: 4
        undefined4 timeSkirmishGameStart; // 0x001092A4 length: 4
        int DAT_MapU4Int2_2; // 0x001092A8 length: 4
        undefined4 DAT_HashCountdown; // 0x001092AC length: 4
        BOOLEnum connectionInfoExpanded; // 0x001092B0 length: 4
        undefined4 skirmishStrongWalls; // 0x001092B4 length: 4
        undefined4 skirmishAlliances; // 0x001092B8 length: 4
        undefined4 skirmishNoCowThrowing; // 0x001092BC length: 4
        undefined4 skirmishNoDogs; // 0x001092C0 length: 4
        undefined4 skirmishNoRushSetting; // 0x001092C4 length: 4
        undefined4 skirmishExtremeMode; // 0x001092C8 length: 4
        undefined4 skirmishExtremeMode2; // 0x001092CC length: 4
        int allianceRequestTime[9]; // 0x001092D0 length: 36
        int DAT_ReceivedAIVFileAvailabilityPerAIArray[9][20]; // 0x001092F4 length: 720
#ifdef UNICODE
        OpenSHC::Game::Skirmish::SkirmishStatisticsWide finalResults; // 0x001095C4 length: 1912
#else
        SkirmishStatistics finalResults; // 0x001095C4 length: 1912
#endif
#ifdef UNICODE
        // the statistics with narrow names, for the saved games (SkMasterDataEntry)
        SkirmishStatistics finalResultsMultiByte;
#endif
        TCHAR recentIPAddresses[4][20]; // 0x00109D3C length: 80
        int ipArrayIndex; // 0x00109D8C length: 4
        undefined4 DAT_TwoIfNotHost; // 0x00109D90 length: 4
        undefined4 DAT_MapFileReceivingState; // 0x00109D94 length: 4
        short mapTransferStatePerPlayer[9]; // 0x00109D98 length: 18
        undefined1 padding_0x109daa[2]; // 0x00109DAA length: 2
        int mapSendingFileSize; // 0x00109DAC length: 4
        int mapSendingByteBufferAddress[9]; // 0x00109DB0 length: 36
        FILE* mapSendingFileHandles[9]; // 0x00109DD4 length: 36
        FILE* FILEPTR_ReceivedMapFile; // 0x00109DF8 length: 4
        int mapTransferTicksPerPlayer[9]; // 0x00109DFC length: 36
        int mapSendRequestStatePerPlayer[9]; // 0x00109E20 length: 36
        char DAT_RoundTableOrderArray[9]; // 0x00109E44 length: 9
        char DAT_PlayerGroupArray[9]; // 0x00109E4D length: 9
        byte savedPlayerGroupArray[9]; // 0x00109E56 length: 9
        byte slotActionPending[9]; // 0x00109E5F length: 9
        char playerPositionsArray[8]; // 0x00109E68 length: 8
        undefined4 protocolInvokerPlayerID; // 0x00109E70 length: 4
        int currentPlayerSlotID; // 0x00109E74 length: 4
        undefined4 snapshotPlayerSlotID; // 0x00109E78 length: 4
        undefined4 editorPlacementPlayerID; // 0x00109E7C length: 4
        byte field_0x109e80[9]; // 0x00109E80 length: 9
        undefined1 padding_0x109e89[3]; // 0x00109E89 length: 3
        int field_0x109e8c; // 0x00109E8C length: 4
        undefined1 padding_0x109e90[4]; // 0x00109E90 length: 4
        undefined4 lastCommandReceiveTime; // 0x00109E94 length: 4
        undefined4 minPlayerMapTime; // 0x00109E98 length: 4
        int maxPlayerMapTime; // 0x00109E9C length: 4
        undefined4 localPlayerMapTime; // 0x00109EA0 length: 4
        undefined4 playerMapTimeSpread; // 0x00109EA4 length: 4
        int ticksAheadOfSlowestPlayer; // 0x00109EA8 length: 4
        int ticksBehindFastestPlayer; // 0x00109EAC length: 4
        undefined4 field_0x109eb0; // 0x00109EB0 length: 4
        undefined4 field_0x109eb4; // 0x00109EB4 length: 4
        undefined4 field_0x109eb8; // 0x00109EB8 length: 4
        int field_0x109ebc; // 0x00109EBC length: 4
        int field_0x109ec0; // 0x00109EC0 length: 4
        undefined4 receivedCommandMapTimeInTicks; // 0x00109EC4 length: 4
        undefined1 padding_0x109ec8[4]; // 0x00109EC8 length: 4
        int field_0x109ecc; // 0x00109ECC length: 4
        undefined4 lastPingTime; // 0x00109ED0 length: 4
        undefined4 lastSyncMessageTime; // 0x00109ED4 length: 4
        dword field_0x109ed8; // 0x00109ED8 length: 4
        undefined4 gameCommandID; // 0x00109EDC length: 4
        int DAT_GameCommandArrayIndex; // 0x00109EE0 length: 4
        undefined4 DAT_CommandParameterOffset; // 0x00109EE4 length: 4
        int commandDelay; // 0x00109EE8 length: 4
        int selectedGameCommands[100][2]; // 0x00109EEC length: 800
        int selectedCommandsCount; // 0x0010A20C length: 4
        int DPLAYX_SendAndReceiveREsult; // 0x0010A210 length: 4
        undefined4 DAT_TickCount; // 0x0010A214 length: 4

    private:
        GameSynchronyState(GameSynchronyState const&);
        void operator=(GameSynchronyState const&);

    public:
        ~GameSynchronyState();

        GameSynchronyState();

        BOOLEnum isAIPlayer(int playerID);

        void getGUIDForSelectedProvider(GUID* param_1);

        void setMenuTypeBasedOnDirectPlayGUID();

        int createCompoundAddressBasedOnSelectedProvider(LPVOID* pCompoundAddress, SIZE_T* param_2);

        void setDPlaySessionNameValue();

        int initializeDirectPlayAndCreateOrJoinSession(BOOLEnum join);

        void setSessionDescription();

        void setDirectPlaySessionDescription();

        void fetchSessionGUID(GUID* pGUID);

        void resolveEqualEntries(GUID* pGUID);

        void clearSessionsList();

        void disconnectDPlay();

        void readGameSpyConfig();

        void computeLatencyAdjustmentFromMatchTimes(int param_1);

        int compressPacket(int size, char* src, void* dst);

        void decompressTooLongPacketData(byte* source, byte* destination);

        int countActiveHumanPlayers();

        int countOccupiedPlayerSlots();

        int checkPlayerSetValid();

        int countPlayersInSameTeam(int playerID);

        uint translateMultiplayerIDsIntoPlayerIDs(int multiplayerID);

        int addPlayerToCurrentPlayerArray(int playerFullID);

        void handleUnexpectedDPlayXResult();

        BOOLEnum checkAllPlayersReadyAndCleanupSlots();

        int computeUnitsHash();

        void renderDebugDataSplitInfo(int x, int y, int width, int height);

        void addChatMessageToDisplayList(int subjectPlayerID, int objectPlayerID);

        void clearChatEvents();

        void renderInGameChat(int param_1, int param_2, int param_3);

        void renderChatMessageList(int xPos, int yPos, int param_3);

        void resetGameCommands();

        void clearGameCommandEntry(int gameCommandID);

        int sendLongerDataSuchAsResync(GameCommandType commandCategory);

        void scheduleReceivedCommand(char commandCategory, DWORD dxPlayerHandle, dword time, void* address);

        BOOLEnum selectDueGameCommands();

        int getGameCommandArrayIndex();

        int getPendingGameCommandsCount();

        void serializeOrDeserializeCommandParameter(void* destination, size_t size,
            GameCommandParameterLocation srcSwitch, GameCommandParameterReadWrite destSwitch);

        void checkSkirmishGameDefeat();

        int getLordTypeForPlayer(int playerID);

        void initializeFinalResultsForActivePlayers();

        void invokeDirectPlayEnumConnections();

        void restartDPlaySessionEnumeration(BOOLEnum respectTimeout);

        void createDirectPlayInterfaceModem();

        void setupSkirmishLobby();

        int determineGameTicksToPerform(int currentPlayerSlotID);

        void transmitCommand(byte commandCategory, undefined4 time, char* addressOfFullCommandObjectOrCommandParameters,
            int size, undefined4 idTo);

        void sendMatchTimeSyncPacket(undefined4 syncPacketType2);

        void processSyncPacket(int param_1);

        void sendPingPacket();

        void computeAndSetLatencyInformation();

        void renderDebugDataNetwork(int x, int y, int width, int height);

        void queueCommand(GameCommandType commandType);

        void processWaitingCommands();

        void compareGameVersions();

        void initializeMultiplayerLobby();

        void initMultiplayerLobbyState();

        void queueSynchronizedAutosaveProtocol();

        void sendPeriodicSyncMessages();

        BOOLEnum reorderTeamsAndPositions();

        void checkGameSync();

        void recomputeHashesAndSendResync(int dontSendSyncCommand);

        void checkLagAndSyncStatus();

        void broadcastDesyncResyncCommands();

        void sendPendingResyncCommandsInBudget();

        void advanceSyncStatusAndKickLaggers();

        void checkGameLagStatusAndKickAccordingly();

        void throttledMultiplayerSyncUpdate();

        void removePlayerFromLobby(int playerID);

        void checkMultiplayerLaggingPlayers();

        void receiveAllTransmittedCommands();

        void waitForMultiplayerHost();

        void handleCommandLineArguments(char* arguments);
    };

#ifdef UNICODE
    static_assert_cpp98_obj(
        !OPENSHC_UNIT_LIMIT_IS_ORIGINAL || sizeof(GameSynchronyState) == 1114744, GameSynchronyState);
#else
    static_assert_cpp98_obj(
        !OPENSHC_UNIT_LIMIT_IS_ORIGINAL || sizeof(GameSynchronyState) == 1090072, GameSynchronyState);
#endif

#pragma pack(pop)

} // namespace Synchrony
} // namespace OpenSHC
