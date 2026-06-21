
#ifndef FINE_COLLISION_SYSTEM_H
#define FINE_COLLISION_SYSTEM_H

#include "collisionTypes.h"
#include "fineCollisionDetection.h"

namespace pe{

    class FineCollisionSystem{

    public:

        // Detects a collision between two bodies. If so, it returns
        // collision.
        static std::optional<Collision> detectCollision(
            RigidBody* body1, RigidBody* body2,
            BoundingVolume* volume1, BoundingVolume* volume2,
            const Matrix3x4& worldTransform1, const Matrix3x4& worldTransform2,
            const Vector3D& worldScale1, const Vector3D& worldScale2
        ){

            if (volume1->getType() == BoundingVolume::TYPE::BOX &&
                volume2->getType() == BoundingVolume::TYPE::BOX) {

                CollisionBox c1(volume1, body1, worldTransform1, worldScale1);
                CollisionBox c2(volume2, body2, worldTransform2, worldScale2);
                
                return boxAndBox(c1, c2);
            }
            else if (volume1->getType() == BoundingVolume::TYPE::SPHERE &&
                volume2->getType() == BoundingVolume::TYPE::SPHERE) {

                CollisionSphere c1(volume1, body1, worldTransform1, worldScale1);
                CollisionSphere c2(volume2, body2, worldTransform2, worldScale2);
                
                return sphereAndSphere(c1, c2);
            }
            else if (volume1->getType() == BoundingVolume::TYPE::BOX &&
                volume2->getType() == BoundingVolume::TYPE::SPHERE) {

                CollisionBox c1(volume1, body1, worldTransform1, worldScale1);
                CollisionSphere c2(volume2, body2, worldTransform2, worldScale2);
                
                return boxAndSphere(c1, c2);
            }
            else if (volume1->getType() == BoundingVolume::TYPE::SPHERE &&
                volume2->getType() == BoundingVolume::TYPE::BOX) {

                CollisionSphere c1(volume1, body1, worldTransform1, worldScale1);
                CollisionBox c2(volume2, body2, worldTransform2, worldScale2);
                
                return boxAndSphere(c2, c1);
            }

            return std::nullopt;
        }

    };
}

#endif