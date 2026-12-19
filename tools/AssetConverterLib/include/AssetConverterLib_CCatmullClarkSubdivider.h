/*
 *  AssetConverterLib: Catmull-Clark subdivision of a submesh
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

#ifndef ASSETCONVERTERLIB_CCATMULLCLARKSUBDIVIDER_H
#define ASSETCONVERTERLIB_CCATMULLCLARKSUBDIVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSUBMESH_H
#include "AssetConverterLib_CAssetSubMesh.h"
#define ASSETCONVERTERLIB_CASSETSUBMESH_H
#endif /* ASSETCONVERTERLIB_CASSETSUBMESH_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Catmull-Clark subdivision of a triangulated submesh whose triangles know the polygon they came from.
 *
 *  The triangles that share a face number form one polygon again (the boundary loop of the triangles); a triangle with
 *  a number of its own is a triangle face. Every level turns each polygon of n corners into n quads: the vertices of the
 *  mesh are welded by position first, so that the surface is closed where the vertices were split for normals or UVs.
 *  The standard rules are used for interior vertices and edges; boundary edges and boundary vertices follow the cubic
 *  B-spline boundary rule, and a vertex with other than two boundary edges stays. UV sets and colours are corner
 *  attributes: they are interpolated linearly over the corners of each face (face-varying), so seams stay.
 *
 *  The normals of the result are made from the new surface: smooth when the normals of the source are shared between
 *  the faces around a vertex, flat per face when they are not. Tangents, masks, joints, weights and morph targets are
 *  not carried over: the caller does not subdivide a mesh that has them. The quads of the result are written as two
 *  triangles each; the face number of both is the number of the quad.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CCatmullClarkSubdivider
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    CCatmullClarkSubdivider( void );

    /**
     *  Subdivides 'source' 'levels' times, or fewer when another level would exceed the triangle limit; returns the number of
     *  levels that were applied. 'faceOfTriangle' has the face number per triangle of 'source' (empty: every triangle is a face).
     *  'result' and 'resultFaceOfTriangle' are only written when the return value is above 0.
     */
    UInt32 Subdivide( const CAssetSubMesh& source, const TUInt32Vector& faceOfTriangle, UInt32 levels, CAssetSubMesh& result, TUInt32Vector& resultFaceOfTriangle ) const;

    /** The number of triangles that the result may have: a level that would exceed it is not applied. Default 4 million */
    void SetMaxTriangles( UInt32 maxTriangles );

    UInt32 GetMaxTriangles( void ) const;

    private:

    UInt32 m_maxTriangles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CCATMULLCLARKSUBDIVIDER_H ? */
