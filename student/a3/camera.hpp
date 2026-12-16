#pragma once

#include "objects.hpp"
#include <algorithm>

struct Camera
{
    Vec2 position{};
    float angle = 0;
    float height = 6;
};

inline Mat3 viewMatrix(const Camera& c)
{
    // TODO A3.1: inverse camera pose; inverse rotation after inverse translation.
    // Hint: Reuse A2 rotation, translation, and Mat3 multiplication to construct the inverse camera transform.
    return rotation(-c.angle) * translation(-c.position.x, -c.position.y);
}

inline Mat3 cameraToClipSpace(const Camera& c, float aspect)
{
    // TODO A3.2: map the visible camera rectangle to clip-space xy in [-1, 1] with w = 1.
    // Hint: Reuse A2 scaling. Map each camera half-extent to 1 in NDC.
    return scaling(1 / (aspect * c.height * 0.5f), 1 / (c.height * 0.5f));
}

inline void updateCamera(Camera& c, const App& app)
{
    // TODO A3.3: arrows pan, U/J rotate, =/- zoom, C resets; clamp height to [2, 20].
    // Hint: Use app.down, app.pressed, and app.dt. Limit height with std::clamp or std::min/std::max.
    // Pan in world axes. Camera motion does not edit Object positions.

    if (app.pressed(GLFW_KEY_C))
    {
        c = Camera{};
        return;
    }

    Vec2 position{ 0, 0 };
    if (app.down(GLFW_KEY_UP))
        ++position.y;
    if (app.down(GLFW_KEY_DOWN))
        --position.y;
    if (app.down(GLFW_KEY_LEFT))
        --position.x;
    if (app.down(GLFW_KEY_RIGHT))
        ++position.x;

    int height = 0;
    if (app.down(GLFW_KEY_EQUAL))
        --height;
    if (app.down(GLFW_KEY_MINUS))
        ++height;

    int angle = 0;
    if (app.down(GLFW_KEY_U))
        --angle;
    if (app.down(GLFW_KEY_J))
        ++angle;

    c.position.x += position.x * app.dt;
    c.position.y += position.y * app.dt;
    c.height += height * 2.f * app.dt;
    c.height = std::clamp(c.height, 2.f, 20.f);
    c.angle += angle * app.dt;
}

inline std::vector<Object> makeWorld(const Mesh& mesh)
{
    // TODO A3.4: place houses both inside and outside the initial camera view.
    // Hint: Use std::vector<Object> with a shared mesh pointer. Determine the visible region from the initial camera height and aspect ratio.
    std::vector<Object> objects(10);
    for (int i = 0; i < 10; ++i)
    {
        objects[i] = { &mesh, { -10.f + 2 * i, 0 }, 0, { 0.5, 0.5 } };
    }
    return objects;
}

inline void uploadCamera(GLuint program, const Camera& c, int width, int height)
{
    if (width <= 0 || height <= 0) return;

    // TODO A3.5: compute aspect from framebuffer pixels;
    // Hint: Use viewMatrix, cameraToClipSpace, glGetUniformLocation, and glProgramUniformMatrix3fv. Use floating-point division for aspect and GL_FALSE for transpose.
    // upload uView and uCameraToClipSpace.
    // Matrices are column-major.
    glProgramUniformMatrix3fv(program, glGetUniformLocation(program, "uView"), 1, GL_FALSE, viewMatrix(c).m.data());
    glProgramUniformMatrix3fv(program, glGetUniformLocation(program, "uCameraToClipSpace"), 1, GL_FALSE, cameraToClipSpace(c, static_cast<float>(width) / height).m.data());
}
