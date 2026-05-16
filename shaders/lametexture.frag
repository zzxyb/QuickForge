#version 440

layout(location = 0) in vec2 qt_TexCoord;
layout(location = 1) in vec2 lame_ScaledCoord;

layout(location = 0) out vec4 fragColor;

layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    vec4 lame; // x = n, y = a, z = b, w = smooth scale
    float qt_Opacity;
} ubuf;

layout(binding = 1) uniform sampler2D qt_Texture;

void main()
{
    float n = max(ubuf.lame.x, 0.0001);
    float smoothScale = max(ubuf.lame.w, 0.0);

    float sum = pow(abs(lame_ScaledCoord.x), n)
              + pow(abs(lame_ScaledCoord.y), n);
    float aa = max(fwidth(sum) * max(smoothScale, 1.0), 0.0001);
    float alpha = 1.0 - smoothstep(1.0 - aa, 1.0, sum);

    fragColor = texture(qt_Texture, qt_TexCoord) * (alpha * ubuf.qt_Opacity);
}
