#pragma once

#include "Node.h"

DECLARE_NODE(NodeHat2Buttons)

class NodeHat2Buttons : public Node
{
public:
    InputPin<Pin::type::Hat> in;
    OutputPin<Pin::type::Button> up;
    OutputPin<Pin::type::Button> down;
    OutputPin<Pin::type::Button> left;
    OutputPin<Pin::type::Button> right;

    NodeHat2Buttons():Node("Hat > Buttons") {}
    void RegisterPins() override;
    void UpdateOutputs(bool dryrun) override;

    Pin *GetPinUp();
    Pin *GetPinDown();
    Pin *GetPinLeft();
    Pin *GetPinRight();

    DECLARE_NODE_TRAITS(NodeHat2Buttons)
};
