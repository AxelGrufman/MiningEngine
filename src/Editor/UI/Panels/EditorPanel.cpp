#include "EditorPanel.h"

#include "../../EditorContext.h"

#include <imgui.h>
#include <glad/gl.h>

void EditorPanel::draw(EditorContext& context)
{
    if (ImGui::Begin(windowName.c_str(), &open))
    {
        ImVec2 availableSize = ImGui::GetContentRegionAvail();

        int width = static_cast<int>(availableSize.x);
        int height = static_cast<int>(availableSize.y);

        if (framebuffer.resize(width, height))
        {
            framebuffer.bind();

            glClearColor(0.4f, 0.3f, 0.2f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            if (context.renderEditorScene)
            {
                context.renderEditorScene(width, height);
            }

            Framebuffer::unbind();

            ImGui::Image(static_cast<ImTextureID>(framebuffer.getColorTexture()), ImVec2(width, height), ImVec2(0, 1), ImVec2(1, 0));
        }
    }

    ImGui::End();
}

void EditorPanel::shutdown()
{
    framebuffer.destroy();
}