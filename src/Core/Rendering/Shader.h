#pragma once

#include <glad/gl.h>
#include <string>
#include <vector>

class Shader
{
public:
    Shader() = default;

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    bool load(const std::string& vertexPath, const std::string& fragmentPath);
    void use() const;

    GLint getUniformLocation(const char* name) const;

    void destroy();
    
    bool reload();
    void markDirty();
    void reloadIfDirty();

    std::vector<std::string> getSourcePaths() const
    {
        return {vertexSourcePath, fragmentSourcePath};
    }
    
private:
    GLuint programID = 0;
    std::string vertexSourcePath;
    std::string fragmentSourcePath;
    bool dirty = false;
};