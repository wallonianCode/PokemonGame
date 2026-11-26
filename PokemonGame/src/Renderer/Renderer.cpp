#include "../../include/PokemonEngine/Renderer/Renderer.hpp"

namespace PokemonEngine
{
    Renderer::Renderer(const Window& window) : window_(window) {}

    void Renderer::initialize()
    {   /**
          * Window: operating-system Window created through GLFW
          * Framebuffer: destination into which OpenGL renders it output.
          *     - each window comes with a default framebuffer. We can choose another one.
          * Viewport: the rectangular region of the framebuffer into which OpenGL maps its 
          *           rendered output.
          */

        /**
          *  usage of a structured binding for quality.
          *  auto to avoid repeating the type uselessly. The binding is explicit enough.
          */
        // 
        const auto [width, height] = window_.get_frame_buffer_size();

        this->update_viewport(width, height);

        // Set the default background color.
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);


    }

    void Renderer::clear()
    {
        /**
         * OpenGL renders into a framebuffer.
         * The default framebuffer associated with the GLFW window contains several buffers:
         *  - Color buffer:     stores the color of each pixel.
         *  - Depth buffer:     store depth information, used to determine which objects are in 
         *                      front of others
         *  - Stencil buffer:   stores stencil information, used for masking and more advanced 
         *                      rendering operations.
         */
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void Renderer::render()
    {
        // Background rendering
        // Sprite rendering
        // Layer Management
        // UI rendering (dialogue boxes, menus, interface elements...)
    }

    // retrieves the current framebuffer dimensions and updates the viewport.
    void Renderer::update_viewport(const int width, const int height)
    {
       //framebuffer is null. This corresponds for example to a minimized window.
        if (width <= 0 || height <= 0)
        {
            // in this case, the default viewport is kept.
            return;
        }
        glViewport(0, 0, width, height);

        std::cout << "Updated viewport: " << width << ", " << height << std::endl;
    }
}