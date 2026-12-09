#pragma once

#include "mesh.hpp"

// CPU scene data. Mesh is shared; each Object owns only its transform state.
struct Object
{
    const Mesh* mesh = nullptr;
    Vec2 position{};
    float angle = 0; // radians
    Vec2 size{1, 1};
};

inline Mat3 translation(float x, float y)
{
    // TODO A2.1a: homogeneous 2D translation matrix.
    // Hint: Initialize Mat3 with nine entries in braces, written row by row as on paper.
    return {
        1, 0, x,
        0, 1, y,
        0, 0, 1
    };
}

inline Mat3 rotation(float radians)
{
    // TODO A2.1b: counterclockwise 2D rotation matrix.
    // Hint: Use std::cos(radians), std::sin(radians), and a Mat3 initializer. Write entries row by row.
    const auto cos = std::cos(radians);
    const auto sin = std::sin(radians);
    return {
        cos, -sin, 0,
        sin,  cos, 0,
          0,    0, 1
    };
}

inline Mat3 scaling(float x, float y)
{
    // TODO A2.1c: independent x/y scaling matrix.
    // Hint: Initialize Mat3 with x/y scale factors and the homogeneous coordinate entry. No OpenGL calls are needed here.
    return {
        x, 0, 0,
        0, y, 0,
        0, 0, 1
    };
}

inline Mat3 modelMatrix(const Object& o, bool useSRT = false)
{
    // TODO A2.2: TRS normally, SRT when useSRT is true.
    // Hint: Reuse translation, rotation, scaling, and Mat3::operator*. A * B applies B first.
    const auto trn = translation(o.position.x, o.position.y);
    const auto rot = rotation(o.angle);
    const auto scl = scaling(o.size.x, o.size.y);

    if (!useSRT)
        return trn * rot * scl;
    return scl * rot * trn;
}

inline std::vector<Object> makeObjects(const Mesh& mesh)
{
    // TODO A2.3: create three objects sharing mesh, with distinct position/angle/size.
    // Hint: Add Object{mesh pointer, position, angle, size} entries to std::vector<Object>. A2 positions are not measured in pixels.
    return {
        {&mesh, {0, 0}, 0, {0.5, 0.5}},
        {&mesh, {0.5, 0.5}, 1.5708, {0.2, 0.2}},
        {&mesh, {-0.5, 0}, 0, {0.25, 0.25}}
    }; // Prior assignment's single house.
}

inline void updateObject(Object& o, const App& app)
{
    // TODO A2.4: WASD translation, Q/E rotation, Z/X scale, R resets position/angle/size to (0,0)/0/(1,1); use app.dt.
    // Hint: Use app.down(GLFW_KEY_...) for held keys, app.pressed(...) for a new key press, and app.dt for frame time in seconds.
    // Only modify o; do not recreate the VBO or modify shared mesh vertices.

    Vec2 position{ 0, 0 };
    if (app.down(GLFW_KEY_W))
        ++position.y;
    if (app.down(GLFW_KEY_S))
        --position.y;
    if (app.down(GLFW_KEY_A))
        --position.x;
    if (app.down(GLFW_KEY_D))
        ++position.x;

    float angle{ 0 };
    if (app.down(GLFW_KEY_Q))
        --angle;
    if (app.down(GLFW_KEY_E))
        ++angle;

    Vec2 size{ 0, 0 };
    if (app.down(GLFW_KEY_Z))
    {
        --size.x;
        --size.y;
    }
    if (app.down(GLFW_KEY_X))
    {
        ++size.x;
        ++size.y;
    }

    o.position.x += position.x * app.dt;
    o.position.y += position.y * app.dt;

    o.angle += angle * app.dt;

    o.size.x = std::max(0.01f, o.size.x + size.x * app.dt);
    o.size.y = std::max(0.01f, o.size.y + size.y * app.dt);

    if (app.pressed(GLFW_KEY_R))
    {
        o.position = { 0, 0 };
        o.angle = 0;
        o.size = { 1, 1 };
    }
}

inline void drawObject(const Object& o, GLuint program, bool useSRT = false)
{
    if (!o.mesh) return;

    // TODO A2.5: compute model matrix and upload uModel
    // Hint: Use the GLint returned by glGetUniformLocation(program, "uModel") with glProgramUniformMatrix3fv(program, location, count, transpose, data). Access matrix data with m.data().
    // (column-major, transpose GL_FALSE).
    // glProgramUniformMatrix3fv uploads to the named program.
    glProgramUniformMatrix3fv(program, glGetUniformLocation(program, "uModel"), 1, GL_FALSE, modelMatrix(o, useSRT).m.data());
    drawMesh(*o.mesh);
}
