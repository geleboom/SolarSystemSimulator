#include "Mesh.h"

#include <GL/glew.h>
#include <cmath>
#include <cstddef>
#include <utility>

namespace {
constexpr float Pi = 3.14159265358979323846f;

Mesh::Vertex makeVertex(float x, float y, float z, float nx, float ny, float nz,
                        float u, float v, float r = 1.0f, float g = 1.0f,
                        float b = 1.0f, float a = 1.0f) {
    return {{x, y, z}, {nx, ny, nz}, {u, v}, {r, g, b, a}};
}
}

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices)
    : vertices_(std::move(vertices)), indices_(std::move(indices)) {}

void Mesh::draw(bool useVertexColors) const {
    if (empty()) return;

    // Reuse retained interleaved mesh data through indexed OpenGL vertex arrays.
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_NORMAL_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    if (useVertexColors) glEnableClientState(GL_COLOR_ARRAY);
    glVertexPointer(3, GL_FLOAT, sizeof(Vertex),
                    reinterpret_cast<const char*>(vertices_.data()) + offsetof(Vertex, position));
    glNormalPointer(GL_FLOAT, sizeof(Vertex),
                    reinterpret_cast<const char*>(vertices_.data()) + offsetof(Vertex, normal));
    glTexCoordPointer(2, GL_FLOAT, sizeof(Vertex),
                      reinterpret_cast<const char*>(vertices_.data()) + offsetof(Vertex, uv));
    if (useVertexColors) {
        glColorPointer(4, GL_FLOAT, sizeof(Vertex),
                       reinterpret_cast<const char*>(vertices_.data()) + offsetof(Vertex, color));
    }
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices_.size()),
                   GL_UNSIGNED_INT, indices_.data());
    if (useVertexColors) glDisableClientState(GL_COLOR_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
}

Mesh Mesh::makeSphere(unsigned int slices, unsigned int stacks) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    for (unsigned int y = 0; y <= stacks; ++y) {
        const float v = static_cast<float>(y) / stacks;
        const float latitude = Pi * (v - 0.5f);
        const float ringRadius = std::cos(latitude);
        for (unsigned int x = 0; x <= slices; ++x) {
            const float u = static_cast<float>(x) / slices;
            const float longitude = 2.0f * Pi * u;
            const float px = ringRadius * std::cos(longitude);
            const float py = std::sin(latitude);
            const float pz = ringRadius * std::sin(longitude);
            vertices.push_back(makeVertex(px, py, pz, px, py, pz, u, v));
        }
    }
    for (unsigned int y = 0; y < stacks; ++y) {
        for (unsigned int x = 0; x < slices; ++x) {
            const unsigned int a = y * (slices + 1) + x;
            const unsigned int b = a + slices + 1;
            indices.insert(indices.end(), {a, b, a + 1, a + 1, b, b + 1});
        }
    }
    return Mesh(std::move(vertices), std::move(indices));
}

Mesh Mesh::makeRing(unsigned int segments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    const float innerRadius = 1.35f;
    const float outerRadius = 2.25f;
    for (unsigned int i = 0; i <= segments; ++i) {
        const float angle = 2.0f * Pi * static_cast<float>(i) / segments;
        const float c = std::cos(angle);
        const float s = std::sin(angle);
        const float shade = 0.72f + 0.20f * std::sin(angle * 17.0f);
        vertices.push_back(makeVertex(innerRadius * c, 0.0f, innerRadius * s,
            0.0f, 1.0f, 0.0f, 0.0f, static_cast<float>(i) / segments,
            shade, shade * 0.83f, shade * 0.59f, 0.36f));
        vertices.push_back(makeVertex(outerRadius * c, 0.0f, outerRadius * s,
            0.0f, 1.0f, 0.0f, 1.0f, static_cast<float>(i) / segments,
            shade, shade * 0.83f, shade * 0.59f, 0.06f));
    }
    for (unsigned int i = 0; i < segments; ++i) {
        const unsigned int a = i * 2;
        indices.insert(indices.end(), {a, a + 2, a + 1, a + 1, a + 2, a + 3});
    }
    return Mesh(std::move(vertices), std::move(indices));
}

Mesh Mesh::makeAsteroid() {
    const float p[][3] = {
        {0.0f, 1.0f, 0.0f}, {0.85f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.9f},
        {-0.9f, 0.0f, 0.0f}, {0.0f, 0.0f, -0.85f}, {0.0f, -0.8f, 0.0f}
    };
    const unsigned int faces[][3] = {
        {0, 1, 2}, {0, 2, 3}, {0, 3, 4}, {0, 4, 1},
        {5, 2, 1}, {5, 3, 2}, {5, 4, 3}, {5, 1, 4}
    };
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    for (unsigned int face = 0; face < 8; ++face) {
        const glm::vec3 a(p[faces[face][0]][0], p[faces[face][0]][1], p[faces[face][0]][2]);
        const glm::vec3 b(p[faces[face][1]][0], p[faces[face][1]][1], p[faces[face][1]][2]);
        const glm::vec3 c(p[faces[face][2]][0], p[faces[face][2]][1], p[faces[face][2]][2]);
        const glm::vec3 normal = glm::normalize(glm::cross(b - a, c - a));
        const float tone = 0.42f + 0.06f * static_cast<float>(face % 4);
        for (unsigned int corner = 0; corner < 3; ++corner) {
            const float* q = p[faces[face][corner]];
            vertices.push_back(makeVertex(q[0], q[1], q[2], normal.x, normal.y, normal.z,
                0.0f, 0.0f, tone, tone * 0.94f, tone * 0.83f));
            indices.push_back(static_cast<unsigned int>(indices.size()));
        }
    }
    return Mesh(std::move(vertices), std::move(indices));
}
