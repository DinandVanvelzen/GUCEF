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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>
#include <math.h>

#include "meshoptimizer.h"

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H
#include "AssetConverterLib_CFoliageCardReducer.h"
#define ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H
#endif /* ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H ? */

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#ifndef ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H
#include "AssetConverterLib_CLevelTextureFitter.h"
#define ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H
#endif /* ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H
#include "AssetConverterLib_CMeshSimplifyGuide.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYGUIDE_H ? */

#ifndef ASSETCONVERTERLIB_CVERTEXSTREAMSAMPLER_H
#include "AssetConverterLib_CVertexStreamSampler.h"
#define ASSETCONVERTERLIB_CVERTEXSTREAMSAMPLER_H
#endif /* ASSETCONVERTERLIB_CVERTEXSTREAMSAMPLER_H ? */

#include "AssetConverterLib_CMeshSimplifier.h"

#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#include "AssetConverterLib_CSurfaceDeviation.h"
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CMeshSimplifier::AttributeCount;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CAssetSubMesh::TFloatVector TFloatVector;
typedef CAssetSubMesh::TUInt32Vector TUInt32Vector;

typedef std::pair< UInt32, std::pair< UInt32, UInt32 > > TTriangleKey;

/** The vertices of a triangle, the smallest first: the same for each corner that it can start with */
TTriangleKey
ToKey( const UInt32* corners )
{GUCEF_TRACE;

    const UInt32 first = corners[ 0 ] <= corners[ 1 ] && corners[ 0 ] <= corners[ 2 ] ? 0 : ( corners[ 1 ] <= corners[ 2 ] ? 1 : 2 );
    return TTriangleKey( corners[ first ], std::pair< UInt32, UInt32 >( corners[ ( first+1 )%3 ], corners[ ( first+2 )%3 ] ) );
}

/** A triangle whose height is less than this part of its longest side can lie across the surface: its direction has to be one that the source has there */
static const Float32 ThinHeight = 0.1f;

/** The normal of a triangle, 0 for one without an area */
MATH::TFloat32Vector3D
GetFace( const TFloatVector& positions, const UInt32* corners, bool& isThin )
{GUCEF_TRACE;

    MATH::TFloat32Vector3D places[ 3 ], face( 0.0f, 0.0f, 0.0f );
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32* const p = &positions[ (size_t) corners[ c ] * 3 ];
        places[ c ] = MATH::TFloat32Vector3D( p[ 0 ], p[ 1 ], p[ 2 ] );
    }
    const MATH::TFloat32Vector3D across = ( places[ 1 ] - places[ 0 ] ).Cross( places[ 2 ] - places[ 0 ] );
    isThin = false;
    Float32 longest = 0.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        const MATH::TFloat32Vector3D side = places[ ( c+1 )%3 ] - places[ c ];
        longest = std::max( longest, side.Dot( side ) );
    }
    if ( !across.IsFinite() || !across.TryNormalize( face, 1.0e-20f ) )
        return MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
    isThin = sqrtf( across.Dot( across ) ) < ThinHeight * longest;
    return face;
}

/** Whether the normal of a vertex has a cosine of 'least' at least with a triangle */
bool
IsFacing( const TFloatVector& normals, UInt32 vertex, const MATH::TFloat32Vector3D& face, Float32 least )
{GUCEF_TRACE;

    const Float32* const n = &normals[ (size_t) vertex * 3 ];
    MATH::TFloat32Vector3D normal;
    return MATH::TFloat32Vector3D( n[ 0 ], n[ 1 ], n[ 2 ] ).TryNormalize( normal, 1.0e-6f ) && normal.Dot( face ) >= least;
}

/** Where the attributes of a vertex are */
enum
{
    ATTRIBUTE_NORMAL    = 0,
    ATTRIBUTE_UV        = 3,        /**< two sets */
    ATTRIBUTE_COLOUR    = 7,
    ATTRIBUTE_MASK      = 11,
    ATTRIBUTE_SKIN      = 15,       /**< two poses */
    ATTRIBUTE_MORPH     = 21
};

/** The deviation, as a part of the size of the mesh, up to which the seams are kept without trying what the reduction costs without them */
static const Float32 GoodError = 0.01f;

/** A surface that is farther from its source than this part of the largest side shows as a dent or a missing side */
static const Float32 LargestDent = 0.02f;

/** What a reduction with less of the look has to bring the missing area or the dent down to, as a part of what it was: it shows everywhere */
static const Float32 WorthwhilePart = 0.7f;

/** The most parts that a side of a triangle is divided in for the points that its surface is measured at */
static const UInt32 MostSideParts = 16;

/** A normal that is more than this many degrees off its triangle is that of a face that is gone */
static const Float32 LargestNormalAngle = 60.0f;

/** The parts of the weights of the normals, texture coordinates and colours that are tried when the shape suffers from them */
static const Float32 AppearanceParts[] = { 0.3f, 0.1f, 0.03f, 0.01f };

/** The largest part that goes for the target, as a part of the largest side of the mesh */
static const Float32 LargestPart = 0.05f;

/** The longest length, in largest sides of the mesh, that the width of a texture stands for */
static const Float32 LargestTexture = 100.0f;

/** The deviation that is allowed when only the number of triangles counts: more than the attributes can add up to */
static const Float32 AnyError = 1000.0f;

/** How often a reduction with a largest deviation is made again when a vertex is further off */
static const UInt32 LargestDeviationTries = 8;

/** What the normals count for when a normal map brings them back, against a reduction that has none */
static const Float32 BakedNormalPart = 0.3f;

/** The angle in degrees between two triangles of a mesh that is laid out again, above which their edge is hard */
static const Float32 CreaseAngle = 80.0f;

/** A vertex that moved less than this part of the size of the mesh is where it was */
static const Float32 LeastMove = 1.0e-6f;

/** A result with more of the target than this misses it */
static const Float32 TargetTolerance = 1.05f;

/*-------------------------------------------------------------------------*/

/** Orders vertices by their place, those at the same place by their number */
class CPlaceOrder
{
    public:

    explicit CPlaceOrder( const TFloatVector& positions ) : m_positions( positions ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 pa = m_positions[ a*3+c ], pb = m_positions[ b*3+c ];
            if ( pa != pb )
                return pa < pb;
        }
        return a < b;
    }

    bool IsSame( UInt32 a, UInt32 b ) const
    {
        return m_positions[ a*3 ] == m_positions[ b*3 ] && m_positions[ a*3+1 ] == m_positions[ b*3+1 ] && m_positions[ a*3+2 ] == m_positions[ b*3+2 ];
    }

    private:

    const TFloatVector& m_positions;
};

/*-------------------------------------------------------------------------*/

bool
IsNear( const TFloatVector& stream, UInt32 a, UInt32 b, UInt32 size, Float32 tolerance )
{GUCEF_TRACE;

    if ( stream.empty() )
        return true;
    for ( UInt32 c=0; c<size; ++c )
        if ( !( fabsf( stream[ a*size+c ] - stream[ b*size+c ] ) <= tolerance ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** A number from -1 to 1 that belongs to a pair of numbers: the same one every time */
Float32
GetSpread( UInt32 a, UInt32 b )
{GUCEF_TRACE;

    UInt32 h = a * 2654435761u ^ ( b + 1 ) * 2246822519u;
    h ^= h >> 15;
    h *= 3266489917u;
    h ^= h >> 13;
    return (Float32) ( h & 0xFFFF ) / 32767.5f - 1.0f;
}

/*-------------------------------------------------------------------------*/

Float64
GetArea( const TFloatVector& stream, UInt32 size, UInt32 a, UInt32 b, UInt32 c )
{GUCEF_TRACE;

    Float64 u[ 3 ] = { 0.0, 0.0, 0.0 }, v[ 3 ] = { 0.0, 0.0, 0.0 };
    for ( UInt32 i=0; i<size; ++i )
    {
        u[ i ] = (Float64) stream[ b*size+i ] - stream[ a*size+i ];
        v[ i ] = (Float64) stream[ c*size+i ] - stream[ a*size+i ];
    }
    const Float64 x = u[ 1 ] * v[ 2 ] - u[ 2 ] * v[ 1 ], y = u[ 2 ] * v[ 0 ] - u[ 0 ] * v[ 2 ], z = u[ 0 ] * v[ 1 ] - u[ 1 ] * v[ 0 ];
    return 0.5 * sqrt( x * x + y * y + z * z );
}

/*-------------------------------------------------------------------------*/

/** Adds points inside of the triangles with a side longer than 'spacing': the vertices around a large face do not tell that it is gone */
static void
AppendInnerPoints( const TUInt32Vector& indices, Float32 spacing, TFloatVector& positions )
{GUCEF_TRACE;

    if ( !( spacing > 0.0f ) )
        return;
    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        MATH::TFloat32Vector3D corners[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
            corners[ c ] = MATH::TFloat32Vector3D( positions[ (size_t) indices[ i+c ] * 3 ], positions[ (size_t) indices[ i+c ] * 3 + 1 ], positions[ (size_t) indices[ i+c ] * 3 + 2 ] );
        const Float32 longest = std::max( ( corners[ 1 ] - corners[ 0 ] ).GetLength(), std::max( ( corners[ 2 ] - corners[ 1 ] ).GetLength(), ( corners[ 0 ] - corners[ 2 ] ).GetLength() ) );
        if ( !( longest > spacing ) )
            continue;
        // three parts at least, so that there is a point in the middle
        const UInt32 parts = longest < spacing * MostSideParts ? std::max( (UInt32) 3, (UInt32) ( longest / spacing + 1.0f ) ) : MostSideParts;
        for ( UInt32 a=1; a+1<parts; ++a )
            for ( UInt32 b=1; a+b<parts; ++b )
            {
                const MATH::TFloat32Vector3D point = corners[ 0 ] + ( corners[ 1 ] - corners[ 0 ] ) * ( (Float32) a / parts ) + ( corners[ 2 ] - corners[ 0 ] ) * ( (Float32) b / parts );
                positions.push_back( point.x );
                positions.push_back( point.y );
                positions.push_back( point.z );
            }
    }
}

/*-------------------------------------------------------------------------*/

/** Whether the simplifier can read the submesh: whole streams, and places that can be put in an order */
bool
IsReducible( const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    if ( !CIndexOrderOptimiser::IsComplete( subMesh ) || ( !subMesh.m_colours.empty() && subMesh.m_colours.size() != (size_t) subMesh.GetVertexCount() * 4 ) )
        return false;
    for ( size_t p=0; p<subMesh.m_positions.size(); ++p )
        if ( !( fabsf( subMesh.m_positions[ p ] ) <= GUCEF_FLOAT32MAX ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Makes one vertex of those at the same place with the same streams */
void
JoinVertices( CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    TUInt32Vector places, vertices, triangles;
    CMeshSimplifier::FindPlaces( subMesh.m_positions, places );
    CMeshSimplifier::FindVertices( subMesh, places, vertices );
    for ( size_t i=0; i<subMesh.m_indices.size(); ++i )
    {
        subMesh.m_indices[ i ] = vertices[ subMesh.m_indices[ i ] ];
        if ( 0 == i % 3 )
            triangles.push_back( (UInt32) ( i / 3 ) );
    }
    CAssetSubMesh joined;
    subMesh.ExtractTriangles( triangles, joined );
    subMesh = joined;
}

/*-------------------------------------------------------------------------*/

bool
IsLeafMaterial( const CAssetScene& scene, Int32 material )
{GUCEF_TRACE;

    if ( material < 0 || (size_t) material >= scene.m_materials.size() )
        return false;
    const CAssetMaterial& properties = scene.m_materials[ (size_t) material ];
    return ALPHAMODE_OPAQUE != properties.m_alphaMode || properties.m_doubleSided;
}

/*-------------------------------------------------------------------------*/

CFoliageCardReducer::EMaterial
GetFoliageMaterial( const CAssetScene& scene, Int32 material )
{GUCEF_TRACE;

    if ( material >= 0 && (size_t) material >= scene.m_materials.size() )
        return CFoliageCardReducer::MATERIAL_UNKNOWN;
    if ( !IsLeafMaterial( scene, material ) )
        return CFoliageCardReducer::MATERIAL_SOLID;
    return ALPHAMODE_BLEND == scene.m_materials[ (size_t) material ].m_alphaMode ? CFoliageCardReducer::MATERIAL_BLENDED : CFoliageCardReducer::MATERIAL_CUT_OUT;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshSimplifier::CMeshSimplifier( const CAssetScene& scene, CAssetMesh& mesh, const CMeshSimplifySettings& settings, const CMeshSimplifyGuide* guide )
    : m_mesh( mesh )
    , m_settings( settings )
    , m_starts()
    , m_kept( mesh.subMeshes.size() )
    , m_foliage( mesh.subMeshes.size(), GUCEF_NULL )
    , m_positions()
    , m_attributes()
    , m_places()
    , m_indices()
    , m_subMeshFlags()
    , m_seamFlags()
    , m_importantFlags()
    , m_isMoving( false )
    , m_movedPositions()
    , m_movedAttributes()
    , m_scale( 0.0f )
    , m_triangles( 0 )
    , m_keptTriangles( 0 )
    , m_cardTriangles( 0 )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<AttributeCount; ++a )
        m_weights[ a ] = 0.0f;

    // the vertices of all submeshes behind each other
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        m_starts.push_back( (UInt32) ( m_positions.size() / 3 ) );
        m_triangles += subMesh.GetTriangleCount();
        if ( !IsReducible( subMesh ) )
        {
            m_kept[ s ] = subMesh.m_indices;
            m_keptTriangles += subMesh.GetTriangleCount();
            continue;
        }
        m_positions.insert( m_positions.end(), subMesh.m_positions.begin(), subMesh.m_positions.end() );
    }
    m_starts.push_back( (UInt32) ( m_positions.size() / 3 ) );
    if ( m_positions.empty() )
        return;
    // both zeros are the same place, but not the same bytes
    for ( size_t p=0; p<m_positions.size(); ++p )
        m_positions[ p ] += 0.0f;
    m_scale = meshopt_simplifyScale( &m_positions[ 0 ], m_positions.size() / 3, 3 * sizeof( Float32 ) );
    m_attributes.assign( m_positions.size() / 3 * AttributeCount, 0.0f );

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        const UInt32 start = m_starts[ s ];
        if ( start == m_starts[ s+1 ] || subMesh.m_indices.size() < 3 )
            continue;
        TUInt32Vector places, vertices;
        FindPlaces( subMesh.m_positions, places );
        FindVertices( subMesh, places, vertices );
        TUInt32Vector indices( subMesh.m_indices.size() / 3 * 3 );
        for ( size_t i=0; i<indices.size(); ++i )
            indices[ i ] = vertices[ subMesh.m_indices[ i ] ];

        const TUInt32Vector* surface = &indices;
        CFoliageCardReducer* foliage = GUCEF_NEW CFoliageCardReducer( subMesh, indices, places, m_settings, GetFoliageMaterial( scene, subMesh.m_materialIndex ) );
        if ( foliage->IsFoliage() )
        {
            m_foliage[ s ] = foliage;
            m_cardTriangles += foliage->GetDistinctTriangleCount();
            surface = &foliage->GetOtherIndices();
        }
        AddAttributes( subMesh, *surface );
        for ( size_t i=0; i<surface->size(); ++i )
            m_indices.push_back( start + (*surface)[ i ] );
        if ( GUCEF_NULL == m_foliage[ s ] )
            GUCEF_DELETE foliage;
    }
    FindPlaces( m_positions, m_places );
    FindSeams();
    if ( GUCEF_NULL != guide )
        AddImportance( *guide );
}

/*-------------------------------------------------------------------------*/

CMeshSimplifier::~CMeshSimplifier()
{GUCEF_TRACE;

    for ( size_t s=0; s<m_foliage.size(); ++s )
        GUCEF_DELETE m_foliage[ s ];
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::FindPlaces( const TFloatVector& positions, TUInt32Vector& places )
{GUCEF_TRACE;

    const UInt32 count = (UInt32) ( positions.size() / 3 );
    places.resize( count );
    TUInt32Vector order( count );
    for ( UInt32 v=0; v<count; ++v )
        order[ v ] = v;
    const CPlaceOrder place( positions );
    std::sort( order.begin(), order.end(), place );
    for ( UInt32 v=0; v<count; ++v )
        places[ order[ v ] ] = v > 0 && place.IsSame( order[ v ], order[ v-1 ] ) ? places[ order[ v-1 ] ] : order[ v ];
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifier::HasSameStreams( const CAssetSubMesh& subMesh, UInt32 a, UInt32 b )
{GUCEF_TRACE;

    if ( !IsNear( subMesh.m_normals, a, b, 3, 0.01f ) || !IsNear( subMesh.m_colours, a, b, 4, 0.004f ) || !IsNear( subMesh.m_masks, a, b, 4, 0.004f ) )
        return false;
    // the tangents follow from the others, but for the side of a mirrored texture
    if ( !subMesh.m_tangents.empty() && subMesh.m_tangents[ a*4+3 ] * subMesh.m_tangents[ b*4+3 ] < 0.0f )
        return false;
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        if ( !IsNear( subMesh.m_uvSets[ u ], a, b, 2, 0.00001f ) )
            return false;
    for ( UInt32 i=0; i<subMesh.m_influencesPerVertex && !subMesh.m_joints.empty(); ++i )
        if ( subMesh.m_joints[ a*subMesh.m_influencesPerVertex+i ] != subMesh.m_joints[ b*subMesh.m_influencesPerVertex+i ] )
            return false;
    if ( !IsNear( subMesh.m_weights, a, b, subMesh.m_influencesPerVertex, 0.004f ) )
        return false;
    for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
        if ( !IsNear( subMesh.m_morphTargets[ t ].positionDeltas, a, b, 3, 0.0f ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::FindVertices( const CAssetSubMesh& subMesh, const TUInt32Vector& places, TUInt32Vector& vertices )
{GUCEF_TRACE;

    // the vertices that are not equal to an earlier one at their place, as a list per place
    const UInt32 none = GUCEF_UINT32MAX;
    vertices.resize( places.size() );
    TUInt32Vector next( places.size(), none );
    for ( UInt32 v=0; v<places.size(); ++v )
    {
        vertices[ v ] = v;
        UInt32 other = places[ v ], last = none;
        while ( none != other && other != v )
        {
            if ( HasSameStreams( subMesh, v, other ) )
            {
                vertices[ v ] = other;
                break;
            }
            last = other;
            other = next[ other ];
        }
        if ( vertices[ v ] == v && none != last )
            next[ last ] = v;
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::AddAttributes( const CAssetSubMesh& subMesh, const TUInt32Vector& indices )
{GUCEF_TRACE;

    if ( indices.empty() )
        return;
    const UInt32 vertexCount = subMesh.GetVertexCount();
    Float32* attributes = &m_attributes[ (size_t) m_starts[ (size_t) ( &subMesh - &m_mesh.subMeshes[ 0 ] ) ] * AttributeCount ];
    const Float32 toPart = m_scale > 0.0f ? 1.0f / m_scale : 0.0f;

    if ( subMesh.HasNormals() )
    {
        for ( UInt32 c=0; c<3; ++c )
            m_weights[ ATTRIBUTE_NORMAL + c ] = m_settings.m_normalWeight;
        for ( UInt32 v=0; v<vertexCount; ++v )
            for ( UInt32 c=0; c<3; ++c )
                attributes[ v*AttributeCount + ATTRIBUTE_NORMAL + c ] = subMesh.m_normals[ v*3+c ];
    }

    // a texture coordinate counts as the length on the surface that it stands for
    UInt32 used = 0;
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets && used<2; ++u )
    {
        if ( subMesh.m_uvSets[ u ].empty() )
            continue;
        Float64 surfaceArea = 0.0, textureArea = 0.0;
        for ( size_t i=0; i+2<indices.size(); i+=3 )
        {
            surfaceArea += GetArea( subMesh.m_positions, 3, indices[ i ], indices[ i+1 ], indices[ i+2 ] );
            textureArea += GetArea( subMesh.m_uvSets[ u ], 2, indices[ i ], indices[ i+1 ], indices[ i+2 ] );
        }
        // faces that show a point of a palette each have next to no area in the texture: a place in it stands for no length then
        const Float32 length = textureArea > 0.0 ? std::min( LargestTexture, (Float32) sqrt( surfaceArea / textureArea ) * toPart ) : 0.0f;
        for ( UInt32 c=0; c<2; ++c )
        {
            m_weights[ ATTRIBUTE_UV + used*2 + c ] = m_settings.m_uvWeight;
            for ( UInt32 v=0; v<vertexCount; ++v )
                attributes[ v*AttributeCount + ATTRIBUTE_UV + used*2 + c ] = subMesh.m_uvSets[ u ][ v*2+c ] * length;
        }
        ++used;
    }

    const TFloatVector* colours[ 2 ] = { &subMesh.m_colours, &subMesh.m_masks };
    for ( UInt32 k=0; k<2; ++k )
    {
        const UInt32 first = 0 == k ? ATTRIBUTE_COLOUR : ATTRIBUTE_MASK;
        for ( UInt32 c=0; c<4 && !colours[ k ]->empty(); ++c )
        {
            m_weights[ first + c ] = m_settings.m_colourWeight;
            for ( UInt32 v=0; v<vertexCount; ++v )
                attributes[ v*AttributeCount + first + c ] = (*colours[ k ])[ v*4+c ];
        }
    }

    if ( subMesh.IsSkinned() )
        AddPoses( subMesh, attributes, toPart );

    // the targets as two mixtures of them, lengths on the surface like the places
    for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
    {
        const TFloatVector& deltas = subMesh.m_morphTargets[ t ].positionDeltas;
        for ( UInt32 c=0; c<6 && !deltas.empty(); ++c )
        {
            m_weights[ ATTRIBUTE_MORPH + c ] = m_settings.m_morphWeight;
            const Float32 share = GetSpread( (UInt32) t, c / 3 ) < 0.0f ? -toPart : toPart;
            for ( UInt32 v=0; v<vertexCount; ++v )
                attributes[ v*AttributeCount + ATTRIBUTE_MORPH + c ] += deltas[ v*3 + c%3 ] * share;
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshSimplifier::GetSubMeshOf( UInt32 vertex ) const
{GUCEF_TRACE;

    return (UInt32) ( std::upper_bound( m_starts.begin(), m_starts.end(), vertex ) - m_starts.begin() ) - 1;
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::AddPoses( const CAssetSubMesh& subMesh, Float32* attributes, Float32 toPart )
{GUCEF_TRACE;

    typedef MATH::CTQuaternion< Float32 > TQuaternion;
    typedef MATH::CTVector3D< Float32 > TVector;

    // the middle of what each joint moves
    const UInt32 vertexCount = subMesh.GetVertexCount(), influences = subMesh.m_influencesPerVertex;
    GUCEF::vector< TVector > middles;
    TFloatVector sums;
    for ( UInt32 v=0; v<vertexCount; ++v )
        for ( UInt32 i=0; i<influences; ++i )
        {
            const UInt32 joint = subMesh.m_joints[ v*influences+i ];
            const Float32 weight = subMesh.m_weights[ v*influences+i ];
            if ( joint >= middles.size() )
            {
                middles.resize( joint + 1, TVector( 0.0f, 0.0f, 0.0f ) );
                sums.resize( joint + 1, 0.0f );
            }
            middles[ joint ] += TVector( subMesh.m_positions[ v*3 ], subMesh.m_positions[ v*3+1 ], subMesh.m_positions[ v*3+2 ] ) * weight;
            sums[ joint ] += weight;
        }
    for ( size_t j=0; j<middles.size(); ++j )
        if ( sums[ j ] > 0.0f )
            middles[ j ] = middles[ j ] * ( 1.0f / sums[ j ] );

    for ( UInt32 pose=0; pose<2; ++pose )
    {
        GUCEF::vector< TQuaternion > turns;
        for ( UInt32 j=0; j<middles.size(); ++j )
            turns.push_back( TQuaternion::FromXYZW( GetSpread( j, pose*4 ), GetSpread( j, pose*4+1 ), GetSpread( j, pose*4+2 ), GetSpread( j, pose*4+3 ) ).Normalized() );
        for ( UInt32 c=0; c<3; ++c )
            m_weights[ ATTRIBUTE_SKIN + pose*3 + c ] = m_settings.m_skinWeight;
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            const TVector position( subMesh.m_positions[ v*3 ], subMesh.m_positions[ v*3+1 ], subMesh.m_positions[ v*3+2 ] );
            TVector posed( 0.0f, 0.0f, 0.0f );
            for ( UInt32 i=0; i<influences; ++i )
            {
                const UInt32 joint = subMesh.m_joints[ v*influences+i ];
                posed += ( turns[ joint ] * ( position - middles[ joint ] ) + middles[ joint ] ) * subMesh.m_weights[ v*influences+i ];
            }
            posed = ( posed - position ) * toPart;
            Float32* target = attributes + v*AttributeCount + ATTRIBUTE_SKIN + pose*3;
            target[ 0 ] = posed.x;
            target[ 1 ] = posed.y;
            target[ 2 ] = posed.z;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::FindSeams( void )
{GUCEF_TRACE;

    const size_t vertexCount = m_places.size();
    TUInt32Vector first( vertexCount, GUCEF_UINT32MAX );
    m_subMeshFlags.assign( vertexCount, 0 );
    m_seamFlags.assign( vertexCount, 0 );
    for ( size_t i=0; i<m_indices.size(); ++i )
    {
        const UInt32 vertex = m_indices[ i ], place = m_places[ vertex ];
        if ( GUCEF_UINT32MAX == first[ place ] )
        {
            first[ place ] = vertex;
            continue;
        }
        const UInt32 other = first[ place ];
        if ( other == vertex )
            continue;
        if ( GetSubMeshOf( other ) != GetSubMeshOf( vertex ) )
            m_subMeshFlags[ place ] = m_seamFlags[ place ] = meshopt_SimplifyVertex_Protect;
        for ( UInt32 c=0; c<4; ++c )
            if ( fabsf( m_attributes[ (size_t) other*AttributeCount + ATTRIBUTE_UV + c ] - m_attributes[ (size_t) vertex*AttributeCount + ATTRIBUTE_UV + c ] ) > 0.00001f )
                m_seamFlags[ place ] = meshopt_SimplifyVertex_Protect;
    }
    for ( size_t v=0; v<vertexCount; ++v )
    {
        m_subMeshFlags[ v ] = m_subMeshFlags[ m_places[ v ] ];
        m_seamFlags[ v ] = m_seamFlags[ m_places[ v ] ];
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::AddImportance( const CMeshSimplifyGuide& guide )
{GUCEF_TRACE;

    // the simplifier reads the flag at one vertex of a place: all of them have it
    TFlagVector isImportant( m_places.size(), 0 );
    bool hasAny = false;
    for ( size_t s=0; s<m_mesh.subMeshes.size() && s<guide.m_isImportant.size(); ++s )
        for ( UInt32 v=0; v<guide.m_isImportant[ s ].size() && m_starts[ s ] + v < m_starts[ s+1 ]; ++v )
            if ( 0 != guide.m_isImportant[ s ][ v ] )
            {
                isImportant[ m_places[ m_starts[ s ] + v ] ] = meshopt_SimplifyVertex_Priority;
                hasAny = true;
            }
    if ( !hasAny )
        return;
    m_importantFlags.resize( m_places.size() );
    for ( size_t v=0; v<m_places.size(); ++v )
    {
        m_importantFlags[ v ] = isImportant[ m_places[ v ] ];
        m_subMeshFlags[ v ] |= m_importantFlags[ v ];
        m_seamFlags[ v ] |= m_importantFlags[ v ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifier::KeepSubMeshes( TUInt32Vector& indices ) const
{GUCEF_TRACE;

    TUInt32Vector used;
    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        const UInt32 subMesh = GetSubMeshOf( indices[ i ] );
        for ( UInt32 c=1; c<3; ++c )
        {
            if ( subMesh == GetSubMeshOf( indices[ i+c ] ) )
                continue;
            if ( used.empty() )
            {
                // the vertices that the surface uses, by their places
                used = m_indices;
                std::sort( used.begin(), used.end() );
                used.erase( std::unique( used.begin(), used.end() ), used.end() );
            }
            const UInt32 place = m_places[ indices[ i+c ] ];
            TUInt32Vector::const_iterator v = std::lower_bound( used.begin(), used.end(), m_starts[ subMesh ] );
            while ( v != used.end() && *v < m_starts[ subMesh+1 ] && m_places[ *v ] != place )
                ++v;
            if ( v == used.end() || *v >= m_starts[ subMesh+1 ] )
                return false;
            indices[ i+c ] = *v;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::Collapse( const TUInt32Vector& source, UInt32 targetIndices, Float32 maxError, UInt32 options, const TFlagVector* flags, Float32 appearance, TUInt32Vector& indices, Float32& error ) const
{GUCEF_TRACE;

    Float32 weights[ AttributeCount ];
    for ( UInt32 a=0; a<AttributeCount; ++a )
        weights[ a ] = a < ATTRIBUTE_SKIN ? m_weights[ a ] * appearance : m_weights[ a ];

    indices.resize( source.size() );
    float relativeError = 0.0f;
    const size_t count = meshopt_simplifyWithAttributes( &indices[ 0 ], &source[ 0 ], source.size(), &m_positions[ 0 ], m_positions.size() / 3, 3 * sizeof( Float32 ),
                                                         &m_attributes[ 0 ], AttributeCount * sizeof( Float32 ), weights, AttributeCount, GUCEF_NULL != flags ? &(*flags)[ 0 ] : GUCEF_NULL,
                                                         targetIndices, maxError, options, &relativeError );
    indices.resize( count );
    error = relativeError;
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifier::ReduceSurface( UInt32 targetIndices, Float32 maxError, UInt32 options, const TFlagVector* flags, Float32 appearance, TUInt32Vector& indices, Float32& error ) const
{GUCEF_TRACE;

    if ( m_settings.m_lockBorders )
        options |= meshopt_SimplifyLockBorder;
    Collapse( m_indices, targetIndices, maxError, m_settings.m_removeParts ? options | meshopt_SimplifyPrune : options, flags, appearance, indices, error );
    if ( m_settings.m_removeParts && ( indices.empty() || error > LargestPart ) )
    {
        // parts go in the order of their size as long as the target is missed, up to the whole mesh: only small ones may
        TUInt32Vector whole;
        Float32 wholeError = 0.0f;
        Collapse( m_indices, targetIndices, maxError, options, flags, appearance, whole, wholeError );
        if ( whole.size() <= targetIndices || whole.empty() )
        {
            indices.swap( whole );
            error = wholeError;
        }
        else
        {
            Float32 partError = 0.0f;
            Collapse( whole, targetIndices, std::min( maxError, LargestPart ), options | meshopt_SimplifyPrune, flags, appearance, indices, partError );
            if ( indices.empty() )
                indices.swap( whole );
            error = std::max( wholeError, partError );
        }
    }
    return !indices.empty() && KeepSubMeshes( indices );
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::CollapseMoving( const TUInt32Vector& source, UInt32 targetIndices, UInt32 options, TFloatVector& positions, TFloatVector& attributes, TUInt32Vector& indices, Float32& error ) const
{GUCEF_TRACE;

    indices = source;
    float relativeError = 0.0f;
    // no edge holds but the borders of the submeshes
    options |= meshopt_SimplifyPermissive;
    if ( m_settings.m_lockBorders )
        options |= meshopt_SimplifyLockBorder;
    const size_t count = meshopt_simplifyWithUpdate( &indices[ 0 ], indices.size(), &positions[ 0 ], positions.size() / 3, 3 * sizeof( Float32 ), &attributes[ 0 ], AttributeCount * sizeof( Float32 ),
                                                     m_weights, AttributeCount, &m_subMeshFlags[ 0 ], targetIndices, AnyError, options, &relativeError );
    indices.resize( count );
    error = relativeError;
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifier::ReduceMovingSurface( UInt32 targetIndices, TUInt32Vector& indices )
{GUCEF_TRACE;

    m_movedPositions = m_positions;
    m_movedAttributes = m_attributes;
    Float32 error = 0.0f;
    CollapseMoving( m_indices, targetIndices, m_settings.m_removeParts ? meshopt_SimplifyPrune : 0, m_movedPositions, m_movedAttributes, indices, error );
    if ( m_settings.m_removeParts && ( indices.empty() || error > LargestPart ) )
    {
        // as in ReduceSurface(): only small parts may go. Where that takes more triangles the parts all stay
        m_movedPositions = m_positions;
        m_movedAttributes = m_attributes;
        CollapseMoving( m_indices, targetIndices, 0, m_movedPositions, m_movedAttributes, indices, error );
    }
    return !indices.empty() && KeepSubMeshes( indices );
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::MoveVertices( const CAssetMesh& original, CMeshSimplifyLevel& level )
{GUCEF_TRACE;

    if ( m_movedPositions.empty() )
        return;
    CVertexStreamSampler streams( original );
    for ( UInt32 s=0; s<(UInt32) m_mesh.subMeshes.size(); ++s )
    {
        CAssetSubMesh& subMesh = m_mesh.subMeshes[ s ];
        GUCEF::vector< bool > isDone( subMesh.GetVertexCount(), false );
        for ( size_t i=0; i<level.m_indices[ s ].size(); ++i )
        {
            const UInt32 vertex = level.m_indices[ s ][ i ], own = m_starts[ s ] + vertex;
            if ( own >= m_starts[ s+1 ] || isDone[ vertex ] )
                continue;
            isDone[ vertex ] = true;
            Float32* const position = &subMesh.m_positions[ (size_t) vertex * 3 ];
            const Float32* const moved = &m_movedPositions[ (size_t) m_places[ own ] * 3 ];
            const MATH::TFloat32Vector3D from( position[ 0 ], position[ 1 ], position[ 2 ] ), to( moved[ 0 ], moved[ 1 ], moved[ 2 ] );
            if ( !to.IsFinite() )
                continue;
            if ( subMesh.HasNormals() )
            {
                const Float32* const attributes = &m_movedAttributes[ (size_t) own * AttributeCount + ATTRIBUTE_NORMAL ];
                MATH::TFloat32Vector3D normal( attributes[ 0 ], attributes[ 1 ], attributes[ 2 ] );
                if ( normal.IsFinite() && normal.TryNormalize( normal, 1.0e-3f ) )
                {
                    subMesh.m_normals[ (size_t) vertex*3 ] = normal.x;
                    subMesh.m_normals[ (size_t) vertex*3+1 ] = normal.y;
                    subMesh.m_normals[ (size_t) vertex*3+2 ] = normal.z;
                }
            }
            if ( !( ( to - from ).GetLength() > LeastMove * m_scale ) )
                continue;
            for ( UInt32 c=0; c<3; ++c )
                position[ c ] = moved[ c ];
            streams.Sample( s, to, subMesh, vertex );
            ++level.m_movedVertices;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::ChooseSurface( UInt32 targetIndices, Float32 maxError, Float32 appearance, TUInt32Vector& surface, bool& crossedSeams ) const
{GUCEF_TRACE;

    crossedSeams = false;
    const Float32 enough = (Float32) targetIndices * TargetTolerance;
    Float32 error = 0.0f;
    if ( !ReduceSurface( targetIndices, maxError, 0, m_importantFlags.empty() ? GUCEF_NULL : &m_importantFlags, appearance, surface, error ) )
    {
        surface = m_indices;
        error = 0.0f;
    }
    const TFlagVector* flags[ 2 ] = { &m_seamFlags, &m_subMeshFlags };
    for ( UInt32 f=0; f<2 && m_settings.m_crossSeams && ( (Float32) surface.size() > enough || error > GoodError ); ++f )
    {
        TUInt32Vector other;
        Float32 otherError = 0.0f;
        if ( !ReduceSurface( targetIndices, maxError, meshopt_SimplifyPermissive, flags[ f ], appearance, other, otherError ) )
            continue;
        // fewer triangles count while the target is missed, a smaller deviation after that; a seam has to be worth it
        const bool misses = (Float32) surface.size() > enough;
        if ( misses ? (Float32) other.size() < 0.95f * (Float32) surface.size() : ( (Float32) other.size() <= enough && otherError < 0.7f * error ) )
        {
            surface.swap( other );
            error = otherError;
            crossedSeams = true;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::FitNormals( CAssetSubMesh& subMesh, TUInt32Vector& indices )
{GUCEF_TRACE;

    if ( !subMesh.HasNormals() || indices.size() < 3 )
        return;
    typedef MATH::TFloat32Vector3D TVector;
    const Float32 least = cosf( MATH::CTDegree< Float32 >( LargestNormalAngle ).GetRadians() );
    const size_t triangleCount = indices.size() / 3;
    GUCEF::vector< TVector > faces( triangleCount, TVector( 0.0f, 0.0f, 0.0f ) );
    GUCEF::vector< size_t > off;
    GUCEF::vector< bool > isInDoubt( triangleCount, false );
    for ( size_t t=0; t<triangleCount; ++t )
    {
        bool isThin = false;
        faces[ t ] = GetFace( subMesh.m_positions, &indices[ t*3 ], isThin );
        isInDoubt[ t ] = isThin;
        if ( !( faces[ t ].Dot( faces[ t ] ) > 0.0f ) )
            continue;
        for ( UInt32 c=0; c<3; ++c )
            if ( !IsFacing( subMesh.m_normals, indices[ t*3+c ], faces[ t ], least ) )
                off.push_back( t*3+c );
    }
    if ( off.empty() )
        return;

    TUInt32Vector places;
    FindPlaces( subMesh.m_positions, places );

    // triangles of the source are as their maker shaded them, and so are places where no normal of the source fits its triangles, as on a surface that is turned around
    GUCEF::set< TTriangleKey > ofSource;
    TFlagVector isFitting( places.size(), 0 );
    const size_t sourceCount = subMesh.m_indices.size() / 3;
    GUCEF::vector< TVector > sourceFaces( sourceCount );
    TUInt32Vector firstOfSource( places.size(), GUCEF_UINT32MAX ), nextOfSource( sourceCount * 3, GUCEF_UINT32MAX );
    for ( size_t i=0; i<sourceCount * 3; i+=3 )
    {
        const UInt32* const corners = &subMesh.m_indices[ i ];
        ofSource.insert( ToKey( corners ) );
        bool isThin = false;
        const TVector face = GetFace( subMesh.m_positions, corners, isThin );
        sourceFaces[ i / 3 ] = face;
        for ( UInt32 c=0; c<3; ++c )
        {
            nextOfSource[ i+c ] = firstOfSource[ places[ corners[ c ] ] ];
            firstOfSource[ places[ corners[ c ] ] ] = (UInt32) ( i+c );
            if ( IsFacing( subMesh.m_normals, corners[ c ], face, least ) )
                isFitting[ places[ corners[ c ] ] ] = 1;
        }
    }
    for ( size_t t=0; t<triangleCount; ++t )
        for ( UInt32 c=0; c<3 && isInDoubt[ t ]; ++c )
            for ( UInt32 n=firstOfSource[ places[ indices[ t*3+c ] ] ]; GUCEF_UINT32MAX != n && isInDoubt[ t ]; n=nextOfSource[ n ] )
                isInDoubt[ t ] = sourceFaces[ n / 3 ].Dot( faces[ t ] ) < least;
    // the corners at a place, and the copies of a vertex, as chains
    TUInt32Vector firstCorner( places.size(), GUCEF_UINT32MAX ), nextCorner( triangleCount * 3, GUCEF_UINT32MAX );
    for ( size_t i=0; i<nextCorner.size(); ++i )
    {
        nextCorner[ i ] = firstCorner[ places[ indices[ i ] ] ];
        firstCorner[ places[ indices[ i ] ] ] = (UInt32) i;
    }

    const UInt32 vertexCount = subMesh.GetVertexCount();
    TUInt32Vector copies, firstCopy( vertexCount, GUCEF_UINT32MAX ), nextCopy;
    GUCEF::vector< TVector > normals;
    TUInt32Vector fitted( indices );
    for ( size_t o=0; o<off.size(); ++o )
    {
        const size_t corner = off[ o ], triangle = corner / 3;
        if ( isInDoubt[ triangle ] || 0 == isFitting[ places[ indices[ corner ] ] ] || ofSource.find( ToKey( &indices[ triangle*3 ] ) ) != ofSource.end() )
            continue;
        // the mean of the triangles at the place that belong to one surface with this one
        TVector sum( 0.0f, 0.0f, 0.0f ), normal;
        for ( UInt32 a=firstCorner[ places[ indices[ corner ] ] ]; GUCEF_UINT32MAX != a; a=nextCorner[ a ] )
        {
            const size_t other = a / 3, at = a % 3;
            if ( isInDoubt[ other ] || faces[ other ].Dot( faces[ triangle ] ) < least )
                continue;
            const Float32* const p = &subMesh.m_positions[ (size_t) indices[ a ] * 3 ];
            const Float32* const q = &subMesh.m_positions[ (size_t) indices[ other*3 + ( at+1 )%3 ] * 3 ];
            const Float32* const r = &subMesh.m_positions[ (size_t) indices[ other*3 + ( at+2 )%3 ] * 3 ];
            const TVector u( q[ 0 ] - p[ 0 ], q[ 1 ] - p[ 1 ], q[ 2 ] - p[ 2 ] ), v( r[ 0 ] - p[ 0 ], r[ 1 ] - p[ 1 ], r[ 2 ] - p[ 2 ] );
            const TVector area = u.Cross( v );
            sum = sum + faces[ other ] * atan2f( sqrtf( area.Dot( area ) ), u.Dot( v ) );
        }
        if ( !sum.TryNormalize( normal, 1.0e-6f ) )
            normal = faces[ triangle ];

        // corners with the same vertex and normal share the copy
        UInt32 copy = firstCopy[ indices[ corner ] ];
        while ( GUCEF_UINT32MAX != copy && normals[ copy ].Dot( normal ) <= 0.9999f )
            copy = nextCopy[ copy ];
        if ( GUCEF_UINT32MAX == copy )
        {
            copy = (UInt32) copies.size();
            copies.push_back( indices[ corner ] );
            normals.push_back( normal );
            nextCopy.push_back( firstCopy[ indices[ corner ] ] );
            firstCopy[ indices[ corner ] ] = copy;
        }
        fitted[ corner ] = vertexCount + copy;
    }
    if ( copies.empty() )
        return;
    CMeshPreparation::AppendVertexCopies( subMesh, copies );
    for ( size_t c=0; c<copies.size(); ++c )
    {
        const size_t vertex = vertexCount + c;
        const TVector& normal = normals[ c ];
        subMesh.m_normals[ vertex*3 ] = normal.x;
        subMesh.m_normals[ vertex*3+1 ] = normal.y;
        subMesh.m_normals[ vertex*3+2 ] = normal.z;
        if ( !subMesh.HasTangents() )
            continue;
        // the tangent stays along the texture as far as the surface lets it
        Float32* const tangent = &subMesh.m_tangents[ vertex*4 ];
        const TVector old( tangent[ 0 ], tangent[ 1 ], tangent[ 2 ] );
        TVector flat = old - normal * normal.Dot( old );
        if ( !flat.TryNormalize( flat, 1.0e-3f ) )
        {
            const TVector axis = fabsf( normal.x ) < 0.6f ? TVector( 1.0f, 0.0f, 0.0f ) : TVector( 0.0f, 1.0f, 0.0f );
            normal.Cross( axis ).TryNormalize( flat, 1.0e-6f );
        }
        tangent[ 0 ] = flat.x;
        tangent[ 1 ] = flat.y;
        tangent[ 2 ] = flat.z;
    }
    indices.swap( fitted );
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::KeepShape( UInt32 targetIndices, TUInt32Vector& surface, bool& crossedSeams ) const
{GUCEF_TRACE;

    const Float32 limit = LargestDent * m_scale;
    Float32 dent = MeasureSurface( surface );
    Float32 missing = dent > limit ? MeasureMissingPart( surface, limit ) : 0.0f;
    for ( UInt32 p=0; p<sizeof( AppearanceParts ) / sizeof( AppearanceParts[ 0 ] ) && dent > limit; ++p )
    {
        TUInt32Vector other;
        bool otherCrossed = false;
        ChooseSurface( targetIndices, AnyError, AppearanceParts[ p ], other, otherCrossed );
        const Float32 otherDent = MeasureSurface( other );
        const Float32 otherMissing = otherDent > limit ? MeasureMissingPart( other, limit ) : 0.0f;
        // a vertex far off is a small thing next to a face that is gone, and no vertex may tell of that one
        const bool isBetter = otherMissing < WorthwhilePart * missing || ( otherMissing <= missing && otherDent < WorthwhilePart * dent );
        if ( otherDent < 0.0f || otherMissing < 0.0f || !isBetter || (Float32) other.size() > std::max( (Float32) surface.size(), (Float32) targetIndices * TargetTolerance ) )
            continue;
        surface.swap( other );
        crossedSeams = otherCrossed;
        dent = otherDent;
        missing = otherMissing;
    }
}

/*-------------------------------------------------------------------------*/

Float32
CMeshSimplifier::MeasureSurface( const TUInt32Vector& surface ) const
{GUCEF_TRACE;

    TFloatVector source, reduced;
    TUInt32Vector sourceIndices, reducedIndices;
    CSurfaceDeviation::AppendPart( m_positions, m_indices, source, sourceIndices );
    CSurfaceDeviation::AppendPart( m_positions, surface, reduced, reducedIndices );
    if ( source.empty() || reducedIndices.empty() )
        return -1.0f;
    AppendInnerPoints( sourceIndices, LargestDent * m_scale, source );
    return CSurfaceDeviation::Compute( &source[ 0 ], (UInt32) ( source.size() / 3 ), &reduced[ 0 ], (UInt32) ( reduced.size() / 3 ), &reducedIndices[ 0 ], (UInt32) reducedIndices.size() );
}

/*-------------------------------------------------------------------------*/

Float32
CMeshSimplifier::MeasureMissingPart( const TUInt32Vector& surface, Float32 distance ) const
{GUCEF_TRACE;

    TFloatVector source, reduced;
    TUInt32Vector sourceIndices, reducedIndices;
    CSurfaceDeviation::AppendPart( m_positions, m_indices, source, sourceIndices );
    CSurfaceDeviation::AppendPart( m_positions, surface, reduced, reducedIndices );
    if ( sourceIndices.empty() || reducedIndices.empty() )
        return -1.0f;
    return CSurfaceDeviation::ComputeMissingPart( &source[ 0 ], (UInt32) ( source.size() / 3 ), &sourceIndices[ 0 ], (UInt32) sourceIndices.size(),
                                                  &reduced[ 0 ], (UInt32) ( reduced.size() / 3 ), &reducedIndices[ 0 ], (UInt32) reducedIndices.size(), distance );
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifier::MakeLevel( UInt32 targetTriangles, CMeshSimplifyLevel& level )
{GUCEF_TRACE;

    level.Clear();
    level.m_indices.resize( m_mesh.subMeshes.size() );
    level.m_sourceTriangles = m_triangles;
    level.m_targetTriangles = targetTriangles;
    for ( size_t s=0; s<m_foliage.size(); ++s )
        if ( GUCEF_NULL != m_foliage[ s ] )
            level.m_cards += m_foliage[ s ]->GetCardCount();
    const bool hasDeviation = m_settings.m_maxDeviation > 0.0f;
    const UInt32 surfaceTriangles = (UInt32) ( m_indices.size() / 3 );
    const UInt32 reducible = surfaceTriangles + m_cardTriangles;
    if ( ( 0 == targetTriangles && !hasDeviation ) || targetTriangles >= m_triangles || 0 == reducible )
    {
        for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
            level.m_indices[ s ] = m_mesh.subMeshes[ s ].m_indices;
        level.m_triangles = m_triangles;
        return false;
    }
    const UInt32 target = targetTriangles > m_keptTriangles ? targetTriangles - m_keptTriangles : 0;

    // the surface: with its seams, and with fewer of them when that is not good enough
    TUInt32Vector surface;
    if ( surfaceTriangles > 0 )
    {
        const UInt32 targetIndices = (UInt32) ( (Float64) target * surfaceTriangles / reducible + 0.5 ) * 3;
        Float32 maxError = hasDeviation ? m_settings.m_maxDeviation : AnyError;
        if ( !m_isMoving )
        {
            ChooseSurface( targetIndices, maxError, 1.0f, surface, level.m_crossedSeams );
            if ( !hasDeviation )
                KeepShape( targetIndices, surface, level.m_crossedSeams );
        }
        else
        if ( !ReduceMovingSurface( targetIndices, surface ) )
        {
            surface = m_indices;
            m_movedPositions.clear();
        }
        if ( hasDeviation )
        {
            // the error of the reduction is a mean over the triangles around a vertex: a single vertex can be further off
            const Float32 limit = m_settings.m_maxDeviation * m_scale;
            Float32 moved = MeasureSurface( surface );
            if ( !( moved >= 0.0f && moved <= limit ) )
            {
                // between the largest error that keeps the limit and the smallest that does not
                Float32 good = 0.0f, bad = maxError;
                surface = m_indices;
                level.m_crossedSeams = false;
                for ( UInt32 i=0; i<LargestDeviationTries; ++i )
                {
                    maxError = good > 0.0f ? sqrtf( good * bad ) : bad * ( moved > limit ? std::max( 0.3f, std::min( 0.8f, limit / moved ) ) : 0.3f );
                    TUInt32Vector other;
                    bool crossedSeams = false;
                    ChooseSurface( targetIndices, maxError, 1.0f, other, crossedSeams );
                    moved = MeasureSurface( other );
                    if ( !( moved >= 0.0f && moved <= limit ) )
                    {
                        bad = maxError;
                        continue;
                    }
                    good = maxError;
                    if ( other.size() < surface.size() )
                    {
                        surface.swap( other );
                        level.m_crossedSeams = crossedSeams;
                    }
                }
            }
        }
        level.m_triangles += (UInt32) ( surface.size() / 3 );
    }
    for ( size_t i=0; i+2<surface.size(); i+=3 )
    {
        const UInt32 subMesh = GetSubMeshOf( surface[ i ] );
        for ( UInt32 c=0; c<3; ++c )
            level.m_indices[ subMesh ].push_back( surface[ i+c ] - m_starts[ subMesh ] );
    }

    const UInt32 surfaceLeft = level.m_triangles;
    for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
    {
        CAssetSubMesh& subMesh = m_mesh.subMeshes[ s ];
        const UInt32 vertexCount = subMesh.GetVertexCount();
        if ( level.m_crossedSeams && !level.m_indices[ s ].empty() )
        {
            CLevelTextureFitter fitter( subMesh );
            fitter.FitLevel( level.m_indices[ s ] );
            fitter.Apply();
        }
        if ( !m_isMoving )
            FitNormals( subMesh, level.m_indices[ s ] );
        if ( GUCEF_NULL != m_foliage[ s ] )
        {
            const UInt32 forCards = target > surfaceLeft ? target - surfaceLeft : 0;
            const UInt32 share = (UInt32) ( (Float64) forCards * m_foliage[ s ]->GetDistinctTriangleCount() / m_cardTriangles + 0.5 );
            m_foliage[ s ]->Reduce( share, hasDeviation ? (Float64) m_settings.m_maxDeviation * m_scale : 0.0, level.m_indices[ s ] );
        }
        level.m_indices[ s ].insert( level.m_indices[ s ].end(), m_kept[ s ].begin(), m_kept[ s ].end() );
        level.m_addedVertices += subMesh.GetVertexCount() - vertexCount;
    }
    level.m_triangles = 0;
    for ( size_t s=0; s<level.m_indices.size(); ++s )
        level.m_triangles += (UInt32) ( level.m_indices[ s ].size() / 3 );
    return level.m_triangles < m_triangles;
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::MeasureDeviation( CMeshSimplifyLevel& level ) const
{GUCEF_TRACE;

    MeasureDeviation( m_mesh, level );
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::MeasureDeviation( const CAssetMesh& full, CMeshSimplifyLevel& level ) const
{GUCEF_TRACE;

    level.m_deviation = -1.0f;
    TFloatVector source, reduced;
    TUInt32Vector sourceIndices, reducedIndices;
    for ( size_t s=0; s<m_mesh.subMeshes.size() && s<level.m_indices.size(); ++s )
    {
        if ( GUCEF_NULL != m_foliage[ s ] )
            continue;
        CSurfaceDeviation::AppendPart( full.subMeshes[ s ].m_positions, full.subMeshes[ s ].m_indices, source, sourceIndices );
        CSurfaceDeviation::AppendPart( m_mesh.subMeshes[ s ].m_positions, level.m_indices[ s ], reduced, reducedIndices );
    }
    if ( !source.empty() && !reducedIndices.empty() )
        level.m_deviation = CSurfaceDeviation::Compute( &source[ 0 ], (UInt32) ( source.size() / 3 ), &reduced[ 0 ], (UInt32) ( reduced.size() / 3 ), &reducedIndices[ 0 ], (UInt32) reducedIndices.size() );
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifier::Simplify( const CAssetScene& scene, const CAssetMesh& mesh, const CMeshSimplifySettings& settings, UInt32 targetTriangles, CAssetMesh& reduced, CMeshSimplifyLevel& level, const CMeshSimplifyGuide* guide )
{GUCEF_TRACE;

    CAssetMesh source( mesh );
    reduced = mesh;
    const bool isMoving = GUCEF_NULL != guide && guide->m_isLaidOutAgain && !( settings.m_maxDeviation > 0.0f );
    CMeshSimplifySettings used( settings );
    CMeshPreparation::TBoolVector keepsNormals;
    if ( isMoving )
    {
        used.m_normalWeight *= BakedNormalPart;
        for ( size_t s=0; s<source.subMeshes.size(); ++s )
        {
            for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
                source.subMeshes[ s ].m_uvSets[ u ].clear();
            source.subMeshes[ s ].m_tangents.clear();
            for ( size_t t=0; t<source.subMeshes[ s ].m_morphTargets.size(); ++t )
                source.subMeshes[ s ].m_morphTargets[ t ].tangentDeltas.clear();
        }
    }
    {
        CMeshSimplifier simplifier( scene, source, used, guide );
        simplifier.m_isMoving = isMoving;
        if ( !simplifier.MakeLevel( targetTriangles, level ) )
            return false;
        if ( isMoving )
            simplifier.MoveVertices( mesh, level );
        simplifier.MeasureDeviation( mesh, level );
        for ( size_t s=0; s<source.subMeshes.size(); ++s )
            if ( !level.m_indices[ s ].empty() )
                keepsNormals.push_back( GUCEF_NULL != simplifier.m_foliage[ s ] );
    }
    reduced.subMeshes.clear();
    for ( size_t s=0; s<source.subMeshes.size(); ++s )
    {
        if ( level.m_indices[ s ].empty() )
            continue;
        source.subMeshes[ s ].m_indices = level.m_indices[ s ];
        TUInt32Vector triangles( level.m_indices[ s ].size() / 3 );
        for ( size_t t=0; t<triangles.size(); ++t )
            triangles[ t ] = (UInt32) t;
        reduced.subMeshes.push_back( CAssetSubMesh() );
        source.subMeshes[ s ].ExtractTriangles( triangles, reduced.subMeshes.back() );
    }
    if ( isMoving )
    {
        // the normals of the source belong to its shape, and its textures show them: the reduced one has smooth normals with few borders of islands
        CMeshPreparation::GenerateNormals( reduced, CreaseAngle, keepsNormals );
        for ( size_t s=0; s<reduced.subMeshes.size(); ++s )
            JoinVertices( reduced.subMeshes[ s ] );
    }
    for ( size_t s=0, r=0; s<source.subMeshes.size(); ++s )
    {
        if ( level.m_indices[ s ].empty() )
            continue;
        CAssetSubMesh& made = reduced.subMeshes[ r++ ];
        if ( !IsLeafMaterial( scene, source.subMeshes[ s ].m_materialIndex ) || ALPHAMODE_BLEND != scene.m_materials[ (size_t) source.subMeshes[ s ].m_materialIndex ].m_alphaMode )
        {
            CIndexOrderOptimiser::OrderTriangles( made.m_indices, made.GetVertexCount() );
            CIndexOrderOptimiser::OrderVertices( made );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
