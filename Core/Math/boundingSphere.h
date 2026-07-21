/*
	Header file for class representing a bounding ball.
	The shape is simple enough that it can be used in coarse collision
	detection, which means that it should fuffil the requirements of
	the Resizable concept.
*/

#ifndef BOUNDING_SPHERE_H
#define BOUNDING_SPHERE_H

#include "boundingVolume.h"
#include "../System/logger.h"

namespace pe {

	class BoundingSphere : public BoundingVolume {

	protected:

		// The radius of the sphere
		real radius;

		// The offset of the sphere in local coordinates
		Vector3D offset;

		// No need to store a rotation as it is rotation invariant 

	public:


		BoundingSphere() :
			radius{ 0 }, offset{Vector3D::ZERO} {}


		BoundingSphere(
			real radius,
			const Vector3D& offset = Vector3D::ZERO
		) : radius{radius}, offset{offset} {}


		TYPE getType() const override {
			return TYPE::SPHERE;
		}


		bool fit(const std::vector<Vector3D>& vertices) override {
			/*
				Calculates the smallest bounding sphere that encompasses
				the given vertices.
				This is different from finding the point furthest from the
				center of the given polyhedron, as the smallest sphere might
				not be centered at the centroid.
			*/

			if (vertices.empty()) {
				LOG_ERROR("Vertex array is empty.")
				return false;
			}

			// Initializes the center to the first point
			Vector3D center = vertices[0];

			/*
				First we find the center of the bounding sphere which
				may differ from the centre of gravity if we wish the bounding
				sphere to be minimal.
			*/
			for (const Vector3D& point : vertices) {
				center.x += point.x;
				center.y += point.y;
				center.z += point.z;
			}
			center.x /= vertices.size();
			center.y /= vertices.size();
			center.z /= vertices.size();

			// We then calculates its radius
			radius = (real)0.0;
			for (const Vector3D& point : vertices) {
				float distance = realSqrt(
					(point.x - center.x) * (point.x - center.x) +
					(point.y - center.y) * (point.y - center.y) +
					(point.z - center.z) * (point.z - center.z)
				);
				if (distance > radius) {
					radius = distance;
				}
			}

			offset = center;

			return true;
		}


		real getRadius() const {
			return radius;
		}


		Matrix3x4 getTransformMatrix() const override {
			// Rotation is always the identity
			return Matrix3x4(offset);
		}


		Vector3D getScale() const override{
			return Vector3D(radius);
		}

	};
}

#endif