#pragma once

#include <string>

class EditorContext;

class Panel
{
public:
    Panel(unsigned int id, const std::string& title) : windowName(title + "###Panel_" + std::to_string(id))
    {
    }

    virtual ~Panel() = default;

    virtual void draw(EditorContext& context) = 0;
    virtual void shutdown() {}

    bool isOpen() const
    {
        return open;
    }

protected:
    std::string windowName;
    bool open = true;
};