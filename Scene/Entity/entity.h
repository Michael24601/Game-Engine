
#ifndef ENTITY_H
#define ENTITY_H

#include "Physics3D/RigidBody/rigidBody.h"
#include "Physics3D/FineCollisionDetection/collider.h"
#include "Graphics/Mesh/mesh.h"
#include "Graphics/Material/material.h"
#include "Graphics/OpenGL/GLMConverter.h"

namespace pe{

    class Entity{

    private:

        // Local transform and scale (relative to rigid body)
        // Combine with rigid body transform to get the full transform
        Matrix3x4 localTransform;
        Vector3D localScale;

        // Physics rigid body
        RigidBody* body;

        // Collision volume (doesn't have to be the same bounding volume
        // as the mesh).
        Collider* collider;
    
        // Contains mesh and vbo, vao, and ebo
        Mesh* mesh;

        // Contains material unfiroms and shader
        Material* material;

    public:

        
        Entity::Entity(
            Mesh* mesh,
            Material* material,
            RigidBody* body,
            Collider* collider,
            Matrix3x4 transform = Matrix3x4::IDENTITY,
            Vector3D scale = Vector3D::ONE
        ) : localTransform(transform),
            localScale(scale),
            body(body),
            collider(collider),
            mesh(mesh),
            material(material){}


        // After integrating the body, calculates the full world transform,
        // Collider (based on the physics),
        // and material uniforms (based on physics).
        void update(real dt){
            
            Matrix3x4 transform = localTransform.combine(
                Matrix3x4(body->orientation, body->position));
            // Rigid body has no scale to combine 
            
            // The collider updates its own localTransform with the
            // world transform of the entity, which is its own local
            // transform with body transform.
            collider->update(transform, localScale);

            // Assumes this uniform exists
            material->setUniform("model", convert(transform));
            material->setUniform("scale", convert(scale));
        }


        void draw(){
            // Automatically binds the shader, then binds the materials,
            // then draws the VBO contens
            material->bindToShader();
            mesh->getVertexBuffer()->draw();
        }
        
    }

}

#endif