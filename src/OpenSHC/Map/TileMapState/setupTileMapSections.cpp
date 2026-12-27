#include "../TileMapState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00512170
    // FUNCTION: STRONGHOLDCRUSADER 0x00511DF0
    void TileMapState::setupTileMapSections()
    {
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->GfxLayer), 0, this->GfxLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->AlphaGFXLayer), 0, this->AlphaGFXLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->ConstructionGFXLayer), 0, this->ConstructionGFXLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->PillarGFXLayer), 0, this->PillarGFXLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->WallGFXLayer), 0, this->WallGFXLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->FloatingLayer), 0, this->FloatingLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->UnitLayer), 0, this->UnitLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->EntityLayer), 0, this->EntityLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->EntityLayerLT25), 0, this->EntityLayerLT25);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->BuildingLayer), 0, this->BuildingLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->LogicLayer), 0, this->LogicLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->Logic2Layer), 0, this->Logic2Layer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->ChangedLayer), 0, this->ChangedLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->OrganismLayer), 0, this->OrganismLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->DamageLayer), 0, this->DamageLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->MacroLayer), 0, this->MacroLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->HeightLayer), 0, this->HeightLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->DefaultHeightLayer), 0, this->DefaultHeightLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->ShowHiLayer), 0, this->ShowHiLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->MiscDisplayLayer), 0, this->MiscDisplayLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->LuminesenceLayer), 0, this->LuminesenceLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->WallOwnerLayer), 0, this->WallOwnerLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->BuildingWasLayer), 0, this->BuildingWasLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->OccupancyLayer), 0, this->OccupancyLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->AIZoneLayer), 0, this->AIZoneLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->AIInfoLayer), 0, this->AIInfoLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->unitDeathHeatMap), 0, this->unitDeathHeatMap);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->SEC_TileMap1104), 0, this->SEC_TileMap1104);
        DAT_LowLevelMemory.fillMemory_ByteValue(
            sizeof(this->SEC_PathfindingCostTileMap1105), 0, this->SEC_PathfindingCostTileMap1105);

        for (int tile = 0; tile < countof(this->RandomLayer); tile++) {
            SEC_RNG.nextRandomNumber2();
            this->RandomLayer[tile] = SEC_RNG.currentNumber2;
        }
        this->changeMapOrientation(OpenSHC::Map::Enums::MO_NORTH);
        this->DAT_FutureMapOrientation = OpenSHC::Map::Enums::MO_UPPER_LIMIT;
    }

}
}
