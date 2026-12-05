#include "NodeHat2Buttons.h"

void NodeHat2Buttons::RegisterPins()
{
    RegisterPin("Hat", in);
    RegisterPin("Up", up);
    RegisterPin("Down", down);
    RegisterPin("Left", left);
    RegisterPin("Right", right);
}

void NodeHat2Buttons::UpdateOutputs(bool dryrun)
{
    up = in & Pin::hat::UP;
    down = in & Pin::hat::DOWN;
    left = in & Pin::hat::LEFT;
    right = in & Pin::hat::RIGHT;
}
