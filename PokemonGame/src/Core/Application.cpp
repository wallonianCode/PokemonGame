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

            //TODO : update game logic, render current frame.

            this->window_.swapBuffers();
        }
    }

    void Application::shutdown()
    {
    }

}
