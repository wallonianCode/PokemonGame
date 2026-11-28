#include "../../include/PokemonEngine/Core/Application.hpp"

namespace PokemonEngine
{
    Application::Application() : window_(), renderer_(window_) {}

    void Application::initialize()
    {
        if (this->initialized_)
        {
            throw std::logic_error(
                "Application has already been initialized."
            );
        }

        // separates object construction from resource initialization
        this->window_.initialize(1280, 720, "Pokemon Game");
        this->renderer_.initialize();

        window_.set_user_pointer(this);
        window_.set_framebuffer_size_callback(
            &Application::framebuffer_size_callback
        );
        //this->window_.set_user_pointer(this);
        //TODO init renderer, game & input
        this->initialized_ = true;

    }

    void Application::run()
    {
				std::chrono::steady_clock::time_point start, end;
				std::chrono::duration<double> diff;

        while (this->window_.isOpen())
        {
		 		  	start = std::chrono::steady_clock::now();

            this->window_.pollEvents();

            // clear the previous frame.
            this->renderer_.clear();
            // render the current frame.
            this->renderer_.render(); 

            //TODO : update game logic, render current frame.

            this->window_.swapBuffers();
						
						end = std::chrono::steady_clock::now();
						diff = end - start;
        }

				std::cout << "Frame rate: " << 1.0f/diff.count() << std::endl;
		}


    void Application::shutdown()
    {
        
    }


    void Application::framebuffer_size_callback(
        GLFWwindow* window,
        int width, 
        int height)
    {
        auto* application = static_cast<Application*>(
            glfwGetWindowUserPointer(window)
        );

        if (application == nullptr)
        {
            return;
        }

        application->renderer_.update_viewport(width, height);
    }
    

    
    void Application::print_opengl_infos()
    {
       std::cout << "OpenGL Vendor: "
                 << glGetString(GL_VENDOR) << '\n';

       std::cout << "OpenGL Renderer: "
                 << glGetString(GL_RENDERER) << '\n';

       std::cout << "OpenGL Version: "
                 << glGetString(GL_VERSION) << '\n';
    }

}
