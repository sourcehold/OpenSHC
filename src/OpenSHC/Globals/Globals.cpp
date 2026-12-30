// Defines every global of src/OpenSHC/Globals that is not built with constructor arguments in Global/Init.
// Each header declares its global and carries its GLOBAL marker. __declspec(selectany) gives each global a section of
// its own, which the linker places in the original's address order (cmake/data-order.txt).
// The compiler aligns a large object at 8; __declspec(align(N)) gives the original's alignment where that differs: 4
// for data the original holds as several smaller globals, 8 for the first global of a translation unit. The UNK_Unused_
// arrays are memory between two globals that the original never refers to.

#include "OpenSHC/Globals/BOOLEnum_00b98404.hpp"
#include "OpenSHC/Globals/BOOLEnum_00b98414.hpp"
#include "OpenSHC/Globals/BOOLEnum_00b9870c.hpp"
#include "OpenSHC/Globals/BOOLEnum_00ed279c.hpp"
#include "OpenSHC/Globals/BOOLEnum_00ed313c.hpp"
#include "OpenSHC/Globals/BOOLEnum_00ee0fd0.hpp"
#include "OpenSHC/Globals/BOOLEnum_00ee0fd8.hpp"
#include "OpenSHC/Globals/BOOLEnum_00ee0fe0.hpp"
#include "OpenSHC/Globals/BOOLEnum_02427470.hpp"
#include "OpenSHC/Globals/BOOL_CurrentMenuClickState.hpp"
#include "OpenSHC/Globals/BOOL_RelatedToInitialGranaryAndKeepPlacement.hpp"
#include "OpenSHC/Globals/BOOL_WasInteracting.hpp"
#include "OpenSHC/Globals/CHAR_00eb0e44.hpp"
#include "OpenSHC/Globals/CHAR_ARRAY_00eb0ab0.hpp"
#include "OpenSHC/Globals/CHAR_ARRAY_00eb9ac8.hpp"
#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_BLUE.hpp"
#include "OpenSHC/Globals/COL_BRIGHT_YELLOW.hpp"
#include "OpenSHC/Globals/COL_DARK_CYAN_GREY.hpp"
#include "OpenSHC/Globals/COL_DARK_GRAYISH_GREEN.hpp"
#include "OpenSHC/Globals/COL_DARK_GREEN.hpp"
#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/COL_DARK_RED.hpp"
#include "OpenSHC/Globals/COL_GREYISH_YELLOW.hpp"
#include "OpenSHC/Globals/COL_LIGHT_GREY.hpp"
#include "OpenSHC/Globals/COL_LIME.hpp"
#include "OpenSHC/Globals/COL_MODERATE_GREEN.hpp"
#include "OpenSHC/Globals/COL_RED.hpp"
#include "OpenSHC/Globals/COL_VERY_DARK_GREY.hpp"
#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/COL_VIVID_BLUE.hpp"
#include "OpenSHC/Globals/COL_WHITE.hpp"
#include "OpenSHC/Globals/DAT_00b95b3c.hpp"
#include "OpenSHC/Globals/DAT_00b95b68.hpp"
#include "OpenSHC/Globals/DAT_00b95b6c.hpp"
#include "OpenSHC/Globals/DAT_00b95b70.hpp"
#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_00b960f4.hpp"
#include "OpenSHC/Globals/DAT_00b960f8.hpp"
#include "OpenSHC/Globals/DAT_00b96108.hpp"
#include "OpenSHC/Globals/DAT_00b9610c.hpp"
#include "OpenSHC/Globals/DAT_00b96110.hpp"
#include "OpenSHC/Globals/DAT_00b9841c.hpp"
#include "OpenSHC/Globals/DAT_00b98420.hpp"
#include "OpenSHC/Globals/DAT_00b98424.hpp"
#include "OpenSHC/Globals/DAT_00b98428.hpp"
#include "OpenSHC/Globals/DAT_00b9842c.hpp"
#include "OpenSHC/Globals/DAT_00b98430.hpp"
#include "OpenSHC/Globals/DAT_00b9843c.hpp"
#include "OpenSHC/Globals/DAT_00b98448.hpp"
#include "OpenSHC/Globals/DAT_00b98450.hpp"
#include "OpenSHC/Globals/DAT_00b98454.hpp"
#include "OpenSHC/Globals/DAT_00b9845c.hpp"
#include "OpenSHC/Globals/DAT_00b9869c.hpp"
#include "OpenSHC/Globals/DAT_00b986f0.hpp"
#include "OpenSHC/Globals/DAT_00df2964.hpp"
#include "OpenSHC/Globals/DAT_00df296c.hpp"
#include "OpenSHC/Globals/DAT_00df3348.hpp"
#include "OpenSHC/Globals/DAT_00df334c.hpp"
#include "OpenSHC/Globals/DAT_00df3374.hpp"
#include "OpenSHC/Globals/DAT_00df33ac.hpp"
#include "OpenSHC/Globals/DAT_00df423c.hpp"
#include "OpenSHC/Globals/DAT_00df4240.hpp"
#include "OpenSHC/Globals/DAT_00df4284.hpp"
#include "OpenSHC/Globals/DAT_00df4288.hpp"
#include "OpenSHC/Globals/DAT_00df4290.hpp"
#include "OpenSHC/Globals/DAT_00df4298.hpp"
#include "OpenSHC/Globals/DAT_00df42b0.hpp"
#include "OpenSHC/Globals/DAT_00df51f0.hpp"
#include "OpenSHC/Globals/DAT_00df51f4.hpp"
#include "OpenSHC/Globals/DAT_00df51f8.hpp"
#include "OpenSHC/Globals/DAT_00df51fc.hpp"
#include "OpenSHC/Globals/DAT_00df5200.hpp"
#include "OpenSHC/Globals/DAT_00df5530.hpp"
#include "OpenSHC/Globals/DAT_00df5538.hpp"
#include "OpenSHC/Globals/DAT_00df5540.hpp"
#include "OpenSHC/Globals/DAT_00df5544.hpp"
#include "OpenSHC/Globals/DAT_00df5558.hpp"
#include "OpenSHC/Globals/DAT_00df555c.hpp"
#include "OpenSHC/Globals/DAT_00df5560.hpp"
#include "OpenSHC/Globals/DAT_00df556c.hpp"
#include "OpenSHC/Globals/DAT_00df5588.hpp"
#include "OpenSHC/Globals/DAT_00df558c.hpp"
#include "OpenSHC/Globals/DAT_00eb0b20.hpp"
#include "OpenSHC/Globals/DAT_00eb0e40.hpp"
#include "OpenSHC/Globals/DAT_00eb1234.hpp"
#include "OpenSHC/Globals/DAT_00eb9af4.hpp"
#include "OpenSHC/Globals/DAT_00eb9af8.hpp"
#include "OpenSHC/Globals/DAT_00eb9b0c.hpp"
#include "OpenSHC/Globals/DAT_00eb9b28.hpp"
#include "OpenSHC/Globals/DAT_00eb9b2c.hpp"
#include "OpenSHC/Globals/DAT_00eb9b30.hpp"
#include "OpenSHC/Globals/DAT_00eb9b34.hpp"
#include "OpenSHC/Globals/DAT_00eb9b38.hpp"
#include "OpenSHC/Globals/DAT_00eb9b3c.hpp"
#include "OpenSHC/Globals/DAT_00eb9b40.hpp"
#include "OpenSHC/Globals/DAT_00ec02f4.hpp"
#include "OpenSHC/Globals/DAT_00ed2780.hpp"
#include "OpenSHC/Globals/DAT_00ed2784.hpp"
#include "OpenSHC/Globals/DAT_00ed2788.hpp"
#include "OpenSHC/Globals/DAT_00ed278c.hpp"
#include "OpenSHC/Globals/DAT_00ed2794.hpp"
#include "OpenSHC/Globals/DAT_00ed2798.hpp"
#include "OpenSHC/Globals/DAT_00ed27a0.hpp"
#include "OpenSHC/Globals/DAT_00ed2bd8.hpp"
#include "OpenSHC/Globals/DAT_00ed3118.hpp"
#include "OpenSHC/Globals/DAT_00ed3124.hpp"
#include "OpenSHC/Globals/DAT_00ed3148.hpp"
#include "OpenSHC/Globals/DAT_00ed31a0.hpp"
#include "OpenSHC/Globals/DAT_00ed31d0.hpp"
#include "OpenSHC/Globals/DAT_00ee0fb4.hpp"
#include "OpenSHC/Globals/DAT_00ee0fe8.hpp"
#include "OpenSHC/Globals/DAT_00ee1028.hpp"
#include "OpenSHC/Globals/DAT_00ee102c.hpp"
#include "OpenSHC/Globals/DAT_00ee1030.hpp"
#include "OpenSHC/Globals/DAT_00ee1034.hpp"
#include "OpenSHC/Globals/DAT_00ee1090.hpp"
#include "OpenSHC/Globals/DAT_00ee1094.hpp"
#include "OpenSHC/Globals/DAT_AIVPlacementFit.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00618050.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00618070.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_0061818c.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00df2b78.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00ec0348.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00ec0840.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00ed26d0.hpp"
#include "OpenSHC/Globals/DAT_AlliesCount.hpp"
#include "OpenSHC/Globals/DAT_ArmoryIconsPositionNudges.hpp"
#include "OpenSHC/Globals/DAT_ArmoryMenuResourceIcons.hpp"
#include "OpenSHC/Globals/DAT_ArmoryMenuResourceTypes.hpp"
#include "OpenSHC/Globals/DAT_ArrayOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_BlendFilterArrays.hpp"
#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingSizeIndexMapping.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CheatCodeStringTrackerIndex.hpp"
#include "OpenSHC/Globals/DAT_ClickedMercUnitType.hpp"
#include "OpenSHC/Globals/DAT_CopyOfScenarioGold.hpp"
#include "OpenSHC/Globals/DAT_CounterFoodWarningInterval.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_CurrentClimbDataID.hpp"
#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_CurrentFramerate.hpp"
#include "OpenSHC/Globals/DAT_CurrentMenuID_3.hpp"
#include "OpenSHC/Globals/DAT_CurrentPlayerRanking.hpp"
#include "OpenSHC/Globals/DAT_CurrentPlayerUnitLosses.hpp"
#include "OpenSHC/Globals/DAT_CurrentPlayerUnitLossesHistory.hpp"
#include "OpenSHC/Globals/DAT_CurrentResourceCoreName.hpp"
#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_CurrentlyRenderedSpriteID.hpp"
#include "OpenSHC/Globals/DAT_DestroyedBuildingsCountHistory.hpp"
#include "OpenSHC/Globals/DAT_DisableMercPostPortraits.hpp"
#include "OpenSHC/Globals/DAT_DisableTutorialRestrictions.hpp"
#include "OpenSHC/Globals/DAT_EnemyArrayIndex.hpp"
#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"
#include "OpenSHC/Globals/DAT_ExtremeTrailCsvField.hpp"
#include "OpenSHC/Globals/DAT_FileDoesntExist.hpp"
#include "OpenSHC/Globals/DAT_FinalResultsOrderByColumn.hpp"
#include "OpenSHC/Globals/DAT_FoodTypes.hpp"
#include "OpenSHC/Globals/DAT_GL_Counter.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_GMImageSizes.hpp"
#include "OpenSHC/Globals/DAT_GameLoopDurationBuffer.hpp"
#include "OpenSHC/Globals/DAT_GmImageAddressToBeRendered.hpp"
#include "OpenSHC/Globals/DAT_GreatestLordDefinedData.hpp"
#include "OpenSHC/Globals/DAT_HasNoQueryPerformanceFrequency.hpp"
#include "OpenSHC/Globals/DAT_HighlightedSkirmishType.hpp"
#include "OpenSHC/Globals/DAT_HusbandID.hpp"
#include "OpenSHC/Globals/DAT_HusbandUnitType.hpp"
#include "OpenSHC/Globals/DAT_IntroBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_IntroStep.hpp"
#include "OpenSHC/Globals/DAT_IntroTimestamp.hpp"
#include "OpenSHC/Globals/DAT_IntroTransitionStep.hpp"
#include "OpenSHC/Globals/DAT_IsKeepEnclosed.hpp"
#include "OpenSHC/Globals/DAT_KeepEnclosementCooldown.hpp"
#include "OpenSHC/Globals/DAT_LastSpeechSFXFilename.hpp"
#include "OpenSHC/Globals/DAT_LastTeamMemberIndex.hpp"
#include "OpenSHC/Globals/DAT_LoadingBarProgress.hpp"
#include "OpenSHC/Globals/DAT_LobbyAddAICurrentlyHoveredAI.hpp"
#include "OpenSHC/Globals/DAT_MainMenuSwingSwordBool.hpp"
#include "OpenSHC/Globals/DAT_MapEditorProperties_ClickedButton.hpp"
#include "OpenSHC/Globals/DAT_MapMissionType.hpp"
#include "OpenSHC/Globals/DAT_MapNameCache.hpp"
#include "OpenSHC/Globals/DAT_MarketStonksOrder.hpp"
#include "OpenSHC/Globals/DAT_MenuViewStackTop.hpp"
#include "OpenSHC/Globals/DAT_MenuView_TriggerPrepare.hpp"
#ifdef OPENSHC_CJK
#include "OpenSHC/Globals/DAT_Unknown60CheckTime.hpp"
#endif
#include "OpenSHC/Globals/DAT_MillisecCarry.hpp"
#include "OpenSHC/Globals/DAT_MiniMapColorByLogicBit.hpp"
#include "OpenSHC/Globals/DAT_MiniMapNeutralColors.hpp"
#include "OpenSHC/Globals/DAT_MiniMapPlayerColors.hpp"
#include "OpenSHC/Globals/DAT_MissingResourceState.hpp"
#include "OpenSHC/Globals/DAT_MissionScores.hpp"
#include "OpenSHC/Globals/DAT_ModalMenuArrayPointerToStackTop.hpp"
#include "OpenSHC/Globals/DAT_NumberOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_PerformanceCounterFrequency.hpp"
#include "OpenSHC/Globals/DAT_PictureNumToGmIDArray_UNUSED.hpp"
#include "OpenSHC/Globals/DAT_PointerToDisplayElementStackTop.hpp"
#include "OpenSHC/Globals/DAT_PopularityMessageLayout.hpp"
#include "OpenSHC/Globals/DAT_RawResourceTypes.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_DrawSomeX.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_DrawSomeY.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_ImageID.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_RowsLeft.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_SecondBlitImageIndex.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_WhatToDraw.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_YOffset.hpp"
#include "OpenSHC/Globals/DAT_RenderMiniMapOrBinkFlag.hpp"
#include "OpenSHC/Globals/DAT_RenderRelatedX.hpp"
#include "OpenSHC/Globals/DAT_RenderRelatedY.hpp"
#include "OpenSHC/Globals/DAT_RenderedUnitOwner.hpp"
#include "OpenSHC/Globals/DAT_RequestedGoodsByWhoArray.hpp"
#include "OpenSHC/Globals/DAT_RotateMapOrPullDownTerrain.hpp"
#include "OpenSHC/Globals/DAT_SFXAmbientEventCountersRescaled.hpp"
#include "OpenSHC/Globals/DAT_SFXFadeDeltaAccumulator.hpp"
#include "OpenSHC/Globals/DAT_SFXFadeState.hpp"
#include "OpenSHC/Globals/DAT_SFX_Cooldown_WeAreUnderAttack.hpp"
#include "OpenSHC/Globals/DAT_SFX_Interval_Campfire.hpp"
#include "OpenSHC/Globals/DAT_SH1_SiegeAdvancedMode.hpp"
#include "OpenSHC/Globals/DAT_SentOrRequestedGoodsAmount.hpp"
#include "OpenSHC/Globals/DAT_SettingsFileState.hpp"
#include "OpenSHC/Globals/DAT_ShortcutDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SiegeInformationArray.hpp"
#include "OpenSHC/Globals/DAT_SiegeInformationArray_2.hpp"
#include "OpenSHC/Globals/DAT_SiegeRemainingPoints.hpp"
#include "OpenSHC/Globals/DAT_SkMasterDataEntry.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2Data.hpp"
#include "OpenSHC/Globals/DAT_SkirmishLobbySetupStructureLongMapName.hpp"
#include "OpenSHC/Globals/DAT_SkirmishTrailRelated1.hpp"
#include "OpenSHC/Globals/DAT_SomeTeamMemberPlayerIDArray.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/DAT_StockpileIconsPositionNudges.hpp"
#include "OpenSHC/Globals/DAT_StockpileMenuResourceIcons.hpp"
#include "OpenSHC/Globals/DAT_StockpileMenuResourceTypes.hpp"
#include "OpenSHC/Globals/DAT_StopHandlingMenuItems.hpp"
#include "OpenSHC/Globals/DAT_StoredGameMode.hpp"
#include "OpenSHC/Globals/DAT_TacticalPowersHelpTextDisplayBool.hpp"
#include "OpenSHC/Globals/DAT_TextRelatedTime.hpp"
#include "OpenSHC/Globals/DAT_TickRateBuffer.hpp"
#include "OpenSHC/Globals/DAT_Time_Allies1.hpp"
#include "OpenSHC/Globals/DAT_TotalUnitValueLossesEnemyHistory.hpp"
#include "OpenSHC/Globals/DAT_Tribe_HighestID.hpp"
#include "OpenSHC/Globals/DAT_TutorialCurrentStep.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitTypeGroups.hpp"
#include "OpenSHC/Globals/DAT_UnitTypeRelatedCounter.hpp"
#include "OpenSHC/Globals/DAT_UnitValueLossesPerEnemyPlayer.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkIndex.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/DAT_UnknownTime_01.hpp"
#include "OpenSHC/Globals/DAT_UpdateUnitsTracker.hpp"
#include "OpenSHC/Globals/DAT_VictoryMusicVariation.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"
#include "OpenSHC/Globals/DAT_WavArabianUnitRecruitment.hpp"
#include "OpenSHC/Globals/DAT_WavEuropeanUnitRecruitment.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#include "OpenSHC/Globals/DAT_WifeID.hpp"
#include "OpenSHC/Globals/DAT_WifeUnitType.hpp"
#include "OpenSHC/Globals/DPLAY_CurrentSessionGUID.hpp"
#include "OpenSHC/Globals/DPLAY_InterfacePointer.hpp"
#include "OpenSHC/Globals/DWORD_00b95b1c.hpp"
#include "OpenSHC/Globals/DWORD_00b98410.hpp"
#include "OpenSHC/Globals/DWORD_00df3364.hpp"
#include "OpenSHC/Globals/DWORD_00df336c.hpp"
#include "OpenSHC/Globals/DWORD_00df3370.hpp"
#include "OpenSHC/Globals/DWORD_00df3378.hpp"
#include "OpenSHC/Globals/DWORD_00df5534.hpp"
#include "OpenSHC/Globals/DWORD_00df5548.hpp"
#include "OpenSHC/Globals/DWORD_00df5568.hpp"
#include "OpenSHC/Globals/DWORD_00df564c.hpp"
#include "OpenSHC/Globals/DWORD_00eb9ac4.hpp"
#include "OpenSHC/Globals/DWORD_00ed27a8.hpp"
#include "OpenSHC/Globals/DWORD_00ed27b4.hpp"
#include "OpenSHC/Globals/DWORD_00ed311c.hpp"
#include "OpenSHC/Globals/DWORD_00ed3138.hpp"
#include "OpenSHC/Globals/DWORD_00ee0fcc.hpp"
#include "OpenSHC/Globals/DWORD_00ee0fd4.hpp"
#include "OpenSHC/Globals/DWORD_00ee0fdc.hpp"
#include "OpenSHC/Globals/DWORD_00ee1044.hpp"
#include "OpenSHC/Globals/DWORD_00ee1048.hpp"
#include "OpenSHC/Globals/DWORD_00ee104c.hpp"
#include "OpenSHC/Globals/DWORD_00ee1050.hpp"
#include "OpenSHC/Globals/DWORD_00ee1054.hpp"
#include "OpenSHC/Globals/DWORD_00ee1058.hpp"
#include "OpenSHC/Globals/DWORD_00ee105c.hpp"
#include "OpenSHC/Globals/DWORD_00ee1060.hpp"
#include "OpenSHC/Globals/DWORD_00ee1064.hpp"
#include "OpenSHC/Globals/DWORD_0242746c.hpp"
#include "OpenSHC/Globals/DWORD_KeepEnclosementTimer.hpp"
#include "OpenSHC/Globals/DWORD_LatestPLayerStatusMessageTime.hpp"
#include "OpenSHC/Globals/Dat_UnitValueLossesHistoryPerEnemyPlayer.hpp"
#include "OpenSHC/Globals/FLAG_JokeAIMessageArray.hpp"
#include "OpenSHC/Globals/FLOAT_00b986e8.hpp"
#include "OpenSHC/Globals/FLOAT_00b986ec.hpp"
#include "OpenSHC/Globals/FLOAT_00b986f8.hpp"
#include "OpenSHC/Globals/FLOAT_00b98704.hpp"
#include "OpenSHC/Globals/FLOAT_00b98708.hpp"
#include "OpenSHC/Globals/FLOAT_00eb0e2c.hpp"
#include "OpenSHC/Globals/FLOAT_00eb9b1c.hpp"
#include "OpenSHC/Globals/FLOAT_00ec0834.hpp"
#include "OpenSHC/Globals/FLOAT_00ec083c.hpp"
#include "OpenSHC/Globals/FLOAT_00ed312c.hpp"
#include "OpenSHC/Globals/FLOAT_Between1And5.hpp"
#include "OpenSHC/Globals/FLOAT_Between1and0dot2.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"
#include "OpenSHC/Globals/GUID_APP.hpp"
#include "OpenSHC/Globals/GUID_CLSID_DirectPlay.hpp"
#include "OpenSHC/Globals/GUID_CLSID_DirectPlayLobby.hpp"
#include "OpenSHC/Globals/GUID_DPAID_INet.hpp"
#include "OpenSHC/Globals/GUID_DPAID_Modem.hpp"
#include "OpenSHC/Globals/GUID_DPAID_Phone.hpp"
#include "OpenSHC/Globals/GUID_DPAID_ServiceProvider.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_IPX.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_MODEM.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_TCPIP.hpp"
#include "OpenSHC/Globals/GUID_IID_IDirectPlay4.hpp"
#include "OpenSHC/Globals/GUID_IID_IDirectPlay4A.hpp"
#include "OpenSHC/Globals/GUID_IID_IDirectPlayLobby3.hpp"
#include "OpenSHC/Globals/GUID_NULL.hpp"
#include "OpenSHC/Globals/HLP_WCHAR_Buffer.hpp"
#include "OpenSHC/Globals/IID_IDirectDraw7.hpp"
#include "OpenSHC/Globals/INT_0061824c.hpp"
#include "OpenSHC/Globals/INT_00b95950.hpp"
#include "OpenSHC/Globals/INT_00b95954.hpp"
#include "OpenSHC/Globals/INT_00b95958.hpp"
#include "OpenSHC/Globals/INT_00b95960.hpp"
#include "OpenSHC/Globals/INT_00b95ab8.hpp"
#include "OpenSHC/Globals/INT_00b95abc.hpp"
#include "OpenSHC/Globals/INT_00b95b2c.hpp"
#include "OpenSHC/Globals/INT_00b95b34.hpp"
#include "OpenSHC/Globals/INT_00b95b64.hpp"
#include "OpenSHC/Globals/INT_00b95b74.hpp"
#include "OpenSHC/Globals/INT_00b95f64.hpp"
#include "OpenSHC/Globals/INT_00b95f68.hpp"
#include "OpenSHC/Globals/INT_00b95f6c.hpp"
#include "OpenSHC/Globals/INT_00b960b0.hpp"
#include "OpenSHC/Globals/INT_00b960cc.hpp"
#include "OpenSHC/Globals/INT_00b960d0.hpp"
#include "OpenSHC/Globals/INT_00b960d4.hpp"
#include "OpenSHC/Globals/INT_00b960e0.hpp"
#include "OpenSHC/Globals/INT_00b960e4.hpp"
#include "OpenSHC/Globals/INT_00b960ec.hpp"
#include "OpenSHC/Globals/INT_00b960f0.hpp"
#include "OpenSHC/Globals/INT_00b960fc.hpp"
#include "OpenSHC/Globals/INT_00b96100.hpp"
#include "OpenSHC/Globals/INT_00b96120.hpp"
#include "OpenSHC/Globals/INT_00b96124.hpp"
#include "OpenSHC/Globals/INT_00b9840c.hpp"
#include "OpenSHC/Globals/INT_00b9844c.hpp"
#include "OpenSHC/Globals/INT_00b98458.hpp"
#include "OpenSHC/Globals/INT_00b98484.hpp"
#include "OpenSHC/Globals/INT_00b98664.hpp"
#include "OpenSHC/Globals/INT_00b98698.hpp"
#include "OpenSHC/Globals/INT_00df2968.hpp"
#include "OpenSHC/Globals/INT_00df2970.hpp"
#include "OpenSHC/Globals/INT_00df3350.hpp"
#include "OpenSHC/Globals/INT_00df335c.hpp"
#include "OpenSHC/Globals/INT_00df3360.hpp"
#include "OpenSHC/Globals/INT_00df3368.hpp"
#include "OpenSHC/Globals/INT_00df4244.hpp"
#include "OpenSHC/Globals/INT_00df552c.hpp"
#include "OpenSHC/Globals/INT_00df5554.hpp"
#include "OpenSHC/Globals/INT_00df5564.hpp"
#include "OpenSHC/Globals/INT_00df5574.hpp"
#include "OpenSHC/Globals/INT_00df557c.hpp"
#include "OpenSHC/Globals/INT_00df5580.hpp"
#include "OpenSHC/Globals/INT_00df5584.hpp"
#include "OpenSHC/Globals/INT_00df5590.hpp"
#include "OpenSHC/Globals/INT_00df563c.hpp"
#include "OpenSHC/Globals/INT_00df5640.hpp"
#include "OpenSHC/Globals/INT_00df5644.hpp"
#include "OpenSHC/Globals/INT_00df5648.hpp"
#include "OpenSHC/Globals/INT_00df5650.hpp"
#include "OpenSHC/Globals/INT_00df5654.hpp"
#include "OpenSHC/Globals/INT_00eb0b24.hpp"
#include "OpenSHC/Globals/INT_00eb0e28.hpp"
#include "OpenSHC/Globals/INT_00eb0e30.hpp"
#include "OpenSHC/Globals/INT_00eb1230.hpp"
#include "OpenSHC/Globals/INT_00eb9ac0.hpp"
#include "OpenSHC/Globals/INT_00eb9ae8.hpp"
#include "OpenSHC/Globals/INT_00eb9b20.hpp"
#include "OpenSHC/Globals/INT_00eb9b24.hpp"
#include "OpenSHC/Globals/INT_00eb9b44.hpp"
#include "OpenSHC/Globals/INT_00eb9b48.hpp"
#include "OpenSHC/Globals/INT_00eb9b4c.hpp"
#include "OpenSHC/Globals/INT_00eb9b60.hpp"
#include "OpenSHC/Globals/INT_00ec02e8.hpp"
#include "OpenSHC/Globals/INT_00ec0828.hpp"
#include "OpenSHC/Globals/INT_00ec082c.hpp"
#include "OpenSHC/Globals/INT_00ec0838.hpp"
#include "OpenSHC/Globals/INT_00ed2778.hpp"
#include "OpenSHC/Globals/INT_00ed277c.hpp"
#include "OpenSHC/Globals/INT_00ed2790.hpp"
#include "OpenSHC/Globals/INT_00ed27a4.hpp"
#include "OpenSHC/Globals/INT_00ed27b0.hpp"
#include "OpenSHC/Globals/INT_00ed27b8.hpp"
#include "OpenSHC/Globals/INT_00ed27bc.hpp"
#include "OpenSHC/Globals/INT_00ed27c4.hpp"
#include "OpenSHC/Globals/INT_00ed2bdc.hpp"
#include "OpenSHC/Globals/INT_00ed3068.hpp"
#include "OpenSHC/Globals/INT_00ed3110.hpp"
#include "OpenSHC/Globals/INT_00ed3114.hpp"
#include "OpenSHC/Globals/INT_00ed3120.hpp"
#include "OpenSHC/Globals/INT_00ed3130.hpp"
#include "OpenSHC/Globals/INT_00ed3134.hpp"
#include "OpenSHC/Globals/INT_00ed3140.hpp"
#include "OpenSHC/Globals/INT_00ed3144.hpp"
#include "OpenSHC/Globals/INT_00ed314c.hpp"
#include "OpenSHC/Globals/INT_00ed3154.hpp"
#include "OpenSHC/Globals/INT_00ed315c.hpp"
#include "OpenSHC/Globals/INT_00ee1038.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00b4d0f0.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00b960b8.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00df5598.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb0af0.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb0b28.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb0e48.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb1238.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb96d8.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb9afc.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed2630.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed27f0.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed2be0.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed2fc8.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed3070.hpp"
#include "OpenSHC/Globals/INT_GameLoopTimeDataIndex.hpp"
#include "OpenSHC/Globals/INT_MiniMapCachedKeepEnclosed.hpp"
#include "OpenSHC/Globals/INT_MiniMapCachedMapOrientation.hpp"
#include "OpenSHC/Globals/PTR_005b6000.hpp"
#include "OpenSHC/Globals/PTR_005b7968.hpp"
#include "OpenSHC/Globals/PTR_005b7970.hpp"
#include "OpenSHC/Globals/PTR_00618250.hpp"
#include "OpenSHC/Globals/PTR_00ab5718.hpp"
#include "OpenSHC/Globals/PTR_00ab8e10.hpp"
#include "OpenSHC/Globals/PTR_00ab9168.hpp"
#include "OpenSHC/Globals/PTR_00b333a8.hpp"
#include "OpenSHC/Globals/PTR_00b37cb8.hpp"
#include "OpenSHC/Globals/PTR_00b38688.hpp"
#include "OpenSHC/Globals/PTR_00b38b78.hpp"
#include "OpenSHC/Globals/PTR_00b39074.hpp"
#include "OpenSHC/Globals/PTR_00b39078.hpp"
#include "OpenSHC/Globals/PTR_00b39338.hpp"
#include "OpenSHC/Globals/PTR_00b39340.hpp"
#include "OpenSHC/Globals/PTR_00b39360.hpp"
#include "OpenSHC/Globals/PTR_00b39628.hpp"
#include "OpenSHC/Globals/PTR_00b3eb30.hpp"
#include "OpenSHC/Globals/PTR_00b42b50.hpp"
#include "OpenSHC/Globals/PTR_00b44218.hpp"
#include "OpenSHC/Globals/PTR_00b46120.hpp"
#include "OpenSHC/Globals/PTR_00b47e10.hpp"
#include "OpenSHC/Globals/PTR_00b48ee0.hpp"
#include "OpenSHC/Globals/PTR_00b48f50.hpp"
#include "OpenSHC/Globals/PTR_00b4c700.hpp"
#include "OpenSHC/Globals/PTR_00b4d138.hpp"
#include "OpenSHC/Globals/PTR_00b4df40.hpp"
#include "OpenSHC/Globals/PTR_00b4df48.hpp"
#include "OpenSHC/Globals/PTR_00b601b8.hpp"
#include "OpenSHC/Globals/PTR_ARRAY_00c9a490.hpp"
#include "OpenSHC/Globals/PTR_ARRAY_Unknown_UnitGMHeights.hpp"
#include "OpenSHC/Globals/SEC_SkirmishLobbySetupStructure.hpp"
#include "OpenSHC/Globals/TGX_RepeatRunHandlers.hpp"
#include "OpenSHC/Globals/TGX_StreamRunHandlers.hpp"
#include "OpenSHC/Globals/TIME_2.hpp"
#include "OpenSHC/Globals/TIME_ClickedMercUnitTypeMoment.hpp"
#include "OpenSHC/Globals/TIME_EnumerateSessionsMoment.hpp"
#include "OpenSHC/Globals/TIME_IdentityOptions.hpp"
#include "OpenSHC/Globals/TIME_IntroVideo_Prepare.hpp"
#include "OpenSHC/Globals/TIME_LastGhostSoundMoment.hpp"
#include "OpenSHC/Globals/TIME_LastSiegeTowerWarningMoment.hpp"
#include "OpenSHC/Globals/TIME_LastThanksBikPlaybackTime.hpp"
#include "OpenSHC/Globals/TIME_LastVisualLoadingBarUpdate.hpp"
#include "OpenSHC/Globals/TIME_LoadSaveBar.hpp"
#include "OpenSHC/Globals/TIME_MercPostAudio.hpp"
#include "OpenSHC/Globals/TIME_PreviousClick.hpp"
#include "OpenSHC/Globals/TIME_PreviousQuery.hpp"
#include "OpenSHC/Globals/TIME_QueryMargin.hpp"
#include "OpenSHC/Globals/TIME_ReceivedMessage_1.hpp"
#include "OpenSHC/Globals/TIME_ReceivedMessage_2.hpp"
#include "OpenSHC/Globals/TIME_Sum_1.hpp"
#include "OpenSHC/Globals/TUT_RotateMapHappened.hpp"
#include "OpenSHC/Globals/UI_MissionModeIntent.hpp"
#include "OpenSHC/Globals/UI_NetworkSessionsShadeLogic.hpp"
#include "OpenSHC/Globals/UNK_UnusedTextLocation1.hpp"
#include "OpenSHC/Globals/UNK_Unused_00b95784.hpp"
#include "OpenSHC/Globals/UNK_Unused_00b9578c.hpp"
#include "OpenSHC/Globals/UNK_Unused_00b9594c.hpp"
#include "OpenSHC/Globals/UNK_Unused_00b95b20.hpp"
#include "OpenSHC/Globals/UNK_Unused_00b95b30.hpp"
#include "OpenSHC/Globals/UNK_Unused_00b96104.hpp"
#include "OpenSHC/Globals/UNK_Unused_00df3d2c.hpp"
#include "OpenSHC/Globals/UNK_Unused_00df5618.hpp"
#include "OpenSHC/Globals/UNK_Unused_00eb0b14.hpp"
#include "OpenSHC/Globals/UNK_Unused_00eb0b1c.hpp"
#include "OpenSHC/Globals/UNK_Unused_00eb0e34.hpp"
#include "OpenSHC/Globals/UNK_Unused_00eb9aec.hpp"
#include "OpenSHC/Globals/UNK_Unused_00eb9b10.hpp"
#include "OpenSHC/Globals/UNK_Unused_00eb9b54.hpp"
#include "OpenSHC/Globals/UNK_Unused_00eb9b5c.hpp"
#include "OpenSHC/Globals/UNK_Unused_00ec02f0.hpp"
#include "OpenSHC/Globals/UNK_Unused_00ed27ac.hpp"
#include "OpenSHC/Globals/UNK_Unused_00ed3150.hpp"
#include "OpenSHC/Globals/UNK_Unused_00ed3184.hpp"
#include "OpenSHC/Globals/UNK_Unused_00ee0fc0.hpp"
#include "OpenSHC/Globals/UNK_Unused_00ee23a4.hpp"
#include "OpenSHC/Globals/UNK_Unused_00ee23d0.hpp"

namespace OpenSHC {

__declspec(selectany) _GUID const GUID_IID_IDirectPlay4
    = { 0x0AB1C530, 0x4745, 0x11D1, { 0xA7, 0xA1, 0x00, 0x00, 0xF8, 0x03, 0xAB, 0xFC } };
__declspec(selectany) _GUID const GUID_IID_IDirectPlay4A
    = { 0x0AB1C531, 0x4745, 0x11D1, { 0xA7, 0xA1, 0x00, 0x00, 0xF8, 0x03, 0xAB, 0xFC } };
__declspec(selectany) _GUID const GUID_CLSID_DirectPlay
    = { 0xD1EB6D20, 0x8923, 0x11D0, { 0x9D, 0x97, 0x00, 0xA0, 0xC9, 0x0A, 0x43, 0xCB } };
__declspec(selectany) _GUID const GUID_DPSPGUID_IPX
    = { 0x685BC400, 0x9D2C, 0x11CF, { 0xA9, 0xCD, 0x00, 0xAA, 0x00, 0x68, 0x86, 0xE3 } };
__declspec(selectany) _GUID const GUID_DPSPGUID_TCPIP
    = { 0x36E95EE0, 0x8577, 0x11CF, { 0x96, 0x0C, 0x00, 0x80, 0xC7, 0x53, 0x4E, 0x82 } };
__declspec(selectany) _GUID const GUID_DPSPGUID_MODEM
    = { 0x44EAA760, 0xCB68, 0x11CF, { 0x9C, 0x4E, 0x00, 0xA0, 0xC9, 0x05, 0x42, 0x5E } };
__declspec(selectany) _GUID const IID_IDirectDraw7
    = { 0x15E65EC0, 0x3B9C, 0x11D2, { 0xB9, 0x2F, 0x00, 0x60, 0x97, 0x97, 0xEA, 0x5B } };
__declspec(selectany) _GUID const GUID_IID_IDirectPlayLobby3
    = { 0x2DB72490, 0x652C, 0x11D1, { 0xA7, 0xA8, 0x00, 0x00, 0xF8, 0x03, 0xAB, 0xFC } };
__declspec(selectany) _GUID const GUID_CLSID_DirectPlayLobby
    = { 0x2FE8F810, 0xB2A5, 0x11D0, { 0xA7, 0x87, 0x00, 0x00, 0xF8, 0x03, 0xAB, 0xFC } };
__declspec(selectany) _GUID const GUID_DPAID_ServiceProvider
    = { 0x07D916C0, 0xE0AF, 0x11CF, { 0x9C, 0x4E, 0x00, 0xA0, 0xC9, 0x05, 0x42, 0x5E } };
__declspec(selectany) _GUID const GUID_DPAID_Phone
    = { 0x78EC89A0, 0xE0AF, 0x11CF, { 0x9C, 0x4E, 0x00, 0xA0, 0xC9, 0x05, 0x42, 0x5E } };
__declspec(selectany) _GUID const GUID_DPAID_Modem
    = { 0xF6DCC200, 0xA2FE, 0x11D0, { 0x9C, 0x4F, 0x00, 0xA0, 0xC9, 0x05, 0x42, 0x5E } };
__declspec(selectany) _GUID const GUID_DPAID_INet
    = { 0xC4A54DA0, 0xE0AF, 0x11CF, { 0x9C, 0x4E, 0x00, 0xA0, 0xC9, 0x05, 0x42, 0x5E } };
// Crusader Extreme has its own DirectPlay application, so its sessions and the original's do not see each other
#ifdef OPENSHC_EXTREME
__declspec(selectany) _GUID const GUID_APP
    = { 0x490C4DF0, 0x9BC7, 0x4C4C, { 0xB9, 0x59, 0xD4, 0x1F, 0x1C, 0xCE, 0x46, 0x0E } };
#else
__declspec(selectany) _GUID const GUID_APP
    = { 0x1D5E2F48, 0xE8C0, 0x49E5, { 0xAE, 0xD8, 0xB1, 0x24, 0xDA, 0x9E, 0x30, 0x59 } };
#endif
__declspec(selectany) _GUID const GUID_NULL
    = { 0x00000000, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } };
// This and the other PTR_ globals set to "bad allocation" are copies of <exception>'s _bad_alloc_Message, a
// header static that each of the original's translation units holds in front of its own data.
__declspec(selectany) __declspec(align(8)) pointer PTR_005b6000 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_005b7968 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_005b7970 = (pointer) "bad allocation";
__declspec(selectany) OpenSHC::Game::Resources::ResourceTypeInt DAT_StockpileMenuResourceTypes[8]
    = { 2, 3, 4, 6, 7, 9, 14, 16 };
__declspec(selectany) int DAT_StockpileMenuResourceIcons[8] = { 46, 48, 50, 54, 58, 60, 70, 74 };
__declspec(selectany) OpenSHC::UI::Position DAT_StockpileIconsPositionNudges[8]
    = { { 0, 0 }, { -1, 0 }, { -3, 0 }, { -5, 0 }, { 0, -5 }, { 8, -5 }, { 4, 0 }, { 0, -5 } };
__declspec(selectany) int DAT_ArmoryMenuResourceTypes[8] = { 17, 19, 21, 18, 20, 22, 23, 24 };
__declspec(selectany) int DAT_ArmoryMenuResourceIcons[8] = { 76, 80, 84, 78, 82, 86, 88, 90 };
__declspec(selectany) OpenSHC::UI::Position DAT_ArmoryIconsPositionNudges[8]
    = { { 0, 0 }, { 0, 0 }, { -2, 0 }, { -4, 4 }, { -2, 0 }, { -2, 0 }, { 4, 0 }, { -4, 0 } };
__declspec(selectany) int DAT_MarketStonksOrder[20]
    = { 12, 11, 13, 3, 2, 4, 19, 17, 21, 23, 14, 9, 10, 0, 6, 7, 18, 20, 22, 24 };
__declspec(selectany) OpenSHC::Game::Resources::ResourceTypeInt DAT_FoodTypes[8] = { 12, 11, 13, 3, 14, 9, 16, 10 };
__declspec(selectany) int DAT_RawResourceTypes[4] = { 2, 4, 6, 7 };
__declspec(selectany) int DAT_ARRAY_00618050[8] = { 19, 17, 21, 23, 18, 20, 22, 24 };
__declspec(selectany) OpenSHC::UI::Position DAT_ARRAY_00618070[25]
    = { { 0, 0 }, { 0, 0 }, { 20, 5 }, { 5, 10 }, { 4, 2 }, { 0, 0 }, { 15, 10 }, { 10, 0 }, { 0, 0 }, { 20, -5 },
          { 5, 10 }, { 20, 15 }, { 20, 15 }, { 20, 12 }, { 15, 5 }, { 0, 0 }, { 10, 0 }, { 10, 7 }, { 15, 10 },
          { 20, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 }, { 15, 0 }, { 10, 3 } };
__declspec(selectany) int DAT_PopularityMessageLayout[7][3] = { { 0, 355, 523 }, { 0, 355, 547 }, { 1, 193, 475 },
    { 1, 193, 499 }, { 1, 193, 523 }, { 1, 193, 547 }, { 1, 355, 475 } };
__declspec(selectany) __declspec(align(4)) int DAT_ARRAY_0061818c[21]
    = { 12, 11, 10, 13, 66, 64, 62, 68, 2, 0, 0, 0, -4, 0, -4, 0, 2, 1, 0, 3, 0 };
__declspec(selectany) OpenSHC::Map::Units::UnitTypeInt DAT_UnitTypeGroups[3][9]
    = { { 22, 24, 26, 23, 25, 27, 28, 30, 37 }, { 29, 60, 59, 58, 39, 40, 41, 61, 5 },
          { 70, 71, 72, 73, 74, 75, 76, 77, 77 } };
__declspec(selectany) int INT_0061824c = -1;
__declspec(selectany) __declspec(align(8)) pointer PTR_00618250 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00ab5718 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00ab8e10 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00ab9168 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b333a8 = (pointer) "bad allocation";
__declspec(selectany) char DAT_WavEuropeanUnitRecruitment[7][32]
    = { "arch_s2.wav", "cross_s1.wav", "spear_s1.wav", "pike_s1.wav", "mace_s2.wav", "sword_s2.wav", "knight_s4.wav" };
__declspec(selectany) char DAT_WavArabianUnitRecruitment[7][32] = { "abow_s3.wav", "aslave_m3.wav", "asling_s2.wav",
    "aassasin_s3.wav", "ahorse_s1.wav", "asword_s3.wav", "agrenadier_s6.wav" };
__declspec(selectany) __declspec(align(8)) pointer PTR_00b37cb8 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b38b78 = (pointer) "bad allocation";
__declspec(selectany) pointer PTR_00b39074 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b39078 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b39338 = (pointer) "bad allocation";
__declspec(selectany) OpenSHC::UI::GreatestLordDefinedData DAT_GreatestLordDefinedData = { -1 };
__declspec(selectany) __declspec(align(8)) pointer PTR_00b39340 = (pointer) "bad allocation";
__declspec(selectany) OpenSHC::UI::ShortcutDefinedData DAT_ShortcutDefinedData = { 1, 1, "TRIBLADE2002" };
__declspec(selectany) __declspec(align(8)) pointer PTR_00b39360 = (pointer) "bad allocation";
__declspec(selectany) ushort DAT_MiniMapNeutralColors[4][2] = { { 29526, 59030 }, { 29560, 59096 }, { 31609, 63225 } };
__declspec(selectany) ushort DAT_MiniMapPlayerColors[8][4][2]
    = { { { 32008, 64008 }, { 30951, 61895 }, { 29894, 59782 }, { 30951, 61895 } },
          { { 511, 991 }, { 478, 926 }, { 445, 861 }, { 478, 926 } },
          { { 32520, 65032 }, { 31463, 62919 }, { 30406, 60806 }, { 31463, 62919 } },
          { { 32736, 65504 }, { 31680, 63392 }, { 30624, 61280 }, { 31680, 63392 } },
          { { 29725, 59421 }, { 30750, 61470 }, { 29725, 59421 }, { 30750, 61470 } },
          { { 0 }, { 1057, 2113 }, { 2114, 4226 }, { 1057, 2113 } },
          { { 1023, 2047 }, { 990, 1982 }, { 957, 1917 }, { 990, 1982 } },
          { { 992, 2016 }, { 960, 1952 }, { 928, 1888 }, { 960, 1952 } } };
__declspec(selectany) MapColorRelatedStructure1 DAT_MiniMapColorByLogicBit[8] = { { 1024, { 10536, 21064 } },
    { 2, { 10536, 21064 } }, { 268435456, { 20970, 41930 } }, { 768, { 26425, 52825 } }, { 4194304, { 26425, 52825 } },
    { 2048, { 21140, 42260 } }, { 251658240, { 11525, 23045 } }, { 0, { 800, 1600 } } };
__declspec(selectany) int INT_MiniMapCachedKeepEnclosed = -1;
__declspec(selectany) int INT_MiniMapCachedMapOrientation = -1;
__declspec(selectany) __declspec(align(8)) pointer PTR_00b39628 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b3eb30 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b42b50 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b44218 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b46120 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b47e10 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b38688 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b48ee0 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b48f50 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b4c700 = (pointer) "bad allocation";
__declspec(selectany) int INT_ARRAY_00b4d0f0[18] = { 2, 3, 4, 4, 1, 0, 0, 0, 2, 3, 0, 0, 3, -1, 0, 0, -1, 0 };
__declspec(selectany) __declspec(align(8)) pointer PTR_00b4d138 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b4df40 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b4df48 = (pointer) "bad allocation";
__declspec(selectany) __declspec(align(8)) pointer PTR_00b601b8 = (pointer) "bad allocation";
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum DAT_RenderMiniMapOrBinkFlag;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOLEnum_02427470;
__declspec(selectany) DWORD DWORD_0242746c;
#ifdef UNICODE
__declspec(selectany) __declspec(align(4)) byte UNK_UnusedTextLocation1[2004];
#else
__declspec(selectany) __declspec(align(4)) byte UNK_UnusedTextLocation1[1004];
#endif
__declspec(selectany) uint TIME_ReceivedMessage_2;
__declspec(selectany) uint TIME_ReceivedMessage_1;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum FLAG_JokeAIMessageArray[17];
__declspec(selectany) OpenSHC::Map::WallAndPitchState DAT_WallAndPitchState;
__declspec(selectany) OpenSHC::Rendering::Bink::AIMessageQueue DAT_VideoBikQueue;
__declspec(selectany) int TIME_2;
__declspec(selectany) __declspec(align(2)) OpenSHC::IO::SettingsFileState DAT_SettingsFileState;
__declspec(selectany) OpenSHC::Util::WideCharMultiByteState DAT_WideCharMultiByteState;
__declspec(selectany) OpenSHC::Audio::MissingResourceState DAT_MissingResourceState;
__declspec(selectany) undefined4 DAT_00ee1094;
__declspec(selectany) undefined4 DAT_00ee1090;
__declspec(selectany) OpenSHC::UI::BottomLeftTextDisplayState DAT_BottomLeftTextDisplayState;
__declspec(selectany) uint TIME_Sum_1;
__declspec(selectany) DWORD DWORD_00ee1064;
__declspec(selectany) DWORD DWORD_00ee1060;
__declspec(selectany) DWORD DWORD_00ee105c;
__declspec(selectany) DWORD DWORD_00ee1058;
__declspec(selectany) DWORD DWORD_00ee1054;
__declspec(selectany) DWORD DWORD_00ee1050;
__declspec(selectany) DWORD DWORD_00ee104c;
__declspec(selectany) DWORD DWORD_00ee1048;
__declspec(selectany) DWORD DWORD_00ee1044;
__declspec(selectany) DWORD TIME_LastSiegeTowerWarningMoment;
__declspec(selectany) DWORD TIME_LastGhostSoundMoment;
__declspec(selectany) int INT_00ee1038;
__declspec(selectany) undefined4 DAT_00ee1034;
__declspec(selectany) undefined4 DAT_00ee1030;
__declspec(selectany) undefined4 DAT_00ee102c;
__declspec(selectany) undefined4 DAT_00ee1028;
__declspec(selectany) uint DAT_00ee0fe8[16];
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOLEnum_00ee0fe0;
__declspec(selectany) DWORD DWORD_00ee0fdc;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOLEnum_00ee0fd8;
__declspec(selectany) DWORD DWORD_00ee0fd4;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOLEnum_00ee0fd0;
__declspec(selectany) DWORD DWORD_00ee0fcc;
__declspec(selectany) int DAT_CurrentUnitSlotID;
__declspec(selectany) undefined4 DAT_UpdateUnitsTracker;
__declspec(selectany) byte UNK_Unused_00ee23d0[8];
__declspec(selectany) byte UNK_Unused_00ee23a4[24];
__declspec(selectany) byte UNK_Unused_00ee0fc0[4];
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum DAT_UnitHasBecomeIdle;
__declspec(selectany) int DAT_Tribe_HighestID;
__declspec(selectany) undefined4 DAT_00ee0fb4;
__declspec(selectany) int DAT_CurrentTribeID;
__declspec(selectany) OpenSHC::Map::Buildings::BuildingSizeIndexMapping DAT_BuildingSizeIndexMapping[14][169];
__declspec(selectany) DWORD DAT_TextRelatedTime;
__declspec(selectany) OpenSHC::UI::MenuView* DAT_MenuViewStackTop;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOL_CurrentMenuClickState;
__declspec(selectany) undefined4 DAT_00ed31d0;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum DAT_ButtonUnknownZero;
__declspec(selectany) undefined4 DAT_StopHandlingMenuItems;
__declspec(selectany) int DAT_ButtonBlendStrength;
__declspec(selectany) int DAT_CurrentButtonPictureInGm;
__declspec(selectany) undefined4 DAT_CurrentButtonGmDataIndex;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum DAT_ButtonCurrentlyInteracting;
__declspec(selectany) int DAT_ButtonH;
__declspec(selectany) int DAT_ButtonW;
__declspec(selectany) int DAT_ButtonY;
__declspec(selectany) int DAT_ButtonX;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum DAT_MenuView_TriggerPrepare;
__declspec(selectany) undefined4 DAT_00ed31a0;
__declspec(selectany) int DAT_CurrentTreeID;
__declspec(selectany) int DAT_CurrentRockID;
__declspec(selectany) byte UNK_Unused_00ed3184[20];
__declspec(selectany) int DAT_CurrentlyRenderedSpriteID;
__declspec(selectany) undefined4 DAT_RenderMap_WhatToDraw;
__declspec(selectany) int DAT_RenderMap_DrawSomeX;
__declspec(selectany) int DAT_GmImageAddressToBeRendered;
__declspec(selectany) int DAT_RenderMap_RowsLeft;
__declspec(selectany) undefined4 DAT_RenderMap_SecondBlitImageIndex;
__declspec(selectany) int DAT_RenderMap_ImageID;
__declspec(selectany) int DAT_RenderMap_YOffset;
__declspec(selectany) int DAT_RenderMap_DrawSomeY;
__declspec(selectany) int INT_00ed315c;
__declspec(selectany) int DAT_RenderedUnitOwner;
__declspec(selectany) int INT_00ed3154;
__declspec(selectany) byte UNK_Unused_00ed3150[4];
__declspec(selectany) int INT_00ed314c;
__declspec(selectany) undefined4 DAT_00ed3148;
__declspec(selectany) int INT_00ed3144;
__declspec(selectany) int INT_00ed3140;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOLEnum_00ed313c;
__declspec(selectany) dword DWORD_00ed3138;
__declspec(selectany) int INT_00ed3134;
__declspec(selectany) int INT_00ed3130;
__declspec(selectany) float FLOAT_00ed312c;
__declspec(selectany) bool DAT_TacticalPowersHelpTextDisplayBool;
__declspec(selectany) undefined4 DAT_00ed3124;
__declspec(selectany) int INT_00ed3120;
__declspec(selectany) dword DWORD_00ed311c;
__declspec(selectany) undefined4 DAT_00ed3118;
__declspec(selectany) int INT_00ed3114;
__declspec(selectany) int INT_00ed3110;
__declspec(selectany) int INT_ARRAY_00ed3070[40];
__declspec(selectany) undefined4 DAT_RenderRelatedX;
__declspec(selectany) int INT_00ed3068;
__declspec(selectany) int INT_ARRAY_00ed2fc8[40];
__declspec(selectany) int INT_ARRAY_00ed2be0[250];
__declspec(selectany) int INT_00ed2bdc;
__declspec(selectany) undefined4 DAT_00ed2bd8;
__declspec(selectany) int INT_ARRAY_00ed27f0[250];
__declspec(selectany) int DAT_MissionScores[10];
__declspec(selectany) int INT_00ed27c4;
__declspec(selectany) int DAT_SkirmishTrailRelated1;
__declspec(selectany) int INT_00ed27bc;
__declspec(selectany) int INT_00ed27b8;
__declspec(selectany) DWORD DWORD_00ed27b4;
__declspec(selectany) int INT_00ed27b0;
__declspec(selectany) byte UNK_Unused_00ed27ac[4];
__declspec(selectany) dword DWORD_00ed27a8;
__declspec(selectany) int INT_00ed27a4;
__declspec(selectany) undefined4 DAT_00ed27a0;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOLEnum_00ed279c;
__declspec(selectany) OpenSHC::UI::Enums::ScenarioDescriptionPageInt DAT_00ed2798;
__declspec(selectany) undefined4 DAT_00ed2794;
__declspec(selectany) int INT_00ed2790;
__declspec(selectany) undefined4 DAT_00ed278c;
__declspec(selectany) undefined4 DAT_00ed2788;
__declspec(selectany) int DAT_00ed2784;
__declspec(selectany) undefined4 DAT_00ed2780;
__declspec(selectany) int INT_00ed277c;
__declspec(selectany) int INT_00ed2778;
__declspec(selectany) OpenSHC::Map::Navigation::Algorithms::XYPair DAT_ARRAY_00ed26d0[21];
__declspec(selectany) int INT_ARRAY_00ed2630[40];
__declspec(selectany) OpenSHC::IO::Graphics::GFXRelatedBuffer1 DAT_ARRAY_00ec0840[600];
__declspec(selectany) float FLOAT_00ec083c;
__declspec(selectany) int INT_00ec0838;
__declspec(selectany) float FLOAT_00ec0834;
__declspec(selectany) int DAT_CurrentMenuID_3;
__declspec(selectany) int INT_00ec082c;
__declspec(selectany) int INT_00ec0828;
__declspec(selectany) OpenSHC::UI::Credits::CreditsRelatedStructure DAT_ARRAY_00ec0348[24];
__declspec(selectany) __declspec(align(4)) OpenSHC::Game::CampaignInfoSubStructure1 DAT_00ec02f4;
__declspec(selectany) byte UNK_Unused_00ec02f0[4];
__declspec(selectany) int DAT_NumberOfStoredMenuStrings;
__declspec(selectany) int INT_00ec02e8;
__declspec(selectany) OpenSHC::UI::Credits::CreditsRelatedStructure2 DAT_ARRAY_00eb9b68[288];
__declspec(selectany) int DAT_FinalResultsOrderByColumn;
__declspec(selectany) int INT_00eb9b60;
__declspec(selectany) byte UNK_Unused_00eb9b5c[4];
__declspec(selectany) int DAT_StoredGameMode;
__declspec(selectany) byte UNK_Unused_00eb9b54[4];
__declspec(selectany) int DAT_UnknownBinkCount;
__declspec(selectany) int INT_00eb9b4c;
__declspec(selectany) int INT_00eb9b48;
__declspec(selectany) int INT_00eb9b44;
__declspec(selectany) undefined4 DAT_00eb9b40;
__declspec(selectany) undefined4 DAT_00eb9b3c;
__declspec(selectany) undefined4 DAT_00eb9b38;
__declspec(selectany) undefined4 DAT_00eb9b34;
__declspec(selectany) undefined4 DAT_00eb9b30;
__declspec(selectany) undefined4 DAT_00eb9b2c;
__declspec(selectany) undefined4 DAT_00eb9b28;
__declspec(selectany) int INT_00eb9b24;
__declspec(selectany) int INT_00eb9b20;
__declspec(selectany) float FLOAT_00eb9b1c;
__declspec(selectany) byte UNK_Unused_00eb9b10[12];
__declspec(selectany) undefined4 DAT_00eb9b0c;
__declspec(selectany) int INT_ARRAY_00eb9afc[4];
__declspec(selectany) undefined4 DAT_00eb9af8;
__declspec(selectany) undefined4 DAT_00eb9af4;
__declspec(selectany) int DAT_UnknownBinkIndex;
__declspec(selectany) byte UNK_Unused_00eb9aec[4];
__declspec(selectany) int INT_00eb9ae8;
__declspec(selectany) char CHAR_ARRAY_00eb9ac8[32];
__declspec(selectany) dword DWORD_00eb9ac4;
__declspec(selectany) int INT_00eb9ac0;
__declspec(selectany) int INT_ARRAY_00eb96d8[250];
__declspec(selectany) TCHAR DAT_ArrayOfStoredMenuStrings[33][1024];
__declspec(selectany) int INT_ARRAY_00eb1238[40];
__declspec(selectany) undefined4 DAT_00eb1234;
__declspec(selectany) int INT_00eb1230;
__declspec(selectany) int INT_ARRAY_00eb0e48[250];
__declspec(selectany) char CHAR_00eb0e44;
__declspec(selectany) int DAT_00eb0e40;
__declspec(selectany) undefined4 DAT_RenderRelatedY;
__declspec(selectany) byte UNK_Unused_00eb0e34[8];
__declspec(selectany) int INT_00eb0e30;
__declspec(selectany) float FLOAT_00eb0e2c;
__declspec(selectany) int INT_00eb0e28;
__declspec(selectany) int INT_ARRAY_00eb0b28[48][4];
__declspec(selectany) int INT_00eb0b24;
__declspec(selectany) undefined4 DAT_00eb0b20;
__declspec(selectany) byte UNK_Unused_00eb0b1c[4];
#ifdef OPENSHC_EXTREME
__declspec(selectany) char DAT_ExtremeTrailCsvField[1000];
#endif
__declspec(selectany) DWORD TIME_LastThanksBikPlaybackTime;
__declspec(selectany) byte UNK_Unused_00eb0b14[4];
__declspec(selectany) int INT_ARRAY_00eb0af0[9];
__declspec(selectany) TCHAR CHAR_ARRAY_00eb0ab0[64];
__declspec(selectany) OpenSHC::IO::SkMasters2Data DAT_SkMasters2Data;
__declspec(selectany) OpenSHC::IO::SkMasterDataEntry DAT_SkMasterDataEntry;
__declspec(selectany) int INT_00df5654;
__declspec(selectany) int INT_00df5650;
__declspec(selectany) DWORD DWORD_00df564c;
__declspec(selectany) int INT_00df5648;
__declspec(selectany) int INT_00df5644;
__declspec(selectany) int INT_00df5640;
__declspec(selectany) int INT_00df563c;
__declspec(selectany) undefined4 DAT_UnknownTime_01;
__declspec(selectany) byte UNK_Unused_00df5618[32];
__declspec(selectany) int INT_ARRAY_00df5598[32];
__declspec(selectany) int DAT_CopyOfScenarioGold;
__declspec(selectany) int INT_00df5590;
__declspec(selectany) undefined4 DAT_00df558c;
__declspec(selectany) undefined4 DAT_00df5588;
__declspec(selectany) int INT_00df5584;
__declspec(selectany) int INT_00df5580;
__declspec(selectany) int INT_00df557c;
__declspec(selectany) int TUT_RotateMapHappened;
__declspec(selectany) int INT_00df5574;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum DAT_FileDoesntExist;
__declspec(selectany) int DAT_00df556c;
__declspec(selectany) DWORD DWORD_00df5568;
__declspec(selectany) int INT_00df5564;
__declspec(selectany) undefined4 DAT_00df5560;
__declspec(selectany) int DAT_00df555c;
__declspec(selectany) int DAT_00df5558;
__declspec(selectany) int INT_00df5554;
__declspec(selectany) int DAT_TutorialCurrentStep;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum DAT_DisableTutorialRestrictions;
__declspec(selectany) DWORD DWORD_00df5548;
__declspec(selectany) undefined4 DAT_00df5544;
__declspec(selectany) undefined4 DAT_00df5540;
__declspec(selectany) int DAT_CheatCodeStringTrackerIndex;
__declspec(selectany) undefined4 DAT_00df5538;
__declspec(selectany) DWORD DWORD_00df5534;
__declspec(selectany) undefined4 DAT_00df5530;
__declspec(selectany) int INT_00df552c;
__declspec(selectany) int INT_GameLoopTimeDataIndex;
__declspec(selectany) int DAT_GameLoopDurationBuffer[100];
__declspec(selectany) int DAT_TickRateBuffer[100];
__declspec(selectany) undefined4 DAT_00df5200;
__declspec(selectany) undefined4 DAT_00df51fc;
__declspec(selectany) undefined4 DAT_00df51f8;
__declspec(selectany) undefined4 DAT_00df51f4;
__declspec(selectany) undefined4 DAT_00df51f0;
__declspec(selectany) OpenSHC::UI::DisplayElement* DAT_PointerToDisplayElementStackTop;
__declspec(selectany) undefined4 DAT_00df42b0;
__declspec(selectany) undefined4 DAT_Time_Allies1;
__declspec(selectany) undefined4 DAT_LastTeamMemberIndex;
__declspec(selectany) OpenSHC::UI::MenuModal* DAT_ModalMenuArrayPointerToStackTop;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOL_RelatedToInitialGranaryAndKeepPlacement;
__declspec(selectany) int DAT_AlliesCount;
__declspec(selectany) undefined4 DAT_00df4298;
__declspec(selectany) int DAT_EnemyArrayIndex;
__declspec(selectany) undefined4 DAT_00df4290;
__declspec(selectany) int DAT_SentOrRequestedGoodsAmount;
__declspec(selectany) undefined4 DAT_00df4288;
__declspec(selectany) undefined4 DAT_00df4284;
__declspec(selectany) int DAT_SomeTeamMemberPlayerIDArray[6];
__declspec(selectany) int DAT_CurrentFramerate;
__declspec(selectany) int DAT_RequestedGoodsByWhoArray[7];
__declspec(selectany) undefined4 DAT_LobbyAddAICurrentlyHoveredAI;
__declspec(selectany) int INT_00df4244;
__declspec(selectany) undefined4 DAT_00df4240;
__declspec(selectany) undefined4 DAT_00df423c;
__declspec(selectany) int DAT_CurrentClimbDataID;
__declspec(selectany) DWORD TIME_LoadSaveBar;
__declspec(selectany) DWORD TIME_IdentityOptions;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum UI_MissionModeIntent;
__declspec(selectany) int DAT_MillisecCarry;
__declspec(selectany) DWORD TIME_EnumerateSessionsMoment;
__declspec(selectany) undefined4 UI_NetworkSessionsShadeLogic;
__declspec(selectany) OpenSHC::Game::Skirmish::SkirmishLobbySetupStructure SEC_SkirmishLobbySetupStructure;
__declspec(selectany) __declspec(align(4)) byte UNK_Unused_00df3d2c[1004];
__declspec(selectany) _GUID DPLAY_CurrentSessionGUID;
__declspec(selectany) IDirectPlay4* DPLAY_InterfacePointer;
__declspec(selectany) OpenSHC::Game::Skirmish::SkirmishLobbySetupStructureLongName
    DAT_SkirmishLobbySetupStructureLongMapName;
__declspec(selectany) OpenSHC::Audio::SoundEffectsHelperData1 DAT_SoundEffectsHelperData1;
__declspec(selectany) TCHAR DAT_CurrentResourceCoreName[1000];
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_LIGHT_GREY;
__declspec(selectany) _LARGE_INTEGER DAT_PerformanceCounterFrequency;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_DARK_GREEN;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_VERY_DARK_GREY;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_GREYISH_YELLOW;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_BRIGHT_YELLOW;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_BLACK;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_LIME;
__declspec(selectany) undefined4 TIME_QueryMargin;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_RED;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_DARK_RED;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_DARK_LIME;
__declspec(selectany) float FLOAT_Between1and0dot2;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_VERY_SOFT_YELLOW;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_DARK_CYAN_GREY;
__declspec(selectany) undefined4 DAT_00df33ac;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_DARK_GRAYISH_GREEN;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_VIVID_BLUE;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_BLUE;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum DAT_HasNoQueryPerformanceFrequency;
__declspec(selectany) float FLOAT_Between1And5;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_MODERATE_GREEN;
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_WHITE;
__declspec(selectany) undefined4 TIME_PreviousQuery;
__declspec(selectany) DWORD TIME_MercPostAudio;
__declspec(selectany) OpenSHC::Map::Units::UnitTypeInt DAT_ClickedMercUnitType;
__declspec(selectany) DWORD TIME_ClickedMercUnitTypeMoment;
__declspec(selectany) DWORD DWORD_00df3378;
__declspec(selectany) undefined4 DAT_00df3374;
__declspec(selectany) DWORD DWORD_00df3370;
__declspec(selectany) DWORD DWORD_00df336c;
__declspec(selectany) int INT_00df3368;
__declspec(selectany) DWORD DWORD_00df3364;
__declspec(selectany) int INT_00df3360;
__declspec(selectany) int INT_00df335c;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum DAT_EnoughGoldForRequestedUnit;
__declspec(selectany) int DAT_DisableMercPostPortraits;
__declspec(selectany) int INT_00df3350;
__declspec(selectany) undefined4 DAT_00df334c;
__declspec(selectany) undefined4 DAT_00df3348;
__declspec(selectany) wchar_t DAT_ARRAY_00df2b78[1000];
__declspec(selectany) wchar_t HLP_WCHAR_Buffer[256];
__declspec(selectany) int INT_00df2970;
__declspec(selectany) undefined4 DAT_00df296c;
__declspec(selectany) int INT_00df2968;
__declspec(selectany) undefined4 DAT_00df2964;
__declspec(selectany) int DAT_CounterFoodWarningInterval;
__declspec(selectany) undefined4 DAT_RotateMapOrPullDownTerrain;
__declspec(selectany) dword TIME_LastVisualLoadingBarUpdate;
__declspec(selectany) int DAT_PictureNumToGmIDArray_UNUSED[116000];
__declspec(selectany) short DAT_BlendFilterArrays[33][64][4];
__declspec(selectany) uint DAT_LoadingBarProgress;
__declspec(selectany) pointer TGX_StreamRunHandlers[32];
__declspec(selectany) int GMFirstPictureIndex[240];
__declspec(selectany) int DAT_GMImageOffsets[116000];
__declspec(selectany) int DAT_GMImageSizes[116000];
__declspec(selectany) pointer TGX_RepeatRunHandlers[32];
__declspec(selectany) pointer PTR_ARRAY_00c9a490[32];
__declspec(selectany) OpenSHC::IO::Graphics::ImageHeaders DAT_GMImageHeaders;
__declspec(selectany) pointer PTR_ARRAY_Unknown_UnitGMHeights[32];
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOLEnum_00b9870c;
__declspec(selectany) float FLOAT_00b98708;
__declspec(selectany) float FLOAT_00b98704;
__declspec(selectany) float DAT_SFXFadeDeltaAccumulator;
__declspec(selectany) OpenSHC::Audio::SFX::SFXFadeStateInt DAT_SFXFadeState;
__declspec(selectany) float FLOAT_00b986f8;
__declspec(selectany) int DAT_GL_Counter;
__declspec(selectany) undefined4 DAT_00b986f0;
__declspec(selectany) float FLOAT_00b986ec;
__declspec(selectany) float FLOAT_00b986e8;
__declspec(selectany) DWORD DAT_SFX_Cooldown_WeAreUnderAttack;
__declspec(selectany) int DAT_VictoryMusicVariation;
__declspec(selectany) char DAT_LastSpeechSFXFilename[64];
__declspec(selectany) undefined4 DAT_00b9869c;
__declspec(selectany) int INT_00b98698;
__declspec(selectany) int DAT_TotalUnitValueLossesEnemyHistory[10];
__declspec(selectany) dword DWORD_LatestPLayerStatusMessageTime;
__declspec(selectany) int DAT_CurrentPlayerRanking;
__declspec(selectany) int INT_00b98664;
__declspec(selectany) dword DAT_KeepEnclosementCooldown;
__declspec(selectany) undefined4 DAT_IsKeepEnclosed;
__declspec(selectany) int DAT_CurrentPlayerUnitLosses;
__declspec(selectany) int DAT_CurrentPlayerUnitLossesHistory[10];
__declspec(selectany) int DAT_DestroyedBuildingsCountHistory[5];
__declspec(selectany) dword DWORD_KeepEnclosementTimer;
__declspec(selectany) int DAT_SFXAmbientEventCountersRescaled[10];
__declspec(selectany) int Dat_UnitValueLossesHistoryPerEnemyPlayer[9][10];
__declspec(selectany) int INT_00b98484;
__declspec(selectany) int DAT_UnitValueLossesPerEnemyPlayer[9];
__declspec(selectany) int DAT_00b9845c;
__declspec(selectany) int INT_00b98458;
__declspec(selectany) undefined4 DAT_00b98454;
__declspec(selectany) undefined4 DAT_00b98450;
__declspec(selectany) int INT_00b9844c;
__declspec(selectany) int DAT_00b98448;
__declspec(selectany) undefined4 DAT_WifeID;
__declspec(selectany) undefined4 DAT_HusbandID;
__declspec(selectany) undefined4 DAT_00b9843c;
__declspec(selectany) OpenSHC::Map::Units::UnitTypeInt DAT_HusbandUnitType;
__declspec(selectany) OpenSHC::Map::Units::UnitTypeInt DAT_WifeUnitType;
__declspec(selectany) int DAT_00b98430;
__declspec(selectany) int DAT_00b9842c;
__declspec(selectany) int DAT_00b98428;
__declspec(selectany) undefined4 DAT_00b98424;
__declspec(selectany) undefined4 DAT_00b98420;
__declspec(selectany) undefined4 DAT_00b9841c;
__declspec(selectany) DWORD TIME_PreviousClick;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOLEnum_00b98414;
__declspec(selectany) DWORD DWORD_00b98410;
__declspec(selectany) int INT_00b9840c;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOL_WasInteracting;
__declspec(selectany) OpenSHC::WindowsHelper::Enums::BOOLEnum BOOLEnum_00b98404;
__declspec(selectany) int INT_00b96124;
__declspec(selectany) int INT_00b96120;
__declspec(selectany) int DAT_IntroStep;
__declspec(selectany) int DAT_IntroBlendStrength;
__declspec(selectany) undefined4 DAT_IntroTransitionStep;
__declspec(selectany) undefined4 DAT_00b96110;
__declspec(selectany) undefined4 DAT_00b9610c;
__declspec(selectany) undefined4 DAT_00b96108;
__declspec(selectany) byte UNK_Unused_00b96104[4];
__declspec(selectany) int INT_00b96100;
__declspec(selectany) int INT_00b960fc;
__declspec(selectany) undefined4 DAT_00b960f8;
__declspec(selectany) int DAT_00b960f4;
__declspec(selectany) int INT_00b960f0;
__declspec(selectany) int INT_00b960ec;
__declspec(selectany) int DAT_ButtonBackgroundBlendStrength;
__declspec(selectany) int INT_00b960e4;
__declspec(selectany) int INT_00b960e0;
__declspec(selectany) undefined4 DAT_00b960dc;
__declspec(selectany) dword DAT_IntroTimestamp;
__declspec(selectany) int INT_00b960d4;
__declspec(selectany) int INT_00b960d0;
__declspec(selectany) int INT_00b960cc;
__declspec(selectany) int DAT_SH1_SiegeAdvancedMode;
__declspec(selectany) int INT_ARRAY_00b960b8[4];
__declspec(selectany) undefined4 DAT_SiegeRemainingPoints;
__declspec(selectany) int INT_00b960b0;
__declspec(selectany) int DAT_UnitTypeRelatedCounter[80];
__declspec(selectany) int INT_00b95f6c;
__declspec(selectany) int INT_00b95f68;
__declspec(selectany) int INT_00b95f64;
#ifdef UNICODE
__declspec(selectany) TCHAR DAT_MapNameCache[1002];
#else
__declspec(selectany) TCHAR DAT_MapNameCache[1004];
#endif
__declspec(selectany) int INT_00b95b74;
__declspec(selectany) undefined4 DAT_00b95b70;
__declspec(selectany) undefined4 DAT_00b95b6c;
__declspec(selectany) undefined4 DAT_00b95b68;
__declspec(selectany) int INT_00b95b64;
__declspec(selectany) int DAT_AIVPlacementFit[9];
__declspec(selectany) undefined4 DAT_00b95b3c;
__declspec(selectany) undefined4 DAT_MapMissionType;
__declspec(selectany) int INT_00b95b34;
__declspec(selectany) byte UNK_Unused_00b95b30[4];
__declspec(selectany) int INT_00b95b2c;
__declspec(selectany) int DAT_HighlightedSkirmishType;
__declspec(selectany) byte UNK_Unused_00b95b20[8];
__declspec(selectany) DWORD DWORD_00b95b1c;
__declspec(selectany) int DAT_SiegeInformationArray[7][3];
__declspec(selectany) int DAT_MapEditorProperties_ClickedButton;
__declspec(selectany) DWORD TIME_IntroVideo_Prepare;
__declspec(selectany) int INT_00b95abc;
__declspec(selectany) int INT_00b95ab8;
__declspec(selectany) int DAT_SiegeInformationArray_2[4][7][3];
__declspec(selectany) int DAT_MainMenuSwingSwordBool;
__declspec(selectany) int INT_00b95960;
__declspec(selectany) int DAT_UnknownGFXIndex;
__declspec(selectany) int INT_00b95958;
__declspec(selectany) int INT_00b95954;
__declspec(selectany) int INT_00b95950;
__declspec(selectany) byte UNK_Unused_00b9594c[4];
__declspec(selectany) undefined4 DAT_SFX_Interval_Campfire;
__declspec(selectany) __declspec(align(4)) byte UNK_Unused_00b9578c[444];
__declspec(selectany) int DAT_CurrentBuildingID;
__declspec(selectany) byte UNK_Unused_00b95784[4];
__declspec(selectany) int DAT_CurrentEntityID;
#ifdef OPENSHC_CJK
__declspec(selectany) int DAT_Unknown60CheckTime;
// Space the Chinese and Japanese versions have among the colours and the resource name, which nothing uses (named by
// their address there; GLOBAL markers STRONGHOLDCRUSADER_CHINESE and _JAPANESE)
__declspec(selectany) __declspec(align(4)) byte UNK_Unused_00df5534[260];
__declspec(selectany) __declspec(align(4)) byte UNK_Unused_00df563c[132];
__declspec(selectany) byte UNK_Unused_00df56c4[4];
__declspec(selectany) byte UNK_Unused_00df56e8[4];
__declspec(selectany) byte UNK_Unused_00df5714[4];
#endif
#ifdef UNICODE
// and between the two resource names, which every language version has
__declspec(selectany) __declspec(align(4)) byte UNK_Unused_00df5b00[16];
#endif

} // namespace OpenSHC
