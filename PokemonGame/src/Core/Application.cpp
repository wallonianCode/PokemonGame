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

        this->initialized_ = true;
    }

    void Application::run()
    {
    }

    void Application::shutdown()
    {
    }

}