#pragma once

#include <string>
#include <unordered_map>
#include <memory>
#include <map>
#include "Joystick.h"
#include <windows.h>
#include "OrbiterSDK.h"
#include "Vessel.h"
#include "NodeCustomActionGroup.h"

class ControllerGraph;
class NodeLegacyControls;

class ControllerWizard : public ImGuiDialog
{
public:
    ControllerWizard():ImGuiDialog("Joystick Wizard", {620,451}) {}
    void OnDraw() override;
};

class ControllerEditor : public ImGuiDialog
{
public:
    ControllerEditor():ImGuiDialog("Joystick Graph") {}
    void OnDraw() override;
};

class InputController {
    static inline ControllerGraph *graph;
    static inline struct {
        float x,y,Rz,throttle;
        int alt, hat;
    } state;
    static inline DWORD m_cmdWizard;
    static inline DWORD m_cmdEditor;
    
    // The key should be an SDL_JoystickID but we don't want to include SDL headers just for that
    // There's a static_assert in the .cpp file to detect if SDL_JoystickID changes type.
    static inline std::unordered_map<uint32_t, std::unique_ptr<Joystick>> joysticks;
    static inline std::unique_ptr<ControllerWizard> wizard;
    static inline std::unique_ptr<ControllerEditor> editor;

    struct ActionContext {
        CbAction cbAction;
        void *context;
        NodeCustomActionGroup *actionGroup;
    };

    static inline std::multimap<Vessel *, ActionContext> vesselActionGroups;
    static inline Vessel *currentVessel;
public:
    static void GlobalInit();
    static void GlobalExit();
    static void GetJoystickCtrl(float ctrl[15]);
    static ControllerGraph *GetGraph() { return graph; }
    static void ScanControllers();
    static ACTIONGROUP_HANDLE RegisterActionGroup(const char *stablename, const char *name, ActionDesc *actionDesc);
    static void UnregisterActionGroup(ACTIONGROUP_HANDLE);

    static void SubscribeActionGroup(ACTIONGROUP_HANDLE h, Vessel *vessel, CbAction cbAction, void *context);
    static void UnsubscribeActionGroup(ACTIONGROUP_HANDLE h, Vessel *vessel);
    static void FocusChanged(Vessel *newVessel);
};
