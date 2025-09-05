#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 ourColor;

uniform mat4 transform;
uniform vec3 color;

void main()
{
    gl_Position = transform * vec4(aPos, 1.0);
    ourColor = clamp(aColor + color, 0.0, 1.0);

}