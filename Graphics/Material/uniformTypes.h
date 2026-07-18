
#ifndef UNIFORM_TYPES_H
#define UNIFORM_TYPES_H

#include <GL/glew.h>
#include <filesystem>
#include <glm.hpp>
#include <glm.hpp>
#include <gtc/matrix_transform.hpp>

namespace pe{

    // Possible uniform types

    struct TextureUniform{
        GLuint textureId;
        GLenum textureType;
        GLuint textureUnit;

        TextureUniform(GLuint textureId, GLenum textureType,
            GLuint textureUnit) : textureId{textureId},
            textureType{textureType}, textureUnit { textureUnit }{}
    };

    using Uniform = std::variant<
        float,
        int,
        glm::vec3,
        glm::vec4,
        glm::mat3,
        glm::mat4,
        std::vector<glm::vec3>,
        std::vector<glm::vec4>,
        TextureUniform
    >;

};

#endif