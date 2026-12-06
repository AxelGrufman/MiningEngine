#pragma once

#include "../Panel.h"

#include <filesystem>

class ContentDrawerPanel : public Panel
{
public:
    explicit ContentDrawerPanel(unsigned int id);

    void draw(EditorContext& context) override;

private:
    std::filesystem::path currentDirectory;
};