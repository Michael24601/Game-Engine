
#ifndef MATERIAL_H
#define MATERIAL_H

#include "shader.h"

namespace pe{

    class Material{

    public:

        using Uniform = std::variant<
            float, 
            glm::vec3, 
            glm::vec4, 
            glm::mat3, 
            glm::mat4>;

    private:

        // Shader the material uses
        Shader* shader;

        // Set of uniforms used, based on shader type
        std::unordered_map<std::string, Uniform> uniforms;


    public:

        Material(Shader* shader) : shader{shader}{}


        // Sets a uniform or adds it if it doesn't yet exist
        void setUniform(const std::string& name, Uniform value){
            uniforms[name] = std::move(value);
        }

        
        // Binds uniform to shader, binds shader first, and leaves it
        // bound.
        void bindToShader() {
            // First binds shader
            shader->bindProgram();

            // Sets using overloaded function in shader
            for (const auto& [name, value] : uniforms){
                std::visit([&](auto&& uniform){
                    shader->setUniform(name, uniform);

                }, value);
            }
        }

        
        Shader* getShader() const{
            return shader;
        }

    };

}

#endif