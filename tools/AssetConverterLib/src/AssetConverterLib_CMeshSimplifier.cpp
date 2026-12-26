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

/** The largest part that goes for the target, as a part of the largest side of the mesh */
static const Float32 LargestPart = 0.05f;

/** The longest length, in largest sides of the mesh, that the width of a texture stands for */
static const Float32 LargestTexture = 100.0f;

/** The deviation that is allowed when only the number of triangles counts: more than the attributes can add up to */
static const Float32 AnyError = 1000.0f;

/** How often a reduction with a largest deviation is made again when a vertex is further off */
static const UInt32 LargestDeviationTries = 8;

/** What the normals count for when a normal map brings them back, against a reduction that has none */
static const Float32 BakedNormalPart = 0.5f;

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

/** Whether the simplifier can read the submesh: whole streams, and places that can be put in an order */
bool
IsReducible( const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    if ( !CIndexOrderOptimiser::IsComplete( subMesh ) || ( !subMesh.colours.empty() && subMesh.colours.size() != (size_t) subMesh.GetVertexCount() * 4 ) )
        return false;
    for ( size_t p=0; p<subMesh.positions.size(); ++p )
        if ( !( fabsf( subMesh.positions[ p ] ) <= GUCEF_FLOAT32MAX ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsLeafMaterial( const CAssetScene& scene, Int32 material )
{GUCEF_TRACE;

    if ( material < 0 || (size_t) material >= scene.materials.size() )
        return false;
    const CAssetMaterial& properties = scene.materials[ (size_t) material ];
    return ALPHAMODE_OPAQUE != properties.alphaMode || properties.doubleSided;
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
            m_kept[ s ] = subMesh.indices;
            m_keptTriangles += subMesh.GetTriangleCount();
            continue;
        }
        m_positions.insert( m_positions.end(), subMesh.positions.begin(), subMesh.positions.end() );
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
        if ( start == m_starts[ s+1 ] || subMesh.indices.size() < 3 )
            continue;
        TUInt32Vector places, vertices;
        FindPlaces( subMesh.positions, places );
        FindVertices( subMesh, places, vertices );
        TUInt32Vector indices( subMesh.indices.size() / 3 * 3 );
        for ( size_t i=0; i<indices.size(); ++i )
            indices[ i ] = vertices[ subMesh.indices[ i ] ];

        const TUInt32Vector* surface = &indices;
        CFoliageCardReducer* foliage = GUCEF_NEW CFoliageCardReducer( subMesh, indices, places, m_settings, IsLeafMaterial( scene, subMesh.materialIndex ) );
        if ( foliage->IsFoliage() )
        {
            m_foliage[ s ] = foliage;
            m_cardTriangles += foliage->GetTriangleCount();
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
CMeshSimplifier::HasSameStreams( const CAssetSubMesh& subMesh, UInt32 a, UInt32 b ) const
{GUCEF_TRACE;

    if ( !IsNear( subMesh.normals, a, b, 3, 0.01f ) || !IsNear( subMesh.colours, a, b, 4, 0.004f ) || !IsNear( subMesh.masks, a, b, 4, 0.004f ) )
        return false;
    // the tangents follow from the others, but for the side of a mirrored texture
    if ( !subMesh.tangents.empty() && subMesh.tangents[ a*4+3 ] * subMesh.tangents[ b*4+3 ] < 0.0f )
        return false;
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        if ( !IsNear( subMesh.uvSets[ u ], a, b, 2, 0.00001f ) )
            return false;
    for ( UInt32 i=0; i<subMesh.influencesPerVertex && !subMesh.joints.empty(); ++i )
        if ( subMesh.joints[ a*subMesh.influencesPerVertex+i ] != subMesh.joints[ b*subMesh.influencesPerVertex+i ] )
            return false;
    if ( !IsNear( subMesh.weights, a, b, subMesh.influencesPerVertex, 0.004f ) )
        return false;
    for ( size_t t=0; t<subMesh.morphTargets.size(); ++t )
        if ( !IsNear( subMesh.morphTargets[ t ].positionDeltas, a, b, 3, 0.0f ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::FindVertices( const CAssetSubMesh& subMesh, const TUInt32Vector& places, TUInt32Vector& vertices ) const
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
            m_weights[ ATTRIBUTE_NORMAL + c ] = m_settings.normalWeight;
        for ( UInt32 v=0; v<vertexCount; ++v )
            for ( UInt32 c=0; c<3; ++c )
                attributes[ v*AttributeCount + ATTRIBUTE_NORMAL + c ] = subMesh.normals[ v*3+c ];
    }

    // a texture coordinate counts as the length on the surface that it stands for
    UInt32 used = 0;
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets && used<2; ++u )
    {
        if ( subMesh.uvSets[ u ].empty() )
            continue;
        Float64 surfaceArea = 0.0, textureArea = 0.0;
        for ( size_t i=0; i+2<indices.size(); i+=3 )
        {
            surfaceArea += GetArea( subMesh.positions, 3, indices[ i ], indices[ i+1 ], indices[ i+2 ] );
            textureArea += GetArea( subMesh.uvSets[ u ], 2, indices[ i ], indices[ i+1 ], indices[ i+2 ] );
        }
        // faces that show a point of a palette each have next to no area in the texture: a place in it stands for no length then
        const Float32 length = textureArea > 0.0 ? std::min( LargestTexture, (Float32) sqrt( surfaceArea / textureArea ) * toPart ) : 0.0f;
        for ( UInt32 c=0; c<2; ++c )
        {
            m_weights[ ATTRIBUTE_UV + used*2 + c ] = m_settings.uvWeight;
            for ( UInt32 v=0; v<vertexCount; ++v )
                attributes[ v*AttributeCount + ATTRIBUTE_UV + used*2 + c ] = subMesh.uvSets[ u ][ v*2+c ] * length;
        }
        ++used;
    }

    const TFloatVector* colours[ 2 ] = { &subMesh.colours, &subMesh.masks };
    for ( UInt32 k=0; k<2; ++k )
    {
        const UInt32 first = 0 == k ? ATTRIBUTE_COLOUR : ATTRIBUTE_MASK;
        for ( UInt32 c=0; c<4 && !colours[ k ]->empty(); ++c )
        {
            m_weights[ first + c ] = m_settings.colourWeight;
            for ( UInt32 v=0; v<vertexCount; ++v )
                attributes[ v*AttributeCount + first + c ] = (*colours[ k ])[ v*4+c ];
        }
    }

    if ( subMesh.IsSkinned() )
        AddPoses( subMesh, attributes, toPart );

    // the targets as two mixtures of them, lengths on the surface like the places
    for ( size_t t=0; t<subMesh.morphTargets.size(); ++t )
    {
        const TFloatVector& deltas = subMesh.morphTargets[ t ].positionDeltas;
        for ( UInt32 c=0; c<6 && !deltas.empty(); ++c )
        {
            m_weights[ ATTRIBUTE_MORPH + c ] = m_settings.morphWeight;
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
    const UInt32 vertexCount = subMesh.GetVertexCount(), influences = subMesh.influencesPerVertex;
    GUCEF::vector< TVector > middles;
    TFloatVector sums;
    for ( UInt32 v=0; v<vertexCount; ++v )
        for ( UInt32 i=0; i<influences; ++i )
        {
            const UInt32 joint = subMesh.joints[ v*influences+i ];
            const Float32 weight = subMesh.weights[ v*influences+i ];
            if ( joint >= middles.size() )
            {
                middles.resize( joint + 1, TVector( 0.0f, 0.0f, 0.0f ) );
                sums.resize( joint + 1, 0.0f );
            }
            middles[ joint ] += TVector( subMesh.positions[ v*3 ], subMesh.positions[ v*3+1 ], subMesh.positions[ v*3+2 ] ) * weight;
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
            m_weights[ ATTRIBUTE_SKIN + pose*3 + c ] = m_settings.skinWeight;
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            const TVector position( subMesh.positions[ v*3 ], subMesh.positions[ v*3+1 ], subMesh.positions[ v*3+2 ] );
            TVector posed( 0.0f, 0.0f, 0.0f );
            for ( UInt32 i=0; i<influences; ++i )
            {
                const UInt32 joint = subMesh.joints[ v*influences+i ];
                posed += ( turns[ joint ] * ( position - middles[ joint ] ) + middles[ joint ] ) * subMesh.weights[ v*influences+i ];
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
    for ( size_t s=0; s<m_mesh.subMeshes.size() && s<guide.isImportant.size(); ++s )
        for ( UInt32 v=0; v<guide.isImportant[ s ].size() && m_starts[ s ] + v < m_starts[ s+1 ]; ++v )
            if ( 0 != guide.isImportant[ s ][ v ] )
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
CMeshSimplifier::Collapse( const TUInt32Vector& source, UInt32 targetIndices, Float32 maxError, UInt32 options, const TFlagVector* flags, TUInt32Vector& indices, Float32& error ) const
{GUCEF_TRACE;

    indices.resize( source.size() );
    float relativeError = 0.0f;
    const size_t count = meshopt_simplifyWithAttributes( &indices[ 0 ], &source[ 0 ], source.size(), &m_positions[ 0 ], m_positions.size() / 3, 3 * sizeof( Float32 ),
                                                         &m_attributes[ 0 ], AttributeCount * sizeof( Float32 ), m_weights, AttributeCount, GUCEF_NULL != flags ? &(*flags)[ 0 ] : GUCEF_NULL,
                                                         targetIndices, maxError, options, &relativeError );
    indices.resize( count );
    error = relativeError;
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifier::ReduceSurface( UInt32 targetIndices, Float32 maxError, UInt32 options, const TFlagVector* flags, TUInt32Vector& indices, Float32& error ) const
{GUCEF_TRACE;

    if ( m_settings.lockBorders )
        options |= meshopt_SimplifyLockBorder;
    Collapse( m_indices, targetIndices, maxError, m_settings.removeParts ? options | meshopt_SimplifyPrune : options, flags, indices, error );
    if ( m_settings.removeParts && ( indices.empty() || error > LargestPart ) )
    {
        // parts go in the order of their size as long as the target is missed, up to the whole mesh: only small ones may
        TUInt32Vector whole;
        Float32 wholeError = 0.0f;
        Collapse( m_indices, targetIndices, maxError, options, flags, whole, wholeError );
        if ( whole.size() <= targetIndices || whole.empty() )
        {
            indices.swap( whole );
            error = wholeError;
        }
        else
        {
            Float32 partError = 0.0f;
            Collapse( whole, targetIndices, std::min( maxError, LargestPart ), options | meshopt_SimplifyPrune, flags, indices, partError );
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
    if ( m_settings.lockBorders )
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
    CollapseMoving( m_indices, targetIndices, m_settings.removeParts ? meshopt_SimplifyPrune : 0, m_movedPositions, m_movedAttributes, indices, error );
    if ( m_settings.removeParts && ( indices.empty() || error > LargestPart ) )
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
        for ( size_t i=0; i<level.indices[ s ].size(); ++i )
        {
            const UInt32 vertex = level.indices[ s ][ i ], own = m_starts[ s ] + vertex;
            if ( own >= m_starts[ s+1 ] || isDone[ vertex ] )
                continue;
            isDone[ vertex ] = true;
            Float32* const position = &subMesh.positions[ (size_t) vertex * 3 ];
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
                    subMesh.normals[ (size_t) vertex*3 ] = normal.x;
                    subMesh.normals[ (size_t) vertex*3+1 ] = normal.y;
                    subMesh.normals[ (size_t) vertex*3+2 ] = normal.z;
                }
            }
            if ( !( ( to - from ).GetLength() > LeastMove * m_scale ) )
                continue;
            for ( UInt32 c=0; c<3; ++c )
                position[ c ] = moved[ c ];
            streams.Sample( s, to, subMesh, vertex );
            ++level.movedVertices;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifier::ChooseSurface( UInt32 targetIndices, Float32 maxError, TUInt32Vector& surface, bool& crossedSeams ) const
{GUCEF_TRACE;

    crossedSeams = false;
    const Float32 enough = (Float32) targetIndices * TargetTolerance;
    Float32 error = 0.0f;
    if ( !ReduceSurface( targetIndices, maxError, 0, m_importantFlags.empty() ? GUCEF_NULL : &m_importantFlags, surface, error ) )
    {
        surface = m_indices;
        error = 0.0f;
    }
    const TFlagVector* flags[ 2 ] = { &m_seamFlags, &m_subMeshFlags };
    for ( UInt32 f=0; f<2 && m_settings.crossSeams && ( (Float32) surface.size() > enough || error > GoodError ); ++f )
    {
        TUInt32Vector other;
        Float32 otherError = 0.0f;
        if ( !ReduceSurface( targetIndices, maxError, meshopt_SimplifyPermissive, flags[ f ], other, otherError ) )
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

Float32
CMeshSimplifier::MeasureSurface( const TUInt32Vector& surface ) const
{GUCEF_TRACE;

    TFloatVector source, reduced;
    TUInt32Vector sourceIndices, reducedIndices;
    CSurfaceDeviation::AppendPart( m_positions, m_indices, source, sourceIndices );
    CSurfaceDeviation::AppendPart( m_positions, surface, reduced, reducedIndices );
    if ( source.empty() || reducedIndices.empty() )
        return -1.0f;
    return CSurfaceDeviation::Compute( &source[ 0 ], (UInt32) ( source.size() / 3 ), &reduced[ 0 ], (UInt32) ( reduced.size() / 3 ), &reducedIndices[ 0 ], (UInt32) reducedIndices.size() );
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifier::MakeLevel( UInt32 targetTriangles, CMeshSimplifyLevel& level )
{GUCEF_TRACE;

    level.Clear();
    level.indices.resize( m_mesh.subMeshes.size() );
    level.sourceTriangles = m_triangles;
    level.targetTriangles = targetTriangles;
    for ( size_t s=0; s<m_foliage.size(); ++s )
        if ( GUCEF_NULL != m_foliage[ s ] )
            level.sourceCards += m_foliage[ s ]->GetCardCount();
    const bool hasDeviation = m_settings.maxDeviation > 0.0f;
    const UInt32 surfaceTriangles = (UInt32) ( m_indices.size() / 3 );
    const UInt32 reducible = surfaceTriangles + m_cardTriangles;
    if ( ( 0 == targetTriangles && !hasDeviation ) || targetTriangles >= m_triangles || 0 == reducible )
    {
        for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
            level.indices[ s ] = m_mesh.subMeshes[ s ].indices;
        level.triangles = m_triangles;
        level.cards = level.sourceCards;
        return false;
    }
    const UInt32 target = targetTriangles > m_keptTriangles ? targetTriangles - m_keptTriangles : 0;

    // the surface: with its seams, and with fewer of them when that is not good enough
    TUInt32Vector surface;
    if ( surfaceTriangles > 0 )
    {
        const UInt32 targetIndices = (UInt32) ( (Float64) target * surfaceTriangles / reducible + 0.5 ) * 3;
        Float32 maxError = hasDeviation ? m_settings.maxDeviation : AnyError;
        if ( !m_isMoving )
            ChooseSurface( targetIndices, maxError, surface, level.crossedSeams );
        else
        if ( !ReduceMovingSurface( targetIndices, surface ) )
        {
            surface = m_indices;
            m_movedPositions.clear();
        }
        if ( hasDeviation )
        {
            // the error of the reduction is a mean over the triangles around a vertex: a single vertex can be further off
            const Float32 limit = m_settings.maxDeviation * m_scale;
            Float32 moved = MeasureSurface( surface );
            if ( !( moved >= 0.0f && moved <= limit ) )
            {
                // between the largest error that keeps the limit and the smallest that does not
                Float32 good = 0.0f, bad = maxError;
                surface = m_indices;
                level.crossedSeams = false;
                for ( UInt32 i=0; i<LargestDeviationTries; ++i )
                {
                    maxError = good > 0.0f ? sqrtf( good * bad ) : bad * ( moved > limit ? std::max( 0.3f, std::min( 0.8f, limit / moved ) ) : 0.3f );
                    TUInt32Vector other;
                    bool crossedSeams = false;
                    ChooseSurface( targetIndices, maxError, other, crossedSeams );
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
                        level.crossedSeams = crossedSeams;
                    }
                }
            }
        }
        level.triangles += (UInt32) ( surface.size() / 3 );
    }
    for ( size_t i=0; i+2<surface.size(); i+=3 )
    {
        const UInt32 subMesh = GetSubMeshOf( surface[ i ] );
        for ( UInt32 c=0; c<3; ++c )
            level.indices[ subMesh ].push_back( surface[ i+c ] - m_starts[ subMesh ] );
    }

    const UInt32 surfaceLeft = level.triangles;
    for ( size_t s=0; s<m_mesh.subMeshes.size(); ++s )
    {
        CAssetSubMesh& subMesh = m_mesh.subMeshes[ s ];
        const UInt32 vertexCount = subMesh.GetVertexCount();
        if ( level.crossedSeams && !level.indices[ s ].empty() )
        {
            CLevelTextureFitter fitter( subMesh );
            fitter.FitLevel( level.indices[ s ] );
            fitter.Apply();
        }
        if ( GUCEF_NULL != m_foliage[ s ] )
        {
            const UInt32 forCards = target > surfaceLeft ? target - surfaceLeft : 0;
            const UInt32 share = (UInt32) ( (Float64) forCards * m_foliage[ s ]->GetTriangleCount() / m_cardTriangles + 0.5 );
            level.cards += m_foliage[ s ]->Reduce( share, hasDeviation ? (Float64) m_settings.maxDeviation * m_scale : 0.0, subMesh, level.indices[ s ] );
        }
        level.indices[ s ].insert( level.indices[ s ].end(), m_kept[ s ].begin(), m_kept[ s ].end() );
        level.addedVertices += subMesh.GetVertexCount() - vertexCount;
    }
    level.triangles = 0;
    for ( size_t s=0; s<level.indices.size(); ++s )
        level.triangles += (UInt32) ( level.indices[ s ].size() / 3 );
    return level.triangles < m_triangles;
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

    level.deviation = -1.0f;
    TFloatVector source, reduced;
    TUInt32Vector sourceIndices, reducedIndices;
    for ( size_t s=0; s<m_mesh.subMeshes.size() && s<level.indices.size(); ++s )
    {
        if ( GUCEF_NULL != m_foliage[ s ] )
            continue;
        CSurfaceDeviation::AppendPart( full.subMeshes[ s ].positions, full.subMeshes[ s ].indices, source, sourceIndices );
        CSurfaceDeviation::AppendPart( m_mesh.subMeshes[ s ].positions, level.indices[ s ], reduced, reducedIndices );
    }
    if ( !source.empty() && !reducedIndices.empty() )
        level.deviation = CSurfaceDeviation::Compute( &source[ 0 ], (UInt32) ( source.size() / 3 ), &reduced[ 0 ], (UInt32) ( reduced.size() / 3 ), &reducedIndices[ 0 ], (UInt32) reducedIndices.size() );
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifier::Simplify( const CAssetScene& scene, const CAssetMesh& mesh, const CMeshSimplifySettings& settings, UInt32 targetTriangles, CAssetMesh& reduced, CMeshSimplifyLevel& level, const CMeshSimplifyGuide* guide )
{GUCEF_TRACE;

    CAssetMesh source( mesh );
    reduced = mesh;
    const bool isMoving = GUCEF_NULL != guide && guide->isLaidOutAgain && !( settings.maxDeviation > 0.0f );
    CMeshSimplifySettings used( settings );
    if ( isMoving )
    {
        used.normalWeight *= BakedNormalPart;
        for ( size_t s=0; s<source.subMeshes.size(); ++s )
        {
            for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
                source.subMeshes[ s ].uvSets[ u ].clear();
            source.subMeshes[ s ].tangents.clear();
            for ( size_t t=0; t<source.subMeshes[ s ].morphTargets.size(); ++t )
                source.subMeshes[ s ].morphTargets[ t ].tangentDeltas.clear();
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
    }
    reduced.subMeshes.clear();
    for ( size_t s=0; s<source.subMeshes.size(); ++s )
    {
        if ( level.indices[ s ].empty() )
            continue;
        source.subMeshes[ s ].indices = level.indices[ s ];
        TUInt32Vector triangles( level.indices[ s ].size() / 3 );
        for ( size_t t=0; t<triangles.size(); ++t )
            triangles[ t ] = (UInt32) t;
        reduced.subMeshes.push_back( CAssetSubMesh() );
        source.subMeshes[ s ].ExtractTriangles( triangles, reduced.subMeshes.back() );
        if ( !IsLeafMaterial( scene, source.subMeshes[ s ].materialIndex ) || ALPHAMODE_BLEND != scene.materials[ (size_t) source.subMeshes[ s ].materialIndex ].alphaMode )
        {
            CIndexOrderOptimiser::OrderTriangles( reduced.subMeshes.back().indices, reduced.subMeshes.back().GetVertexCount() );
            CIndexOrderOptimiser::OrderVertices( reduced.subMeshes.back() );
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
