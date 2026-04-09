#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

// MISION 1 + 2: Quedarse solo con 4 VERTICES y configurar el COLOR (INTERCALADO)

float vertices[] =
{
    // posiciones        // colores
    -0.5f, -0.5f, 0.0f,  1.0f, 0.5f, 0.0f,
     0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
     0.5f,  0.5f, 0.0f,  1.0f, 1.0f, 0.0f,
    -0.5f,  0.5f, 0.0f,  1.0f, 0.3f, 0.0f,
};

// MISION 1: Establecer INDICES (EBO) para poder graficar con solo 4 vértices
unsigned int indices[] =
{
    0, 1, 2,
    2, 3, 0
};

// VERTEX SHADER (MISION 2): Agregar el atributo de color
const char* VertexShaderData =
"#version 330 core\n"
"layout(location = 0) in vec3 aPos;\n"
//Atributo de color
"layout(location = 1) in vec3 aColor;\n"
"out vec3 vColor;\n"
"void main()\n"
"{\n"
"    gl_Position = vec4(aPos, 1.0);\n"
"    vColor = aColor;\n"
"}\0";


// FRAGMENT SHADER (MISION 3)

const char* FragmentShaderData =
"#version 330 core\n"
"in vec3 vColor;\n"
"out vec4 FragColor;\n"
"uniform float u_time;\n"
"void main()\n"
"{\n"
//Establecer una funcion para la animacion 
"    float intensidad = (sin(u_time) + 1.0) / 2.0;\n"
"    FragColor = vec4(vColor * intensidad, 1.0);\n"
"}\0";

int main()
{
    // Inicializar GLFW
    glfwInit();

    // Configuración de OpenGL
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // Crear ventana
    GLFWwindow* window = glfwCreateWindow(1200, 800, "PC-SEM02 - GRUPO 05", NULL, NULL);

    if (!window)
    {
        std::cout << "Error en la inicialización de la ventana\n";
        glfwTerminate();
    }

    glfwMakeContextCurrent(window);

    // Inicializar GLEW
    if (glewInit() != GLEW_OK)
    {
        std::cout << "Error en la inicialización de GLEW\n";
        glfwTerminate();
    }

    // SHADERS
    GLuint vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &VertexShaderData, NULL);
    glCompileShader(vertex);

    int success;
    char infolog[1024];

    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertex, 1024, NULL, infolog);
        std::cout << "Error Vertex Shader: " << infolog << std::endl;
    }

    GLuint fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &FragmentShaderData, NULL);
    glCompileShader(fragment);

    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragment, 1024, NULL, infolog);
        std::cout << "Error Fragment Shader: " << infolog << std::endl;
    }

    // Programa
    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(program, 1024, NULL, infolog);
        std::cout << "Error en el programa: " << infolog << std::endl;
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    // BUFFERS
    unsigned int VBO, VAO, EBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    // VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // ATRIBUTOS (MISION 2)
    //configuración de atributors
    // Posición
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Color
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // UNIFORM (MISION 3)
    int timeLocation = glGetUniformLocation(program, "u_time");

    // =======================
    // LOOP
    // =======================
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.2f, 0.4f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);

        // Tiempo dinámico
        double timeValue = glfwGetTime();
        glUniform1f(timeLocation, timeValue);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Limpieza
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
