#version 330 core

// Outputs colors in RGBA
out vec4 FragColor;

// Inputs the texture coordinates from the Vertex Shader
in vec2 texCoord;

// Texture sampler
uniform sampler2D tex0;

void main()
{
	FragColor = texture(tex0, texCoord);
}
