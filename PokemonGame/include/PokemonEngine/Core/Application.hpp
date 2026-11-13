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