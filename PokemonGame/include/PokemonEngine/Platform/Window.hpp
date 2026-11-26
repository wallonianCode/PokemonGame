/*
 * Creates the GLFW window. 
 * Process window events.
 */

#ifndef WINDOW_H
#define WINDOW_H

//include glad first because you glad includes itself an OpenGL headers
//and double-checks for the 
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <stdexcept>
#include <iostream>

/** 
  * This class cannot be a singleton because in this case,
  * the whole application and all of its components would 
  * be able to access it.
  * Instead, we take care that a single instance of Window
  * is hold by the main application.
  */

  /**
   * OpenGL cannot, by itself, perform all the tasks necessary 
   * to create a window and display graphics on the screen.
   * OpenGL:
   *    - creates and manages graphic resources (textures, buffers, shaders)
   *    - defines geometric data (such as the vertices of a Pkmn sprite)
   *    - executes rendering operations
   *    - control how objects are drawn onto the screen
   * GLSW:  handles tbe interaction between our application and the OS.
   *    - creates and destroys windows
   *    - handles keyboard and mouse input
   *    - creates an OpenGL context
   *    - process OS window events
   *    - presents the rendered image by swapping buffers.
   * 
   * We could use the Win32 API & WGL for Windows.
   * We could use the X11/GLX or another platform interface for Linux.
   *  -> in order to manager OpenGL content more directly.
   *  But in this case, we would be forced to implement different 
   *  platform-specific code for each OS.
   */

/**
 * Texture: image that we store in graphics memory (GPU memory).
 *   -> This image is then available for the rendering process.
 * Sprite: a 2D visual object in the game.
 *   -> Usually represented by a rectangular piece of geometry 
 *      displaying some or all of the texture.
 * 
 * Shader: small program that runs directly on the GPU and determines
 *         how graphics are processed during rendering.
 *  -> a shader determines certain stages of OpenGL's rendering pipeline.
 *     A vertex shader might:
 *          - transform vertex positions
 *          - apply scaling, rotation & translation.
 *          - pass texture coordinates to the next stage.
 *     A fragment shader might:
 *          - sample a texture
 *          - modify colours
 *          - apply transparency
 *          - calculate lightning effects
 * A shader is only a candidate contribution to a pixel in the 
 * rendering target. Depth testing, blending and other operations 
 * can affect the final result.
 * 
 * Rasterization: process of converting geometric primitives (such as 
 * triangles) into fragments that can potentially contribute to pixels in 
 * an image. 
 *  -> determines which location on a pixel grid are convered by the triangle 
 *     and generates corresponding fragments.
 * 
 * Rendering: process of generating an image from graphical data.
 * 
 * OpenGL Pipeline example:
 *      Game Data -> Vertex Data -> Vertex Shader -> Rasterization -> 
 *      Fragment Shader -> Framebuffer (Rendered Image) -> Display.
 */

 /**
  * 
  */
namespace PokemonEngine
{

    class Window
    {
    public:
        Window() = default;
        /* 
         * Since this class manages an external resource (GLFWindow),
         * we cannot make this destructor default. 
         */ 
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        void initialize(int width, int height, const char* title);

        bool isOpen() const;
        void pollEvents();
        void swapBuffers();

        std::pair<int, int> get_frame_buffer_size() const;

        /**
         * The GLFW user pointer let us associate an arbitrary pointer
         * with a GLFWwindow and retrieve it whenever we receive that 
         * window's handle.
         * 
         * Pointing to the owner of the window is a common and particularly 
         * useful pattern. It allows callbacks to access the application's 
         * state without requiring global variables or singleton objects.
         */
        void set_user_pointer(void* pointer);

        // called upon frame buffer resizing
        void set_framebuffer_size_callback(
            GLFWframebuffersizefun callback
        );

    private:
        GLFWwindow* window_ = nullptr;
};

}

 #endif