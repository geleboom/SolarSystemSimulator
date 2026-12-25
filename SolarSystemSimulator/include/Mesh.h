#pragma once

#include <glm/glm.hpp>
#include <cstddef>
#include <vector>

class Mesh {
public:
    struct Vertex {
        float position[3];
        float normal[3];
        float uv[2];
        float color[4];
    };

    Mesh() = default;
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);

    void draw(bool useVertexColors = true) const;
    bool empty() const { return vertices_.empty() || indices_.empty(); }

    static Mesh makeSphere(unsigned int slices = 48, unsigned int stacks = 32);
    static Mesh makeRing(unsigned int segments = 128);
    static Mesh makeAsteroid();

private:
    std::vector<Vertex> vertices_;
    std::vector<unsigned int> indices_;
};
