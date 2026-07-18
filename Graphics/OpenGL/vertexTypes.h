
#ifndef VERTEX_TYPES_H
#define VERTEX_TYPES_H

#include "../../Core/System/precision.h"

namespace pe{

    enum class BufferUsage{
        STATIC,
        DYNAMIC,
        STREAM
    };


    enum class Topology{
        TRIANGLE,
        LINE,
        POINT
    };


    // Describes to the GPU the vertex data format and count
    struct VertexDataType{
        // The total number of vertices sent to the GPU.
        // May be the total number of unique vertices if using an EBO,
        // or total number of vertices period if not.
        unsigned int vertexCount;
        // How many floats are in each attribute
        std::vector<unsigned int> attributes;
        BufferUsage bufferUsage;

        VertexDataType() : vertexCount{0}, bufferUsage{BufferUsage::STATIC}{}

        VertexDataType(unsigned int count, 
            const std::vector<unsigned int>& attributes, 
            BufferUsage usage) : vertexCount(count), 
            attributes(attributes), 
            bufferUsage(usage) {}
    };
}

#endif