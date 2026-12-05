#pragma once
#define IMGUI_DEFINE_MATH_OPERATORS
#include <imgui.h>

void DrawStarfield(ImVec2 size, float yaw, float pitch);
void DrawEngineIndicator(ImVec2 size, float val);
void DrawADI(ImVec2 size, float pitch, float bank, float yaw);
