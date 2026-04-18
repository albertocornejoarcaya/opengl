#version 330 core
out vec4 FragColor;

uniform float turboActivo;

void main()
{
//Modificar el color de acuerdo al modo de ejecución
	if(turboActivo == 1.0)
	{
		// Modo turbo → rojo
		FragColor = vec4(1.0, 0.1, 0.1, 1.0);
	}
	else
	{
		// Normal → azul
		FragColor = vec4(0.0, 0.5, 1.0, 1.0);
	}
}