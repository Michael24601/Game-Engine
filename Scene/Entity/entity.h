
#ifndef ENTITY_H
#define ENTITY_H

#include "../../Physics3D/RigidBody/rigidBody.h"
#include "../../Core/Math/boundingVolume.h"
#include "../../Graphics/Mesh/mesh.h"
#include "../../Graphics/Material/material.h"
#include "../../Graphics/OpenGL/GLMConverter.h"
#include "../../Core/Math/transform.h"

namespace pe{

    class Entity{

    private:

        // Local transform and scale (relative to rigid body)
        // Combine with rigid body transform to get the full transform
        Transform meshTransform;

        // Physics rigid body
        RigidBody* body;

        // Collision volume (stored in world coordinates and computed
        // from the mesh BV each frame)
        BoundingVolume* volume;
    
        // Contains mesh and vbo, vao, and ebo
        Mesh* mesh;

        // Contains material unfiroms and shader
        Material* material;

    public:

        
        Entity::Entity(
            Mesh* mesh,
            Material* material,
            Matrix3x4 transform = Matrix3x4::IDENTITY,
            Vector3D scale = Vector3D::ONE
        ) : localTransform(transform), localScale(scale), body(body),
            collider(collider), mesh(mesh), material(material){

            // Initially, the collider consists of the bounding volume
            // of the mesh transformed by the mesh offset.
            // Each frame, the body transform will also be applied.
            volume = new BoundingVolume(mesh->getBoundingVolume()->getTransform());
            volume->transform(meshTransform);

            // The inertia tensor of the body is that of the collider
            // after including its local fit transform and the mesh
            // transform (then the body applies its transform to it
            // each frame). 
            real mass = 1.0;
            Transform localTransform = mesh->getBoundingVolume()->
                getTransform().combine(meshTransform);
            Matrix3x3 tensor = collider->getInertiaTensor(mass);
            tensor = InertiaTensorUtil::transform(tensor, 
                meshTransform, meshScale, mass);

            // Initially, we can just apply the mesh transform,
            // but each step we will apply the body transform as well
            body = new RigidBody(1.0, tensor);
        }


        ~Entity(){
            delete body;
            delete collider;
        }


        // After integrating the body, calculates the full world transform,
        // Collider (based on the physics),
        // and material uniforms (based on physics).
        void update(real dt){
            
            Matrix3x4 transform = meshTransform.combine(
                Matrix3x4(body->orientation, body->position));
            // Rigid body has no scale to combine 
            
            // The collider updates its own localTransform with the
            // world transform of the entity, which is its own local
            // transform of mesh with body transform
            this->collider->getVolume()->update(transform, meshScale);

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