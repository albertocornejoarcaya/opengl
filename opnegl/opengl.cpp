#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
//figura 1
float vertices1[] =
{

	-0.5f, -0.5f, 0.0f,
	 0.5f, -0.5f, 0.0f,
	 0.5f,  0.5f, 0.0f,

	 0.5f,  0.5f, 0.0f,
	-0.5f,  0.5f, 0.0f,
	-0.5f, -0.5f, 0.0f,

	//Lado izquierdo
	-0.5f,  0.5f, 0.0f,
	-0.5f, -0.5f, 0.0f,
	-0.75f, -0.0f, 0.0f,

	//Lado derecho
	 0.5f, 0.5f, 0.0f,
	0.5f,  -0.5f, 0.0f,
	 0.75f,  0.0f, 0.0f

};

//figura 2

float vertices2[] =
{
   -0.25f, -0.5f, 0.0f,
	0.25f, -0.5f, 0.0f,
	0.25f,  0.5f, 0.0f,

	-0.25f, -0.5f, 0.0f,
	0.25f,  0.5f, 0.0f,
	-0.25f, 0.5f, 0.0f,


	//Lado izquiero
	//Arriba
	-0.5f, 0.15f, 0.0f,
	-0.25f,  0.5f, 0.0f,
	-0.25f, 0.15f, 0.0f,

	//Abajo
	-0.5f, -0.15f, 0.0f,
	-0.25f,  -0.5f, 0.0f,
	-0.25f, -0.15f, 0.0f,

	//Centro superior
	-0.5f, 0.15f, 0.0f,
	-0.15f,  -0.25f, 0.0f,
	-0.15f, 0.25f, 0.0f,

	//Centro inferios
	-0.5f, 0.15f, 0.0f,
	-0.15f,  -0.15f, 0.0f,
	-0.5f, -0.15f, 0.0f,


	//Lado derecho
	//abajo
	0.5f, -0.15f, 0.0f,
	0.25f,  -0.5f, 0.0f,
	0.25f, -0.15f, 0.0f,

	//arriba
	0.5f, 0.15f, 0.0f,
	0.25f, 0.5f, 0.0f,
	0.25f, 0.15f, 0.0f,

	//Centro inferior
	0.5f, -0.15f, 0.0f,
	0.15f, 0.25f, 0.0f,
	0.15f, -0.25f, 0.0f,

	//Centro inferior
	0.5f, -0.15f, 0.0f,
	0.15f, 0.15f, 0.0f,
	0.5f, 0.15f, 0.0f

};

//Figura 3
float vertices[] =
{
   0.2f, 0.5f, 0.0f,
	0.4f, 0.5f, 0.0f,
	0.3f,  0.65f, 0.0f,

	0.2f, 0.5f, 0.0f,
	0.4f, 0.5f, 0.0f,
	0.4f, 0.3f, 0.0f,

	0.2f, 0.5f, 0.0f,
	0.2f, 0.3f, 0.0f,
	0.4f, 0.3f, 0.0f,

	0.4f, 0.5f, 0.0f,
	0.3f, 0.3f, 0.0f,
	0.5f, 0.3f, 0.0f,

	0.5f, 0.1f, 0.0f,
	0.3f, 0.3f, 0.0f,
	0.5f, 0.3f, 0.0f,

	0.5f, 0.1f, 0.0f,
	0.3f, 0.3f, 0.0f,
	0.3f, 0.1f, 0.0f,

	0.5f, 0.3f, 0.0f,
	0.5f, 0.1f, 0.0f,
	0.7f, 0.1f, 0.0f,

	0.5f, 0.3f, 0.0f,
	0.7f, 0.3f, 0.0f,
	0.7f, 0.1f, 0.0f,

	0.5f, 0.1f, 0.0f,
	0.7f, 0.1f, 0.0f,
	0.6f, -0.1f, 0.0f

};

const char* VertexShaderData =
"#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"	gl_Position = vec4(aPos, 1.0f);\n"
"}\0";

const char* FragmentShaderData =
"#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"	FragColor = vec4(0.4f, 0.1f, 0.3f, 0.2f);\n"
"}\0";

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

	//Shaders
	//Vertex
	GLuint vertex = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(vertex, 1, &VertexShaderData, NULL);
	glCompileShader(vertex);

	int success;
	char infolog[1024];

	glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(vertex, 1024, NULL, infolog);
		std::cout << "Error en el Shader<" << infolog << ">" << std::endl;
	}
	//fragment
	GLuint fragment = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragment, 1, &FragmentShaderData, NULL);
	glCompileShader(fragment);

	glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(fragment, 1024, NULL, infolog);
		std::cout << "Error en el Shader Fragment<" << infolog << ">" << std::endl;
	}

	//Programa
	GLuint program = glCreateProgram();

	glAttachShader(program, vertex);
	glAttachShader(program, fragment);
	glLinkProgram(program);

	glGetProgramiv(program, GL_LINK_STATUS, &success);

	if (!success)
	{
		glGetProgramInfoLog(program, 1024, NULL, infolog);
		std::cout << "Error en el programa<" << infolog << ">" << std::endl;
	}

	glDeleteShader(vertex);
	glDeleteShader(fragment);

	//Buffers
	unsigned int VBO, VAO, EBO;

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);


	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);


	//Iniciamos
	while (!glfwWindowShouldClose(window))
	{

		//Render - Color
		glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // 0.0f - 1.0f
		glClear(GL_COLOR_BUFFER_BIT);

		//Dibujo
		glUseProgram(program);
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 50);


		// Traspaso de la pantalla 
		glfwSwapBuffers(window);

		// cambio de eventos (congela)
		glfwPollEvents();
	}

	//Limpiamos
	glfwDestroyWindow(window);
	glfwTerminate();
}