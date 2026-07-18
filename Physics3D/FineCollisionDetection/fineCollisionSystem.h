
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
            const Collider* c1, const Collider* c2
        ){

            if (c1->getVolume()->getType() == BoundingVolume::TYPE::BOX &&
                c2->getVolume()->getType() == BoundingVolume::TYPE::BOX) {

                CollisionBox b1(c1, body1);
                CollisionBox b2(c2, body2);
                
                return boxAndBox(b1, b2);
            }
            else if (c1->getVolume()->getType() == BoundingVolume::TYPE::SPHERE &&
                c2->getVolume()->getType() == BoundingVolume::TYPE::SPHERE) {

                CollisionSphere b1(c1, body1);
                CollisionSphere b2(c2, body2);
                
                return sphereAndSphere(b1, b2);
            }
            else if (c1->getVolume()->getType() == BoundingVolume::TYPE::BOX &&
                c2->getVolume()->getType() == BoundingVolume::TYPE::SPHERE) {

                CollisionBox b1(c1, body1);
                CollisionSphere b2(c2, body2);
                
                return boxAndSphere(b1, b2);
            }
            else if (c1->getVolume()->getType() == BoundingVolume::TYPE::SPHERE &&
                c2->getVolume()->getType() == BoundingVolume::TYPE::BOX) {

                CollisionSphere b1(c1, body1);
                CollisionBox b2(c2, body2);
                
                return boxAndSphere(b2, b1);
            }

            return std::nullopt;
        }

    };
}

#endif