
#ifndef VERTEX_BUFFER_H
#define VERTEX_BUFFER_H

#include "shaderProgram.h"
#include "vertexTypes.h"
#include "../../Core/System/logger.h"

namespace pe {

	class VertexBuffer {

	private:

        void checkForOpenGLError() const {
            GLenum error;
            while ((error = glGetError()) != GL_NO_ERROR) {
                LOG_ERROR("OpenGL error: " + std::to_string(error) + ".");
            }
        }

        /*
            Given the number of attributes (such as vertex, normal, uv etc...)
            and the number of vertices, and the size of each vertex
            (vec3, vec4...), and the draw type (static or dynamic) this function
            allocated the memory on the GPU, to be filled later on.
        */
        void allocateBuffer(std::vector<unsigned int> indexes = {}) {

            // Generating VAO and VBO
            glGenVertexArrays(1, &vao);
            glGenBuffers(1, &vbo);

            // Binding the VAO and VBO
            glBindVertexArray(vao);
            glBindBuffer(GL_ARRAY_BUFFER, vbo);

            // Allocating the buffer space without uploading any data
            glBufferData(GL_ARRAY_BUFFER, totalDataSize, nullptr, drawType);

            // Error checking
            checkForOpenGLError();

            // Optional EBO
            if (useIndexes) {

                glGenBuffers(1, &ebo);
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

                glBufferData(
                    GL_ELEMENT_ARRAY_BUFFER,
                    indexes.size() * sizeof(unsigned int),
                    indexes.data(),
                    drawType
                );
            }

            size_t offset = 0;
            for (int i = 0; i < attributes.size(); i++) {
                glVertexAttribPointer(
                    i,
                    attributes[i],
                    GL_FLOAT,
                    GL_FALSE,
                    sizeof(float) * attributes[i],
                    (void*)(offset)
                );

                glEnableVertexAttribArray(i);

                offset += vertexNumber * sizeof(float) * attributes[i];
            }

            // Unbinding the VAO
            glBindVertexArray(0);

            // Cleaning up the VBO
            glBindBuffer(GL_ARRAY_BUFFER, 0);
        }


	public:

        // Static or dynamic drawing type, for deformable and rigid meshes
        GLenum drawType;

		// For faces
		GLuint vao;
		GLuint vbo;
        GLuint ebo;

        /*
            The size of each attribute, meaning whether it is a vec2, vec3,
            or vec4.
        */
        std::vector<unsigned int> attributes;

        // The total size of the data
        size_t totalDataSize;

        // Vertex number (unique vertices, regardless of EBO)
        const GLsizei vertexNumber;

        // The number of indexes in EBO (total number of vertices)
        const GLsizei indexCount;

        // To use or not to use an ebo
        bool useIndexes;

        GLenum topologyType;

        VertexBuffer(VertexDataType dataType, Topology topology,
            std::vector<unsigned int> indexes = {}) : 
            vertexNumber{dataType.vertexCount},
            useIndexes{!indexes.empty()},
            indexCount{indexes.size()} {

            attributes = dataType.attributes;

            if(topology == Topology::LINE) topologyType = GL_LINES;
            else if(topology == Topology::TRIANGLE) topologyType = GL_TRIANGLES;
            else if(topology == Topology::POINT) topologyType = GL_POINTS;

            if(dataType.bufferUsage == BufferUsage::STATIC) 
                drawType =  GL_STATIC_DRAW;
            else if(dataType.bufferUsage == BufferUsage::DYNAMIC)
                drawType = GL_DYNAMIC_DRAW;

            totalDataSize = 0;
            for (int i = 0; i < attributes.size(); i++) {
                totalDataSize += vertexNumber * sizeof(float) * attributes[i];
            }
            
            if(useIndexes){
                allocateBuffer(indexes);
            }
            else{
                allocateBuffer();
            }
        }


        ~VertexBuffer() {
            if (vao != 0) {
                glDeleteVertexArrays(1, &vao);
                vao = 0;
            }
            if (vbo != 0) {
                glDeleteBuffers(1, &vbo);
                vbo = 0;
            }
            if (ebo != 0) {
                glDeleteBuffers(1, &ebo);
                ebo = 0;
            }
        }


        /*
            Function to modify data in the existing VBO.
            The attribute index always starts at 0.
            Note that the data is set sequentially not interleaved.
        */
        void setAttributeData(
            int attributeIndex, 
            const std::vector<float>& attributeData
        ) {
            glBindBuffer(GL_ARRAY_BUFFER, vbo);

            if (attributeIndex >= attributes.size() || attributeIndex < 0) {
                throw std::invalid_argument(
                    "The attribute index is out of bounds"
                );
            }

            if (attributeData.size() * sizeof(float) != totalDataSize) {
                throw std::invalid_argument(
                    "The number of data points must match the number of vertices"
                );
            }

            // Moving past previous attributes
            int offset = 0;
            for (int i = 0; i < attributeIndex; i++) {
                offset += vertexNumber * sizeof(float) * attributes[i];
            }

            // The data size for the current attribute
            int dataSize = 
                vertexNumber * sizeof(float) * attributes[attributeIndex];

            // Updating the attribute data at the specific offset
            glBufferSubData(GL_ARRAY_BUFFER, offset, dataSize, attributeData.data());

            // Unbinding the VBO
            glBindBuffer(GL_ARRAY_BUFFER, 0);

            // Error check
            checkForOpenGLError();
        }


        /*
            Becasuse repeatedly binding and unbinding the VBO can be
            inefficient, we can set the entire VBO data here.
        */
        void setData(const std::vector<float>& combinedData) {

            if (combinedData.size() * sizeof(float) != totalDataSize) {
                throw std::invalid_argument(
                    "The combined data size must be attributeNumber * vertexNumber"
                );
            }

            glBindBuffer(GL_ARRAY_BUFFER, vbo);

            // Uploading all the combined attribute data at once
            glBufferSubData(GL_ARRAY_BUFFER, 0, totalDataSize, combinedData.data());

            glBindBuffer(GL_ARRAY_BUFFER, 0);

            // Error check
            checkForOpenGLError();
        }


        /*
            Renders the VAO content.
            Note that this function must be called after a shader program
            has been activated/used.
        */
        void draw() const {

            // Binds VAO and draw
            glBindVertexArray(vao);

            // Depends on whether or not we have a VBO
            if(useIndexes){
                glDrawElements(
                    topologyType,
                    indexCount,
                    GL_UNSIGNED_INT,
                    nullptr
                );
            }
            else
            {
                glDrawArrays(
                    topologyType,
                    0,
                    vertexNumber
                );
            }

            // Unbinds the VAO
            glBindVertexArray(0);

            // Error checking
            checkForOpenGLError();
        }

	};
}

#endif