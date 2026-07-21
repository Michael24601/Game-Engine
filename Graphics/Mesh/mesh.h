
#ifndef MESH_H
#define MESH_H

#include "../OpenGL/vertexTypes.h"
#include "../OpenGL/vertexBuffer.h"
#include "../../Core/Math/boundingVolume.h"

namespace pe{

    /*
        GPU friendly mesh class. Can be referenced and stored long term.
        Does not know store vertices an attributes in an easy to access way,
        but a GPU ready way.
    */
    class Mesh{

    private:

        // The combined vertex data, which can be parsed using
        // the attribute vector. These are unique vertices if an EBO is used,
        // or all vertices if not.
        std::vector<float> vertexData;
        // Used in order to creates edges and triangles out of the
        // vertex data. Can be parsed using the topology type.
        std::vector<unsigned int> indexes;

        // Set to false if we want to directly store all vertices in
        // the data.
        bool useIndexes;

        // The total number of vertices in the vertexData array.
        // Should be data.size() / sum of attribute sizes.
        // This will be the number of unique vertices if using an
        // index list, or the total number of vertices if not.
        unsigned int vertexCount;

        // Stores the attribute vector, number of vertices in total
        // (not just uniuqe), and draw type.
        VertexDataType dataType;

        Topology topology;

        // Vertex buffer, fully owned 
        VertexBuffer* buffer;

        // A bounding volume around the mesh, fully owned
        BoundingVolume* volume;

    public:

        Mesh(const std::vector<float>& vertexData, 
            unsigned int vertexCount,
            const std::vector<unsigned int>& attributes,
            Topology topology,
            BufferUsage bufferUsage,
            BoundingVolume* volume,
            // The EBO is optional
            const std::vector<unsigned int>& indexes = {}
        ) : vertexData(vertexData),
            indexes(indexes),
            topology(topology),
            vertexCount(vertexCount)
        {
            useIndexes = !indexes.empty();
            dataType = VertexDataType(vertexCount, attributes, bufferUsage);
            this->volume = volume;

            if(useIndexes){
                buffer = new VertexBuffer(dataType, topology, indexes);
            }
            else{
                buffer = new VertexBuffer(dataType, topology);
            }

            buffer->setData(vertexData);
        }


        ~Mesh(){
            delete buffer;
            delete volume;
        }


        VertexBuffer* getVertexBuffer() const{
            return buffer;
        }


        BoundingVolume* getBoundingVolume() const{
            return volume;
        }


    };
}

#endif