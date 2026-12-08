#pragma once

#include "Node.h"

DECLARE_ACTION_NODE(NodeHUDCtl)

class NodeHUDCtl : public Node
{
public:
    InputPin<Pin::type::Button> Show;
    InputPin<Pin::type::ButtonPressed> Toggle;
    InputPin<Pin::type::ButtonPressed> Switch;
    InputPin<Pin::type::ButtonPressed> Orbit;
    InputPin<Pin::type::ButtonPressed> Surface;
    InputPin<Pin::type::ButtonPressed> Docking;
    InputPin<Pin::type::ButtonPressed> ToggleColour;
    InputPin<Pin::type::Axis> Intensity;

    OutputPin<Pin::type::Button> OutOrbit;
    OutputPin<Pin::type::Button> OutSurface;
    OutputPin<Pin::type::Button> OutDocking;

    NodeHUDCtl():Node("HUD control") {}
    void RegisterPins() override;
    void UpdateOutputs(bool dryrun) override;

    DECLARE_NODE_TRAITS(NodeHUDCtl)
};
