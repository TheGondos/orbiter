#pragma once
#include "crude_json.h"
#include "imgui.h"
#include <optional>
#include <vector>
#include <string>
#include <list>
#include <map>
#include <memory>
#include <functional>
#include <chrono>
#include <variant>

#include "Pin.h"
#include "NodeKeyBinds.h"

class NodeJoystick;
class Node;

class AxisAssignment {
public:
    NodeJoystick *jsnode;
    int axis = 0;
    Pin::Context context;

    void ToJSON(crude_json::value &out);
    bool FromJSON(crude_json::value &in, std::function<Node *(int)> nodeFromId);
};

class HatAssignment {
public:
    NodeJoystick *jsnode;
    int hat = 0;
    bool flip;

    void ToJSON(crude_json::value &out);
    bool FromJSON(crude_json::value &in, std::function<Node *(int)> nodeFromId);
};

// A button assignment can either be a basic button, or an hat direction
struct ButtonAssignment {
    struct HatButton {
        int hat = 0;
        Pin::hat button;
    };

    NodeJoystick *jsnode = NULL;
    std::variant<int, HatButton> button;

    void ToJSON(crude_json::value &out);
    bool FromJSON(crude_json::value &in, std::function<Node *(int)> nodeFromId);
};

class InputDetector {

    struct AxisRange {
        int min;
        int max;
        AxisRange(int val) {
            min = val;
            max = val;
        }
        int Update(int val) {
            if(val>max) max = val;
            if(val<min) min = val;
            return max - min;
        }
    };

    struct AxisCandidate {
        NodeJoystick *jsnode = NULL;
        int bestRange = 0;
        int axis;
        std::chrono::steady_clock::time_point when;
        bool found = false;

        void Update(NodeJoystick *js, int best, int ax);
        bool Found() { return found; }
    };

    std::vector<Node *> nodes;
    std::unordered_map<NodeJoystick*, std::vector<AxisRange>> axisRanges;
    std::optional<ButtonAssignment> detectedButton;
    std::optional<HatAssignment> detectedHat;
    std::optional<AxisAssignment> detectedAxis;

    AxisCandidate bestCandidate;
public:
    void Reset() {
        detectedButton.reset();
        detectedHat.reset();
        detectedAxis.reset();
        bestCandidate = {};
    }
    void Reset(const std::vector<std::unique_ptr<Node>> &n);
    std::optional<ButtonAssignment> DetectButton();
    std::optional<HatAssignment>    DetectHat();
    std::optional<AxisAssignment>   DetectAxis();
};

class WizardConfig {
public:
    std::optional<AxisAssignment> pitch;
    std::optional<AxisAssignment> bank;
    std::optional<AxisAssignment> yaw;
    std::optional<AxisAssignment> thrusters;
    std::optional<HatAssignment> camera;
    std::optional<ButtonAssignment> modkey;

    struct ModifierBinding {
        ImVec4 color;
        std::optional<ButtonAssignment> button;
    };

    ModifierBinding mod1{ImVec4(0.000f, 0.447f, 0.698f, 1.0f)};
    ModifierBinding mod2{ImVec4(0.902f, 0.624f, 0.000f, 1.0f)};

    enum class Modifier {
        None,
        Mod1,
        Mod2,
        Mod12,
        Any
    };

    struct ActionBinding {
        std::string nodeType;
        std::string pinName;
        Modifier modifier;
        std::optional<ButtonAssignment> button;
    };
    std::vector<ActionBinding> actions;

    struct KeyBinding {
        Modifier modifier;
        std::optional<ButtonAssignment> button;
        NodeKeyBinds::KeyBind bind;
    };

    std::vector<KeyBinding> keybinds;

    void ToJSON(crude_json::value &out);
    bool FromJSON(crude_json::value &in, std::function<Node *(int)> nodeFromId);
};

class ControllerGraph;

class GraphWizard {
public:
    InputDetector detector;
    void ResetDetectors(const std::vector<std::unique_ptr<Node>> &nodes) {
        detector.Reset(nodes);
    }
    struct ActionName {
        std::string displayname;
        std::string internalname;
    };
    std::map<std::string, std::vector<ActionName>> actionsMap;

    WizardConfig wcfg;
    bool DrawWizard(ControllerGraph *graph); // returns true on apply
    void DrawWizardActions(ControllerGraph *graph);
    void CreateGraphFromWizard(ControllerGraph *graph);
    bool AssignButton(const char *str_id, std::optional<ButtonAssignment> &assignment);
};
