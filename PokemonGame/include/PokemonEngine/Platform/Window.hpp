/*
 * Creates the GLFW window. 
 * Process window events.
 */

#ifndef WINDOW_H
#define WINDOW_H


#include <GLFW/glfw3.h>

/** 
  * This class cannot be a singleton because in this case,
  * the whole application and all of its components would 
  * be able to access it.
  * Instead, we take care that a single instance of Window
  * is hold by the main application.
  */

namespace PokemonEngine
{

    class Window
    {
    public:
        Window() = default;
        /* 
         * Since this class manages an external resource (GLFWindow),
         * we cannot make this destructor default. 
         */ 
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        void initialize(int width, int height, const char* title);

        bool isOpen() const;
        void pollEvents();
        void swapBuffers();

    private:
        GLFWwindow* window = nullptr;
};

}

 #endif