/*
 * Initializes components
 * Manages the main loop
 * Coordinates shutdown
 * 
 * This class is meant to be the composition root of the engine:
 *  - creates the major subsystems (Windows, Renderer, Input, Game)
 *  - controls the lifetime of these subsystems
 *          - does not implement their internal functionality
 */
 #ifndef APPLICATION_H
 #define APPLICATION_H

 #include <stdexcept>
 #include <iostream>
 #include <chrono>

 #include "../Platform/Window.hpp"
 #include "../Game/Game.hpp"
 #include "../Input/Input.hpp"
 #include "../Renderer/Renderer.hpp"


 /*
  * Gives us a logical boundary for the engine's public API
  * Prevents naming conflicts with other libraries
  */
 namespace PokemonEngine
 {
    // engine declarations
    class Application
    {
    public:
        // Construct the application and its components
        Application();
        /**
          * A default destructor destroys the members automatically, 
          * in reverse declaration order.
          * If construction fails, already-constructed members are destroyed
          */
        ~Application() = default;

        /*
         * Initialize components in the required sequence
         * Each component remains responsible for initializing its own resources.
         */ 
        void initialize();
        // Execute the main loop
        void run();
        // Explicitely shut down components in the required sequence.
        void shutdown();

        /*
         * a static method does not implicitly receive a 'this' pointer 
         * as regular methods and threfore respects a callback's signature.
         * 
         * GLFW handles the event.
         * The callback recovers the Application instance through the user pointer.
         * The application delegates the work to the appropriate component.
         */
        static void framebuffer_size_callback(
            GLFWwindow*,
            int width, 
            int height);

    private:
        void print_opengl_infos();

        Window window_;
        Input input_;
        Renderer renderer_;
        Game game_;

        // Prevents accidentally starting the main loop before initialization.
        bool initialized_ = false;
    };

 }

 #endif
