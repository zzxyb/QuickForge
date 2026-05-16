#version 440

layout(location = 0) in vec4 qt_Vertex;
layout(location = 1) in vec2 qt_MultiTexCoord0;

layout(location = 0) out vec2 qt_TexCoord;
layout(location = 1) out vec2 v_localPos;
layout(location = 2) out float v_radius;

// std140 UBO — 96 bytes total
// offset  0: mat4  qt_Matrix   (64 bytes)
// offset 64: vec2  size        ( 8 bytes) — item size in logical pixels
// offset 72: float qt_Opacity  ( 4 bytes) — only used by transparent frag shader
// offset 76: float _pad        ( 4 bytes)
// offset 80: vec4  radii       (16 bytes) — (topLeft, topRight, bottomRight, bottomLeft)
layout(std140, binding = 0) uniform buf {
    mat4  qt_Matrix;
    vec2  size;
    float qt_Opacity;
    float _pad;
    vec4  radii;
} ubuf;

void main()
{
    qt_TexCoord = qt_MultiTexCoord0;
    v_localPos  = qt_Vertex.xy;

    // Select the corner radius for this vertex on the CPU-side (per-vertex, not per-fragment).
    // qt_Vertex.xy is in item-local space [0, size]; center it and use step()/mix() — no branches.
    vec2 c       = qt_Vertex.xy - ubuf.size * 0.5;
    float xRight  = step(0.0, c.x);  // 1 = right side, 0 = left side
    float yBottom = step(0.0, c.y);  // 1 = bottom side, 0 = top side
    // radii: x=topLeft, y=topRight, z=bottomRight, w=bottomLeft
    v_radius = mix(
        mix(ubuf.radii.x, ubuf.radii.y, xRight),   // top row
        mix(ubuf.radii.w, ubuf.radii.z, xRight),   // bottom row
        yBottom
    );

    gl_Position = ubuf.qt_Matrix * qt_Vertex;
}
