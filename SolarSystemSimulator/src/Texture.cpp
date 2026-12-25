#include "Texture.h"

#include <GL/glew.h>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

Texture::~Texture() {
    if (id_ != 0) glDeleteTextures(1, &id_);
}

Texture::Texture(Texture&& other) noexcept : id_(other.id_) {
    other.id_ = 0;
}

Texture& Texture::operator=(Texture&& other) noexcept {
    if (this != &other) {
        if (id_ != 0) glDeleteTextures(1, &id_);
        id_ = other.id_;
        other.id_ = 0;
    }
    return *this;
}

bool Texture::load(const std::string& path) {
    int width = 0;
    int height = 0;
    int channels = 0;
    stbi_set_flip_vertically_on_load(1);
    unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!pixels) {
        std::cerr << "Texture unavailable: " << path << " (" << stbi_failure_reason()
                  << "); using the planet's base color.\n";
        return false;
    }

    GLenum format = channels == 4 ? GL_RGBA : (channels == 1 ? GL_RED : GL_RGB);
    glGenTextures(1, &id_);
    glBindTexture(GL_TEXTURE_2D, id_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(format), width, height, 0,
                 format, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(pixels);
    return true;
}

void Texture::bind() const {
    if (id_ != 0) glBindTexture(GL_TEXTURE_2D, id_);
}

void Texture::unbind() {
    glBindTexture(GL_TEXTURE_2D, 0);
}

bool TextureSet::loadAll(const std::string& directory) {
    const std::vector<std::string> files = {
        "earth.jpg", "mars.jpg", "moon.png", "saturn.png"
    };
    textures_.clear();
    textures_.resize(files.size());
    bool allLoaded = true;
    for (std::size_t i = 0; i < files.size(); ++i) {
        if (!textures_[i].load(directory + "/" + files[i])) allLoaded = false;
    }
    return allLoaded;
}

void TextureSet::bind(int index) const {
    if (index >= 0 && static_cast<std::size_t>(index) < textures_.size()) {
        textures_[static_cast<std::size_t>(index)].bind();
    } else {
        Texture::unbind();
    }
}
