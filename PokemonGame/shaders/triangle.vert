#version 330 core //we are using GLSL version 3.3

/*
 * This is an input variable for the vertex shader.
 * layout (location = 0): Associates the input with vertex attribute 0.
 * in: indicates that this is an input to the shader.
 * vec2: a two component floating-point vector
 * position: name given to input variable 
 *  (we assume the shader being called on one vertex after the other)
 */
layout (location = 0) in vec2 position;
layout (location = 1) in vec2 texture_coordinates;

out vec2 TexCoord;

/*
 * Actual processing performed by our vertex shader.
 *  
 *    
 */
void main()
{
    /*
     * The vertices positions are translated into homogeneous coordinates
     *  (x,y) -> (x,y,z,w)
     *  w : homogeneous coordinate, used in perspective transformations
     *      W = 1 means there is no perspective scaling applied by the homogeneous divide.
     */
    gl_Position = vec4(position.x, position.y, 0.0, 1.0);
    /**
      * The texture coordinates are simply passed onwards without 
      * modifications.
      */
    TexCoord = texture_coordinates;
}