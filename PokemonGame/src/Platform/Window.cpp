#include "../../include/PokemonEngine/Platform/Window.hpp"

namespace PokemonEngine
{
    Window::~Window()
    {
        if (window != nullptr)
        {
            glfwDestroyWindow(window);
        }

        glfwTerminate();
    }


    void Window::initialize(int width, int height, const char* title)
    {

    }

    bool Window::isOpen() const
    {
        return glfwWindowShouldClose(window);
    }

    void Window::pollEvents()
    {

    }

    void Window::swapBuffers()
    {

    }
}