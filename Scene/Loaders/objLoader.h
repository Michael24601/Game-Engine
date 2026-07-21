
#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

// Needed for tiny_obj_loader
#define TINYOBJLOADER_IMPLEMENTATION

#include "meshLoader.h"
#include "../../Core/Math/boundingBox.h"
#include <tiny_obj_loader.h>

namespace pe{

    /*
        Basic mesh loader class. Temporary, not stored long term.
        Can be extended for more specific mesh layouts (like including
        other materials and vertex attributes).
    */
    class ObjLoader : public MeshLoader{

    public:

        // Given an OBJ file, loads a mesh
        Mesh* loadMesh(std::string filename) override {

            tinyobj::attrib_t attrib;
            std::vector<tinyobj::shape_t> shapes;
            std::vector<tinyobj::material_t> materials;

            std::string warn;
            std::string err;


            if (!tinyobj::LoadObj(
                    &attrib,
                    &shapes,
                    &materials,
                    &warn,
                    &err,
                    filename.c_str())){

                throw std::runtime_error(err);
            }

            std::vector<float> data;
            std::vector<Vector3D> vertices;
            bool normalFlag = false;
            bool textureFlag = false;

            for (const auto& shape : shapes) {
                for (const auto& idx : shape.mesh.indices) {

                    data.push_back(attrib.vertices[3 * idx.vertex_index + 0]);
                    data.push_back(attrib.vertices[3 * idx.vertex_index + 1]);
                    data.push_back(attrib.vertices[3 * idx.vertex_index + 2]);

                    vertices.push_back(Vector3D(
                        attrib.vertices[3 * idx.vertex_index + 0],
                        attrib.vertices[3 * idx.vertex_index + 1],
                        attrib.vertices[3 * idx.vertex_index + 2]
                    ));
                }
            }

            for (const auto& shape : shapes) {
                for (const auto& idx : shape.mesh.indices) {

                    if (idx.normal_index >= 0) {
                        data.push_back(
                            attrib.normals[3 * idx.normal_index + 0]
                        );
                        data.push_back(
                            attrib.normals[3 * idx.normal_index + 1]
                        );
                        data.push_back(
                            attrib.normals[3 * idx.normal_index + 2]
                        );

                        normalFlag = true;
                    }
                }
            }

            for (const auto& shape : shapes) {
                for (const auto& idx : shape.mesh.indices) {

                    if (idx.texcoord_index >= 0) {
                        data.push_back(
                            attrib.texcoords[2 * idx.texcoord_index + 0]
                        );
                        data.push_back(
                            attrib.texcoords[2 * idx.texcoord_index + 1]
                        );

                        textureFlag = true;
                    }
                }
            }

            std::vector<unsigned int> attributes{3};
            if (normalFlag)
                attributes.push_back(3);
            if (textureFlag)
                attributes.push_back(2);

            // Uses a Bounding Box
            BoundingBox* box = new BoundingBox();
            box->fit(vertices);

            // Defines mesh (not using EBO here)
            Mesh* mesh = new Mesh(data, vertices.size(), attributes, 
                Topology::TRIANGLE, BufferUsage::STATIC, box);

            return mesh;
        }
    };
}

#endif