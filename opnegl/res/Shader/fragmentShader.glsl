#version 330 core

out vec4 FragColor;

in vec2 TexCoords;
in vec3 ourColor;

uniform vec3 colors;

uniform sampler2D textures[4];
uniform float alpha;

void main()
{
    float scaled = alpha * 3.0; // 4 texturas → 3 tramos

    vec4 result = vec4(0.0);

    for(int i = 0; i < 3; i++)
    {
        if(scaled >= float(i) && scaled < float(i + 1))
        {
            float localAlpha = scaled - float(i);

            vec4 tex1 = texture(textures[i], TexCoords);
            vec4 tex2 = texture(textures[i + 1], TexCoords);

            result = mix(tex1, tex2, localAlpha);
        }
    }

    FragColor = result;
}