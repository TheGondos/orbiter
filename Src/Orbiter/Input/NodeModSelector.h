#pragma once

#include "Node.h"

DECLARE_NODE(NodeModSelector)

class NodeModSelector : public Node
{
public:
    InputPin<Pin::type::Button> iMod1;
    InputPin<Pin::type::Button> iMod2;
    OutputPin<Pin::type::Button> oNone;
    OutputPin<Pin::type::Button> oMod1;
    OutputPin<Pin::type::Button> oMod2;
    OutputPin<Pin::type::Button> oMod12;

    NodeModSelector():Node("Mod selector") {}
    void RegisterPins() override;
    void UpdateOutputs(bool dryrun) override;

    DECLARE_NODE_TRAITS(NodeModSelector)
};
