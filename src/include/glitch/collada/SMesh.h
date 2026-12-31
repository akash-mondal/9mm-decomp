#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size 0x38, the record of one mesh buffer: the streams are indices into the vertex data of the mesh, -1 = none
struct SMeshBuffer {
    int m_primitiveType; // +0x0
    char pad_4[8]; // +0x4
    signed char m_positionStream; // +0xC
    signed char m_normalStream; // +0xD
    signed char m_colorStreams[2]; // +0xE
    signed char m_texCoordStreams[4]; // +0x10
    signed char m_binormalStreams[4]; // +0x14
    signed char m_tangentStreams[4]; // +0x18
    signed char m_extraStreams[2]; // +0x1C
    char pad_1E[2]; // +0x1E
    int m_firstVertex; // +0x20
    int m_lastVertex; // +0x24
    int m_indexCount; // +0x28
    void *m_indices; // +0x2C
    boost::intrusive_ptr<glitch::video::IBuffer> m_indexBuffer; // +0x30
    boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_meshBuffer; // +0x34
};

// size about 0x2C (never allocated alone)
struct SMesh {
    typedef SMeshBuffer SPrimitives;
    struct SInterleavedVertices {
        int m_stride; // +0x0
        int m_offsetsCount; // +0x4
        unsigned int *m_offsets; // +0x8, one per stream, as the next three
        int m_typesCount; // +0xC
        glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE *m_types; // +0x10
        int m_componentCountsCount; // +0x14
        int *m_componentCounts; // +0x18
        int m_rangesCount; // +0x1C
        const float **m_ranges; // +0x20, offset and scale of the quantised values, 0 = none
        void *m_data; // +0x24
        boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x28
    };
    struct SVertexStream {
        glitch::video::E_VERTEX_ATTRIBUTE_VALUE_TYPE m_type; // +0x0
        int m_componentCount; // +0x4
        int m_valueCount; // +0x8
        void *m_data; // +0xC
        boost::intrusive_ptr<glitch::video::IBuffer> m_buffer; // +0x10
    };

    int m_isInterleaved; // +0x0
    int m_streamCount; // +0x4
    union {
        SInterleavedVertices *m_interleaved; // +0x8
        SVertexStream *m_streams;
    };
    int m_primitivesCount; // +0xC
    SPrimitives *m_primitives; // +0x10
    float m_minEdge[3]; // +0x14, the bounding box
    float m_maxEdge[3]; // +0x20
};
}}
SIZE_IS(glitch::collada::SMesh, 0x2C); // estimated
AT(glitch::collada::SMesh, m_primitives, 0x10);
AT(glitch::collada::SMeshBuffer, m_indexBuffer, 0x30);
AT(glitch::collada::SMesh::SInterleavedVertices, m_buffer, 0x28);
AT(glitch::collada::SMesh::SVertexStream, m_buffer, 0x10);
