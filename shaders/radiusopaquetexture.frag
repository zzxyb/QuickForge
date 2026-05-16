#version 440

layout(location = 0) in vec2 qt_TexCoord;
layout(location = 2) in float v_radius;

layout(location = 0) out vec4 fragColor;

layout(std140, binding = 0) uniform buf {
    mat4  qt_Matrix;
    vec2  size;
    float qt_Opacity;
    float _pad;
    // radii: x = topLeft, y = topRight, z = bottomRight, w = bottomLeft
    vec4  radii;
} ubuf;

layout(binding = 1) uniform sampler2D qt_Texture;

// Signed distance to a rounded rectangle.
//   p  — fragment position relative to box centre (pixels)
//   b  — box half-extents (pixels)
//   r  — corner radius (pixels)
// Returns negative inside, positive outside.
float sdRoundedBox(vec2 p, vec2 b, float r)
{
    r = min(r, min(b.x, b.y));
    vec2 q = abs(p) - b + r;
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;
}

void main()
{
    vec2 halfSize = ubuf.size * 0.5;
    vec2 p = (qt_TexCoord - vec2(0.5)) * ubuf.size;

    float dist = sdRoundedBox(p, halfSize, v_radius);

    // 1-pixel smooth antialiased edge (matches shadertoy approach in pixel space).
    float alpha = 1.0 - smoothstep(-0.5, 0.5, dist);

    // Premultiplied alpha output.
    fragColor = texture(qt_Texture, qt_TexCoord) * alpha;
}
