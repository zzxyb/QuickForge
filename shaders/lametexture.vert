#version 440

layout(location = 0) in vec4 qt_Vertex;
layout(location = 1) in vec2 qt_MultiTexCoord0;
layout(location = 2) in vec2 qt_LameCoord;

layout(location = 0) out vec2 qt_TexCoord;
layout(location = 1) out vec2 lame_ScaledCoord;

layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    vec4 lame;
    float qt_Opacity;
} ubuf;

void main()
{
    qt_TexCoord = qt_MultiTexCoord0;
    float a = max(ubuf.lame.y, 0.0001);
    float b = max(ubuf.lame.z, 0.0001);
    lame_ScaledCoord = vec2((qt_LameCoord.x - 0.5) / a,
                            (qt_LameCoord.y - 0.5) / b);
    gl_Position = ubuf.qt_Matrix * qt_Vertex;
}
