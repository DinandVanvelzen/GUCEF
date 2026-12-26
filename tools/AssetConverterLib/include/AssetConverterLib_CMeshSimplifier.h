/*
 *  AssetConverterLib: reduces a mesh to fewer triangles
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

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#include "AssetConverterLib_CMeshSimplifyLevel.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#include "AssetConverterLib_CMeshSimplifySettings.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H ? */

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

class CAssetScene;
class CFoliageCardReducer;
class CMeshSimplifyGuide;

/*-------------------------------------------------------------------------*/

/**
 *  Reduces a mesh to fewer triangles: as levels of detail that share its vertices, or as a mesh of its own.
 *
 *  Edges are collapsed onto one of their ends in the order of a quadric error metric that has the shape, the normals, the texture
 *  coordinates, the colours, the influences and the morph targets in it (meshoptimizer). What stays are vertices of the source, so their
 *  influences, morph targets and texture coordinates are exact. The submeshes are reduced together: the triangles go where they are missed the
 *  least, and the border between two materials moves on both sides alike, without a gap.
 *
 *  1. The seams of the texture and the hard edges are kept: both sides collapse together.
 *  2. When that misses the target or costs much more than it has to, hard edges may go; then seams of the texture as well
 *     (CMeshSimplifySettings::crossSeams), whose triangles CLevelTextureFitter gives the coordinates of one side.
 *
 *  With a CMeshSimplifyGuide some vertices are harder to remove than others, and a mesh whose texture layout is made again has no seams to keep: its
 *  vertices move to where they fit the full detail best, and get the influences, colours and morph targets of that place
 *  (CVertexStreamSampler). Submesh borders stay closed.
 *
 *  Leaves and other loose cards are reduced by CFoliageCardReducer. Both share the target by their triangles.
 *
 *  A level is made from the full detail, whatever levels were made before it. Submeshes with incomplete streams stay as they are.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CMeshSimplifier
{
    public:

    typedef CAssetSubMesh::TFloatVector TFloatVector;
    typedef CAssetSubMesh::TUInt32Vector TUInt32Vector;

    /**
     *  'mesh' has the full detail. It has to stay alive, and only the simplifier may change it as long as levels are made. Of the guide only the
     *  important vertices count: levels share the vertices of the mesh, so none can move
     */
    CMeshSimplifier( const CAssetScene& scene, CAssetMesh& mesh, const CMeshSimplifySettings& settings, const CMeshSimplifyGuide* guide = GUCEF_NULL );

    ~CMeshSimplifier();

    /**
     *  Makes a level of 'targetTriangles' triangles, 0 when only the deviation of the settings ends it. The mesh gets the vertices that the
     *  level needs beyond its own behind those that it has, for its texture coordinates and for its normals: its triangles do not change.
     *  @return false when the level has no fewer triangles than the mesh; it has those of the mesh then
     */
    bool MakeLevel( UInt32 targetTriangles, CMeshSimplifyLevel& level );

    /** Measures the deviation of a level that MakeLevel() made: it takes a search for the nearest triangle per vertex */
    void MeasureDeviation( CMeshSimplifyLevel& level ) const;

    /**
     *  A reduced copy of the mesh, with only the vertices it uses. Submeshes without triangles are left out.
     *  @param targetTriangles as of MakeLevel()
     *  @param guide what the use of the result adds; without one the result only depends on the mesh and the settings. A mesh that is laid out again has no texture
     *         coordinates and tangents afterwards
     *  @return false when the reduction gains nothing; 'reduced' is a copy of the mesh then
     */
    static bool Simplify( const CAssetScene& scene, const CAssetMesh& mesh, const CMeshSimplifySettings& settings, UInt32 targetTriangles, CAssetMesh& reduced, CMeshSimplifyLevel& level, const CMeshSimplifyGuide* guide = GUCEF_NULL );

    /** Gives per vertex the first vertex at its place */
    static void FindPlaces( const TFloatVector& positions, TUInt32Vector& places );

    /** Gives per vertex the first one at its place with the same streams but for rounding; 'places' is that of FindPlaces() */
    static void FindVertices( const CAssetSubMesh& subMesh, const TUInt32Vector& places, TUInt32Vector& vertices );

    private:

    typedef GUCEF::vector< CFoliageCardReducer* > TReducerVector;
    typedef GUCEF::vector< UInt8 > TFlagVector;

    static const UInt32 AttributeCount = 27;

    CMeshSimplifier( const CMeshSimplifier& src );              /**< not implemented */
    CMeshSimplifier& operator=( const CMeshSimplifier& src );   /**< not implemented */

    static bool HasSameStreams( const CAssetSubMesh& subMesh, UInt32 a, UInt32 b );

    void AddAttributes( const CAssetSubMesh& subMesh, const TUInt32Vector& indices );

    /** Adds where two poses with turned joints move the vertices, lengths on the surface like the places */
    void AddPoses( const CAssetSubMesh& subMesh, Float32* attributes, Float32 toPart );

    /** Marks the places that triangles of several submeshes share, and those with a seam of the texture */
    void FindSeams( void );

    /** Adds the important vertices of the guide to the flags of the seams */
    void AddImportance( const CMeshSimplifyGuide& guide );

    /** One reduction of triangles that are not empty; 'error' receives the deviation as a part of the largest side of the mesh.
        'appearance' is the part of their weight that the normals, texture coordinates and colours get */
    void Collapse( const TUInt32Vector& source, UInt32 targetIndices, Float32 maxError, UInt32 options, const TFlagVector* flags, Float32 appearance, TUInt32Vector& indices, Float32& error ) const;

    /** Reduces the triangles that are no cards; false when the result cannot be used */
    bool ReduceSurface( UInt32 targetIndices, Float32 maxError, UInt32 options, const TFlagVector* flags, Float32 appearance, TUInt32Vector& indices, Float32& error ) const;

    /** Collapse() with vertices that move: the positions and attributes are read and written */
    void CollapseMoving( const TUInt32Vector& source, UInt32 targetIndices, UInt32 options, TFloatVector& positions, TFloatVector& attributes, TUInt32Vector& indices, Float32& error ) const;

    /** ReduceSurface() with vertices that move, into m_movedPositions and m_movedAttributes */
    bool ReduceMovingSurface( UInt32 targetIndices, TUInt32Vector& indices );

    /** Gives the vertices of the level the places of the last ReduceMovingSurface(), and the other streams of 'original', the mesh with its full detail, there */
    void MoveVertices( const CAssetMesh& original, CMeshSimplifyLevel& level );

    /** Measures the deviation of a level from the triangles of 'full' */
    void MeasureDeviation( const CAssetMesh& full, CMeshSimplifyLevel& level ) const;

    /** The best of the reductions that keep the seams and that do not */
    void ChooseSurface( UInt32 targetIndices, Float32 maxError, Float32 appearance, TUInt32Vector& surface, bool& crossedSeams ) const;

    /** Gives the corners of a level that have the normal of a face that is gone vertices with that of the faces there, behind those of the submesh */
    static void FitNormals( CAssetSubMesh& subMesh, TUInt32Vector& indices );

    /** Replaces a surface with a dent by one that has less of the look and more of the shape, when less of it is missing then */
    void KeepShape( UInt32 targetIndices, TUInt32Vector& surface, bool& crossedSeams ) const;

    /** The largest distance from a vertex of the surface to its reduction; negative when that has no triangles */
    Float32 MeasureSurface( const TUInt32Vector& surface ) const;

    /** The part of the area of the surface that is farther than 'distance' from its reduction; negative when that has no triangles */
    Float32 MeasureMissingPart( const TUInt32Vector& surface, Float32 distance ) const;

    /** Gives the corners of every triangle vertices of the submesh of its first corner; false when one has none there */
    bool KeepSubMeshes( TUInt32Vector& indices ) const;

    UInt32 GetSubMeshOf( UInt32 vertex ) const;

    CAssetMesh& m_mesh;
    const CMeshSimplifySettings m_settings;
    TUInt32Vector m_starts;             /**< per submesh its first vertex among those of all, and their number behind the last */
    GUCEF::vector< TUInt32Vector > m_kept;  /**< per submesh the triangles that are not reduced */
    TReducerVector m_foliage;           /**< per submesh, null when it is not foliage */
    TFloatVector m_positions;           /**< of the vertices of all submeshes */
    TFloatVector m_attributes;
    Float32 m_weights[ AttributeCount ];
    TUInt32Vector m_places;             /**< per vertex the first of all submeshes at its place */
    TUInt32Vector m_indices;            /**< the triangles of the surface */
    TFlagVector m_subMeshFlags;
    TFlagVector m_seamFlags;
    TFlagVector m_importantFlags;       /**< without the seams; empty when no vertex is important */
    bool m_isMoving;                    /**< vertices move and texture coordinates are gone */
    TFloatVector m_movedPositions;
    TFloatVector m_movedAttributes;
    Float32 m_scale;                    /**< the largest side of the mesh */
    UInt32 m_triangles;
    UInt32 m_keptTriangles;
    UInt32 m_cardTriangles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */
