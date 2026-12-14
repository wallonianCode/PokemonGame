/*
 * Initializes OpenGL
 * Handles drawing & graphics resources
 */

 #ifndef RENDERER_H
 #define RENDERER_H

 #include <glad/gl.h>
 #include <GLFW/glfw3.h>

 #include <fstream>
 #include <sstream>
 #include <string>
 
 #include <vector>
 #include <array>

 #include "../Platform/Window.hpp"
 
 namespace PokemonEngine
 {
    struct Point2D
    {
      float x, y;
    };


    struct Vertex
    {
      Point2D position, 
              texture_coordinates;
    };

    
    struct Pixel 
    {
      GLubyte r, g, b, a;
    };



    /**
     * static_assert is evaluated at compile time, not at runtime.
     * If sizeof(Pixel) equals 4, compilation proceeds.
     * If it doesn't, compilation fails and reports the assertion.
     */
    static_assert(sizeof(Pixel) == 4);

    
    class Renderer
    {
    public:
        /**
          * Because the renderer constructor accepts only one 
          * argument, C++ can use it for implicit conversions.
          * For example:
          * Renderer renderer = window.
          * The renderer would be correctly constructed, but this 
          * otherwise valid semantics would be confusing.
          */
        explicit Renderer(const Window& window);
        ~Renderer();
        void initialize();
        void clear();
        void render();
        void update_viewport(const int, const int);
        
    private:
        // configure viewport & clear color
        void initialize_viewport();
        // create VBO & VAO
        void initialize_geometry();
        // compile & link shaders
        void initialize_shader_program();
        // generate and upload texture
        void initialize_texture();
        bool check_shader_compilation(const GLuint shader);
        bool check_program_linking(const GLuint program);
     
   
        /**
         * Reference to an existing Window object.
         * The renderer cannot modify the referenced object through 
         * the reference.
         * A double && reference would have meant an object whose 
         * resources might be exploited. (An object that might be 
         * moved from).
         * 
         * A reference enforces the following:
         *  - A Renderer must be associated with an existing Window.
         *  - The reference cannot be null.
         *  - The reference cannot be reassigned to refer to another object.
         *  - The renderer does not own the window.
         * With a pointer, we would need to check on every access the 
         * validity of the pointed object. A pointer only makes sense 
         * if the window is genuinely optional.
         * 
         * The fact that a reference cannot be null is an object invariant:
         * this is a condition that must hold whenever an object is accessible to 
         * its users.
         */
        const Window& window_;

				/*
				 * Identifier of the current vertex buffer object.
				 * The vertex buffer object contains copies of graphical data.
				 * Graphical data are any geometric element added (rectangles etc)
				 * Graphical data are first created and exist on the CPU memory.
				 * The VBO exists on the GPU memory in order to be easily accessed 
				 * by the graphic card.
				 */
				GLuint vbo_id_ = 0;
				GLuint vao_id_ = 0;
        GLuint shader_program_index_ = 0;
        GLuint texture_id_ = 0;
    };
   

};



 #endif
