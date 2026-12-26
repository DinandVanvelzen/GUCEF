/*
 *  AssetConverterLib: the triangles of a mesh that no view shows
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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#include "AssetConverterLib_CIPieceProcessor.h"
#define ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIPIECEPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CMESHVIEWSET_H
#include "AssetConverterLib_CMeshViewSet.h"
#define ASSETCONVERTERLIB_CMESHVIEWSET_H
#endif /* ASSETCONVERTERLIB_CMESHVIEWSET_H ? */

#ifndef ASSETCONVERTERLIB_CPIECEWORK_H
#include "AssetConverterLib_CPieceWork.h"
#define ASSETCONVERTERLIB_CPIECEWORK_H
#endif /* ASSETCONVERTERLIB_CPIECEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#include "AssetConverterLib_CSurfaceTransferShape.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H ? */

#include "AssetConverterLib_CHiddenTriangleFinder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CMeshViewSet::TVector3 TVector3;

const UInt32 TrianglesPerPiece = 64;

/** A step past a surface, as a part of the largest side of the mesh */
const Float32 SkinPart = 1.0e-5f;

/** The surfaces that hide nothing that a ray passes at most; behind more of them a triangle counts as seen */
const UInt32 MaxLayers = 32;

/** A triangle with a side longer than this part of the largest side of the mesh is looked at in more points */
const Float32 LongSide = 1.0f / 16.0f;
const UInt32 MostParts = 8;

/** Points of a triangle, as the weights of its second and third corner: the middle, near the corners and near the sides */
const Float32 Points[ 7 ][ 2 ] = { { 0.3333333f, 0.3333333f }, { 0.05f, 0.05f }, { 0.9f, 0.05f }, { 0.05f, 0.9f }, { 0.475f, 0.05f }, { 0.05f, 0.475f }, { 0.475f, 0.475f } };

/** The pixels along a side of a depth picture at most and at least, and those of all pictures together at most */
const UInt32 LargestPicture = 1024;
const UInt32 SmallestPicture = 256;
const UInt32 MostPixels = 32u * 1024u * 1024u;

/**
 *  How near the surface that hides what is behind it is to an eye in a direction, for the whole shape. A point that is behind the farthest of the
 *  pixels around it needs no ray, which is most of what a shape has inside. A gap in the surface that is smaller than a pixel is not seen.
 */
class CDepthPicture
{
    public:

    CDepthPicture( void )
        : m_direction()
        , m_across()
        , m_up()
        , m_left( 0.0f )
        , m_low( 0.0f )
        , m_scale( 0.0f )
        , m_side( 0 )
        , m_depths()
    {GUCEF_TRACE;
    }

    void Draw( const CSurfaceTransferShape& shape, const TVector3& direction, const CHiddenTriangleFinder::TBoolVector& isTwoSided, const CHiddenTriangleFinder::TBoolVector& isBlocker, UInt32 side )
    {GUCEF_TRACE;

        m_direction = direction;
        const TVector3 other = fabsf( direction.x ) < 0.6f ? TVector3( 1.0f, 0.0f, 0.0f ) : TVector3( 0.0f, 1.0f, 0.0f );
        m_across = other.Cross( direction );
        m_across.TryNormalize( m_across, 1.0e-12f );
        m_up = direction.Cross( m_across );
        Float32 right = -GUCEF_FLOAT32MAX, high = -GUCEF_FLOAT32MAX;
        m_left = m_low = GUCEF_FLOAT32MAX;
        for ( UInt32 t=0; t<shape.GetTriangleCount(); ++t )
            for ( UInt32 c=0; c<3; ++c )
            {
                const TVector3 corner = shape.GetCorner( t, c );
                const Float32 x = corner.Dot( m_across ), y = corner.Dot( m_up );
                m_left = std::min( m_left, x );
                right = std::max( right, x );
                m_low = std::min( m_low, y );
                high = std::max( high, y );
            }
        const Float32 size = std::max( right - m_left, high - m_low );
        m_side = size > 0.0f && size < GUCEF_FLOAT32MAX ? side : 0;
        if ( 0 == m_side )
            return;
        m_scale = (Float32) side / size;

        GUCEF::vector< Float32 > nearest( (size_t) side * side, -GUCEF_FLOAT32MAX );
        for ( UInt32 t=0; t<shape.GetTriangleCount(); ++t )
        {
            const UInt32 subMesh = shape.GetOrigin( t ).subMesh;
            if ( isBlocker[ subMesh ] && ( isTwoSided[ subMesh ] || shape.GetFaceNormal( t ).Dot( direction ) > 0.0f ) )
                DrawTriangle( shape, t, nearest );
        }
        // the farthest of the pixels around each one, first along the rows and then along the columns; nothing is around the picture
        GUCEF::vector< Float32 > rows( nearest.size(), -GUCEF_FLOAT32MAX );
        for ( UInt32 y=0; y<side; ++y )
            for ( UInt32 x=1; x+1<side; ++x )
            {
                const Float32* const at = &nearest[ (size_t) y*side + x ];
                rows[ (size_t) y*side + x ] = std::min( at[ -1 ], std::min( at[ 0 ], at[ 1 ] ) );
            }
        m_depths.assign( nearest.size(), -GUCEF_FLOAT32MAX );
        for ( UInt32 y=1; y+1<side; ++y )
            for ( UInt32 x=1; x+1<side; ++x )
            {
                const size_t at = (size_t) y*side + x;
                m_depths[ at ] = std::min( rows[ at-side ], std::min( rows[ at ], rows[ at+side ] ) );
            }
    }

    /** Whether the point is behind the surface by more than a distance */
    bool IsBehind( const TVector3& point, Float32 distance ) const
    {GUCEF_TRACE;

        const Float32 x = ( point.Dot( m_across ) - m_left ) * m_scale, y = ( point.Dot( m_up ) - m_low ) * m_scale;
        if ( 0 == m_side || !( x >= 0.0f && y >= 0.0f && x < (Float32) m_side && y < (Float32) m_side ) )
            return false;
        return point.Dot( m_direction ) + distance < m_depths[ (size_t) y * m_side + (size_t) x ];
    }

    private:

    void DrawTriangle( const CSurfaceTransferShape& shape, UInt32 triangle, GUCEF::vector< Float32 >& nearest ) const
    {GUCEF_TRACE;

        Float32 x[ 3 ], y[ 3 ], z[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            const TVector3 corner = shape.GetCorner( triangle, c );
            x[ c ] = ( corner.Dot( m_across ) - m_left ) * m_scale - 0.5f;
            y[ c ] = ( corner.Dot( m_up ) - m_low ) * m_scale - 0.5f;
            z[ c ] = corner.Dot( m_direction );
        }
        const Float32 area = ( x[ 1 ]-x[ 0 ] ) * ( y[ 2 ]-y[ 0 ] ) - ( x[ 2 ]-x[ 0 ] ) * ( y[ 1 ]-y[ 0 ] );
        if ( !( fabsf( area ) > 1.0e-12f ) )
            return;
        const Float32 most = (Float32) m_side - 1.0f;
        const Int32 firstRow = (Int32) std::max( 0.0f, ceilf( std::min( y[ 0 ], std::min( y[ 1 ], y[ 2 ] ) ) ) ), lastRow = (Int32) std::min( most, floorf( std::max( y[ 0 ], std::max( y[ 1 ], y[ 2 ] ) ) ) );
        const Int32 firstColumn = (Int32) std::max( 0.0f, ceilf( std::min( x[ 0 ], std::min( x[ 1 ], x[ 2 ] ) ) ) ), lastColumn = (Int32) std::min( most, floorf( std::max( x[ 0 ], std::max( x[ 1 ], x[ 2 ] ) ) ) );
        const Float32 inverse = 1.0f / area;
        for ( Int32 row=firstRow; row<=lastRow; ++row )
            for ( Int32 column=firstColumn; column<=lastColumn; ++column )
            {
                const Float32 dx = (Float32) column - x[ 0 ], dy = (Float32) row - y[ 0 ];
                const Float32 b = ( dx * ( y[ 2 ]-y[ 0 ] ) - ( x[ 2 ]-x[ 0 ] ) * dy ) * inverse, c = ( ( x[ 1 ]-x[ 0 ] ) * dy - dx * ( y[ 1 ]-y[ 0 ] ) ) * inverse;
                if ( b < 0.0f || c < 0.0f || b + c > 1.0f )
                    continue;
                Float32& depth = nearest[ (size_t) row * m_side + (size_t) column ];
                depth = std::max( depth, z[ 0 ] + b * ( z[ 1 ]-z[ 0 ] ) + c * ( z[ 2 ]-z[ 0 ] ) );
            }
    }

    TVector3 m_direction;
    TVector3 m_across;
    TVector3 m_up;
    Float32 m_left;
    Float32 m_low;
    Float32 m_scale;                        /**< pixels per unit */
    UInt32 m_side;                          /**< 0 without a picture */
    GUCEF::vector< Float32 > m_depths;
};
typedef GUCEF::vector< CDepthPicture > TDepthPictureVector;

/** Draws the depth pictures of all directions */
class CDepthWork : public CIPieceProcessor
{
    public:

    CDepthWork( const CSurfaceTransferShape& shape, const CMeshViewSet::TVector3Vector& directions, const CHiddenTriangleFinder::TBoolVector& isTwoSided, const CHiddenTriangleFinder::TBoolVector& isBlocker, TDepthPictureVector& pictures )
        : CIPieceProcessor()
        , m_shape( shape )
        , m_directions( directions )
        , m_isTwoSided( isTwoSided )
        , m_isBlocker( isBlocker )
        , m_pictures( pictures )
        , m_side( LargestPicture )
    {GUCEF_TRACE;

        while ( m_side > SmallestPicture && (Float64) m_side * m_side * directions.size() > (Float64) MostPixels )
            m_side /= 2;
        m_pictures.resize( directions.size() );
    }

    virtual ~CDepthWork() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool ProcessPiece( UInt32 index ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_pictures[ index ].Draw( m_shape, m_directions[ index ], m_isTwoSided, m_isBlocker, m_side );
        return true;
    }

    private:

    CDepthWork( const CDepthWork& src );              /**< not implemented */
    CDepthWork& operator=( const CDepthWork& src );   /**< not implemented */

    const CSurfaceTransferShape& m_shape;
    const CMeshViewSet::TVector3Vector& m_directions;
    const CHiddenTriangleFinder::TBoolVector& m_isTwoSided;     /**< per submesh */
    const CHiddenTriangleFinder::TBoolVector& m_isBlocker;      /**< per submesh */
    TDepthPictureVector& m_pictures;                            /**< per direction */
    UInt32 m_side;
};

/** Looks at the triangles of one pose that no earlier pose showed */
class CViewWork : public CIPieceProcessor
{
    public:

    CViewWork( const CSurfaceTransferShape& shape, const CMeshViewSet::TVector3Vector& directions, const TDepthPictureVector& pictures, const CHiddenTriangleFinder::TBoolVector& isTwoSided, const CHiddenTriangleFinder::TBoolVector& isBlocker, GUCEF::vector< UInt8 >& isSeen )
        : CIPieceProcessor()
        , m_shape( shape )
        , m_directions( directions )
        , m_pictures( pictures )
        , m_isTwoSided( isTwoSided )
        , m_isBlocker( isBlocker )
        , m_isSeen( isSeen )
        , m_skin( SkinPart * shape.GetLargestSide() )
    {GUCEF_TRACE;
    }

    virtual ~CViewWork() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    UInt32 GetPieceCount( void ) const
    {GUCEF_TRACE;

        return ( m_shape.GetTriangleCount() + TrianglesPerPiece - 1 ) / TrianglesPerPiece;
    }

    virtual bool ProcessPiece( UInt32 index ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const UInt32 end = std::min( ( index + 1 ) * TrianglesPerPiece, m_shape.GetTriangleCount() );
        for ( UInt32 t=index * TrianglesPerPiece; t<end; ++t )
            if ( 0 == m_isSeen[ t ] && IsSeen( t ) )
                m_isSeen[ t ] = 1;
        return true;
    }

    private:

    CViewWork( const CViewWork& src );              /**< not implemented */
    CViewWork& operator=( const CViewWork& src );   /**< not implemented */

    bool IsSeen( UInt32 triangle ) const
    {GUCEF_TRACE;

        const TVector3& normal = m_shape.GetFaceNormal( triangle );
        if ( !( normal.Dot( normal ) > 0.5f ) )
            return true;    // without an area it has no side: it is not for this to judge
        for ( UInt32 p=0; p<7; ++p )
            if ( IsPointSeen( triangle, normal, Points[ p ][ 0 ], Points[ p ][ 1 ] ) )
                return true;
        Float32 longest = 0.0f;
        for ( UInt32 c=0; c<3; ++c )
            longest = std::max( longest, ( m_shape.GetCorner( triangle, c ) - m_shape.GetCorner( triangle, ( c + 1 ) % 3 ) ).GetLength() );
        const UInt32 parts = std::min( MostParts, (UInt32) ceilf( longest / ( LongSide * m_shape.GetLargestSide() ) ) );
        for ( UInt32 i=0; i<parts && parts > 1; ++i )
            for ( UInt32 j=0; i+j<parts; ++j )
            {
                const Float32 size = 1.0f / (Float32) parts;
                if ( IsPointSeen( triangle, normal, ( (Float32) i + 0.3333333f ) * size, ( (Float32) j + 0.3333333f ) * size ) ||
                     ( i + j + 1 < parts && IsPointSeen( triangle, normal, ( (Float32) i + 0.6666667f ) * size, ( (Float32) j + 0.6666667f ) * size ) ) )
                    return true;
            }
        return false;
    }

    bool IsPointSeen( UInt32 triangle, const TVector3& normal, Float32 u, Float32 v ) const
    {GUCEF_TRACE;

        const TVector3 point = m_shape.GetPoint( triangle, u, v );
        const bool isTwoSided = m_isTwoSided[ m_shape.GetOrigin( triangle ).subMesh ];
        for ( size_t d=0; d<m_directions.size(); ++d )
        {
            const Float32 facing = normal.Dot( m_directions[ d ] );
            if ( 0.0f == facing || m_pictures[ d ].IsBehind( point, 2.0f * m_skin ) )
                continue;
            const TVector3 from = facing > 0.0f ? point + normal * m_skin : point - normal * m_skin;
            // from the back of a one sided triangle only light counts, which every opaque triangle stops
            if ( IsFree( from, m_directions[ d ], facing > 0.0f || isTwoSided ) )
                return true;
        }
        return false;
    }

    /** Whether nothing hides the point from the direction */
    bool IsFree( TVector3 from, const TVector3& direction, bool isForEye ) const
    {GUCEF_TRACE;

        const Float32 length = 4.0f * m_shape.GetLargestSide();
        for ( UInt32 layer=0; layer<MaxLayers; ++layer )
        {
            CSurfaceTransferShape::TBvh::TRayHit hit;
            if ( !m_shape.RayCast( from, direction, length, hit ) )
                return true;
            const UInt32 subMesh = m_shape.GetOrigin( (UInt32) hit.featureIndex ).subMesh;
            const bool isFront = 0 != ( hit.flags & GEOMETRY::RAYHIT_BACKFACE );    // the ray comes out of it
            if ( m_isBlocker[ subMesh ] && ( isFront || !isForEye || m_isTwoSided[ subMesh ] ) )
                return false;
            from += direction * ( hit.distance + m_skin );
        }
        return true;
    }

    const CSurfaceTransferShape& m_shape;
    const CMeshViewSet::TVector3Vector& m_directions;
    const TDepthPictureVector& m_pictures;                      /**< per direction */
    const CHiddenTriangleFinder::TBoolVector& m_isTwoSided;     /**< per submesh */
    const CHiddenTriangleFinder::TBoolVector& m_isBlocker;      /**< per submesh */
    GUCEF::vector< UInt8 >& m_isSeen;                           /**< per triangle of the shape; a byte each, as the pieces write at once */
    Float32 m_skin;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CHiddenTriangleFinder::Find( const CAssetScene& scene, UInt32 meshIndex, Float32 lowestElevation, TTrianglesVector& hidden, UInt32 threadCount )
{GUCEF_TRACE;

    hidden.clear();
    if ( meshIndex >= scene.m_meshes.size() )
        return 0;
    const CAssetMesh& mesh = scene.m_meshes[ meshIndex ];
    TBoolVector isTwoSided, isBlocker;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        hidden.push_back( TBoolVector( subMesh.GetTriangleCount(), false ) );
        const bool hasMaterial = subMesh.m_materialIndex >= 0 && (size_t) subMesh.m_materialIndex < scene.m_materials.size();
        const CAssetMaterial material( hasMaterial ? scene.m_materials[ (size_t) subMesh.m_materialIndex ] : CAssetMaterial() );
        isTwoSided.push_back( material.m_doubleSided );
        isBlocker.push_back( ALPHAMODE_OPAQUE == material.m_alphaMode && CAssetMaterial::DOMAIN_SURFACE == material.m_domain && 0 == subMesh.m_hiddenBy );
    }

    CMeshViewSet views;
    if ( !views.Build( scene, meshIndex, lowestElevation ) )
        return 0;
    GUCEF::vector< UInt8 > isSeen;
    UInt32 count = 0;
    for ( UInt32 p=0; p<views.GetPoseCount(); ++p )
    {
        CSurfaceTransferShape shape;
        CORE::CString problem;
        const TBoolVector all;
        if ( !shape.Build( views.GetPose( p ), all, problem ) )
            return 0;
        if ( 0 == p )
            isSeen.assign( shape.GetTriangleCount(), 0 );
        if ( isSeen.size() != shape.GetTriangleCount() )
            return 0;
        TDepthPictureVector pictures;
        CDepthWork drawing( shape, views.GetDirections( p ), isTwoSided, isBlocker, pictures );
        if ( !CPieceWork( drawing, (UInt32) pictures.size() ).Run( threadCount ) )
            return 0;
        CViewWork work( shape, views.GetDirections( p ), pictures, isTwoSided, isBlocker, isSeen );
        if ( !CPieceWork( work, work.GetPieceCount() ).Run( threadCount ) )
            return 0;
        if ( p + 1 < views.GetPoseCount() )
            continue;
        const UInt32 seen = (UInt32) std::count( isSeen.begin(), isSeen.end(), (UInt8) 1 );
        if ( 0 == seen )
            return 0;
        for ( UInt32 t=0; t<shape.GetTriangleCount(); ++t )
            if ( 0 == isSeen[ t ] )
            {
                hidden[ shape.GetOrigin( t ).subMesh ][ shape.GetOrigin( t ).triangle ] = true;
                ++count;
            }
    }
    for ( size_t s=0; s<hidden.size(); ++s )
        if ( !hidden[ s ].empty() && std::find( hidden[ s ].begin(), hidden[ s ].end(), false ) == hidden[ s ].end() )
        {
            hidden[ s ][ 0 ] = false;
            --count;
        }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CHiddenTriangleFinder::CanRemove( const CAssetScene& scene, UInt32 meshIndex )
{GUCEF_TRACE;

    if ( meshIndex >= scene.m_meshes.size() )
        return false;
    const Int32 index = (Int32) meshIndex;
    const CAssetMesh& mesh = scene.m_meshes[ meshIndex ];
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        if ( mesh.subMeshes[ s ].IsSkinned() || !mesh.subMeshes[ s ].m_morphTargets.empty() )
            return false;

    GUCEF::vector< bool > isMoved( scene.m_nodes.size(), false );
    for ( size_t a=0; a<scene.m_animations.size(); ++a )
        for ( size_t c=0; c<scene.m_animations[ a ].channels.size(); ++c )
            if ( scene.m_animations[ a ].channels[ c ].targetNode < isMoved.size() )
                isMoved[ scene.m_animations[ a ].channels[ c ].targetNode ] = true;
    // clips of other files move the joints of a skeleton
    for ( size_t k=0; k<scene.m_skins.size(); ++k )
        for ( size_t j=0; j<scene.m_skins[ k ].joints.size(); ++j )
            if ( scene.m_skins[ k ].joints[ j ] < isMoved.size() )
                isMoved[ scene.m_skins[ k ].joints[ j ] ] = true;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        for ( size_t c=0; c<scene.m_nodes[ n ].colliders.size(); ++c )
            if ( index == scene.m_nodes[ n ].colliders[ c ].meshIndex )
                return false;
        if ( index != scene.m_nodes[ n ].mesh )
            continue;
        Int32 node = (Int32) n;
        for ( size_t step=0; node >= 0 && (size_t) node < scene.m_nodes.size() && step<scene.m_nodes.size(); ++step )
        {
            if ( isMoved[ (size_t) node ] )
                return false;
            node = scene.m_nodes[ (size_t) node ].parent;
        }
    }
    for ( size_t c=0; c<scene.m_cloths.size(); ++c )
        if ( index == scene.m_cloths[ c ].mesh )
            return false;
    for ( size_t g=0; g<scene.m_grooms.size(); ++g )
        if ( index == scene.m_grooms[ g ].bindMesh )
            return false;
    for ( size_t b=0; b<scene.m_instanceBatches.size(); ++b )
        if ( index == scene.m_instanceBatches[ b ].mesh )
            return false;
    for ( size_t p=0; p<scene.m_particleSystems.size(); ++p )
    {
        if ( index == scene.m_particleSystems[ p ].renderer.mesh || index == scene.m_particleSystems[ p ].shape.mesh )
            return false;
        for ( size_t e=0; e<scene.m_particleSystems[ p ].meshParticles.meshes.size(); ++e )
            if ( index == scene.m_particleSystems[ p ].meshParticles.meshes[ e ].mesh )
                return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CHiddenTriangleFinder::Remove( CAssetMesh& mesh, const TTrianglesVector& hidden )
{GUCEF_TRACE;

    for ( size_t s=0; s<mesh.subMeshes.size() && s<hidden.size(); ++s )
    {
        CAssetSubMesh::TUInt32Vector kept;
        const UInt32 count = mesh.subMeshes[ s ].GetTriangleCount();
        for ( UInt32 t=0; t<count; ++t )
            if ( t >= hidden[ s ].size() || !hidden[ s ][ t ] )
                kept.push_back( t );
        if ( kept.size() == count )
            continue;
        CAssetSubMesh rest;
        mesh.subMeshes[ s ].ExtractTriangles( kept, rest );
        mesh.subMeshes[ s ] = rest;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
