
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
        // object combined with object's world transform matrix 
        // and scale).
        Matrix3x4 transformMatrix;
        Vector3D halfSize;
        RigidBody* body;

        CollisionBox(const BoundingVolume* box, RigidBody* body,
            const Matrix3x4& worldTransform, const Vector3D& worldScale) {

            // Combines initial scale used to fit box to local object,
            // with the scale of the object in world coordinates.
            halfSize = box->getScale().componentProduct(worldScale);
            this->body = body;

            // Combines the two
            transformMatrix = 
                box->getTransformMatrix().combine(worldTransform);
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

        CollisionSphere(const BoundingVolume* sphere, RigidBody* body,
            const Matrix3x4& worldTransform, const Vector3D& worldScale) {
            // We expect the scale of the sphere to be the same in
            // all directions. So we use any of the local scale components.
            // For world scales we err on the side of caution and use the
            // largest, though usually the world scale is also the same
            // for all components.
            radius = sphere->getScale().x * worldScale.max();
            this->body = body;
            
            // Sphere transform only includes translation since it is
            // rotationally invariant
            transformMatrix = Matrix3x4(
                sphere->getTransformMatrix().getTranslation() +
                worldTransform.getTranslation());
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