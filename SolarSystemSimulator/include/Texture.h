#pragma once

#include <string>
#include <vector>

class Texture {
public:
    Texture() = default;
    ~Texture();
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    bool load(const std::string& path);
    void bind() const;
    static void unbind();
    unsigned int id() const { return id_; }

private:
    unsigned int id_ = 0;
};

class TextureSet {
public:
    bool loadAll(const std::string& directory);
    void bind(int index) const;
    std::size_t size() const { return textures_.size(); }

private:
    std::vector<Texture> textures_;
};
