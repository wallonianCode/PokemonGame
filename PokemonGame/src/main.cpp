#include <iostream>
#include <exception>

#include "../include/PokemonEngine/Core/Application.hpp"

int main()
{
    try
    {
        PokemonEngine::Application application;

        application.initialize();
        application.run();
        application.shutdown();
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}