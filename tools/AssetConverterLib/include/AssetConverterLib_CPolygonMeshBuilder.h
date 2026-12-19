/*
 *  AssetConverterLib: makes the triangle mesh of the model from polygons with attributes of any scope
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

#ifndef ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H
#define ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Builds a CAssetMesh from the polygons of a source: points, the faces as lists of points, and attributes (normals,
 *  texture coordinate sets, colours) that have a value per point, per corner of a face, per face or one for the mesh,
 *  directly or through an index list. Faces with more than three corners are triangulated: quads along the diagonal
 *  that stays inside, other polygons by ear clipping in the plane of the face. The result has one submesh per material
 *  (the material of each face is the scene material index given, -1 for none); corners that have the same point and
 *  the same attribute values share a vertex of the submesh.
 *
 *  Without normals the normal of a vertex is the sum of the normals of the faces around its point, weighted by area.
 *  The faces wind counter-clockwise when 'reverse winding' is off; with it on the order of the corners of every face is
 *  reversed first, for sources whose faces wind clockwise. Attribute values stay with their corners.
 *
 *  What the source holds that cannot be used (faces with points that do not exist, indices outside the attribute
 *  values, faces without area) is counted and described by GetProblems(), so the importer can report it.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPolygonMeshBuilder
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    /** Where an attribute has its values */
    enum EScope
    {
        SCOPE_CONSTANT = 0,     /**< one value for the whole mesh */
        SCOPE_FACE            , /**< one value per face */
        SCOPE_POINT           , /**< one value per point */
        SCOPE_CORNER            /**< one value per corner of a face, in the order of the corners of the faces */
    };

    /** The values of one attribute: 'componentCount' numbers per value, with an optional index list that maps the positions of the scope to values */
    class ASSETCONVERTERLIB_PUBLIC_CPP CAttribute
    {
        public:

        CAttribute( void );

        void Set( const TFloatVector& values, UInt32 componentCount, const TUInt32Vector& indices, EScope scope );

        bool IsSet( void ) const;

        UInt32 GetComponentCount( void ) const;

        EScope GetScope( void ) const;

        /** The value for a corner into 'out' (GetComponentCount() numbers); false when the position has no value */
        bool Get( UInt32 corner, UInt32 face, UInt32 point, Float32* out ) const;

        private:

        TFloatVector m_values;
        TUInt32Vector m_indices;
        UInt32 m_componentCount;
        EScope m_scope;
    };

    CPolygonMeshBuilder( void );

    ~CPolygonMeshBuilder();

    /** The positions of the points, three numbers per point */
    void SetPositions( const TFloatVector& positions );

    /** The faces: the number of corners of each and the point of every corner, face after face */
    void SetTopology( const TUInt32Vector& faceCounts, const TUInt32Vector& cornerPoints );

    /** The scene material index of every face; empty for none */
    void SetFaceMaterials( const TInt32Vector& faceMaterials );

    void SetNormals( const CAttribute& normals );

    /** The texture coordinates of one of the sets (below CAssetSubMesh::MaxUvSets), two numbers per value */
    void SetUvSet( UInt32 set, const CAttribute& uvs );

    /** The colours: three (RGB) or four (RGBA) numbers per value */
    void SetColours( const CAttribute& colours );

    void SetReverseWinding( bool reverseWinding );

    /** Builds the mesh; false when no triangle results */
    bool Build( const CORE::CString& name, CAssetMesh& mesh );

    /** For every submesh of the last Build(), the point of the source of each of its vertices */
    const GUCEF::vector< TUInt32Vector >& GetSubMeshPoints( void ) const;

    /** What the last Build() could not use, as sentences */
    const CORE::CString::StringVector& GetProblems( void ) const;

    private:

    CPolygonMeshBuilder( const CPolygonMeshBuilder& src );
    CPolygonMeshBuilder& operator=( const CPolygonMeshBuilder& src );

    class CSubMeshState;

    void Triangulate( const TUInt32Vector& corners, const TFloatVector& faceNormal, TUInt32Vector& triangles ) const;

    TFloatVector m_positions;
    TUInt32Vector m_faceCounts;
    TUInt32Vector m_cornerPoints;
    TInt32Vector m_faceMaterials;
    CAttribute m_normals;
    CAttribute m_uvSets[ CAssetSubMesh::MaxUvSets ];
    CAttribute m_colours;
    bool m_reverseWinding;
    GUCEF::vector< TUInt32Vector > m_subMeshPoints;
    CORE::CString::StringVector m_problems;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPOLYGONMESHBUILDER_H ? */
