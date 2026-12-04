#pragma once

#include <functional>

class EditorContext
{
public:
    std::function<void(int, int)> renderEditorScene;
};