/*
 *  assetpluginBLEND: The vertices and faces of a Blender mesh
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHTOPOLOGY_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHTOPOLOGY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The vertices and faces of a Blender mesh as the mesh has them (before the triangulation): the positions, and per face its corners as
 *  vertices. It gives what the instancing of vertices and faces needs: vertex normals (the normals of the faces around the vertex
 *  weighted by their angle at the vertex), face normals, centres (the mean of the corners) and areas.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendMeshTopology
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    CBlendMeshTopology( void );

    /** 'faceOffsets' holds one more entry than there are faces: face f has the corners faceOffsets[ f ] up to faceOffsets[ f + 1 ] of 'cornerVerts' */
    void Set( const TFloatVector& positions, const TUInt32Vector& faceOffsets, const TUInt32Vector& cornerVerts );

    bool IsEmpty( void ) const;

    UInt32 GetVertexCount( void ) const;

    UInt32 GetFaceCount( void ) const;

    MATH::TFloat32Vector3D GetPosition( UInt32 vertex ) const;

    MATH::TFloat32Vector3D GetVertexNormal( UInt32 vertex ) const;

    UInt32 GetCornerCount( UInt32 face ) const;

    /** The vertex of corner 'corner' of the face */
    UInt32 GetCornerVertex( UInt32 face, UInt32 corner ) const;

    /** The unit normal of the face (Newell's method); zero for a face without area */
    MATH::TFloat32Vector3D GetFaceNormal( UInt32 face ) const;

    /** The mean of the corners */
    MATH::TFloat32Vector3D GetFaceCenter( UInt32 face ) const;

    Float32 GetFaceArea( UInt32 face ) const;

    private:

    TFloatVector m_positions;
    TUInt32Vector m_faceOffsets;
    TUInt32Vector m_cornerVerts;
    TFloatVector m_vertexNormals;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHTOPOLOGY_H ? */
