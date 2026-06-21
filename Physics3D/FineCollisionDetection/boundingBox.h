/*
	Header file for class representing a bounding box.
	This class extends the functionality of the bounding volume class,
	specifying the shape of the volume (being a box, or rectangulat prism).
	In particular, this is an OBB, since it can be oriented.
*/

#ifndef BOUNDING_BOX_H
#define BOUNDING_BOX_H

#include <Eigen/Dense>
#include "boundingVolume.h"

namespace pe{

	class BoundingBox : public BoundingVolume {

	protected:

		/*
			The scale of the box after having fit it in local coordinates.
		*/
		Vector3D halfsize;

		
		/*
			The orientation of the bounding volume after fitting it
			to the local object (still in local space).
		*/
		Matrix3x3 orientation;

		/*
			The offset of the object after fitting it in local space.
		*/
		Vector3D offset;


	public:

		BoundingBox() : halfsize{ Vector3D(1.0f) }, 
			orientation{Matrix3x3::IDENTITY}, offset{Vector3D::ZERO} {}


		BoundingBox(
			const Vector3D& offset, 
			const Matrix3x3& orientation,
			const Vector3D& halfsize
		) : halfsize{halfsize}, orientation{orientation}, 
			offset{offset} {}


		TYPE getType() const override {
			return TYPE::BOX;
		}


		void fit(const std::vector<Vector3D>& vertices) {

			/*
				Calculates the offset, halfsize, and initial orientation (needs
				to be called only once, at the start, sinde oriented bounding
				boxes rotate and move with the polyhedron, and can use the updated
				polyhedron transform matrix and the afore mentioned values to
				stay accurate frame by frame).

				This method (using Principal Component Analysis), is an
				approximation, but can be calculated quite fast.
			*/

			if (vertices.empty()) {
				return;
			}

			int size = vertices.size();

			// Converting vector of points to Eigen matrix
			Eigen::MatrixXd data(size, 3);
			for (size_t i = 0; i < size; ++i) {
				data.row(i) = Eigen::Vector3d(
					vertices[i].x,
					vertices[i].y,
					vertices[i].z
				);
			}

			Eigen::MatrixXd centered = data.rowwise() - data.colwise().mean();
			Eigen::MatrixXd covariance = (centered.transpose() * centered) / double(size);

			// Computing eigenvalues and eigenvectors
			Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> eigensolver(covariance);
			if (eigensolver.info() != Eigen::Success) {
				std::cerr << "Eigen decomposition failed.\n";
				return;
			}

			Eigen::VectorXd eigenvalues = eigensolver.eigenvalues();
			Eigen::MatrixXd eigenvectors = eigensolver.eigenvectors();

			/*
				We can then use the eigenvectors to find the base orientation of
				the OBB (the orientation of the OBB when the object is still in
				local coordinates.
			*/
			orientation = Matrix3x3(
				eigenvectors(0, 0), eigenvectors(0, 1), eigenvectors(0, 2),
				eigenvectors(1, 0), eigenvectors(1, 1), eigenvectors(1, 2),
				eigenvectors(2, 0), eigenvectors(2, 1), eigenvectors(2, 2)
			);

			// Centroid of the bounding box
			Eigen::Vector3d center = data.colwise().mean();

			/*
				Here we rotate data to align with the coordinate axes and then
				get the min.max values.
			*/
			Eigen::MatrixXd alignedData = (data.rowwise() - center.transpose()) *
				eigenvectors;
			Eigen::Vector3d minValues = alignedData.colwise().minCoeff();
			Eigen::Vector3d maxValues = alignedData.colwise().maxCoeff();

			// The half-size calculation
			Eigen::Vector3d hs = (maxValues - minValues) * 0.5;
			halfsize = Vector3D(hs.x(), hs.y(), hs.z());

			// The offset from the object's local origin (centroid)
			Eigen::Vector3d o = eigenvectors * center;
			offset = Vector3D(o.x(), o.y(), o.z());
		}


		/*
			Returns the position and orientation and scale
			as a homogeneous matrix.
		*/
		Matrix3x4 getTransformMatrix() const override {
			return Matrix3x4(orientation, offset);
		}


		Vector3D getScale() const override{
			return halfsize;
		}


		Matrix3x3 getInertiaTensor(real mass) const override{
			// In the local space of the collision box (axis aligned),
			// a box has the following inertia tensor.
			real w2 = halfsize.x * halfsize.x * 4;
			real h2 = halfsize.y * halfsize.y * 4;
			real d2 = halfsize.z * halfsize.z * 4;
			real factor = mass / 12.0;

			Matrix3x3 tensor(Vector3D(
				factor * (h2 + d2), factor * (w2 + d2), factor * (w2 + h2)
			));

			return tensor;
		}

	};
}

#endif