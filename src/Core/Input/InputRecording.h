#pragma once

#include "InputAction.h"
#include "Scene/SceneData.h"

#include <vector>

struct RecordedFrame
{
    float deltaTime = 0.0f;
    std::vector<InputActionEvent> actions;
};

struct InputRecording
{
    SceneData initialState;
    std::vector<RecordedFrame> frames;
};