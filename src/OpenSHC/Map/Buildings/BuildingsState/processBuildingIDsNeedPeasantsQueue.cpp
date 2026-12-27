#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::Map::Units::UnitType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040F9E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0040F9D0
        void BuildingsState::processBuildingIDsNeedPeasantsQueue(undefined4 playerID)
        {
            // Assigns peasants to the free worker slots of the queued buildings
            for (int i = 0; i < this->DAT_CountOfBuildingsNeedPeasants; ++i) {
                int buildingID = this->DAT_BuildingIDsNeedPeasantsQueue[i];
                if (this->buildings[buildingID].buildingTypeBasedEmployeeCount == 1) {
                    UnitType workerType = (UnitType)DAT_BuildingDefinedData
                                              .WorkerTypeForBuildingType[this->buildings[buildingID].buildingType];
                    int unitID = DAT_UnitsState.assignPeasantToBuilding(workerType, buildingID, playerID, 0);
                    this->assignWorkerToBuilding(buildingID, unitID, 0);
                    continue;
                }

                if (this->buildings[buildingID].buildingType == BT_QUARRY) {
                    if (this->hasWorker(buildingID, 0) == FALSE) {
                        int unitID = DAT_UnitsState.assignPeasantToBuilding(
                            OpenSHC::Map::Units::UT_QUARRYMASON, buildingID, playerID, 0);
                        this->assignWorkerToBuilding(buildingID, unitID, 0);
                    }

                    if (this->hasWorker(buildingID, 1) == FALSE) {
                        int unitID = DAT_UnitsState.assignPeasantToBuilding(
                            OpenSHC::Map::Units::UT_QUARRYMASON, buildingID, playerID, 1);
                        this->assignWorkerToBuilding(buildingID, unitID, 1);
                    }

                    if (this->hasWorker(buildingID, 2) == FALSE) {
                        int unitID = DAT_UnitsState.assignPeasantToBuilding(
                            OpenSHC::Map::Units::UT_QUARRYMASON, buildingID, playerID, 2);
                        this->assignWorkerToBuilding(buildingID, unitID, 2);
                    }

                } else if (this->buildings[buildingID].buildingType == BT_IRONMINE) {
                    if (this->hasWorker(buildingID, 0) == FALSE) {
                        int unitID = DAT_UnitsState.assignPeasantToBuilding(
                            OpenSHC::Map::Units::UT_MINER, buildingID, playerID, 0);
                        this->assignWorkerToBuilding(buildingID, unitID, 0);
                    }
                    if (this->hasWorker(buildingID, 1) == FALSE) {
                        int unitID = DAT_UnitsState.assignPeasantToBuilding(
                            OpenSHC::Map::Units::UT_TRANSPORTMINER, buildingID, playerID, 1);
                        this->assignWorkerToBuilding(buildingID, unitID, 1);
                    }
                } else {
                    // The mill, water pot and cathedral share the code for their three workers
                    UnitType workerType;
                    if (this->buildings[buildingID].buildingType == BT_MILL) {
                        workerType = (UnitType)DAT_BuildingDefinedData.WorkerTypeForBuildingType[BT_MILL];
                    } else if (this->buildings[buildingID].buildingType == BT_WATERPOT) {
                        workerType = (UnitType)DAT_BuildingDefinedData.WorkerTypeForBuildingType[BT_WATERPOT];
                    } else if (this->buildings[buildingID].buildingType == BT_CHURCH) {
                        workerType = (UnitType)DAT_BuildingDefinedData.WorkerTypeForBuildingType[BT_CHURCH];
                        if (this->hasWorker(buildingID, 0) == FALSE) {
                            int unitID = DAT_UnitsState.assignPeasantToBuilding(workerType, buildingID, playerID, 0);
                            this->assignWorkerToBuilding(buildingID, unitID, 0);
                        }

                        if (this->hasWorker(buildingID, 1) == FALSE) {
                            int unitID = DAT_UnitsState.assignPeasantToBuilding(workerType, buildingID, playerID, 1);
                            this->assignWorkerToBuilding(buildingID, unitID, 1);
                        }

                        continue;
                    } else if (this->buildings[buildingID].buildingType == BT_CATHEDRAL) {
                        workerType = (UnitType)DAT_BuildingDefinedData.WorkerTypeForBuildingType[BT_CATHEDRAL];
                    } else {
                        continue;
                    }
                    if (this->hasWorker(buildingID, 0) == FALSE) {
                        int unitID = DAT_UnitsState.assignPeasantToBuilding(workerType, buildingID, playerID, 0);
                        this->assignWorkerToBuilding(buildingID, unitID, 0);
                    }

                    if (this->hasWorker(buildingID, 1) == FALSE) {
                        int unitID = DAT_UnitsState.assignPeasantToBuilding(workerType, buildingID, playerID, 1);
                        this->assignWorkerToBuilding(buildingID, unitID, 1);
                    }

                    if (this->hasWorker(buildingID, 2) == FALSE) {
                        int unitID = DAT_UnitsState.assignPeasantToBuilding(workerType, buildingID, playerID, 2);
                        this->assignWorkerToBuilding(buildingID, unitID, 2);
                    }
                }
            }
        }

    }
}
}
