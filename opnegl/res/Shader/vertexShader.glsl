#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

// Variables para recibir el movimiento
uniform float xOffset;
uniform float yOffset;

out vec3 ourColor;

void main()
{
	ourColor = aColor;
    
	// Le sumamos las nuevas coordenadas
	gl_Position = vec4(aPos.x + xOffset, aPos.y + yOffset, aPos.z, 1.0f);
}