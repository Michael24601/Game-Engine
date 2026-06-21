
#ifndef FINE_COLLISION_DETECTION_H
#define FINE_COLLISION_DETECTION_H

#include "collisionTypes.h"

namespace pe {

    static inline real transformToAxis(
        const CollisionBox& box,
        const Vector3D& axis
    );

    /*
        This function checks if the two boxes overlap
        along the given axis, returning the ammount of overlap.
        The final parameter toCentre
        is used to pass in the vector between the boxes centre
        points, to avoid having to recalculate it each time.
    */
    static inline real penetrationOnAxis(
        const CollisionBox& one,
        const CollisionBox& two,
        const Vector3D& axis,
        const Vector3D& toCentre
    );


    /*
        This function checks if the two boxes overlap
        along the given axis. The final parameter toCentre
        is used to pass in the vector between the boxes centre
        points, to avoid having to recalculate it each time.
    */
    static inline bool overlapOnAxis(
        const CollisionBox& one,
        const CollisionBox& two,
        const Vector3D& axis,
        const Vector3D& toCentre
    );


    bool checkBoxAndBox(
        const CollisionBox& one,
        const CollisionBox& two
    );


    static inline bool tryAxis(
        const CollisionBox& one,
        const CollisionBox& two,
        Vector3D axis,
        const Vector3D& toCentre,
        unsigned int index,
        // These values may be updated
        real& smallestPenetration,
        unsigned int& smallestCase
    );


    Collision fillPointFaceBoxBox(
        const CollisionBox& one,
        const CollisionBox& two,
        const Vector3D& toCentre,
        unsigned best,
        real pen
    );


    static inline Vector3D contactPoint(
        const Vector3D& pOne,
        const Vector3D& dOne,
        real oneSize,
        const Vector3D& pTwo,
        const Vector3D& dTwo,
        real twoSize,
        bool useOne
    );


    bool checkSphereAndSphere(
        const CollisionSphere& one,
        const CollisionSphere& two
    );


    std::optional<Collision> boxAndBox(
        const CollisionBox& one,
        const CollisionBox& two
    );


    std::optional<Collision> sphereAndSphere(
        const CollisionSphere& one,
        const CollisionSphere& two
    );


    std::optional<Collision> boxAndSphere(
        const CollisionBox& box,
        const CollisionSphere& sphere
    );

}

#endif