
#ifndef COLLISION_TYPES_H
#define COLLISION_TYPES_H

#include "collider.h"
#include "../RigidBody/rigidBody.h"
#include "../../Core/Math/matrix3x4.h"

namespace pe{

    /*
        This is a class for a temporary bounding box object. It is not
        meant to be stored long term, and is only used temporarily while
        detecting collisions.
    */
    struct CollisionBox {

        // The world transform matrix (local transform to fit the
        // object combined with object's world transform matrix 
        // and scale).
        Matrix3x4 transformMatrix;
        Vector3D halfSize;
        RigidBody* body;

        CollisionBox(const Collider* box, RigidBody* body) {
            this->body = body;
            halfSize = box->getScale();
            transformMatrix = box->getTransformMatrix();
        }


        /* 
            The axes are the columns of the transform matrix, and they
            are expected to be normalized (no scale included in transform).
            Note that getAxis(3) returns the transation.
        */
        Vector3D getAxis(int index) const {
            return transformMatrix.getColumnVector(index);
        }
    };


    struct CollisionSphere {

        Matrix3x4 transformMatrix;
        RigidBody* body;
        real radius;

        CollisionSphere(const Collider* sphere, RigidBody* body) {
            this->body = body;
            // We expect the scale of the sphere to be the same in
            // all directions.
            radius = sphere->getScale().x;
            // Sphere transform only includes translation since it is
            // rotationally invariant
            transformMatrix = sphere->getTransformMatrix();
        }

        
        /* 
            The axes are the columns of the transform matrix, and they
            are expected to be normalized (no scale included in transform).
            Note that getAxis(3) returns the transation.
        */
        Vector3D getAxis(int index) const {
            return body->transformMatrix.getColumnVector(index);
        }
    };



    // Records a collision event
    struct Collision{
        RigidBody* body[2];

        // Position of the contact point in world coordinates
		Vector3D contactPoint;
		
		// Direction of the contact, also in world coordinates
		Vector3D contactNormal;
		
		/*
			Holds the depth of the interpenetration of the two bodies. In
			that case, the contactPoint maybe be the coordinate of the
			halfway point between the two interpenetrating points.
		*/
		real penetration;

        Collision(){}

        Collision(
            RigidBody* body0,
            RigidBody* body1,
            const Vector3D& contactPoint,
            const Vector3D& contactNormal,
            real penetration
        ) : contactPoint(contactPoint),
            contactNormal(contactNormal),
            penetration(penetration) {
            body[0] = body0;
            body[1] = body1;
        }
    };

}

#endif