#include "../Commands.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/WallAndPitchState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004847E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004845B0
    void Commands::CommandSpawnEntity()
    {
        // the player, the position (x, y and height), the entity type and the owner colour
        DAT_GameSynchronyState.DAT_CommandSize = 9;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                1, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam2,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam3,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam4,
                1, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam5,
                1, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        int readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 1,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam0 = (char)readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam1 = (short)readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam2 = (short)readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam3 = (short)readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 1,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam4 = (char)readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 1,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam5 = (char)readBuffer;
        int const entityID = DAT_EntityState.spawnProjectileEntity(0, DAT_GameSynchronyState.DAT_GameCommandParam0,
            DAT_GameSynchronyState.DAT_GameCommandParam5, DAT_GameSynchronyState.DAT_GameCommandParam1,
            DAT_GameSynchronyState.DAT_GameCommandParam2, DAT_GameSynchronyState.DAT_GameCommandParam3,
            DAT_GameSynchronyState.DAT_GameCommandParam1, DAT_GameSynchronyState.DAT_GameCommandParam2,
            DAT_GameSynchronyState.DAT_GameCommandParam3,
            (OpenSHC::Map::Entities::EntityType)DAT_GameSynchronyState.DAT_GameCommandParam4, 0);
        if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT
            && DAT_GameSynchronyState.DAT_GameCommandParam4 == OpenSHC::Map::Entities::ET_BRAZIER) {
            // readBuffer also receives the gold cost (a local of its own adds a stack slot)
            int stoneCost;
            DAT_BuildingsState.getBuildingCost(OpenSHC::Map::M_MAPPER_BRAZIER, &stoneCost, &readBuffer);
            DAT_BuildingsState.processResourceLoss(
                DAT_GameSynchronyState.DAT_GameCommandParam0, OpenSHC::Game::Resources::RT_GOLD, readBuffer, 0);
        }
        if (DAT_GameSynchronyState.protocolInvokerPlayerID == DAT_GameSynchronyState.currentPlayerSlotID) {
            DAT_WallAndPitchState.startEntityDestructionConfirmation(entityID);
        }
    }

}
}
