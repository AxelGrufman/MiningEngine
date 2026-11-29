#pragma once

class DotNetHost
{
public:
    bool initialize();
    void shutdown();
    
    DotNetHost() = default;

    DotNetHost(const DotNetHost&) = delete;
    DotNetHost& operator=(const DotNetHost&) = delete;
    
    ~DotNetHost();
private:
    void* hostfxrLibrary = nullptr;
};