#include "../../include/PokemonEngine/Core/Application.hpp"

namespace PokemonEngine
{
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

        //TODO init renderer, game & input
        this->initialized_ = true;

    }

    void Application::run()
    {
 

        while (this->window_.isOpen())
        {
            this->window_.pollEvents();

            //Test OpenGL initialization
            glClearColor(0.2f, 0.3f, 0.8f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

     

            //TODO : update game logic, render current frame.

            this->window_.swapBuffers();
        }
    }

    void Application::shutdown()
    {
        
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