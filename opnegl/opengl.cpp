#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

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
	GLFWwindow* window = glfwCreateWindow(1200, 800, "Mi primera ventana", NULL, NULL);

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

	//Iniciamos

	while (!glfwWindowShouldClose(window))
	{

		glClearColor(0.1f, 0.2f, 0.4f, 1.0f); // 0.0f - 1.0f
		glClear(GL_COLOR_BUFFER_BIT);

		// Traspaso de la pantalla 
		glfwSwapBuffers(window);

		// cambio de eventos (congela)
		glfwPollEvents();

	}

	//Limpiamos
	glfwDestroyWindow(window);
	glfwTerminate();
}
