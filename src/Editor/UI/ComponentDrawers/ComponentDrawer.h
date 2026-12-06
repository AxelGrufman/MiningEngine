#pragma once

#include <flecs.h>
#include <string>

class EditorContext;

class ComponentDrawer
{
public:
    explicit ComponentDrawer(const std::string& displayName, bool removable = true, bool disableable = true);
    virtual ~ComponentDrawer() = default;

    bool draw(EditorContext& context, flecs::entity entity);

protected:
    virtual void drawContent(EditorContext& context, flecs::entity entity) = 0;

private:
    std::string displayName;
    bool removable;
    bool disableable;
};