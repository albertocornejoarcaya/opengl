#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <stack>
#include <cmath>
#include <ctime>
#include <tuple>
#include "src/Shader.h"

// ---------- L-SYSTEM ----------
std::string generateLSystem(int iter)
{
    std::string axiom = "F";

    for (int i = 0; i < iter; i++)
    {
        std::string next = "";

        for (char c : axiom)
        {
            if (c == 'F')
            {
                int r = rand() % 3;

                if (r == 0)
                    next += "F[+F][-F][++F][--F]F";   // muchas bifurcaciones
                else if (r == 1)
                    next += "FF[+F][-F]F[+F]";        // denso
                else
                    next += "F[+F]F[-F]F[+F][-F]";    // balanceado
            }
            else
                next += c;
        }

        axiom = next;
    }

    return axiom;
}

// ---------- GENERAR VÉRTICES ----------
std::vector<float> generateTree(const std::string& str, float length, float angleDeg)
{
    std::vector<float> vertices;

    std::stack<std::tuple<float, float, float>> stack;

    float x = 0.0f;
    float y = -0.9f;
    float angle = 90.0f;

    for (char c : str)
    {
        if (c == 'F')
        {
            float rad = angle * 3.14159f / 180.0f;

            float newX = x + cos(rad) * length;
            float newY = y + sin(rad) * length;

            // TRONCO (marrón)
            float r = 0.4f;
            float g = 0.2f;
            float b = 0.1f;

            // HOJAS si es rama pequeña
            if (length < 0.02f)
            {
                r = 0.1f;
                g = 0.8f;
                b = 0.1f;
            }

            vertices.insert(vertices.end(), {
                x, y, 0.0f, r, g, b,
                newX, newY, 0.0f, r, g, b
                });

            x = newX;
            y = newY;

            length *= 0.98f; // afinamiento progresivo
        }
        else if (c == '+') angle += angleDeg;
        else if (c == '-') angle -= angleDeg;
        else if (c == '[') stack.push(std::make_tuple(x, y, angle));
        else if (c == ']')
        {
            float sx = std::get<0>(stack.top());
            float sy = std::get<1>(stack.top());
            float sa = std::get<2>(stack.top());
            stack.pop();
            x = sx; y = sy; angle = sa;
        }
    }

    return vertices;
}

// ---------- MAIN ----------
int main()
{
    srand(time(0));

    glfwInit();
    GLFWwindow* window = glfwCreateWindow(1200, 800, "Bosque Procedural", NULL, NULL);

    glfwMakeContextCurrent(window);
    glewInit();

    Shader shader("res/Shader/vertexShader.glsl", "res/Shader/fragmentShader.glsl");

    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // 🌳 GENERAR BOSQUE
    std::vector<std::vector<float>> bosque;

    for (int i = 0; i < 6; i++)
    {
        std::string treeStr = generateLSystem(8 + rand() % 2);
        auto tree = generateTree(treeStr, 0.05f, 20.0f + rand() % 10);

        float offsetX = -0.8f + i * 0.3f;

        // mover cada árbol
        for (int j = 0; j < tree.size(); j += 6)
        {
            tree[j] += offsetX;
        }

        bosque.push_back(tree);
    }

    // LOOP
    while (!glfwWindowShouldClose(window))
    {
        float time = glfwGetTime();


        glClearColor(0.957f, 0.969f, 0.984f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.use();

        glBindVertexArray(VAO);

        // 🌬️ viento
        float wind = sin(time * 2.0f) * 5.0f;

        for (auto& tree : bosque)
        {
            glBufferData(GL_ARRAY_BUFFER, tree.size() * sizeof(float), tree.data(), GL_DYNAMIC_DRAW);
            glDrawArrays(GL_LINES, 0, tree.size() / 6);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
}