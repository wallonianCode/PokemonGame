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
        const auto [width, height] = 
					window_.get_frame_buffer_size();
			  
				// harmonize window size with buffer size.
        this->update_viewport(width, height);

        // Set the default background color.
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

				/*
				 * define the vertex data
				 *
				 */
				const float vertices[] = {
					-0.5f, -0.5f,
					0.5f,  -0.5f,
					0.0f,  0.5f
				};

				glGenBuffers(1, &vbo_id_);
				/*
				 * GL_ARRAY_BUFFER is an OpenGL-defined binding point 
				 * that represents an access to a buffer object.
				 * The binding point describes how the buffer is gonna be 
				 * used.
				 * GL_ARRAY_BUFFER Stores vertex attributes, such as positions,
				 *                 colors and texture coordinates.
				 * GL_ELEMENT_ARRAY_BUFFER Stores indices specifying the order
				 *                         in which vertices are referenced 
				 *                         when drawing geometry.
				 * GL_UNIFORM_BUFFER Stores uniform data shared between shaders
				 *                   or shader programs.
				 * GL_PIXEL_PACK_BUFFER Stores pixel data when reading pixels 
				 * 										  from OpenGL.
				 * ...
				 *
				 * A binding represents a state change in OpenGL.
				 */
				glBindBuffer(GL_ARRAY_BUFFER, vbo_id_);

				/*
				 * Upload the vertex data.
				 * GL_STATIC_DRAW: 
				 * 		STATIC: the buffer's data are either specified once
				 *            or very infrequently modified.
				 *    DRAW: Use the buffer's data for rendering operations. 
				 */
				glBufferData(
						GL_ARRAY_BUFFER,
						sizeof(vertices),
						vertices,
						GL_STATIC_DRAW
				);

				/*
				 * The VAO (Vertex Attribute Object) 
				 * represents a configuration we append to a specific VBO. 
				 * 	- Each vertex has two attributes
				 * 	- The attributes are of type float.
				 * 	- The first value represents the X coordinates
				 * 	- ...
				 * 	- Associated RGB values
				 * 	- Associated texture coordinates.
				 * 	- Normal vectors
				 * 	- etc.
				 *
				 * We may reuse the same VBO with different attribute 
				 * configurations.
				 */
				glGenVertexArrays(1, &vao_id_);
				/*
				 * Makes out of a particular VAO the active VAO in the current 
				 * OpenGL context. 
				 * This means selecting the VAO whose configuration you want to 
				 * modify or use.
				 */
				glBindVertexArray(vao_id_);
				
				/*
				 * 2:	OpenGL interpets the components of the vertices 
				 * 					 present in the VBO as pairs.
				 * GL_Float: OpenGL does not interpret the original C++ 
				 * 					 declaration of the vertices as a permanent 
				 * 					 description of buffer's contents.
				 * 					 Only the bites corresponding to the vertices's
				 * 					 memory usage are copied into the VBO buffer.
				 * 					 The C++ type information associated with the 
				 * 					 original array are not retained!
				 *
				 */
			  glVertexAttribPointer(
						0,
						2,
						GL_FLOAT,
						GL_FALSE,
						2* sizeof(float),
						(void*)0
				);

				glEnableVertexAttribArray(0);
    }


    void Renderer::clear()
    {
        /**
         * OpenGL renders into a framebuffer.  * The default framebuffer associated with the GLFW window contains several buffers:
         *  - Color buffer:     stores the color of each pixel.
         *  - Depth buffer:     store depth information, used to determine which objects are in 
         *                      front of others
         *  - Stencil buffer:   stores stencil information, used for masking and more advanced 
         *                      rendering operations.
         */
        glClear(GL_COLOR_BUFFER_BIT);
				glDeleteBuffers(1, &vbo_id_);
    }

    void Renderer::render()
    {
			  glBindVertexArray(vao_id_);
				glDrawArrays(GL_TRIANGLES, 0, 3);
				// vertex shader to process the vertex positions
				// fragment shader to determine the colour of the pixels

				// Later on:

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
