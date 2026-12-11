#include "ScriptCompiler.h"

#include <Windows.h>
#include <iostream>

bool ScriptCompiler::compile(const std::filesystem::path& projectPath, const std::filesystem::path& outputDirectory, bool debugBuild)
{
    if (!std::filesystem::is_regular_file(projectPath))
    {
        std::cerr << "[ScriptCompiler] Project file not found!\n";
        return false;
    }

    std::wstring configuration = debugBuild ? L"Debug" : L"Release";
    std::wstring command = L"dotnet build \"" + projectPath.wstring() + L"\" --configuration " + configuration + L" --output \"" + outputDirectory.wstring() + L"\"";

    STARTUPINFOW startupInfo{};
    startupInfo.cb = sizeof(startupInfo);

    PROCESS_INFORMATION processInfo{};

    if (!CreateProcessW(nullptr, command.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startupInfo, &processInfo))
    {
        std::cerr << "[ScriptCompiler] Failed to start compiler!\n";
        return false;
    }

    DWORD waitResult = WaitForSingleObject(processInfo.hProcess, INFINITE);

    DWORD exitCode = 1;
    bool success = waitResult == WAIT_OBJECT_0 && GetExitCodeProcess(processInfo.hProcess, &exitCode) && exitCode == 0;

    CloseHandle(processInfo.hThread);
    CloseHandle(processInfo.hProcess);

    return success;
}