/*
 *  AssetWorkbenchLib: a model painted with what is to be seen of its surface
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

#ifndef ASSETWORKBENCHLIB_CSURFACEPAINTER_H
#include "AssetWorkbenchLib_CSurfacePainter.h"
#define ASSETWORKBENCHLIB_CSURFACEPAINTER_H
#endif /* ASSETWORKBENCHLIB_CSURFACEPAINTER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#include "AssetWorkbenchLib_CIStageSkinWeightDisplay.h"
#define ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

using ASSETCONVERTER::CAssetScene;
using ASSETCONVERTER::CAssetSubMesh;

typedef CSurfacePainter::CMaterialTexture TMaterialTexture;
typedef CSurfacePainter::TMaterialTextureVector TMaterialTextureVector;
typedef GUCEF::vector< UInt32 > TUInt32Vector;
typedef GUCEF::vector< Float32 > TFloatVector;
typedef MATH::TFloat32Vector3D TVector;

const char* const ViewNames[ CSurfacePainter::VIEW_COUNT ] = { "shaded", "density", "islands", "missed", "importance" };
const Float32 HitColour[ 3 ] = { 0.62f, 0.62f, 0.64f };
const Float32 MissedColour[ 3 ] = { 0.95f, 0.08f, 0.06f };
const Float32 UnknownColour[ 3 ] = { 0.25f, 0.35f, 0.60f };

/** An area with a texel density */
class CDensityOfArea
{
    public:

    CDensityOfArea( Float32 density, Float32 area ) : m_density( density ), m_area( area ) {}

    Float32 GetDensity( void ) const { return m_density; }
    Float32 GetArea( void ) const { return m_area; }
    bool operator<( const CDensityOfArea& other ) const { return m_density < other.m_density; }

    private:

    Float32 m_density;
    Float32 m_area;
};
typedef GUCEF::vector< CDensityOfArea > TDensityVector;

/** Numbers that are joined into groups */
class CGroups
{
    public:

    explicit CGroups( UInt32 count )
        : m_above( count )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<count; ++i )
            m_above[ i ] = i;
    }

    UInt32 Find( UInt32 index )
    {GUCEF_TRACE;

        while ( m_above[ index ] != index )
        {
            m_above[ index ] = m_above[ m_above[ index ] ];
            index = m_above[ index ];
        }
        return index;
    }

    void Join( UInt32 a, UInt32 b )
    {GUCEF_TRACE;

        a = Find( a );
        b = Find( b );
        m_above[ std::max( a, b ) ] = std::min( a, b );
    }

    private:

    TUInt32Vector m_above;
};

/*-------------------------------------------------------------------------*/

/** Orders the corners of triangles by their place in space and in the texture */
class CCornerOrder
{
    public:

    CCornerOrder( const CAssetSubMesh& subMesh, const TFloatVector& uvs )
        : m_subMesh( &subMesh )
        , m_uvs( &uvs )
    {GUCEF_TRACE;

    }

    Int32 Compare( UInt32 a, UInt32 b ) const
    {
        for ( UInt32 c=0; c<3; ++c )
            if ( m_subMesh->m_positions[ (size_t) a * 3 + c ] != m_subMesh->m_positions[ (size_t) b * 3 + c ] )
                return m_subMesh->m_positions[ (size_t) a * 3 + c ] < m_subMesh->m_positions[ (size_t) b * 3 + c ] ? -1 : 1;
        for ( UInt32 c=0; c<2; ++c )
            if ( (*m_uvs)[ (size_t) a * 2 + c ] != (*m_uvs)[ (size_t) b * 2 + c ] )
                return (*m_uvs)[ (size_t) a * 2 + c ] < (*m_uvs)[ (size_t) b * 2 + c ] ? -1 : 1;
        return 0;
    }

    bool operator()( UInt32 a, UInt32 b ) const { return Compare( a, b ) < 0; }

    private:

    const CAssetSubMesh* m_subMesh;
    const TFloatVector* m_uvs;
};

/*-------------------------------------------------------------------------*/

/** An edge of a triangle between two places, the smaller number first */
class CEdge
{
    public:

    CEdge( UInt32 a, UInt32 b, UInt32 triangle ) : m_first( std::min( a, b ) ), m_second( std::max( a, b ) ), m_triangle( triangle ) {}

    UInt32 GetTriangle( void ) const { return m_triangle; }
    bool IsSamePlace( const CEdge& other ) const { return m_first == other.m_first && m_second == other.m_second; }
    bool operator<( const CEdge& other ) const { return m_first != other.m_first ? m_first < other.m_first : m_second < other.m_second; }

    private:

    UInt32 m_first;
    UInt32 m_second;
    UInt32 m_triangle;
};

/*-------------------------------------------------------------------------*/

bool
HasUvs( const CAssetSubMesh& subMesh, UInt32 uvSet )
{GUCEF_TRACE;

    return uvSet < CAssetSubMesh::MaxUvSets && subMesh.m_uvSets[ uvSet ].size() == (size_t) subMesh.GetVertexCount() * 2;
}

/*-------------------------------------------------------------------------*/

/** Whether the indices are triangles of vertices that are there */
bool
IsUsable( const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const UInt32 vertices = subMesh.GetVertexCount();
    if ( subMesh.m_indices.empty() || 0 != subMesh.m_indices.size() % 3 )
        return false;
    for ( size_t i=0; i<subMesh.m_indices.size(); ++i )
        if ( subMesh.m_indices[ i ] >= vertices )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

TVector
GetPosition( const CAssetSubMesh& subMesh, UInt32 vertex )
{GUCEF_TRACE;

    return TVector( subMesh.m_positions[ (size_t) vertex * 3 ], subMesh.m_positions[ (size_t) vertex * 3 + 1 ], subMesh.m_positions[ (size_t) vertex * 3 + 2 ] );
}

/*-------------------------------------------------------------------------*/

TVector
Cross( const TVector& a, const TVector& b )
{GUCEF_TRACE;

    return TVector( a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x );
}

/*-------------------------------------------------------------------------*/

Float32
GetLength( const TVector& a )
{GUCEF_TRACE;

    return sqrtf( a.x * a.x + a.y * a.y + a.z * a.z );
}

/*-------------------------------------------------------------------------*/

/** From the space of the mesh of the node to the scene; a skinned mesh stands where its joints put it at rest */
MATH::TFloat32Matrix4D
GetPlace( const CAssetScene& scene, UInt32 node, const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    const Int32 skin = scene.m_nodes[ node ].skin;
    if ( subMesh.IsSkinned() && skin >= 0 && (size_t) skin < scene.m_skins.size() && subMesh.m_joints[ 0 ] < scene.m_skins[ skin ].joints.size() )
    {
        const UInt32 joint = subMesh.m_joints[ 0 ];
        const MATH::TFloat32Matrix4D world = ASSETCONVERTER::CSceneMath::GetWorld( scene, (Int32) scene.m_skins[ skin ].joints[ joint ] );
        return joint < scene.m_skins[ skin ].inverseBindMatrices.size() ? ASSETCONVERTER::CSceneMath::Multiply( world, ASSETCONVERTER::CSceneMath::ToAffine( scene.m_skins[ skin ].inverseBindMatrices[ joint ] ) ) : world;
    }
    return ASSETCONVERTER::CSceneMath::GetWorld( scene, (Int32) node );
}

/*-------------------------------------------------------------------------*/

const TMaterialTexture&
GetTexture( const TMaterialTextureVector& textures, const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    static const TMaterialTexture none;
    return subMesh.m_materialIndex >= 0 && (size_t) subMesh.m_materialIndex < textures.size() ? textures[ subMesh.m_materialIndex ] : none;
}

/*-------------------------------------------------------------------------*/

/** The area of each triangle in the scene, and its texels per metre: 0 without a texture or without an area */
void
MeasureTriangles( const CAssetScene& scene, UInt32 node, const CAssetSubMesh& subMesh, const TMaterialTexture& texture, TFloatVector& areas, TFloatVector& densities )
{GUCEF_TRACE;

    const MATH::TFloat32Matrix4D place = GetPlace( scene, node, subMesh );
    const bool hasTexture = texture.GetWidth() > 0 && texture.GetHeight() > 0 && HasUvs( subMesh, texture.GetUvSet() );
    const UInt32 count = subMesh.GetTriangleCount();
    areas.assign( count, 0.0f );
    densities.assign( count, 0.0f );
    for ( UInt32 t=0; t<count; ++t )
    {
        const UInt32* const corners = &subMesh.m_indices[ (size_t) t * 3 ];
        const TVector start = GetPosition( subMesh, corners[ 0 ] );
        const MATH::TFloat32Matrix4D::TVector3 a = place.TransformVector( MATH::TFloat32Matrix4D::TVector3( GetPosition( subMesh, corners[ 1 ] ) - start ) );
        const MATH::TFloat32Matrix4D::TVector3 b = place.TransformVector( MATH::TFloat32Matrix4D::TVector3( GetPosition( subMesh, corners[ 2 ] ) - start ) );
        areas[ t ] = 0.5f * GetLength( Cross( TVector( a.x, a.y, a.z ), TVector( b.x, b.y, b.z ) ) );
        if ( !hasTexture || !( areas[ t ] > 0.0f ) )
            continue;
        const TFloatVector& uvs = subMesh.m_uvSets[ texture.GetUvSet() ];
        const Float32 au = uvs[ (size_t) corners[ 1 ] * 2 ] - uvs[ (size_t) corners[ 0 ] * 2 ];
        const Float32 av = uvs[ (size_t) corners[ 1 ] * 2 + 1 ] - uvs[ (size_t) corners[ 0 ] * 2 + 1 ];
        const Float32 bu = uvs[ (size_t) corners[ 2 ] * 2 ] - uvs[ (size_t) corners[ 0 ] * 2 ];
        const Float32 bv = uvs[ (size_t) corners[ 2 ] * 2 + 1 ] - uvs[ (size_t) corners[ 0 ] * 2 + 1 ];
        const Float32 texels = 0.5f * fabsf( au * bv - av * bu ) * (Float32) texture.GetWidth() * (Float32) texture.GetHeight() * fabsf( texture.GetTiling( 0 ) * texture.GetTiling( 1 ) );
        densities[ t ] = sqrtf( texels / areas[ t ] );
    }
}

/*-------------------------------------------------------------------------*/

/** The density that a part of the area is below; the list is in order */
Float32
GetDensityBelow( const TDensityVector& densities, Float64 wholeArea, Float64 part )
{GUCEF_TRACE;

    Float64 area = 0.0;
    for ( size_t d=0; d<densities.size(); ++d )
    {
        area += densities[ d ].GetArea();
        if ( area >= part * wholeArea )
            return densities[ d ].GetDensity();
    }
    return densities.empty() ? 0.0f : densities.back().GetDensity();
}

/*-------------------------------------------------------------------------*/

/** The mesh that the node shows; GUCEF_NULL for none, and for the coarser levels of detail */
const ASSETCONVERTER::CAssetMesh*
GetMeshOfNode( const CAssetScene& scene, size_t node )
{GUCEF_TRACE;

    const Int32 group = scene.m_nodes[ node ].lodGroup;
    if ( group >= 0 && (size_t) group < scene.m_lodGroups.size() )
        for ( size_t l=1; l<scene.m_lodGroups[ group ].m_levels.size(); ++l )
            if ( scene.m_lodGroups[ group ].m_levels[ l ].node == node )
                return GUCEF_NULL;
    const Int32 mesh = scene.m_nodes[ node ].mesh;
    return mesh >= 0 && (size_t) mesh < scene.m_meshes.size() ? &scene.m_meshes[ mesh ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** How much of the light a place with the normal shows: enough for the shape, too little to hide the colour */
Float32
GetShade( const TVector& normal )
{GUCEF_TRACE;

    const Float32 length = GetLength( normal );
    if ( !( length > 0.0f ) )
        return 1.0f;
    const Float32 towardsLight = ( 0.40f * normal.x + 0.80f * normal.y + 0.45f * normal.z ) / length;
    return 0.72f + 0.28f * towardsLight;
}

/*-------------------------------------------------------------------------*/

/** Collects the painted triangles of a submesh, each with vertices of its own */
class CPaintedSubMesh
{
    public:

    CPaintedSubMesh( const CAssetSubMesh& source, const MATH::TFloat32Matrix4D& place, bool isLinear )
        : m_source( &source )
        , m_place( place )
        , m_isLinear( isLinear )
        , m_made()
    {GUCEF_TRACE;

        m_made.m_materialIndex = 0;
        m_made.m_coloursAreBaseColour = true;
        m_made.m_influencesPerVertex = source.IsSkinned() ? source.m_influencesPerVertex : 0;
        m_made.m_hiddenBy = source.m_hiddenBy;
    }

    /** A corner at the weights of the corners of a triangle of the source. The normal is that of the source, else 'faceNormal' */
    void AddCorner( const UInt32 corners[ 3 ], const Float32 weights[ 3 ], const TVector& faceNormal, const Float32 colour[ 3 ] )
    {GUCEF_TRACE;

        const TVector position = GetPosition( *m_source, corners[ 0 ] ) * weights[ 0 ] + GetPosition( *m_source, corners[ 1 ] ) * weights[ 1 ] + GetPosition( *m_source, corners[ 2 ] ) * weights[ 2 ];
        TVector normal = faceNormal;
        if ( m_source->HasNormals() )
        {
            normal = TVector( 0.0f, 0.0f, 0.0f );
            for ( UInt32 c=0; c<3; ++c )
                normal += TVector( m_source->m_normals[ (size_t) corners[ c ] * 3 ], m_source->m_normals[ (size_t) corners[ c ] * 3 + 1 ], m_source->m_normals[ (size_t) corners[ c ] * 3 + 2 ] ) * weights[ c ];
        }
        const MATH::TFloat32Matrix4D::TVector3 turned = m_place.TransformVector( MATH::TFloat32Matrix4D::TVector3( normal ) );
        const Float32 shade = GetShade( TVector( turned.x, turned.y, turned.z ) );
        m_made.m_indices.push_back( m_made.GetVertexCount() );
        m_made.m_positions.push_back( position.x );
        m_made.m_positions.push_back( position.y );
        m_made.m_positions.push_back( position.z );
        const Float32 length = GetLength( normal );
        m_made.m_normals.push_back( length > 0.0f ? normal.x / length : 0.0f );
        m_made.m_normals.push_back( length > 0.0f ? normal.y / length : 1.0f );
        m_made.m_normals.push_back( length > 0.0f ? normal.z / length : 0.0f );
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32 shown = std::min( 1.0f, std::max( 0.0f, colour[ c ] * shade ) );
            m_made.m_colours.push_back( m_isLinear ? IMAGE::CPixelMapChannelAccess::SrgbToLinear( shown ) : shown );
        }
        m_made.m_colours.push_back( 1.0f );
        // the influences of the corner that is nearest: they agree at rest
        const UInt32 nearest = weights[ 0 ] >= weights[ 1 ] && weights[ 0 ] >= weights[ 2 ] ? 0 : ( weights[ 1 ] >= weights[ 2 ] ? 1 : 2 );
        for ( UInt32 i=0; i<m_made.m_influencesPerVertex; ++i )
        {
            m_made.m_joints.push_back( m_source->m_joints[ (size_t) corners[ nearest ] * m_made.m_influencesPerVertex + i ] );
            m_made.m_weights.push_back( m_source->m_weights[ (size_t) corners[ nearest ] * m_made.m_influencesPerVertex + i ] );
        }
    }

    void AddTriangle( UInt32 triangle, const Float32 colours[ 3 ][ 3 ] )
    {GUCEF_TRACE;

        const Float32 weights[ 3 ][ 3 ] = { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
        const UInt32* const corners = &m_source->m_indices[ (size_t) triangle * 3 ];
        const TVector faceNormal = GetFaceNormal( triangle );
        for ( UInt32 c=0; c<3; ++c )
            AddCorner( corners, weights[ c ], faceNormal, colours[ c ] );
    }

    void AddTriangle( UInt32 triangle, const Float32 colour[ 3 ] )
    {GUCEF_TRACE;

        const Float32 colours[ 3 ][ 3 ] = { { colour[ 0 ], colour[ 1 ], colour[ 2 ] }, { colour[ 0 ], colour[ 1 ], colour[ 2 ] }, { colour[ 0 ], colour[ 1 ], colour[ 2 ] } };
        AddTriangle( triangle, colours );
    }

    TVector GetFaceNormal( UInt32 triangle ) const
    {GUCEF_TRACE;

        const UInt32* const corners = &m_source->m_indices[ (size_t) triangle * 3 ];
        const TVector start = GetPosition( *m_source, corners[ 0 ] );
        return Cross( GetPosition( *m_source, corners[ 1 ] ) - start, GetPosition( *m_source, corners[ 2 ] ) - start );
    }

    const CAssetSubMesh& GetMade( void ) const { return m_made; }

    private:

    const CAssetSubMesh* m_source;
    MATH::TFloat32Matrix4D m_place;
    bool m_isLinear;
    CAssetSubMesh m_made;
};

/*-------------------------------------------------------------------------*/

/** How many texels the longest edge of a triangle has in the picture */
Float32
GetLongestEdge( const CAssetSubMesh& subMesh, UInt32 triangle, const TMaterialTexture& texture )
{GUCEF_TRACE;

    const UInt32* const corners = &subMesh.m_indices[ (size_t) triangle * 3 ];
    const TFloatVector& uvs = subMesh.m_uvSets[ texture.GetUvSet() ];
    Float32 longest = 0.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        const size_t a = corners[ c ];
        const size_t b = corners[ ( c + 1 ) % 3 ];
        const Float32 du = ( uvs[ b * 2 ] - uvs[ a * 2 ] ) * (Float32) texture.GetMissed()->GetWidthInPixels();
        const Float32 dv = ( uvs[ b * 2 + 1 ] - uvs[ a * 2 + 1 ] ) * (Float32) texture.GetMissed()->GetHeightInPixels();
        longest = std::max( longest, sqrtf( du * du + dv * dv ) );
    }
    return longest;
}

/*-------------------------------------------------------------------------*/

UInt32
GetPieces( Float32 longestEdge, UInt32 texelsPerPiece )
{GUCEF_TRACE;

    return std::max( 1u, (UInt32) ceilf( longestEdge / (Float32) texelsPerPiece ) );
}

/*-------------------------------------------------------------------------*/

/** The largest value of the grey picture within half a piece of the place */
Float32
ReadMissed( const IMAGE::CPixelMap& picture, Float32 u, Float32 v, UInt32 texelsPerPiece )
{GUCEF_TRACE;

    const Int32 width = (Int32) picture.GetWidthInPixels();
    const Int32 height = (Int32) picture.GetHeightInPixels();
    const UInt32 channels = picture.GetNumberOfChannelsPerPixel();
    const Int32 middleX = (Int32) floorf( u * (Float32) width );
    const Int32 middleY = (Int32) floorf( v * (Float32) height );
    const Int32 reach = (Int32) texelsPerPiece / 2;
    const UInt8* const pixels = static_cast< const UInt8* >( picture.GetDataPtr() );
    UInt8 largest = 0;
    for ( Int32 y=std::max( 0, middleY - reach ); y<=std::min( height - 1, middleY + reach ); ++y )
        for ( Int32 x=std::max( 0, middleX - reach ); x<=std::min( width - 1, middleX + reach ); ++x )
            largest = std::max( largest, pixels[ ( (size_t) y * (size_t) width + (size_t) x ) * channels ] );
    return (Float32) largest / 255.0f;
}

/*-------------------------------------------------------------------------*/

bool
HasMissed( const CAssetSubMesh& subMesh, const TMaterialTexture& texture )
{GUCEF_TRACE;

    return texture.GetMissed() && GUCEF_NULL != texture.GetMissed()->GetDataPtr() && HasUvs( subMesh, texture.GetUvSet() );
}

/*-------------------------------------------------------------------------*/

/** Paints the triangle in pieces of the size of some texels; the part of its corners that missed */
Float32
PaintMissed( CPaintedSubMesh& painted, const CAssetSubMesh& subMesh, UInt32 triangle, const TMaterialTexture& texture, UInt32 texelsPerPiece )
{GUCEF_TRACE;

    const UInt32* const corners = &subMesh.m_indices[ (size_t) triangle * 3 ];
    const TFloatVector& uvs = subMesh.m_uvSets[ texture.GetUvSet() ];
    const UInt32 pieces = GetPieces( GetLongestEdge( subMesh, triangle, texture ), texelsPerPiece );
    const TVector faceNormal = painted.GetFaceNormal( triangle );
    const Float32 step = 1.0f / (Float32) pieces;
    Float32 missed = 0.0f;
    UInt32 count = 0;
    for ( UInt32 i=0; i<pieces; ++i )
        for ( UInt32 j=0; j<pieces - i; ++j )
            for ( UInt32 half=0; half<( i + j + 1 < pieces ? 2u : 1u ); ++half )
            {
                // the piece at ( i, j ), and the one that fills the gap behind it
                const UInt32 places[ 2 ][ 3 ][ 2 ] = { { { i, j }, { i + 1, j }, { i, j + 1 } }, { { i + 1, j }, { i + 1, j + 1 }, { i, j + 1 } } };
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float32 weights[ 3 ] = { 1.0f - (Float32) ( places[ half ][ c ][ 0 ] + places[ half ][ c ][ 1 ] ) * step, (Float32) places[ half ][ c ][ 0 ] * step, (Float32) places[ half ][ c ][ 1 ] * step };
                    Float32 u = 0.0f;
                    Float32 v = 0.0f;
                    for ( UInt32 k=0; k<3; ++k )
                    {
                        u += uvs[ (size_t) corners[ k ] * 2 ] * weights[ k ];
                        v += uvs[ (size_t) corners[ k ] * 2 + 1 ] * weights[ k ];
                    }
                    const Float32 value = ReadMissed( *texture.GetMissed(), u, v, texelsPerPiece );
                    Float32 colour[ 3 ];
                    for ( UInt32 k=0; k<3; ++k )
                        colour[ k ] = HitColour[ k ] + ( MissedColour[ k ] - HitColour[ k ] ) * value;
                    painted.AddCorner( corners, weights, faceNormal, colour );
                    missed += value;
                    ++count;
                }
            }
    return missed / (Float32) count;
}

/*-------------------------------------------------------------------------*/

/** The texels per piece that keep the painted triangles within their limit */
UInt32
GetTexelsPerPiece( const CAssetScene& scene, const TMaterialTextureVector& textures )
{GUCEF_TRACE;

    for ( UInt32 texels=2; texels<1024; texels*=2 )
    {
        UInt64 triangles = 0;
        for ( size_t n=0; n<scene.m_nodes.size() && triangles<=CSurfacePainter::MaxPaintedTriangles; ++n )
        {
            const ASSETCONVERTER::CAssetMesh* mesh = GetMeshOfNode( scene, n );
            for ( size_t s=0; GUCEF_NULL != mesh && s<mesh->subMeshes.size(); ++s )
            {
                const CAssetSubMesh& subMesh = mesh->subMeshes[ s ];
                const TMaterialTexture& texture = GetTexture( textures, subMesh );
                if ( !IsUsable( subMesh ) || !HasMissed( subMesh, texture ) )
                    continue;
                for ( UInt32 t=0; t<subMesh.GetTriangleCount(); ++t )
                {
                    const UInt64 pieces = GetPieces( GetLongestEdge( subMesh, t, texture ), texels );
                    triangles += pieces * pieces;
                }
            }
        }
        if ( triangles <= CSurfacePainter::MaxPaintedTriangles )
            return texels;
    }
    return 1024;
}

} // namespace

/*-------------------------------------------------------------------------*/

CSurfacePainter::CMaterialTexture::CMaterialTexture( void )
    : m_width( 0 )
    , m_height( 0 )
    , m_uvSet( 0 )
    , m_missed()
{GUCEF_TRACE;

    SetTiling( 1.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

CSurfacePainter::CMaterialTexture::CMaterialTexture( UInt32 width, UInt32 height, UInt32 uvSet )
    : m_width( width )
    , m_height( height )
    , m_uvSet( uvSet )
    , m_missed()
{GUCEF_TRACE;

    SetTiling( 1.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

CSurfacePainter::CInput::CInput( void )
    : textures()
    , wantedDensity( 0.0f )
    , parts()
    , hasPickedPart( false )
    , pickedPart()
    , isLinear( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfacePainter::CFacts::CFacts( void )
    : triangles( 0 )
    , medianDensity( 0.0f )
    , lowDensity( 0.0f )
    , highDensity( 0.0f )
    , usedDensity( 0.0f )
    , islands( 0 )
    , missedPart( -1.0f )
    , leastImportance( CModelPartImportance::DefaultImportance )
    , mostImportance( CModelPartImportance::DefaultImportance )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CSurfacePainter::GetViewName( EView view )
{GUCEF_TRACE;

    return (Int32) view >= 0 && view < VIEW_COUNT ? ViewNames[ view ] : "";
}

/*-------------------------------------------------------------------------*/

bool
CSurfacePainter::StringToView( const CORE::CString& text, EView& view )
{GUCEF_TRACE;

    for ( UInt32 v=0; v<(UInt32) VIEW_COUNT; ++v )
        if ( text.Equals( ViewNames[ v ], false ) )
        {
            view = (EView) v;
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSurfacePainter::GetDensityColour( Float32 density, Float32 wantedDensity, Float32 colour[ 3 ] )
{GUCEF_TRACE;

    if ( !( density > 0.0f ) || !( wantedDensity > 0.0f ) )
    {
        for ( UInt32 c=0; c<3; ++c )
            colour[ c ] = HitColour[ c ];
        return;
    }
    // -2 is a quarter, 2 four times as much; the heat colours are green at a third
    const Float32 steps = std::min( 2.0f, std::max( -2.0f, logf( density / wantedDensity ) / logf( 2.0f ) ) );
    CIStageSkinWeightDisplay::GetHeatColour( steps < 0.0f ? ( steps + 2.0f ) / 6.0f : ( 1.0f + steps ) / 3.0f, colour[ 0 ], colour[ 1 ], colour[ 2 ] );
}

/*-------------------------------------------------------------------------*/

void
CSurfacePainter::GetImportanceColour( Float32 importance, Float32 colour[ 3 ] )
{GUCEF_TRACE;

    const Float32 heat = importance < CModelPartImportance::DefaultImportance ? importance / 3.0f
                                                                              : ( 1.0f + 2.0f * ( importance - CModelPartImportance::DefaultImportance ) / ( CModelPartImportance::CPart::MaxImportance - CModelPartImportance::DefaultImportance ) ) / 3.0f;
    CIStageSkinWeightDisplay::GetHeatColour( heat, colour[ 0 ], colour[ 1 ], colour[ 2 ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CSurfacePainter::FindIslands( const CAssetSubMesh& subMesh, UInt32 uvSet, TUInt32Vector& islandOfTriangle )
{GUCEF_TRACE;

    const UInt32 count = subMesh.GetTriangleCount();
    islandOfTriangle.assign( count, 0 );
    if ( 0 == count || !IsUsable( subMesh ) || !HasUvs( subMesh, uvSet ) )
        return 0;
    // vertices at the same place with the same texture coordinates are one
    const CCornerOrder order( subMesh, subMesh.m_uvSets[ uvSet ] );
    TUInt32Vector vertices( subMesh.GetVertexCount() );
    for ( UInt32 v=0; v<(UInt32) vertices.size(); ++v )
        vertices[ v ] = v;
    std::sort( vertices.begin(), vertices.end(), order );
    TUInt32Vector placeOfVertex( vertices.size(), 0 );
    for ( size_t v=1; v<vertices.size(); ++v )
        placeOfVertex[ vertices[ v ] ] = placeOfVertex[ vertices[ v - 1 ] ] + ( 0 != order.Compare( vertices[ v - 1 ], vertices[ v ] ) ? 1 : 0 );

    GUCEF::vector< CEdge > edges;
    edges.reserve( subMesh.m_indices.size() );
    for ( UInt32 t=0; t<count; ++t )
        for ( UInt32 c=0; c<3; ++c )
            edges.push_back( CEdge( placeOfVertex[ subMesh.m_indices[ (size_t) t * 3 + c ] ], placeOfVertex[ subMesh.m_indices[ (size_t) t * 3 + ( c + 1 ) % 3 ] ], t ) );
    std::sort( edges.begin(), edges.end() );
    CGroups groups( count );
    for ( size_t e=1; e<edges.size(); ++e )
        if ( edges[ e ].IsSamePlace( edges[ e - 1 ] ) )
            groups.Join( edges[ e ].GetTriangle(), edges[ e - 1 ].GetTriangle() );

    // the first triangle of an island comes first, so it has the number already
    UInt32 islands = 0;
    for ( UInt32 t=0; t<count; ++t )
    {
        const UInt32 first = groups.Find( t );
        islandOfTriangle[ t ] = first == t ? islands++ : islandOfTriangle[ first ];
    }
    return islands;
}

/*-------------------------------------------------------------------------*/

void
CSurfacePainter::ReadTextures( const CAssetScene& scene, TMaterialTextureVector& textures )
{GUCEF_TRACE;

    textures.assign( scene.m_materials.size(), CMaterialTexture() );
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        // each material once, without the other submeshes: one that cannot be read does not count for the others
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = scene.m_meshes[ m ].subMeshes[ s ];
            if ( subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= textures.size() || textures[ subMesh.m_materialIndex ].GetWidth() > 0 || !IsUsable( subMesh ) )
                continue;
            const ASSETCONVERTER::CAssetMaterial& material = scene.m_materials[ subMesh.m_materialIndex ];
            if ( !material.m_baseColorTexture.IsUsed() && !material.m_normalTexture.IsUsed() && !material.m_metallicRoughnessTexture.IsUsed() )
                continue;
            ASSETCONVERTER::CAssetMesh mesh;
            mesh.subMeshes.push_back( CAssetSubMesh() );
            TUInt32Vector first( 1, 0 );
            subMesh.ExtractTriangles( first, mesh.subMeshes[ 0 ] );
            // the colour counts; a material without one is as fine as its other textures
            const UInt32 maps = material.m_baseColorTexture.IsUsed() ? ASSETCONVERTER::CMaterialSurfaceSampler::MAP_COLOUR
                              : ( material.m_normalTexture.IsUsed() ? ASSETCONVERTER::CMaterialSurfaceSampler::MAP_NORMAL : ASSETCONVERTER::CMaterialSurfaceSampler::MAP_ROUGHNESS_METALNESS );
            ASSETCONVERTER::CMaterialSurfaceSampler sampler;
            sampler.SetUsesMipmaps( false );
            ASSETCONVERTER::CConversionReport report;
            report.SelectAsset( scene.m_name );
            CORE::CString problem;
            if ( !sampler.SetMesh( scene, mesh, report, problem, maps ) || 0 == sampler.GetSurfaceCount() )
                continue;
            const ASSETCONVERTER::CMaterialSurfaceSampler::CSurface& surface = sampler.GetSurface( 0 );
            const ASSETCONVERTER::CMaterialSurfaceSampler::CMap& map = ASSETCONVERTER::CMaterialSurfaceSampler::MAP_COLOUR == maps ? surface.baseColour
                              : ( ASSETCONVERTER::CMaterialSurfaceSampler::MAP_NORMAL == maps ? surface.normal : surface.metallicRoughness );
            UInt32 width = 0;
            UInt32 height = 0;
            if ( !sampler.GetPictureSize( map.picture, width, height ) )
                continue;
            CMaterialTexture texture( width, height, map.uvSet );
            if ( map.hasTransform )
                texture.SetTiling( 0.0f == map.tiling[ 0 ] ? 1.0f : map.tiling[ 0 ], 0.0f == map.tiling[ 1 ] ? 1.0f : map.tiling[ 1 ] );
            textures[ subMesh.m_materialIndex ] = texture;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSurfacePainter::MeasureDensity( const CAssetScene& scene, const TMaterialTextureVector& textures, CFacts& facts )
{GUCEF_TRACE;

    TDensityVector densities;
    TFloatVector areas;
    TFloatVector ofTriangles;
    Float64 wholeArea = 0.0;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const ASSETCONVERTER::CAssetMesh* mesh = GetMeshOfNode( scene, n );
        for ( size_t s=0; GUCEF_NULL != mesh && s<mesh->subMeshes.size(); ++s )
        {
            if ( !IsUsable( mesh->subMeshes[ s ] ) )
                continue;
            MeasureTriangles( scene, (UInt32) n, mesh->subMeshes[ s ], GetTexture( textures, mesh->subMeshes[ s ] ), areas, ofTriangles );
            for ( size_t t=0; t<areas.size(); ++t )
                if ( ofTriangles[ t ] > 0.0f )
                {
                    densities.push_back( CDensityOfArea( ofTriangles[ t ], areas[ t ] ) );
                    wholeArea += areas[ t ];
                }
        }
    }
    std::sort( densities.begin(), densities.end() );
    facts.medianDensity = GetDensityBelow( densities, wholeArea, 0.5 );
    facts.lowDensity = GetDensityBelow( densities, wholeArea, 0.05 );
    facts.highDensity = GetDensityBelow( densities, wholeArea, 0.95 );
}

/*-------------------------------------------------------------------------*/

bool
CSurfacePainter::Paint( const CAssetScene& scene, EView view, const CInput& input, CAssetScene& painted, CFacts& facts, CORE::CString& problem )
{GUCEF_TRACE;

    facts = CFacts();
    if ( VIEW_SHADED == view || (Int32) view < 0 || view >= VIEW_COUNT )
    {
        problem = "This view is not painted";
        return false;
    }
    if ( VIEW_DENSITY == view )
    {
        MeasureDensity( scene, input.textures, facts );
        facts.usedDensity = input.wantedDensity > 0.0f ? input.wantedDensity : facts.medianDensity;
        if ( !( facts.medianDensity > 0.0f ) )
        {
            problem = "No material of the model has a texture that can be read";
            return false;
        }
    }

    // the nodes with their skins; nothing else of the scene is drawn
    painted = CAssetScene();
    painted.m_name = scene.m_name;
    painted.m_coordinateSystem = scene.m_coordinateSystem;
    painted.m_nodes = scene.m_nodes;
    painted.m_rootNodes = scene.m_rootNodes;
    painted.m_skins = scene.m_skins;
    ASSETCONVERTER::CAssetMaterial material;
    material.m_name = "surface_view";
    material.m_unlit = true;
    material.m_doubleSided = true;
    painted.m_materials.push_back( material );

    const UInt32 texelsPerPiece = VIEW_MISSED == view ? GetTexelsPerPiece( scene, input.textures ) : 0;
    Float64 missedArea = 0.0;
    Float64 bakedArea = 0.0;
    bool isFirst = true;
    TFloatVector areas;
    TFloatVector densities;
    TFloatVector importance;
    TUInt32Vector islands;
    GUCEF::vector< bool > isInPart;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        ASSETCONVERTER::CAssetNode& node = painted.m_nodes[ n ];
        node.mesh = -1;
        node.lodGroup = -1;
        node.light = -1;
        node.camera = -1;
        node.particleSystem = -1;
        node.gasSimulation = -1;
        node.terrain = -1;
        node.decal = -1;
        node.colliders.clear();
        node.prefabInstance.Clear();
        node.morphWeights.clear();
        const ASSETCONVERTER::CAssetMesh* mesh = GetMeshOfNode( scene, n );
        if ( GUCEF_NULL == mesh )
            continue;
        // a mesh per node: what its parts are, and its size in the scene, can differ between the nodes that show it
        ASSETCONVERTER::CAssetMesh made;
        made.name = mesh->name;
        for ( UInt32 s=0; s<(UInt32) mesh->subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = mesh->subMeshes[ s ];
            if ( !IsUsable( subMesh ) )
                continue;
            const CMaterialTexture& texture = GetTexture( input.textures, subMesh );
            CPaintedSubMesh result( subMesh, GetPlace( scene, (UInt32) n, subMesh ), input.isLinear );
            const UInt32 count = subMesh.GetTriangleCount();
            const bool isBaked = VIEW_MISSED == view && HasMissed( subMesh, texture );
            facts.triangles += count;
            if ( VIEW_DENSITY == view || isBaked )
                MeasureTriangles( scene, (UInt32) n, subMesh, texture, areas, densities );
            if ( VIEW_ISLANDS == view )
            {
                const UInt32 before = facts.islands;
                facts.islands += FindIslands( subMesh, texture.GetUvSet(), islands );
                for ( size_t t=0; t<islands.size(); ++t )
                    islands[ t ] += before;
            }
            if ( VIEW_IMPORTANCE == view )
            {
                CModelPartImportance::GetVertexImportance( scene, (UInt32) n, s, input.parts, importance );
                if ( input.hasPickedPart )
                    CModelPartImportance::GetVerticesOfPart( scene, (UInt32) n, s, input.pickedPart.m_kind, input.pickedPart.m_name, isInPart );
            }
            for ( UInt32 t=0; t<count; ++t )
            {
                Float32 colour[ 3 ] = { UnknownColour[ 0 ], UnknownColour[ 1 ], UnknownColour[ 2 ] };
                if ( isBaked )
                {
                    missedArea += (Float64) PaintMissed( result, subMesh, t, texture, texelsPerPiece ) * areas[ t ];
                    bakedArea += areas[ t ];
                    continue;
                }
                if ( VIEW_IMPORTANCE == view )
                {
                    Float32 colours[ 3 ][ 3 ];
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        const UInt32 vertex = subMesh.m_indices[ (size_t) t * 3 + c ];
                        const Float32 value = importance[ vertex ];
                        facts.leastImportance = isFirst ? value : std::min( facts.leastImportance, value );
                        facts.mostImportance = isFirst ? value : std::max( facts.mostImportance, value );
                        isFirst = false;
                        GetImportanceColour( value, colours[ c ] );
                        for ( UInt32 k=0; k<3 && input.hasPickedPart && !isInPart[ vertex ]; ++k )
                            colours[ c ][ k ] *= 0.35f;
                    }
                    result.AddTriangle( t, colours );
                    continue;
                }
                if ( VIEW_DENSITY == view )
                    GetDensityColour( densities[ t ], facts.usedDensity, colour );
                else
                if ( VIEW_ISLANDS == view && HasUvs( subMesh, texture.GetUvSet() ) )
                    CIStageSkinWeightDisplay::GetBoneColour( islands[ t ], colour[ 0 ], colour[ 1 ], colour[ 2 ] );
                result.AddTriangle( t, colour );
            }
            made.subMeshes.push_back( result.GetMade() );
        }
        if ( made.subMeshes.empty() )
            continue;
        node.mesh = (Int32) painted.m_meshes.size();
        painted.m_meshes.push_back( made );
    }
    if ( bakedArea > 0.0 )
        facts.missedPart = (Float32) ( missedArea / bakedArea );
    if ( painted.m_meshes.empty() )
    {
        problem = "The model has no geometry";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
