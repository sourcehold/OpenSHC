#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Walls/WallConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BOULDERS;
    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
    using OpenSHC::Map::LogicHelpers::L_IRON;
    using OpenSHC::Map::LogicHelpers::L_LOW_WALL;
    using OpenSHC::Map::LogicHelpers::L_PEBBLES;
    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_TREE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;
    using OpenSHC::Map::Walls::WALL_HIGH_CRENAL_HEIGHT;
    using OpenSHC::Map::Walls::WALL_HIGH_HEIGHT;
    using OpenSHC::Map::Walls::WALL_LOW_CRENAL_HEIGHT;
    using OpenSHC::Map::Walls::WALL_LOW_HEIGHT;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00503820
    // FUNCTION: STRONGHOLDCRUSADER 0x005034A0
    void TileMapState::placeDefensiveStructureTile(int playerID, int x, int y, MappersEnum mapper)
    {
        this->validateWallPlacementAtTile(playerID, x, y, mapper);
        if (this->illegalBuild) {
            return;
        }

        int tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
        short command = mapper;
        this->DamageLayer[tile] = 0;
        this->HeightLayer[tile] = this->DefaultHeightLayer[tile];
        if (command == OpenSHC::Map::M_MAPPER_WALL) {
            this->HeightLayer[tile] = this->DefaultHeightLayer[tile] + WALL_HIGH_HEIGHT;
        } else if (command == OpenSHC::Map::M_MAPPER_WOODWALL) {
            this->HeightLayer[tile] = this->DefaultHeightLayer[tile] + WALL_LOW_HEIGHT;
        } else if (command == OpenSHC::Map::M_MAPPER_CRENAL) {
            this->LogicLayer[tile] |= L_CRENEL;
            byte& height = this->HeightLayer[tile];
            height += WALL_HIGH_CRENAL_HEIGHT;
#if defined(UNICODE) && !defined(OPENSHC_CJK)
            // Nested in the Russian and Ukrainian versions: the crenel and low crenel arms share these tests there
            if ((x & 1) == 1) {
                if ((y & 1) == 0) {
                    this->LogicLayer[tile] |= L_CRENEL_MERLON;
                }
            } else if ((y & 1) == 1) {
                this->LogicLayer[tile] |= L_CRENEL_MERLON;
            }
#else
            if ((x & 1) == 1 && (y & 1) == 0) {
                this->LogicLayer[tile] |= L_CRENEL_MERLON;
            } else if ((x & 1) == 0 && (y & 1) == 1) {
                this->LogicLayer[tile] |= L_CRENEL_MERLON;
            }
#endif
        } else if (command == OpenSHC::Map::M_MAPPER_CRENAL2) {
            this->LogicLayer[tile] |= L_CRENEL;
            byte& height = this->HeightLayer[tile];
            height += WALL_LOW_CRENAL_HEIGHT;
#if defined(UNICODE) && !defined(OPENSHC_CJK)
            // Nested in the Russian and Ukrainian versions: the crenel and low crenel arms share these tests there
            if ((x & 1) == 1) {
                if ((y & 1) == 0) {
                    this->LogicLayer[tile] |= L_CRENEL_MERLON;
                }
            } else if ((y & 1) == 1) {
                this->LogicLayer[tile] |= L_CRENEL_MERLON;
            }
#else
            if ((x & 1) == 1 && (y & 1) == 0) {
                this->LogicLayer[tile] |= L_CRENEL_MERLON;
            } else if ((x & 1) == 0 && (y & 1) == 1) {
                this->LogicLayer[tile] |= L_CRENEL_MERLON;
            }
#endif
        } else if (command == OpenSHC::Map::M_MAPPER_STAIR1) {
            this->LogicLayer[tile] |= L_STAIRS;
            this->HeightLayer[tile] += 80;
        } else if (command == OpenSHC::Map::M_MAPPER_STAIR2) {
            this->LogicLayer[tile] |= L_STAIRS;
            this->HeightLayer[tile] += 64;
        } else if (command == OpenSHC::Map::M_MAPPER_STAIR3) {
            this->LogicLayer[tile] |= L_STAIRS;
            this->HeightLayer[tile] += 48;
        } else if (command == OpenSHC::Map::M_MAPPER_STAIR4) {
            this->LogicLayer[tile] |= L_STAIRS;
            this->HeightLayer[tile] += 32;
        } else if (command == OpenSHC::Map::M_MAPPER_STAIR5) {
            this->LogicLayer[tile] |= L_STAIRS;
            this->HeightLayer[tile] += 16;
        }

        this->LogicLayer[tile]
            = this->LogicLayer[tile] & ~(L_LOW_WALL | L_BOULDERS | L_PEBBLES | L_IRON) | L_WALL_OR_GATEHOUSE;
        if ((this->LogicLayer[tile] & L_PLAIN2_AND_PITCH) != 0) {
            this->LogicLayer[tile] &= ~L_PLAIN2_AND_PITCH;
            this->HeightLayer[tile] += 4;
        }
        if ((this->LogicLayer[tile] & L_TREE) != 0) {
            int organism = this->OrganismLayer[tile];
            if (organism < countof(DAT_LandscapeState.trees)) {
                DAT_LandscapeState.trees[organism].state = 3;
            }
        }
        if (command == OpenSHC::Map::M_MAPPER_WOODWALL) {
            this->LogicLayer[tile] |= L_LOW_WALL;
        }
        this->WallOwnerLayer[tile] = (this->WallOwnerLayer[tile] & ~WO_OWNER_MASK) | (playerID - 1);
        DAT_PathFindingState.updatePathLinkagesInAllEightDirections(y, tile);
        this->clearMoat(tile);
        DAT_PathFindingState.updateWalkAndPathLayer(7, x, y);
        if (command != OpenSHC::Map::M_MAPPER_STAIR1 && command != OpenSHC::Map::M_MAPPER_STAIR2
            && command != OpenSHC::Map::M_MAPPER_STAIR3 && command != OpenSHC::Map::M_MAPPER_STAIR4
            && command != OpenSHC::Map::M_MAPPER_STAIR5 && command != OpenSHC::Map::M_MAPPER_STAIR6) {
            DAT_BuildingsState.processWallBuildingLoss(playerID, 1, 0, 0);
        }
        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
        DAT_MinimapViewState.triggerMinimapRedraw(1);
    }

}
}
