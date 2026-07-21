
#ifndef MESH_LOADER_H
#define MESH_LOADER_H

#include "../../Graphics/Mesh/mesh.h"
#include "../../Core/Math/boundingVolume.h"
#include <vector>

namespace pe{

    /*
        Basic mesh loader class. Temporary, not stored long term.
        Can be extended for more specific mesh layouts (like including
        other materials and vertex attributes).
    */
    class MeshLoader{
        
    public:

        // Given a file, loads a mesh, sets vertices
        // Must load data sequentially, not interleaved
        virtual Mesh* loadMesh(std::string fileString) = 0;

    };
}

#endif