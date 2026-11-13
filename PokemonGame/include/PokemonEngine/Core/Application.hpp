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
        ~Application();

        // Initialize components in the required sequence
        void initialize();
        // Execute the main loop
        void run();
        // Explicitely shut down components in the required sequence.
        void shutdown();

    private:
    /*
        * Construction follows declaration order
        * Destruction follows reverse declaration order
        * No explicit delete is necessary
        * If construction fails, already-constructed members are destroyed
        */ 
        Window window;
        Input input;
        Renderer renderer;
        Game game;

        bool initialized = false;
    };

 }

 #endif
