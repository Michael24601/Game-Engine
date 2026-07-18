/*
	An interface that abstracts away the functionalities of shaders.
    Specific shaders will have to extend this class, and provide extra
    functionalities using the functions provided here, such as allowing
    the setting of uniforms specific to them, or setting textures if
    they use textures at all.
*/

#ifndef SHADER_H
#define SHADER_H

#include "../OpenGL/shaderProgram.h"
#include "../OpenGL/openglUtility.h"
#include "../OpenGL/vertexBuffer.h"
#include "uniformTypes.h"

namespace pe {

	class Shader {

    protected:
    
        ShaderProgram shaderProgram;

        /*
            The minimum number of attributes the shader expects
            and the size of each attribute (vec2, vec3, vec4...).
            These can be used to ensure the VBO object sent actually
            has the needed data.
        */
        const unsigned int minAttributeNumber;
        const std::vector<unsigned int> attributeSizes;


    public:

        Shader(
            /*
                The vertex and fragment shader code,
                as well as the attribute sizes.
            */
            const std::vector<unsigned int>& attributeSizes,
            const std::string& vertexShaderSource,
            const std::string& fragmentShaderSource
        ) : shaderProgram(
            readFileToString(vertexShaderSource),
            readFileToString(fragmentShaderSource)
        ), minAttributeNumber{static_cast<unsigned int>(attributeSizes.size())},
           attributeSizes{attributeSizes} {}


        ~Shader() {
            shaderProgram.~ShaderProgram();
            glUseProgram(0);
        }

        
        GLuint getShaderProgram() {
            return shaderProgram.getShaderProgram();
        }


        void bindProgram() const {
            glUseProgram(shaderProgram.getShaderProgram());
        }


        void unbindProgram() const {
            glUseProgram(0);
        }


        /*
            Below are functions that allow us to set uniforms of any type.
            Make sure that the program is bound before and unbound after
            setting uniforms.
        */

        void setUniform(const std::string& name, const glm::mat4& value) {
            GLint location = glGetUniformLocation(shaderProgram.getShaderProgram(), name.c_str());
            if (location != -1) {
                glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
            }
            else {
                // Handle error: Uniform location not found
                std::cerr << "Uniform '" << name << "' not found in shader program.\n";
            }
        }

        void setUniform(const std::string& name, const glm::vec3& value) {
            GLint location = glGetUniformLocation(shaderProgram.getShaderProgram(), name.c_str());
            if (location != -1) {
                glUniform3fv(location, 1, glm::value_ptr(value));
            }
            else {
                // Handle error: Uniform location not found
                std::cerr << "Uniform '" << name << "' not found in shader program.\n";
            }
        }

        void setUniform(const std::string& name, const glm::vec4& value) {
            GLint location = glGetUniformLocation(shaderProgram.getShaderProgram(), name.c_str());
            if (location != -1) {
                glUniform4fv(location, 1, glm::value_ptr(value));
            }
            else {
                // Handle error: Uniform location not found
                std::cerr << "Uniform '" << name << "' not found in shader program.\n";
            }
        }


        void setUniform(const std::string& name, const std::vector<glm::vec3>& arr) {
            GLint location = glGetUniformLocation(shaderProgram.getShaderProgram(), name.c_str());
            if (location != -1) {
                glUniform3fv(location, static_cast<GLsizei>(arr.size()),
                    glm::value_ptr(arr[0]));
            }
            else {
                // Handle error: Uniform location not found
                std::cerr << "Uniform '" << name << "' not found in shader program.\n";
            }
        }

        void setUniform(const std::string& name, const std::vector<glm::vec4>& arr) {
            GLint location = glGetUniformLocation(shaderProgram.getShaderProgram(), name.c_str());
            if (location != -1) {
                glUniform4fv(location, static_cast<GLsizei>(arr.size()),
                    glm::value_ptr(arr[0]));
            }
            else {
                // Handle error: Uniform location not found
                std::cerr << "Uniform '" << name << "' not found in shader program.\n";
            }
        }

        void setUniform(const std::string& name, float value) {
            GLint location = glGetUniformLocation(shaderProgram.getShaderProgram(), name.c_str());
            if (location != -1) {
                glUniform1f(location, value);
            }
            else {
                // Handle error: Uniform location not found
                std::cerr << "Uniform '" << name << "' not found in shader program.\n";
            }
        }

        void setUniform(const std::string& name, int value) {
            GLint location = glGetUniformLocation(shaderProgram.getShaderProgram(), name.c_str());
            if (location != -1) {
                glUniform1i(location, value);
            }
            else {
                // Handle error: Uniform location not found
                std::cerr << "Uniform '" << name << "' not found in shader program. \n";
            }
        }


        /*
            A function that sets a texture, be it a cube map or a normal
            2D texture.
        */
        void setTextureUniform(
            const std::string& name, 
            TextureUniform& uniform
        ) {

            glActiveTexture(GL_TEXTURE0 + uniform.textureUnit);
            glBindTexture(uniform.textureType, uniform.textureId);
            
            GLint location = glGetUniformLocation(
                shaderProgram.getShaderProgram(), 
                name.c_str()
            );
            if (location != -1) {
                glUniform1i(location, uniform.textureUnit);
            }
            else {
                std::cerr << "Sampler uniform '" << name 
                    << "' not found in shader program.\n";
            }

            /*
                We then always reset to use texture unit 0 after setting
                the texture.
            */
            glActiveTexture(GL_TEXTURE0);
        }

	};
}

#endif