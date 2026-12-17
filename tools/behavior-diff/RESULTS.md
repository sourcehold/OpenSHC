# Behaviour diff results

Every function below 100% in `status/addresses-SHC-3BB0A8C1.txt` (but `_DllMainCRTStartup`, which is runtime
library code), 64 generated inputs each, against the build of this branch's base commit. See README.md for
what is compared and what "same" is worth.

- **Compared** is how many of the inputs ran to an end the harness can judge. An input that runs out of
  budget on both sides is not compared.
- **Reached** is the share of each side's instructions that at least one input executed. The original's
  share is a lower bound, because its size is estimated from the next known function.
- **Mutants** is how many deliberate one-instruction changes on reached code the harness caught (see
  README.md); a dash means none of the changes it tried was on reached code, or, for the three functions
  run again with a larger budget, that the check was not run.

| Function | Match | Result | Compared | Reached, original / ours | Mutants |
|---|--:|---|--:|--:|--:|
| `setTileSystemMemoryLookupArrays` (0x4e2050) | 45.2% | same | 8/8 (30M budget) | 98% / 100% | - |
| `traceAndCommitPathPlan` (0x4a97d0) | 48.4% | same | 63/64 | 44% / 45% | 0/2 |
| `aiRecruitUnits` (0x4d3ae0) | 50.8% | same | 64/64 | 57% / 57% | 3/6 |
| `renderMap` (0x4e8cf0) | 52.5% | same | 64/64 | 2% / 2% | 0/1 |
| `UpdateKillingPit` (0x41e650) | 52.9% | same | 51/64 | 64% / 63% | 5/5 |
| `executeDefaultCastleAIV` (0x4f0060) | 53.6% | same | 64/64 | 57% / 57% | 2/4 |
| `giveTribeMoveInstruction` (0x5263a0) | 53.8% | same | 64/64 | 33% / 33% | 1/1 |
| `harassBuildingsWithSiegeAI` (0x53d030) | 56.7% | same | 64/64 | 60% / 61% | 4/5 |
| `UpdateCow` (0x542d10) | 57.0% | same | 64/64 | 38% / 40% | 3/5 |
| `MenuItemActionHandler_InGameMenu_UnitSelectionAndControlsUnk` (0x4348d0) | 60.8% | same | 64/64 | 3% / 3% | 1/1 |
| `UpdateGranary` (0x415110) | 60.9% | same | 63/64 | 94% / 96% | 4/6 |
| `computeLineOfSightDistance` (0x402e20) | 61.1% | same | 64/64 | 96% / 95% | 4/6 |
| `giveTribeAnInstruction` (0x527c80) | 61.9% | same | 64/64 | 5% / 6% | 0/1 |
| `LaunchSkirmishGame` (0x441270) | 62.9% | same | 64/64 | 5% / 5% | 1/1 |
| `sellExcessGoods` (0x4d1d60) | 66.9% | same | 56/64 | 86% / 91% | 6/6 |
| `updatePathLinkageLayerAtTileForSomeLogicalReason` (0x499dc0) | 67.1% | same | 64/64 | 83% / 83% | 6/6 |
| `UpdateTrebutchetBuilding` (0x41f7c0) | 67.9% | same | 63/64 | 73% / 71% | 3/3 |
| `determineBuildingPlacementRotation` (0x4fa000) | 68.7% | same | 64/64 | 72% / 75% | 0/5 |
| `UpdateArmory` (0x412730) | 69.4% | same | 64/64 | 79% / 85% | 5/6 |
| `renderMultilineTextUnk` (0x472ef0) | 70.3% | same | 64/64 | 74% / 77% | 4/5 |
| `stopUnitIfNextToTarget` (0x534240) | 70.3% | same | 64/64 | 85% / 88% | 5/6 |
| `processHelpRichTextTokens` (0x45fdc0) | 70.4% | same | 64/64 | 16% / 16% | 0/1 |
| `processSingleplayerEvents` (0x4c31a0) | 71.6% | same | 62/64 | 4% / 4% | 1/1 |
| `pathPlanningForTribe` (0x4a79a0) | 71.7% | same | 62/64 | 90% / 92% | 2/6 |
| `applyUnitTopSpeedDelayBasedOnTribeSize` (0x524ef0) | 72.6% | same | 64/64 | 59% / 64% | 2/3 |
| `recomputeAttackInfo` (0x51e300) | 73.7% | same | 18/64 | 78% / 78% | 1/4 |
| `chooseHusbandAndWife` (0x539df0) | 74.0% | same | 52/64 | 72% / 76% | 2/5 |
| `RenderGreatestLordScreen` (0x4d5810) | 74.1% | same | 38/64 | 65% / 66% | 3/6 |
| `RenderStatusMenu_Army` (0x447fa0) | 75.1% | same | 38/64 | 85% / 85% | 3/6 |
| `findBuildingAccessPoint` (0x4a8860) | 75.9% | same | 60/64 | 96% / 99% | 4/6 |
| `MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand` (0x4451c0) | 76.2% | same | 64/64 | 1% / 1% | 1/1 |
| `useTerrainHeightBrush` (0x502680) | 76.4% | same | 59/64 | 75% / 78% | 3/5 |
| `UpdateSiegeTowerBuilding` (0x41fc90) | 77.0% | same | 63/64 | 69% / 72% | 3/4 |
| `UpdateBatteringRamBuilding` (0x420120) | 77.0% | same | 63/64 | 69% / 72% | 3/4 |
| `UpdateLord` (0x56c560) | 77.1% | same | 64/64 | 14% / 14% | 2/2 |
| `findNearestEnemyAndHeadTowardsIt` (0x54a7b0) | 78.2% | same | 54/64 | 30% / 27% | 1/2 |
| `UpdateShieldBuilding` (0x4205b0) | 78.8% | same | 63/64 | 69% / 71% | 3/4 |
| `updateBuildingPreviewPosition` (0x4e8430) | 78.9% | same | 64/64 | 13% / 13% | 1/1 |
| `RenderDebugNumbersDisplayElement` (0x4af860) | 80.6% | same | 62/64 | 94% / 100% | 4/6 |
| `UpdateTannersWorkshop` (0x4140b0) | 81.2% | same | 64/64 | 60% / 62% | 3/4 |
| `EnumConnectionsCallback` (0x47d5b0) | 81.8% | same | 64/64 | 52% / 52% | 4/5 |
| `bltMapGameSurfaceToScreen` (0x4706e0) | 82.1% | same | 64/64 | 87% / 88% | 2/3 |
| `findNextTileInExistingSearchThatIsModuloDistanceAway` (0x496f90) | 82.5% | same | 64/64 | 84% / 100% | 4/6 |
| `isTribePathToDestinationClear` (0x524ca0) | 82.6% | same | 64/64 | 62% / 72% | 1/4 |
| `SetupSkirmishMode` (0x4c68d0) | 82.6% | same | 64/64 | 31% / 31% | 1/3 |
| `updateTribeCombatStanceBehavior` (0x52a7d0) | 83.7% | same | 64/64 | 28% / 30% | 3/3 |
| `MenuItemActionHandler_UnusedCreateMessageEvent_SetTextUnk` (0x4bfe20) | 84.0% | same | 63/64 | 28% / 36% | 2/3 |
| `UpdateSiegeTower` (0x544750) | 84.2% | same | 64/64 | 18% / 17% | 2/2 |
| `MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus` (0x4476b0) | 84.6% | same | 64/64 | 32% / 31% | 2/3 |
| `computeBuildingCategoryEntryPointAndDestroyEarlierBuilding` (0x456fd0) | 84.8% | same | 63/64 | 63% / 67% | 4/5 |
| `recruitHarrassingSiegeEngines` (0x4cd2a0) | 85.0% | same | 64/64 | 25% / 26% | 1/3 |
| `handleMenuElementsCallbacks` (0x4f4290) | 85.1% | same | 64/64 | 13% / 14% | 1/1 |
| `renderGmOverlayBuilding` (0x4e3980) | 86.0% | same | 64/64 | 5% / 5% | 1/1 |
| `acquireShootTarget` (0x54b0d0) | 86.6% | same | 55/64 | 28% / 28% | 2/4 |
| `playAiLordMessage` (0x4b7c90) | 86.7% | same | 64/64 | 71% / 72% | 3/4 |
| `takeScreenshot` (0x479540) | 86.8% | same | 64/64 | 8% / 8% | - |
| `setConstructionGFXLayerBasedOnPlacementChecks` (0x504f10) | 87.0% | same | 64/64 | 18% / 18% | 3/3 |
| `updateTribeUnitAssignments` (0x527330) | 88.0% | same | 16/64 | 100% / 100% | 2/6 |
| `MenuView_ScenarioDescription_DoEveryFrame` (0x4dd350) | 88.6% | same | 25/64 | 38% / 40% | 4/4 |
| `computeMissionCompletionScore` (0x4bde40) | 88.7% | same | 55/64 | 67% / 69% | 4/5 |
| `computeAIZoneLayer` (0x4a4470) | 88.8% | same | 54/64 | 87% / 90% | 4/6 |
| `RenderBuildingMenu_ChapelAndChurch` (0x43c1e0) | 89.1% | same | 45/64 | 20% / 20% | 2/2 |
| `MenuModalRenderFunction_GreatestLord` (0x4ae0f0) | 89.1% | same | 30/64 | 69% / 70% | 4/5 |
| `processDamageToBuilding` (0x516b80) | 89.5% | same | 64/64 | 20% / 22% | 0/2 |
| `WindowMsgProcessingFunc` (0x4b2ae0) | 89.7% | same | 64/64 | 3% / 3% | 0/1 |
| `MenuItemRenderFunction_Chat_MostButtons` (0x47fd50) | 90.1% | same | 45/64 | 67% / 71% | 2/5 |
| `processEntityHitBuildingOrUnit` (0x407190) | 90.9% | same | 64/64 | 17% / 17% | 0/2 |
| `processPeasantSpawnAndDespawnCycle` (0x45b4a0) | 91.0% | same | 63/64 | 80% / 85% | 4/6 |
| `renderUnits` (0x4e7810) | 91.1% | same | 53/64 | 50% / 50% | 3/4 |
| `discoverMapFiles` (0x477ee0) | 91.2% | same | 64/64 | 50% / 52% | 1/2 |
| `updateTribes` (0x52b860) | 91.2% | same | 54/64 | 48% / 54% | 3/6 |
| `MenuView_CrusadeMap_DoEveryFrame` (0x4de300) | 91.4% | same | 48/64 | 36% / 36% | 3/3 |
| `RenderPlayerInfoOnHoverDisplayElement` (0x4b0390) | 92.2% | same | 64/64 | 50% / 52% | 3/5 |
| `giveBackResourceForDestroyedBuilding` (0x421d70) | 92.4% | same | 53/64 | 44% / 44% | 4/4 |
| `MenuItemRenderFunction_AlliesSendAndRequestGoods_Main` (0x4ad920) | 92.5% | same | 64/64 | 18% / 19% | 2/3 |
| `MenuItemActionHandler_ProgressBarBox_LoadAndSaveGameButtonLogic` (0x4950b0) | 92.9% | same | 64/64 | 19% / 19% | 2/2 |
| `updatePathLinkageTileMapRelatedToGates` (0x499fa0) | 92.9% | same | 64/64 | 56% / 58% | 2/3 |
| `UpdateOutpostBuilding` (0x411540) | 93.0% | same | 64/64 | 52% / 54% | 2/3 |
| `setupBuildingData` (0x420d20) | 93.0% | same | 64/64 | 27% / 28% | 2/3 |
| `applyAIV` (0x4ef0d0) | 93.0% | same | 64/64 | 3% / 4% | - |
| `BlitMapImageWithVerticalClipAndYOffset` (0x454080) | 93.0% | same | 60/64 | 63% / 64% | 3/4 |
| `loadOrSaveGame` (0x4968a0) | 93.1% | same | 64/64 | 26% / 27% | 0/2 |
| `shootProjectile` (0x532700) | 93.2% | same | 64/64 | 34% / 32% | 1/4 |
| `placeRock` (0x4fb4d0) | 93.5% | same | 64/64 | 77% / 78% | 5/6 |
| `budgetFloodFillOnCertainPathLayer` (0x49ddc0) | 94.0% | same | 64/64 | 68% / 71% | 0/3 |
| `playUnitSelectSpeech` (0x521eb0) | 94.1% | same | 49/64 | 53% / 100% | - |
| `evaluateBuildingPlacementAtCursor` (0x504a30) | 94.2% | same | 63/64 | 47% / 50% | 1/4 |
| `sortAttackInfoTribeIDArrayBasedOn` (0x518380) | 94.5% | same | 64/64 | 70% / 72% | 1/5 |
| `drawFlagsAndUnitDestinations` (0x523a30) | 94.7% | same | 64/64 | 22% / 22% | 1/2 |
| `findFreeTileNearby` (0x5371f0) | 94.7% | same | 57/64 | 25% / 25% | 0/1 |
| `renderBltAndFlip` (0x470040) | 94.9% | same | 64/64 | 24% / 25% | 2/2 |
| `RenderMissionObjectivesUnk` (0x4d76a0) | 95.1% | same | 38/64 | 73% / 74% | 3/6 |
| `drawTableCellBackground` (0x4692e0) | 95.2% | same | 56/64 | 99% / 99% | 4/6 |
| `updateAmbientSoundStream` (0x44bce0) | 95.5% | same | 64/64 | 47% / 48% | 2/2 |
| `RenderBuildingMenu_Keep` (0x43a9f0) | 95.5% | same | 34/64 | 86% / 88% | 4/6 |
| `spawnQueuedReinforcementWaves` (0x527440) | 95.7% | same | 27/64 | 5% / 5% | 0/1 |
| `computeMouseTileFromScreenPosition` (0x4e5ed0) | 96.1% | same | 61/64 | 85% / 87% | 4/5 |
| `smallestTribeOfUnitType` (0x4cc990) | 96.2% | same | 64/64 | 74% / 83% | 3/5 |
| `ParseCampaignMapHotspotBitmap` (0x4d6f60) | 96.2% | same | 64/64 | 4% / 4% | - |
| `predictUnitInterceptPosition` (0x521500) | 96.3% | same | 64/64 | 11% / 11% | 0/1 |
| `processEntityDamageToUnit` (0x531920) | 96.3% | same | 64/64 | 32% / 35% | 1/4 |
| `MenuItemRenderFunction_OptionsMenu_Buttons` (0x491840) | 96.5% | same | 45/64 | 64% / 68% | 1/4 |
| `createAnimal` (0x525ba0) | 96.5% | same | 64/64 | 29% / 30% | 2/3 |
| `locatePlayerKeepPositionsOnMinimap` (0x4b5f70) | 96.7% | same | 64/64 | 86% / 89% | 1/5 |
| `recountAttackTroopValue` (0x51fb90) | 96.7% | same | 63/64 | 72% / 77% | 5/5 |
| `MenuItemActionHandler_General_CreateEventCallbackFunction` (0x4c1770) | 97.1% | same | 64/64 | 3% / 4% | 0/1 |
| `createCompoundAddressBasedOnSelectedProvider` (0x47d6a0) | 97.2% | same | 64/64 | 42% / 42% | 2/3 |
| `updateAIStrengthState` (0x4d3320) | 97.2% | same | 63/64 | 62% / 64% | 2/5 |
| `rotateAIV` (0x4ed0b0) | 97.2% | same | 64/64 | 74% / 76% | 5/5 |
| `checkBuildingCanBePlacedHere` (0x5037b0) | 97.3% | same | 56/64 | 31% / 32% | 5/5 |
| `placeBuilding` (0x5162d0) | 97.3% | same | 55/64 | 33% / 36% | 4/4 |
| `MenuItemActionHandler_NewEventAction_Main` (0x4b9c00) | 97.4% | same | 64/64 | 6% / 6% | 0/1 |
| `playRandomBackgroundMusicUnk` (0x47bf20) | 97.5% | same | 64/64 | 3% / 3% | 1/1 |
| `updateUnits` (0x579300) | 97.5% | same | 64/64 | 33% / 36% | 1/2 |
| `computeTribePercentages` (0x5270f0) | 97.7% | same | 64/64 | 88% / 95% | 2/3 |
| `placeOilsmelter` (0x508030) | 98.0% | same | 60/64 | 97% / 98% | 3/4 |
| `determineBuildingEntranceFromCustomArea` (0x41b2b0) | 98.2% | same | 47/64 | 90% / 94% | 5/6 |
| `MenuView_CampaignUnk_Prepare` (0x4dcc90) | 98.2% | same | 63/64 | 64% / 67% | 5/6 |
| `spawnCrowFromNearbyTree` (0x4f3150) | 98.3% | same | 64/64 | 79% / 81% | 4/6 |
| `drawMinimap` (0x4b66c0) | 98.3% | same | 4/8 (30M budget) | 14% / 14% | - |
| `spawnProjectileEntity` (0x404ae0) | 98.4% | same | 64/64 | 55% / 57% | 4/6 |
| `MenuView_RankingGames_DoEveryFrame` (0x4dfb90) | 98.4% | same | 32/64 | 38% / 39% | 0/1 |
| `commandUnitsToLocation` (0x526f00) | 98.4% | same | 64/64 | 33% / 37% | 1/1 |
| `moveTribeToNearbyClearTile` (0x52a640) | 98.4% | same | 64/64 | 80% / 100% | 4/6 |
| `loadMap` (0x4c62c0) | 98.5% | same | 3/8 (30M budget) | 13% / 13% | - |
| `findBestAttackTargetTileWithHeightAndOwner` (0x4a6010) | 98.6% | same | 64/64 | 59% / 61% | 2/3 |
| `moveTribeToIndexedNearbyTile` (0x52a700) | 98.6% | same | 64/64 | 97% / 100% | 5/6 |
| `UpdateMaceman` (0x560700) | 98.7% | same | 64/64 | 13% / 14% | 0/1 |
| `UpdateTower4` (0x41eda0) | 99.0% | same | 64/64 | 83% / 85% | 5/6 |
| `populateDestinationsArrayWithWallTileAndFreeTilePairInSameArea` (0x4a83b0) | 99.0% | same | 59/64 | 92% / 99% | 4/6 |
| `aiDecideOnNewBuildings` (0x4f15c0) | 99.0% | same | 62/64 | 80% / 84% | 5/5 |
| `MenuItemActionHandler_MapEditorLandscaping_QueueCommandCallback` (0x443a30) | 99.1% | same | 64/64 | 29% / 38% | 3/5 |
| `MenuItemActionHandler_TextEditor_Buttons` (0x462340) | 99.1% | same | 64/64 | 26% / 23% | 1/2 |
| `findAndSetNewRallyPointForDeerAndLions` (0x52cab0) | 99.1% | same | 64/64 | 88% / 92% | 2/4 |
| `resetVariousCountsAndStatisticsAndStartGoodsAndResources` (0x455e10) | 99.3% | same | 64/64 | 86% / 94% | 3/5 |
| `restoreSkirmishLobbySetup` (0x490060) | 99.3% | same | 64/64 | 94% / 99% | 1/1 |
| `findLinkageBasedPathOrWalkRadius` (0x497740) | 99.3% | same | 64/64 | 97% / 97% | 3/6 |
| `findAppropriateGridLocationForBuilding` (0x4eee10) | 99.3% | same | 61/64 | 90% / 97% | 4/6 |
| `findSuitableSpawnLocationUnk` (0x497b80) | 99.4% | same | 64/64 | 90% / 92% | 4/6 |
| `MenuItemRenderFunction_Roundtable_Main` (0x4aef70) | 99.5% | same | 64/64 | 46% / 46% | 1/4 |
