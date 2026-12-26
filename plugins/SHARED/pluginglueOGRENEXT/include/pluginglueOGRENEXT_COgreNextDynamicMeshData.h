/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The arrays of a mesh for COgreNextDynamicMesh: parts with a material each, and levels of detail of each part. It is plain memory without
 *  OgreNext, so a task of a worker thread can fill it. Clear() keeps the memory: an object that is used again allocates nothing once it had its
 *  largest content.
 *
 *  All levels of a part share its vertices. A level that has vertices of its own (a skirt, a coarser grid) adds them to those of the part.
 *
 *  A vertex has a position, a normal and four values from 0 to 1 for the material, which the shaders have as the first set of texture
 *  coordinates. COgreNextLayeredSurface and COgreNextFlowSurface say what the four are for them. A part can have an offset per vertex as well: the way
 *  from its place back to the place before a change, which a material can blend out, see COgreNextSurfaceMaterial::SetTransition().
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextDynamicMeshData
{
    public:

    /** A vertex as the render system has it: a memory layout */
    struct SVertex
    {
        Float32 position[ 3 ];
        Int16 frame[ 4 ];           /**< a quaternion whose x axis is the normal */
        UInt8 values[ 4 ];
    };

    typedef GUCEF::vector< SVertex >    TVertexVector;
    typedef GUCEF::vector< Float32 >    TFloatVector;
    typedef GUCEF::vector< UInt32 >     TIndexVector;

    COgreNextDynamicMeshData( void );

    ~COgreNextDynamicMeshData();

    /** Takes the content out and keeps the memory. There are 'partCount' parts with 'levelCount' levels afterwards, all empty */
    void Clear( UInt32 partCount = 1, UInt32 levelCount = 1 );

    UInt32 GetPartCount( void ) const;

    UInt32 GetLevelCount( void ) const;

    /** Adds a vertex and returns its index in the part. The normal need not have the length 1 */
    UInt32 AddVertex( UInt32 part, const Float32 position[ 3 ], const Float32 normal[ 3 ], const UInt8 values[ 4 ] );

    /** Adds vertices from arrays with 3 floats for each position and normal and 4 bytes for the values, NULL for zeros. Returns the index of the first */
    UInt32 AddVertices( UInt32 part, const Float32* positions, const Float32* normals, const UInt8* values, UInt32 count );

    /** Sets the offsets of the vertices of a part, 3 floats for each from the vertex 'first' on. Vertices without have no offset */
    void SetOffsets( UInt32 part, UInt32 first, const Float32* offsets, UInt32 count );

    void AddTriangle( UInt32 part, UInt32 level, UInt32 a, UInt32 b, UInt32 c );

    /** Adds triangles, with 'baseVertex' added to each index */
    void AddIndices( UInt32 part, UInt32 level, const UInt32* indices, UInt32 count, UInt32 baseVertex = 0 );
    void AddIndices( UInt32 part, UInt32 level, const UInt16* indices, UInt32 count, UInt32 baseVertex = 0 );

    /** A number that the caller knows the content by, such as a hash of its source. 0 at first */
    void SetTag( UInt64 tag );

    UInt64 GetTag( void ) const;

    const TVertexVector& GetVertices( UInt32 part ) const;

    /** 3 floats per vertex, empty when the part has no offsets */
    const TFloatVector& GetOffsets( UInt32 part ) const;

    const TIndexVector& GetIndices( UInt32 part, UInt32 level ) const;

    /** The box of all vertices, at both ends of their offsets. False without a vertex */
    bool GetBounds( Float32 lowest[ 3 ], Float32 highest[ 3 ] ) const;

    /** False when an index is beyond the vertices of its part or a level has not whole triangles */
    bool IsValid( void ) const;

    /** Exchanges the content with that of another object without a copy */
    void Swap( COgreNextDynamicMeshData& other );

    /** The quaternion of a normal as SVertex has it */
    static void PackNormal( const Float32 normal[ 3 ], Int16 frame[ 4 ] );

    private:

    /** The arrays of one part */
    class CPart
    {
        public:

        CPart( void );

        TVertexVector vertices;
        TFloatVector offsets;
        GUCEF::vector< TIndexVector > levels;
    };

    typedef GUCEF::vector< CPart > TPartVector;

    COgreNextDynamicMeshData( const COgreNextDynamicMeshData& src );              /**< not implemented */
    COgreNextDynamicMeshData& operator=( const COgreNextDynamicMeshData& src );   /**< not implemented */

    TPartVector m_parts;        /**< can have more than m_partCount: those keep their memory */
    UInt32 m_partCount;
    UInt32 m_levelCount;
    UInt64 m_tag;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDYNAMICMESHDATA_H ? */
