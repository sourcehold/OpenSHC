// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../SendReceiveMap.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004B10D0
        void SendReceiveMap::MenuItemActionHandler_SendReceiveMap_Main(int action)
        {
            if (action != 3) {
                if (action != 68 || DAT_GameSynchronyState.DAT_MapFileReceivingState != 0) {
                    return;
                }
                DAT_GameSynchronyState.DAT_MapFileReceivingState = 1;
                // The original copies the name and appends the extension inline, so the macro is used here.
                TCHAR fileName[OPENSHC_FILE_NAME_BUFFER_LENGTH]; // the size of the original's buffer
                _tcscpy(fileName,
                    DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                        DAT_MenuTextInputState.DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                            + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected]));
                // ".map"
                _tcscat(fileName, TEXT(S__MAP_005A2294));
                DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, fileName);
                DAT_GameSynchronyState.mapSendingFileSize = DAT_ResourceManager.getCurrentResourceSize();
                DAT_GameSynchronyState.FILEPTR_ReceivedMapFile = NULL;
                // Open the map file once for each player waiting for it (transfer state 1).
                for (int player = 1; player < 9; ++player) {
                    DAT_GameSynchronyState.mapSendRequestStatePerPlayer[player] = 0;
                    DAT_GameSynchronyState.mapSendingByteBufferAddress[player] = 0;
                    DAT_GameSynchronyState.mapTransferTicksPerPlayer[player] = 0;
                    if (DAT_GameSynchronyState.mapTransferStatePerPlayer[player] == 1) {
                        // "rb"
#ifdef UNICODE
                        DAT_GameSynchronyState.mapSendingFileHandles[player] = OpenSHC::OS::_fopen(
                            DAT_ResourceManager.getFileNameOfCurrentActiveResource(), S_RB_005A4E18);
#else
                        char* const resourceFileName = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
                        DAT_GameSynchronyState.mapSendingFileHandles[player]
                            = OpenSHC::OS::_fopen(resourceFileName, S_RB_005A4E18);
#endif
                        DAT_GameSynchronyState.DAT_GameCommandParam0
                            = DAT_MenuTextInputState
                                  .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                                      + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected];
                        DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_GameSynchronyState.mapSendingFileSize;
                        DAT_GameSynchronyState.DAT_GameCommandParam1 = player;
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_START_RECEIVING_MAP_FILE);
                    }
                }
                return;
            }
            if (DAT_GameSynchronyState.DAT_MapFileReceivingState == 1) {
                for (int player = 1; player < 9; ++player) {
                    FILE* const file = DAT_GameSynchronyState.mapSendingFileHandles[player];
                    if (file != NULL) {
                        OpenSHC::OS::_fclose(file);
                        DAT_GameSynchronyState.mapSendingFileHandles[player] = NULL;
                    }
                }
                DAT_GameSynchronyState.DAT_MapFileReceivingState = 0;
            } else if (DAT_GameSynchronyState.DAT_MapFileReceivingState == 2) {
                if (DAT_GameSynchronyState.FILEPTR_ReceivedMapFile != NULL) {
                    OpenSHC::OS::_fclose(DAT_GameSynchronyState.FILEPTR_ReceivedMapFile);
                    DAT_GameSynchronyState.FILEPTR_ReceivedMapFile = NULL;
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = 1;
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ACKNOWLEDGE_OR_CANCEL_MAP_PART);
                }
                DAT_GameSynchronyState.DAT_MapFileReceivingState = 0;
            }
            DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
        }

    }
}
}
