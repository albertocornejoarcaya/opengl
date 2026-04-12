#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <cmath>

#include "src/Shader.h"



float vertices[] =
{

	//Triangulo 1
	//Posición			//Color
-0.5f,-0.5f,0.0f,	1.0f,0.0f,0.0f,
 0.5f,-0.5f,0.0f,	0.0f,1.0f,0.0f,
 0.0f, 0.5f,0.0f,	0.0f,0.0f,1.0f,

 // Triángulo 2
0.4f, 0.4f, 0.0f,   1.0f,0.0f,0.0f,
0.8f, 0.4f, 0.0f,   0.0f,1.0f,0.0f,
0.6f, 0.8f, 0.0f,   0.0f,0.0f,1.0f
};

int main()
{
	//Inicializar GLFW
	glfwInit();

	//Inicializar la version
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	//Crear ventana
	GLFWwindow* window = glfwCreateWindow(1200, 800, "Practica de Campo Semana 03 - Grupo 05", NULL, NULL);

	//Validar la ventana
	if (!window)
	{
		std::cout << "Error en al inicialziación la ventana\n";
		glfwTerminate();
	}

	glfwMakeContextCurrent(window);

	//Validar el glew
	if (glewInit() != GLEW_OK)
	{
		std::cout << "Error en al inicialziación del GLEW\n";
		glfwTerminate();
	}

	//Shader
	Shader myShader("res/Shader/vertexShader.glsl", "res/Shader/fragmentShader.glsl");

	//Buffers
	unsigned int VBO, VAO;

	glGenVertexArrays(1, &VAO);

	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	//Vertices
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	//Colores
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);


	//Iniciamos
	while (!glfwWindowShouldClose(window))
	{

		//Actualización de tiempos y colores
		float time = glfwGetTime();
		float xValue = std::sin(time) / 2.0f + 0.5f; // 0.0f - 1.0f
		float yValue = std::sin(time) / 2.0f + 0.5f; // 0.0f - 1.0f
		float zValue = std::sin(time) / 2.0f + 0.5f; // 0.0f - 1.0f



		// Color dinámico para el fondo
		glClearColor(0.4f * xValue, 0.8f * yValue, 0.7f * xValue, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);


		//Movimiento del triangulo

		// activar shader
		myShader.use();

		/*Calcular el desplazamiento del triángulo
		sin(time) genera un valor entre -1 y 1
		por lo que al multiplicar  * 0.5, lo limita entre -0.5 y 0.5*/


		float movimientox = sin(time) * 0.5f;
		float movimientoy = cos(time) * 0.5f;

		/*Envía el valor de "offset" al Vertex Shader
		Este valor se usa para mover el triángulo en el eje X
		*/
		// Triángulo 1 (izquierda)
		myShader.setFloat("offsetx", movimientox);
		myShader.setFloat("offsety", 0.0f);
		glDrawArrays(GL_TRIANGLES, 0, 3);


		// Triángulo 2 (derecha)
		myShader.setFloat("offsetx", 0.0f);
		myShader.setFloat("offsety", movimientoy);
		glDrawArrays(GL_TRIANGLES, 6, 3);




		//Se usa para cambiar color con el tiempo(efecto animado)
		myShader.setFloat("xColor", xValue);

		//Activa el VAO (Vertex Array Object)
		// Contiene toda la configuración de vértices (posición, color, etc.)
		glBindVertexArray(VAO);

		//Dibuja los vértices como triángulos
		glDrawArrays(GL_TRIANGLES, 0, 3);

		// Traspaso de la pantalla 
		glfwSwapBuffers(window);
		// cambio de eventos (congela)
		glfwPollEvents();



	}

	//Limpiar
	glfwDestroyWindow(window);
	glfwTerminate();

}

