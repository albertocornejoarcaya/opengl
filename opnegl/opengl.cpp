#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <stack>
#include <cmath>
#include <ctime>
#include <tuple>
#include "src/Shader.h"


//  CERROS

std::vector<float> generateHills()
{
    return {
        // x, y, z,             r, g, b

        //  CERRO 1 (más lejano )
        -1.0f, -0.2f, 0.0f,  0.55f, 0.35f, 0.20f,
        -0.5f,  0.25f, 0.0f,  0.60f, 0.40f, 0.25f,
         0.0f, -0.2f, 0.0f,  0.55f, 0.35f, 0.20f,

         // CERRO 2 (medio)
         -0.4f, -0.2f, 0.0f,  0.45f, 0.23f, 0.06f,
          0.2f,  0.4f, 0.0f,  0.50f, 0.28f, 0.10f,
          0.8f, -0.2f, 0.0f,  0.45f, 0.23f, 0.06f,

          // CERRO 3 (más cercano )
           0.3f, -0.2f, 0.0f,  0.30f, 0.18f, 0.05f,
           0.8f,  0.3f, 0.0f,  0.35f, 0.20f, 0.06f,
           1.3f, -0.2f, 0.0f,  0.30f, 0.18f, 0.05f,
    };
}

// PASTO BASE

std::vector<float> generateGrass()
{
    std::vector<float> grass;

    for (int i = 0; i < 500; i++)
    {
        float x = -1.0f + (rand() / (float)RAND_MAX) * 2.0f;
        float y = -1.0f;
        float height = 0.02f + (rand() / (float)RAND_MAX) * 0.2f;

        // Base: Verde oscuro
        float rBase = 0.20f, gBase = 0.30f, bBase = 0.15f;
        // Punta: Verde amarillento claro
        float rPunta = 0.55f, gPunta = 0.60f, bPunta = 0.25f;

        grass.insert(grass.end(), {
           x, y, 0.0f, rBase,  gBase,  bBase,
           x, y + height, 0.0f, rPunta, gPunta, bPunta
            });
    }

    return grass;
}


// SUELO
struct Color {
    float r, g, b;
};

Color color = { 0.70f, 0.60f, 0.20f };

std::vector<float> generateGround()
{
    return {
        -1.0f, -1.0f, 0.0f,  color.r, color.g, color.b,
         1.0f, -1.0f, 0.0f,  color.r, color.g, color.b,
         1.0f, -0.2f, 0.0f,  color.r, color.g, color.b,

        -1.0f, -1.0f, 0.0f,  color.r, color.g, color.b,
         1.0f, -0.2f, 0.0f,  color.r, color.g, color.b,
        -1.0f, -0.2f, 0.0f,  color.r, color.g, color.b,
    };
}

//  L-SYSTEM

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
                    next += "F[+F][-F][+F][-F][++F][--F]";
                else if (r == 1)
                    next += "FF[+F][-F][+F]";
                else
                    next += "F[+F][-F][+F][-F]";
            }
            else next += c;
        }

        axiom = next;
    }

    return axiom;
}

//  GENERAR ÁRBOL

std::vector<float> generateTree(const std::string& str, float length, float angleDeg)
{
    std::vector<float> vertices;
    std::stack<std::tuple<float, float, float>> stack;

    float x = 0.0f;
    float y = 0.0f;
    float angle = 90.0f;

    for (char c : str)
    {
        if (c == 'F')
        {
            float rad = angle * 3.14159f / 180.0f;

            float newX = x + cos(rad) * length;
            float newY = y + sin(rad) * length;

            float r = 0.4f, g = 0.2f, b = 0.1f;

            //hojas
            if (length < 0.04f)
            {
                float size = 0.015f;

                vertices.insert(vertices.end(), {
                    x, y, 0.0f, 0.0f, 0.8f, 0.0f,
                    x - size, y + size, 0.0f, 0.0f, 1.0f, 0.0f,

                    x, y, 0.0f, 0.0f, 0.8f, 0.0f,
                    x + size, y + size, 0.0f, 0.0f, 1.0f, 0.0f
                    });
            }

            //tronco
            vertices.insert(vertices.end(), {
                x, y, 0.0f, r, g, b,
                newX, newY, 0.0f, r, g, b
                });

            x = newX;
            y = newY;

            length *= 0.98f;
        }
        else if (c == '+') angle += angleDeg;
        else if (c == '-') angle -= angleDeg;
        else if (c == '[') stack.push(std::make_tuple(x, y, angle));
        else if (c == ']')
        {
            if (!stack.empty())
            {
                float sx = std::get<0>(stack.top());
                float sy = std::get<1>(stack.top());
                float sa = std::get<2>(stack.top());
                stack.pop();
                x = sx; y = sy; angle = sa;
            }
        }
    }

    return vertices;
}

//Generar arbustos
std::vector<float> generateBush(float centerX, float centerY)
{
    std::vector<float> bush;

    int branches = 10; // cantidad de ramitas

    for (int i = 0; i < branches; i++)
    {
        float angle = (rand() / (float)RAND_MAX) * 2.0f * 3.14159f;
        float length = 0.02f + (rand() / (float)RAND_MAX) * 0.03f;

        float x2 = centerX + cos(angle) * length;
        float y2 = centerY + sin(angle) * length;

        bush.insert(bush.end(), {
            centerX, centerY, 0.0f, 0.0f, 0.6f, 0.0f,
            x2, y2, 0.0f,       0.0f, 0.8f, 0.0f
            });
    }

    return bush;
}
// AJUSTE DE VENTANA

void framebuffer_size_callback(GLFWwindow*, int width, int height)
{
    glViewport(0, 0, width, height);
}

//  MAIN

int main()
{
    srand(time(0));

    glfwInit();
    GLFWwindow* window = glfwCreateWindow(1200, 800, "T01-GRUPO05", NULL, NULL);
    glfwMakeContextCurrent(window);

    glewInit();
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glLineWidth(2.0f);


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

    // ESCENARIO
    auto ground = generateGround();
    auto grassBase = generateGrass();
    auto hills = generateHills();



    // BOSQUE

    std::vector<std::vector<float>> bosque;

    for (int i = 0; i < 20; i++)
    {
        std::string treeStr = generateLSystem(6 + rand() % 2);
        auto tree = generateTree(treeStr, 0.08f, 20.0f + rand() % 10);

        float offsetX = -1.0f + (rand() / (float)RAND_MAX) * 2.0f;
        float yOffset = -0.8f + (rand() / (float)RAND_MAX) * 0.3f;

        //mover árbol
        for (int j = 0; j < tree.size(); j += 6)
        {
            tree[j] += offsetX;
            tree[j + 1] += yOffset;
        }

        bosque.push_back(tree);

        //GENERAR 2-4 ARBUSTOS POR ÁRBOL
        int numBushes = 2 + rand() % 3;

        for (int b = 0; b < numBushes; b++)
        {
            float bx = offsetX + ((rand() / (float)RAND_MAX) - 0.5f) * 0.05f;
            float by = yOffset; 
            auto bush = generateBush(bx, by);

            bosque.push_back(bush);
        }
    }
    // LOOP

    while (!glfwWindowShouldClose(window))
    {
        float time = glfwGetTime();

        glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.use();
        glBindVertexArray(VAO);

        // SUELO
        glBufferData(GL_ARRAY_BUFFER, ground.size() * sizeof(float), ground.data(), GL_STATIC_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, ground.size() / 6);


        // CERROS
        glBufferData(GL_ARRAY_BUFFER, hills.size() * sizeof(float), hills.data(), GL_STATIC_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, hills.size() / 6);


        // ÁRBOLES
        for (auto& tree : bosque)
        {
            std::vector<float> animatedTree = tree;

            for (int i = 0; i < animatedTree.size(); i += 6)
            {
                float x = animatedTree[i];
                float y = animatedTree[i + 1];

                float r = animatedTree[i + 3];
                float g = animatedTree[i + 4];
                float b = animatedTree[i + 5];

                //detectar arbusto (verde)
                if (g > 0.5f && r < 0.2f)
                {
                    float offset = sin(time * 4.0f + x * 10.0f + y * 5.0f) * 0.01f;

                    animatedTree[i] += offset; // mover en X
                }
            }

            glBufferData(GL_ARRAY_BUFFER, animatedTree.size() * sizeof(float), animatedTree.data(), GL_DYNAMIC_DRAW);
            glDrawArrays(GL_LINES, 0, animatedTree.size() / 6);
        }

        // PASTO CON VIENTO
        std::vector<float> animatedGrass;

        for (int i = 0; i < grassBase.size(); i += 12)
        {
            float x = grassBase[i];
            float y = grassBase[i + 1];
            float height = grassBase[i + 7] - y;

            float offset = sin(time * 4.0f + x * 10.0f + y * 5.0f) * 0.015f;

            animatedGrass.insert(animatedGrass.end(), {
                x, y, 0.0f,   0.1f, 0.7f, 0.1f,
                x + offset, y + height, 0.0f,   0.1f, 0.9f, 0.1f
                });
        }

        glBufferData(GL_ARRAY_BUFFER, animatedGrass.size() * sizeof(float), animatedGrass.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_LINES, 0, animatedGrass.size() / 6);



 
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
}