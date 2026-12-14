#version 330 core

// the texture coordinates gotten from the shader
in vec2 TextCoord;
// output variable representing the fragment's colour.
out vec4 FragColor;

// texture sampler
uniform sampler2D ourTexture;

void main()
{
    // specifies an opaque red colour using RGBA.
    //FragColor = vec4(1.0, 0.0, 0.0, 1.0);

    /**
      * FragColor: the resulting color assigned to the fragment.
      * texture(): GLSL function that samples the texture.
      * Operations unfolds in the following way:
      *     1. The rasterizer determines the texture coordinates
      *        for each fragment.
      *     2. The fragment shader requests a colour at those 
      *        coordinates.
      *     3. The texture sampler determines the resulting colour
      *        according to the filtering and wrapping settings.
      *     4. The fragment shader outputs that color.
      * The sampler is a GPU mechanism that the fragment shader 
      * accesses through a GLSL sampler variable.
      *
      */
    FragColor = texture(ourTexture, TexCoord);
}