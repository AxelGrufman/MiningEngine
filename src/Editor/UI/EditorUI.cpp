#include "EditorUI.h"

#include "Panels/HierarchyPanel.h"
#include "Panels/EditorPanel.h"
#include "Panels/InspectorPanel.h"
#include "Panels/ContentDrawerPanel.h"
#include "Panels/GamePanel.h"
#include "../EditorContext.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>

bool EditorUI::initialize(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();

    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

    ImGui::StyleColorsDark();

    if (!ImGui_ImplGlfw_InitForOpenGL(window, true))
    {
        ImGui::DestroyContext();
        return false;
    }

    if (!ImGui_ImplOpenGL3_Init("#version 330"))
    {
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        return false;
    }
    
    panelManager.createPanel<HierarchyPanel>();
    panelManager.createPanel<EditorPanel>();
    panelManager.createPanel<InspectorPanel>();
    panelManager.createPanel<ContentDrawerPanel>();
    panelManager.createPanel<GamePanel>();
    
    return true;
}

void EditorUI::shutdown()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    panelManager.shutdown();
    
    ImGui::DestroyContext();
}

void EditorUI::beginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();

    ImGui::NewFrame();
}

void EditorUI::draw(EditorContext& context)
{
    context.validateSelection();
    
    topbar.draw(panelManager, context);
    dockspace.draw();

    panelManager.draw(context);
}

void EditorUI::endFrame()
{
    ImGui::Render();

    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    
    if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        GLFWwindow* previousContext = glfwGetCurrentContext();

        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();

        glfwMakeContextCurrent(previousContext);
    }
    panelManager.removeClosedPanels();
}

bool EditorUI::wantsKeyboardInput() const
{
    return ImGui::GetIO().WantCaptureKeyboard;
}