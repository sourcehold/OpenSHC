#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/MenuViews/InGamePanel.func.hpp"
#include "OpenSHC/DE/SHCDE/eOnScreenText.hpp"
#include "OpenSHC/UI/Enums/DisplayElementPositionModifier.hpp"

#include "OpenSHC/Globals/ConnectAndPathLinkageInfoTextDisplayElement.hpp"

// Defines the ConnectAndPathLinkageInfoTextDisplayElement instance. Its dynamic initializer (0x0059C440) is generated
// by the compiler from this definition.
__declspec(selectany) OpenSHC::UI::DisplayElement OpenSHC::ConnectAndPathLinkageInfoTextDisplayElement(
    (OpenSHC::DE::SHCDE::eOnScreenText)2, 630, 9, 0,
    &OpenSHC::UI::MenuViews::InGamePanel::RenderConnectAndPathLinkageInfoTextDisplayElement,
    (OpenSHC::UI::Enums::DisplayElementPositionModifier)9);

// SYNTHETIC: STRONGHOLDCRUSADEREXTREME 0x0059C870
// SYNTHETIC: STRONGHOLDCRUSADER 0x0059C440
// OpenSHC::`dynamic initializer for 'ConnectAndPathLinkageInfoTextDisplayElement''
