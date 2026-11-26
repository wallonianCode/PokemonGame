/*
 * Initializes OpenGL
 * Handles drawing & graphics resources
 */

 #ifndef RENDERER_H
 #define RENDERER_H

 namespace PokemonGame 
 {
    class Renderer
    {
    public:
        void initialize();
        void clear();
        void render();
    };

};



 #endif