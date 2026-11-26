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
        Application() = default;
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
