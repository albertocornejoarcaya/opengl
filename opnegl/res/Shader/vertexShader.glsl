//Version de OpenGL
#version 330 core

//Declaración del atributo de posición
layout (location = 0) in vec3 aPos;

//Atributo de color
layout (location = 1) in vec3 aColor;

//Variable de salida del Vertex Shader
out vec3 ourColor;

//Desplazamiento del triángulo, es igual para todos los vértices
uniform float offsetx;
uniform float offsety;



void main()
{
    //Copia la posición original del vértice
    vec3 pos = aPos;

    // Genera el desplazamiento en X
    pos.x += offsetx;

    // Genera el desplazamiento en y, por lo pronto desativado
   pos.y += offsety;




    gl_Position = vec4(pos, 1.0);
    ourColor = aColor;
}