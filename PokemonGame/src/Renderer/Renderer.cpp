#include "../../include/PokemonEngine/Renderer/Renderer.hpp"

namespace PokemonEngine {
Renderer::Renderer(const Window &window) : window_(window) {}

Renderer::~Renderer() {
    glDeleteProgram(shader_program_index_);
    /**
     * A texture object contains:
     * 1. Its dimensions (4x4 in case of the checkerboard example)
     * 2. Its pixel data
     * 3. Its internal pixel format (GL_RG8A8, ...)
     * 4. Its filtering parameters (GL_NEAREST, ...)
     * 5. Its wrapping parameters (GL_CLAMP_TO_EDGE, ...)
     * 
     * The actual implementation and storage management are handled by 
     * the graphics driver.
     * ! this does not erase pixels that have already been rendered into 
     *   the frame buffer.
     */
    glDeleteTextures(1, &texture_id_);
    /**
     * The VAO references the VBO through the vertex attribute
     * configuration established by glVertexAttribPointer().
     *
     * Destroying the vbo does not necessarily destroy its storage
     * immediately: OpenGL retains the buffer object while it remains
     * referenced by a VAO.
     */
    glDeleteVertexArrays(1, &vao_id_);
    glDeleteBuffers(1, &vbo_id_);
 

    texture_id_ = 0;
    vao_id_ = 0;
    vbo_id_ = 0;
}

void Renderer::initialize() {
    this->initialize_viewport();
    this->initialize_geometry();
    this->initialize_shader_program();
    this->initialize_texture();
    // ...
}

void Renderer::clear() {
    /**
     * OpenGL renders into a framebuffer.  * The default framebuffer associated
     * with the GLFW window contains several buffers:
     *  - Color buffer:     stores the color of each pixel.
     *  - Depth buffer:     store depth information, used to determine which
     * objects are in front of others
     *  - Stencil buffer:   stores stencil information, used for masking and more
     * advanced rendering operations.
     */
    glClear(GL_COLOR_BUFFER_BIT);
    glDeleteBuffers(1, &vbo_id_);
}

void Renderer::render() {
    glClear(GL_COLOR_BUFFER_BIT);

    // vertex shader to process the vertex positions
    glUseProgram(shader_program_index_);

    /**
     * Retrieves the location of the sampler uniform.
     * The "uniform sample2D ourTexture" declaration in the fragment 
     * shader tells the GLSL compiler that the shader needs a sampler 
     * through which it can access a texture.
     * Howerver, it does not establish which texture unit the sampler
     * should use.
     * 
     * Out of the GLSL shader program code, OpenGL:
     * 1. Creates shader objects. 
     * 2. Compiles the vertex & fragment shaders.
     * 3. Creates a program object.
     * 4. Attaches the compiled shaders.
     * 5. Links them into an executable shader program.
     * 
     * During execution, OpenGL determines the active uniforms
     * and assigns them locations.
     * 
     * The C++ applications needs to access the active uniforms.
     */
    GLint texture_location =
        glGetUniformLocation(shader_program_index_, "ourTexture");

    /**
     * Assign an integer as a value to the uniform.
     * This integer is a texture unit.
     * Tells OpenGL which texture unit subsequent texture-binding 
     * operations should operate on.
     * GL_TEXTURE0: Background texture
     * GL_TEXTURE1: Character sprite
     * GL_TEXTURE2: Terrain texture
     * GL_TEXTURE3: Interface texture
     */
    glUniform1i(texture_location, 0);

 
    glActiveTexture(GL_TEXTURE0);

    /**
     * GL_TEXTURE_2D is a texture target (a binding point)
     */
    glBindTexture(GL_TEXTURE_2D, texture_id_);

    glBindVertexArray(vao_id_);

    /**
     * GL_TRIANGLES		Interpret every group of three vertices as a
     * triangle. 0				Start with the first index 3
     * Draw six vertices.
     */
    glDrawArrays(GL_TRIANGLES, 0, 6);


    // Later on:

    // Background rendering
    // Sprite rendering
    // Layer Management
    // UI rendering (dialogue boxes, menus, interface elements...)
}

// retrieves the current framebuffer dimensions and updates the viewport.
void Renderer::update_viewport(const int width, const int height) {
    // framebuffer is null. This corresponds for example to a minimized window.
    if (width <= 0 || height <= 0) {
        // in this case, the default viewport is kept.
        return;
    }
    glViewport(0, 0, width, height);

    std::cout << "Updated viewport: " << width << ", " << height << std::endl;
}

void Renderer::initialize_viewport() {
    /**
     * Window: operating-system Window created through GLFW
     * Framebuffer: destination into which OpenGL renders it output.
     *     - each window comes with a default framebuffer. We can choose another
     * one. Viewport: the rectangular region of the framebuffer into which OpenGL
     * maps its rendered output.
     */

    /**
     *  usage of a structured binding for quality.
     *  auto to avoid repeating the type uselessly. The binding is explicit
     * enough.
     */
    const auto [width, height] = window_.get_frame_buffer_size();

    // harmonize window size with buffer size.
    this->update_viewport(width, height);

    // Set the default background color.
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
}

void Renderer::initialize_geometry() {
    /*
     * define the vertex data
     * -> position & texture coordinates.
     */
    //const float vertices[] = {-0.5f, -0.5f, 0.5f, -0.5f, 0.0f, 0.5f};
    // build a rectangle made out of two triangles.
    constexpr Vertex bottom_left = { {-0.5f, -0.5f}, {0.0f, 0.0f} },
                      bottom_right = { {0.5f, -0.5f}, {1.0f, 0.0f} },
                      top_right = { {0.5f, 0.5f}, {1.0f, 1.0f} },
                      top_left = { {-0.5f, 0.5f}, {0.0f, 1.0f} };

    constexpr std::array<Vertex, 6> vertices = {
        bottom_left, bottom_right, top_right, // triangle 1
        bottom_left, top_right, top_left      // triangle 2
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
     * 										  from
     * OpenGL.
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
     * sizeof(vertices) would give the same result
     */
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * vertices.size(), vertices.data(), GL_STATIC_DRAW);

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
     *
     * OpenGL expects the vertex data to be stored in a buffer as a sequence of
     * bytes - it does not inherently know which bytes represent positions,
     * colours, texture coordinates, or anything else.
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
     * Tells OpenGL how to interpret a portion of the data stored in
     * the currently bound VBO as a particular vertex attribute.
     * 0: Identifier that OpenGL uses to distinguish between different attributes
     *	 associated with the vertices.
     *	 For example Id 0 -> describe positional information
     *                Id 1 -> describe the colour to be associated with each
     *vertex OpenGL does not need to know the semantic meaning of an attribute.
     *	 The shader program establishes that meaning.
     * 2:	OpenGL interpets the components of the vertices
     * 					 present in the VBO as pairs.
     * GL_Float: OpenGL does not interpret the original C++
     * 					 declaration of the vertices as a
     *permanent description of buffer's contents. Only the bites corresponding to
     *the vertices's memory usage are copied into the VBO buffer. The C++ type
     *information associated with the original array are not retained! 
     GL_FALSE:
     *Normalization is disabled. Normalizing means converting values to maintain
     *them in the range [0,1] of type float. 2*size_of(float): 
     * Stride. Specifies
     *the distance, in bytes, between the beginning of two consecutive attributes
     *belonging to successive vertices. We could have set it to 0: 0 means that
     *the data are tightly packed, and OpenGL would be able to compute the stride
     *automatically out of this information. Data would not be densely packed
     *should we, for example, add a third unused value to each vertex. {0.5f,
     *-0.5f, 0.0f}... 
     * (void*)0:	Specifies the offset in bytes from the beginning
     *of the currently bound VBO to the first component of the attribute. The
     *offset is applied to the beginning of each vertex. The stride tells OpenGL
     *how far to advance to find the corresponding attribute in the next vertex.
     *
     *			Address = Buffer base address + n x Stride + Offset
     *
     */
    glVertexAttribPointer(0, // vertex attribute index 0
                          2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0);

    glEnableVertexAttribArray(0);


    glVertexAttribPointer(1, 
                          2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, texture_coordinates));
    
    glEnableVertexAttribArray(1);

}

void Renderer::initialize_shader_program() {
    const std::string vertex_shader_path = "PokemonGame/shaders/triangle.vert",
                      fragment_shader_path = "PokemonGame/shaders/triangle.frag";

    std::ifstream vertex_shader_file(vertex_shader_path),
                  fragment_shader_file(fragment_shader_path);

    if (!vertex_shader_file.is_open()) {
        throw std::runtime_error("Failed to load the vertex shader at: " + vertex_shader_path);
    }

    if (!fragment_shader_file.is_open()) {
        throw std::runtime_error("Failed to load the fragment shader at: " + fragment_shader_path);
    }

    /*
     * Vertex shader: small program executed by the GPU for each vertex submitted
     *for rendering. Its primary responsibility is to transform vertex positiions
     *into the coordinate system expected by OpenGL's rendering pipeline. An
     *OpenGL shader object encapsulates the vertex shader's source code and its
     *compiled representation.
     * 	-> Shader Object: represents one shader stage, such as as a
     *vertex/fragment shader.
     *  -> Program Object: combines compiled shaders into an executable program
     *usable for rendering.
     */
    std::stringstream vertex_shader_stream, fragment_shader_stream;

    vertex_shader_stream << vertex_shader_file.rdbuf();
    fragment_shader_stream << fragment_shader_file.rdbuf();

    std::string vertex_shader_source = vertex_shader_stream.str(),
                fragment_shader_source = fragment_shader_stream.str();

    const char *vertex_src = vertex_shader_source.c_str();
    const char *fragment_src = fragment_shader_source.c_str();

    /**
     * shader object creation
     */
    GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);

    /**
     * A shader object has a specific stage, such as vertex, fragment or geometry.
     */
    glShaderSource(vertex_shader, 1, &vertex_src, nullptr);
    glShaderSource(fragment_shader, 1, &fragment_src, nullptr);
    // compile the source
    glCompileShader(vertex_shader);

    this->check_shader_compilation(vertex_shader);

    glCompileShader(fragment_shader);
    this->check_shader_compilation(fragment_shader);

    /**
     * create the program object
     * A program might contain multiple shader stages, provided their interfaces
     * are compatible.
     */
    shader_program_index_ = glCreateProgram();

    // attach the compiled shader objects to the newly created (still empty)
    // program
    glAttachShader(shader_program_index_, vertex_shader);
    glAttachShader(shader_program_index_, fragment_shader);

    /**
     * link the different shaders attached to the program as compiled files,
     * together. Checks that the stages can work together, including compatibility
     * between their inputs & outputs.
     */
    glLinkProgram(shader_program_index_);
    this->check_program_linking(shader_program_index_);

    /**
     * If the shader objects are not detached from the program,
     * OpenGL simply marks them for deletion and wait until the
     * program is himself deleted before deleting them.
     */
    glDetachShader(shader_program_index_, vertex_shader);
    glDetachShader(shader_program_index_, fragment_shader);

    /**
     * now that the program has been created and linked, we no longer
     * need the shader objects associated with this frame.
     */
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
}

void Renderer::initialize_texture() {
    // prepare pixel data
    /**
      * const: guarantees that the an object cannot be modified after initialization
      *        - does not guarantee the value of an object be known at compile time.
      *          Ex: const int texture_with = get_width().
      * constexpr: the value must be usable as a compile-time constant.
      *            -> its initialization must be a constant expression.
      */
    constexpr GLsizei texture_width = 4, texture_height = 4;
    constexpr std::size_t pixel_count =
        static_cast<std::size_t>(texture_width) * static_cast<std::size_t>(texture_height);

    constexpr Pixel black{0, 0, 0, 255}, white{255, 255, 255, 255};
    std::array<Pixel, pixel_count> pixels;

    pixels = {black, white, black, white, 
              white, black, white, black,
              black, white, black, white, 
              white, black, white, black};

    // create and bind an OpenGL texture object.
    /*
     * generate a texture object ID.
     */
    glGenTextures(1, &texture_id_);
    /*
     * makes the texture object the currently bound texture
     * for the specified target.
     */
    glBindTexture(GL_TEXTURE_2D, texture_id_);

    // configure texture parameters.
    /**
     * GL_TEXTURE_MIN_FILTER: filtering when the texture is displayed smaller than
     * its original size. GL_NEAREST: selects the nearest texture pixel when
     * determining the color of a displayed fragment.
     */
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    /**
     * GL_TEXTURE_MAG_FILTER: filtering when the texture is displayed bigger than
     * its original size.
     */
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    /**
     * GL_CLAMP_TO_EDGE: prevents texture coordinates outside
     * 					 the [0, 1] range from repeating the
     * texture. Instead, the edge texels are expanded.
     *   -> The entire texture is located within the [0,1] range.
     *      Texture coordinates outside of this range can be associated
     *      with pixels located inside of the texture.
     *      With the GL_REPEAT option, a pixel located at [1.5,0.5]
     *      should correspond to the position [0.5,0.5].
     *      With the GL_CLAMP option, the same pixel would correspond
     *      to the nearest edge of the texture, which means the position
     * 		[0.5,1].
     *
     * GL_TEXTURE_WRAP_S is referencing the horizontal wrapping.
     * GL_TEXTURE_WRAP_T is referencing the vertical wrapping.
     */
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // upload pixel data
    /*
     * level: corresponds to the base mipmap level.
     * internalFormat: OpenGL should store 8-bit color texels per texel.
     * 				   Supplied values will be converted to this
     * 					 representation. 
		 * border: must be 0 in modern OpenGL. 
		 * format: RGBA color components. 
		 * type: each component is an unsigned byte data: pointer to the
     * 			 first pixel in our CPU-side array.
     */
    glTexImage2D(GL_TEXTURE_2D,    // target
                 0,                // level
                 GL_RGBA8,         // internalFormat
                 texture_width,    // width
                 texture_height,   // height
                 0,                // border
                 GL_RGBA,          // format
                 GL_UNSIGNED_BYTE, // type
                 pixels.data()     // data
    );
}

bool Renderer::check_shader_compilation(const GLuint shader) {
    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (success == GL_FALSE) {
        GLint log_length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);

        if (log_length > 0) {
            std::vector<GLchar> info_log(log_length);

            glGetShaderInfoLog(shader, log_length, nullptr, info_log.data());

            std::cerr << info_log.data() << '\n';
        }

        return false;
    }

    return true;
}

bool Renderer::check_program_linking(const GLuint program) {
    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (success == GL_FALSE) {
        GLint log_length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &log_length);

        if (log_length > 0) {
            std::vector<GLchar> info_log(log_length);
            /*
             * log_length: the maximum number of character the function
             *             is allowed to write into the output buffer.
             *             -> this parameter allows the function to compute
             * 				  how much memory has to be allocated
             * for the information log. nullptr:    actually written_length, this is
             * an output parameter of type GLsizei, which stores the actual number of
             *             characters written into the buffer.
             * info_log.data(): a pointer to the memory area into which OpenGL
             *                  will write the information log
             * 					( Destination buffer for the
             * information log ).
             * 			-> std::vector::data() returns a pointer to the
             * beginning of the memory block containing the vector's elements. Unlike
             * begin(), this member function returns a pointer that is a direct memory
             * address. Furthermore, glGetProgramInfoLog() expects a raw pointer.
             */
            glGetProgramInfoLog(program, log_length, nullptr, info_log.data());

            std::cerr << info_log.data() << '\n';
        }

        return false;
    }

    return true;
}

} // namespace PokemonEngine
