#include <iostream>
#include <windows.h>
#include <GL/gl.h>

/**
  * Compile this file:
  *     g++ .\opengl_info.cpp -o opengl_info.exe -lopengl32 -lgdi32
  */

  /**
    * The OpenGL rendering context is created on top of an already configured drawing 
    * surface. 
    * The drawing surface is the destination into which graphics are rendered.
    * The pixel format defines important characteristics of the drawing surface.
    *           - Width and Height
    *           - Position on the screen
    *           - Relationship with the window.
    *           - Pixel storage and presentation characteristics
    *
    * On Windows, GLFW internally uses WGL to create and manage OpenGL contexts.
    * On Linux, it can use GLX or EGL, depending on the configuration.
    */
int main()
{
    //--------------------------------------------------------------------------------
    //                            WINDOWS GDI: drawing surface
    //--------------------------------------------------------------------------------
    /*
     * HDC = Handle to Device Context
     * A device context: is a Windows object that provides access to a drawing surface.
     *          -> It provides information about how that surface can be drawn to.
     */
    HDC device_context = GetDC(nullptr);

    /*
     * Windows structure
     *   -> describes the properties we want for our drawing surface
     */
    PIXELFORMATDESCRIPTOR pfd{};

    // requirements
    pfd.nSize = sizeof(pfd); //size of the structure in bytes.
    pfd.nVersion = 1;        //structure version
    pfd.dwFlags = PFD_DRAW_TO_WINDOW |  //supports rendering to a window
                  PFD_SUPPORT_OPENGL |  //supports OpenGL
                  PFD_DOUBLEBUFFER;     //supports double-buffering
    pfd.iPixelType = PFD_TYPE_RGBA;     //pixel representation
    pfd.cColorBits = 32;                //nb of bits used for color
    /*
     * double-buffering is particularly important in games:
     *      -> instead of drawing directly into the visible screen, 
     *         we render it into a back buffer and then present the completed image.
     *         -> this prevents flickering and partially rendered buffers.
     */

     /*
      * Evaluates the available pixel formats for the specified device context.
      *   -> they are compared against the requirements described in pfd
      *        -> then returns the best matching format.
      * Some pixel format do not support OPEN_GL.
      */
    int pixel_format = ChoosePixelFormat(device_context, &pfd);
    // use the selected format for our drawing surface.
    SetPixelFormat(device_context, pixel_format, &pfd);

    //---------------------------------------------------------------------------------------
    //                              OPEN GL: Rendering context
    //---------------------------------------------------------------------------------------
    
    // wgl is the Windows-specific interface for establishing and managing OpenGL contexts
    
    /*
     * Handle to Rendering Context
     * rendering context associated with rendering surface is created
     * A rendering context is an OpenGL State environment.
     */
    HGLRC rendering_context =
        wglCreateContext(device_context);

    if (rendering_context == nullptr)
    {
        std::cerr << "Failed to create OpenGL context.\n";
        return -1;
    }

    /*
     * Context made active
     * From that point onwards, OpenGL commands issued by that thread operate through
     * this context.
     * Important point: there may be several threads operating on OpenGL contexts 
     * simultaneously.
     *      - A context cannot be current in multiple threads simultaneously.
     *      - Multiple contexts may share resources.
     *          -> Context A may load textures while Context B renders shared textures.
     */
    wglMakeCurrent(device_context, rendering_context);

    std::cout << "OpenGL Vendor: "
              << glGetString(GL_VENDOR) << '\n';

    std::cout << "OpenGL Renderer: "
              << glGetString(GL_RENDERER) << '\n';

    std::cout << "OpenGL Version: "
              << glGetString(GL_VERSION) << '\n';

    //ressource clean-up process
    wglMakeCurrent(nullptr, nullptr);
    wglDeleteContext(rendering_context);
    ReleaseDC(nullptr, device_context);

    return 0;
}