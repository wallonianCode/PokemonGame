#include "../../include/PokemonEngine/Platform/Window.hpp"

namespace PokemonEngine
{
    Window::~Window()
    {
        if (this->window_ != nullptr)
        {
            glfwDestroyWindow(this->window_);
        }

        glfwTerminate();
    }


    void Window::initialize(int width, int height, const char* title)
    {
        // Initializes GLFW and prepares it to create windows and manage input and graphics contexts.
        if (!glfwInit())
        {
            throw std::runtime_error("Failed to initialize GLFW.");
        }

        // A Hint is a requirement or preference that GLFW will use as the glfw window is created.
        // Major versions represent significant evolution steps in the GLFW API.
        // Minor versions merely introduces additional functionality, refinements while remaining 
        // in the same major version.
        // -> we are choosing GLFW version 3.3
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

        /**
         * Core profile: provides the modern OpenGL API while excluding older, deprecated functionality.
         * Compatibility profile: retains much of the older OpenGL functionality alongside modern 
         * features.
         */
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        // The window provides the surface on which we want to display graphics.
        this->window_ = glfwCreateWindow(
            width,
            height,
            title,
            nullptr,
            nullptr
        );

        if (this->window_ == nullptr)
        {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window.");
        }

        /**
         * Asspciates the context belonging to this window with the calling thread.
         * The OpenGL context:  is the environment in which OpenGL operates.
         *       -> holds the OpenGL state & manages the graphic resource and operations 
         *          associated with that context.  
         */
        glfwMakeContextCurrent(this->window_);

        // Initialize GLAD.
        if (!gladLoadGL(glfwGetProcAddress))
        {
            glfwDestroyWindow(window_);
            window_ = nullptr;
            glfwTerminate();
            throw std::runtime_error("Failed to create GLAD window.");
        }


        const int version = gladLoadGL(glfwGetProcAddress);

        if (version == 0)
        {
          throw std::runtime_error("Failed to initialize GLAD.");
        }


    }


    bool Window::isOpen() const
    {
        return !glfwWindowShouldClose(this->window_);
    }


    void Window::pollEvents()
    {
        /**
         * Processes pending events and invoke any pending callbacks registered for them.
         */
        glfwPollEvents();
    }


    void Window::swapBuffers()
    {
        glfwSwapBuffers(this->window_);
    }

    std::pair<int, int> Window::get_frame_buffer_size() const
    {
        int width;
        int height;

        if (this->window_ == nullptr)
        {
          throw std::runtime_error("Window has not been initialized");
        }

        glfwGetFramebufferSize(window_, &width, &height);

        return {width, height};
    }


    void Window::set_user_pointer(void* pointer)
    {
        glfwSetWindowUserPointer(window_, pointer);
    }

    void Window::set_framebuffer_size_callback(
        GLFWframebuffersizefun callback
    )
    {
        glfwSetFramebufferSizeCallback(window_, callback);
    }
}