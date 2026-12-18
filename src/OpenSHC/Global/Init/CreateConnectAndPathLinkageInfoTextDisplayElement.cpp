#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/MenuViews/InGamePanel.func.hpp"
#include "OpenSHC/DE/SHCDE/eOnScreenText.hpp"
#include "OpenSHC/UI/Enums/DisplayElementPositionModifier.hpp"

#include "OpenSHC/Globals/ConnectAndPathLinkageInfoTextDisplayElement.hpp"

// Defines the ConnectAndPathLinkageInfoTextDisplayElement instance. Its dynamic initializer (0x0059C440) is generated
// by the compiler from this definition.
template <>
OpenSHC::UI::DisplayElement
    StructResolver::ConstructedInstance<OpenSHC::UI::DisplayElement, Address::SHC_3BB0A8C1_0x00DF4C28>::instance(
        (OpenSHC::DE::SHCDE::eOnScreenText)2, 630, 9, 0,
        OpenSHC::UI::MenuViews::InGamePanel_Func::RenderConnectAndPathLinkageInfoTextDisplayElement::get(),
        (OpenSHC::UI::Enums::DisplayElementPositionModifier)9);

// SYNTHETIC: STRONGHOLDCRUSADER 0x0059C440
// `dynamic initializer for 'StructResolver::ConstructedInstance<OpenSHC::UI::DisplayElement,14634024>::instance''
