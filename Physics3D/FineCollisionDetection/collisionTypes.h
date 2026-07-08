
#ifndef COLLISION_TYPES_H
#define COLLISION_TYPES_H

#include "boundingVolume.h"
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
        // object combined with object transform matrix) 
        Matrix3x4 transformMatrix;
        Vector3D halfSize;
        RigidBody* body;

        CollisionBox(const BoundingVolume* box, RigidBody* body) {
            halfSize = box->getScale();
            this->body = body;

            // Combines the two
            transformMatrix = 
                box->getTransformMatrix().combine(body->transformMatrix);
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

        /*
            Constructs a sphere from a spherical polyhedron.
        */
        CollisionSphere(const BoundingVolume* box, RigidBody* body) {
            // We expect the scale of the sphere to be the same in
            // all directions.
            radius = ball->getScale().x;
            this->body = body;
            
            // Sphere transform only includes translation since it is
            // rotationally invariant
            transformMatrix = Matrix3x4(
                box->getTransformMatrix().getTranslation() +
                body->transformMatrix.getTranslation());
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