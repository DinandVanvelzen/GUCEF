/*
 *  AssetConverterLib: bakes the surface of a mesh into textures for another mesh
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
#include <string.h>

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_IMAGE_CCHANNELOPERATIONS_H
#include "gucefIMAGE_CChannelOperations.h"
#define GUCEF_IMAGE_CCHANNELOPERATIONS_H
#endif /* GUCEF_IMAGE_CCHANNELOPERATIONS_H ? */

#ifndef GUCEF_IMAGE_CNORMALVARIANCE_H
#include "gucefIMAGE_CNormalVariance.h"
#define GUCEF_IMAGE_CNORMALVARIANCE_H
#endif /* GUCEF_IMAGE_CNORMALVARIANCE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#include "AssetConverterLib_CIPieceProcessor.h"
#define ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIPIECEPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CPIECEWORK_H
#include "AssetConverterLib_CPieceWork.h"
#define ASSETCONVERTERLIB_CPIECEWORK_H
#endif /* ASSETCONVERTERLIB_CPIECEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERCAGE_H
#include "AssetConverterLib_CSurfaceTransferCage.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERCAGE_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERCAGE_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#include "AssetConverterLib_CSurfaceTransferShape.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSHAPE_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETUNER_H
#include "AssetConverterLib_CSurfaceTuner.h"
#define ASSETCONVERTERLIB_CSURFACETUNER_H
#endif /* ASSETCONVERTERLIB_CSURFACETUNER_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "AssetConverterLib_CSurfaceTransferBaker.h"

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

typedef CSurfaceTransferShape::TVector3 TVector3;
typedef GUCEF::vector< Float32 > TFloatVector;
typedef GUCEF::vector< UInt32 > TUInt32Vector;
typedef GUCEF::vector< UInt8 > TByteVector;

const UInt32 None = GUCEF_UINT32MAX;

/** The joints of a triangle that count: four can have a quarter of the weight */
const UInt32 JointsPerTriangle = 4;
const Float32 LeastJointWeight = 0.25f;

/** A step past a surface, as a part of the largest side of the target */
const Float32 SkinPart = 1.0e-5f;

/** The surfaces behind each other that a ray passes at most */
const UInt32 MaxLayers = 32;

/** One in this many of the rays of the occlusion looks for edges and creases */
const size_t CurvatureRayStep = 4;

/** The rays for edges and creases are at least this many texels long: shorter ones would miss an edge between two of the squares that have a point */
const Float32 CurvatureTexels = 4.0f;

/** A face whose normal is farther from that of the point is the other side of a sheet */
const Float32 OppositeCosine = -0.7f;

/** The closest point is looked for up to this many times the distance of the cage */
const Float32 ClosestReach = 8.0f;

/** The least z of a normal in the frame of the target: formats of two channels have no normals that point away */
const Float32 LeastZ = 0.02f;

/** A difference of the channels of a texture that nobody sees, in steps of 8 bits */
const Int32 EvenSteps = 1;

Float32
Limited( Float32 value )
{GUCEF_TRACE;

    // written so that a value that is no number gives 0
    return value > 0.0f ? ( value < 1.0f ? value : 1.0f ) : 0.0f;
}

TVector3
VectorAt( const CAssetSubMesh::TFloatVector& values, size_t first )
{GUCEF_TRACE;

    return TVector3( values[ first ], values[ first + 1 ], values[ first + 2 ] );
}

/** The joints of the triangles of a shape */
void
FindJoints( const CAssetMesh& mesh, const CSurfaceTransferShape& shape, TUInt32Vector& joints )
{GUCEF_TRACE;

    joints.assign( (size_t) shape.GetTriangleCount() * JointsPerTriangle, None );
    GUCEF::vector< std::pair< UInt32, Float32 > > sums;
    for ( UInt32 t=0; t<shape.GetTriangleCount(); ++t )
    {
        const CSurfaceTransferShape::COrigin& origin = shape.GetOrigin( t );
        const CAssetSubMesh& subMesh = mesh.subMeshes[ origin.subMesh ];
        if ( !subMesh.IsSkinned() )
            continue;
        sums.clear();
        const UInt32 influences = subMesh.m_influencesPerVertex;
        for ( UInt32 c=0; c<3; ++c )
        {
            const size_t first = (size_t) subMesh.m_indices[ (size_t) origin.triangle * 3 + c ] * influences;
            for ( size_t i=first; i<first + influences && i<subMesh.m_joints.size() && i<subMesh.m_weights.size(); ++i )
            {
                size_t s = 0;
                while ( s < sums.size() && sums[ s ].first != subMesh.m_joints[ i ] )
                    ++s;
                if ( s == sums.size() )
                    sums.push_back( std::pair< UInt32, Float32 >( subMesh.m_joints[ i ], 0.0f ) );
                sums[ s ].second += subMesh.m_weights[ i ] / 3.0f;
            }
        }
        UInt32 count = 0;
        for ( size_t s=0; s<sums.size() && count<JointsPerTriangle; ++s )
            if ( sums[ s ].second >= LeastJointWeight - 1.0e-4f )
                joints[ (size_t) t * JointsPerTriangle + count++ ] = sums[ s ].first;
    }
}

/** Fills what has no value from the nearest texel that has one */
class CNearestFill
{
    public:

    /** @param isSet per texel whether it has a value */
    CNearestFill( const TByteVector& isSet, UInt32 side )
        : m_nearest()
    {GUCEF_TRACE;

        TFloatVector places( (size_t) side * side * 4, 0.0f );
        for ( size_t i=0; i<isSet.size(); ++i )
        {
            places[ i*4 ] = (Float32) ( i % side );
            places[ i*4+1 ] = (Float32) ( i / side );
            places[ i*4+3 ] = 0 != isSet[ i ] ? 1.0f : 0.0f;
        }
        IMAGE::CPixelMap map( &places[ 0 ], side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_LE_FLOAT32 );
        IMAGE::CChannelOperations::DilateColour( map, 0 );
        const Float32* const found = static_cast< const Float32* >( map.GetDataPtr() );
        m_nearest.resize( isSet.size() );
        for ( size_t i=0; i<isSet.size(); ++i )
            m_nearest[ i ] = (UInt32) found[ i*4 ] + (UInt32) found[ i*4+1 ] * side;
    }

    void Fill( const TByteVector& isSet, TByteVector& texels, UInt32 channels, UInt32 firstChannel, UInt32 endChannel ) const
    {GUCEF_TRACE;

        for ( size_t i=0; i<isSet.size(); ++i )
            if ( 0 == isSet[ i ] )
                for ( UInt32 c=firstChannel; c<endChannel; ++c )
                    texels[ i*channels + c ] = texels[ (size_t) m_nearest[ i ]*channels + c ];
    }

    private:

    TUInt32Vector m_nearest;
};

/** The closest triangle that a point can take its surface from */
class CClosestVisitor;

/** The bake: a piece is two rows of texels */
class CBakeWork : public CIPieceProcessor
{
    public:

    /** Where a sample gets its values */
    class CFound
    {
        public:

        bool isFound;
        bool isTransparent;     /**< a place of a cut-out that is cut away */
        bool isMissed;          /**< the closest point, or nothing */
        bool isTurned;          /**< the back of a two sided surface */
        UInt32 triangle;        /**< of the source shape */
        Float32 u;
        Float32 v;

        CFound( void )
            : isFound( false )
            , isTransparent( false )
            , isMissed( false )
            , isTurned( false )
            , triangle( 0 )
            , u( 0.0f )
            , v( 0.0f )
        {GUCEF_TRACE;
        }
    };

    CBakeWork( const CSurfaceTransferBaker::CInput& input, const CSurfaceTransferSettings& settings )
        : CIPieceProcessor()
        , targetShape()
        , sourceShape()
        , occluderShape()
        , cage()
        , m_input( input )
        , m_settings( settings )
        , m_target( *input.target )
        , m_source( *input.source )
        , m_side( input.side )
        , m_perSide( settings.m_samplesPerSide )
        , m_skin( 0.0f )
        , m_hasOccluders( false )
        , m_hasOpacity( false )
        , m_hasEmission( false )
        , m_tuner( settings )
        , m_isTuned( m_tuner.IsActive() && settings.HasMap( CSurfaceTransferSettings::MAP_COLOUR ) )
        , m_needsOcclusion( settings.HasMap( CSurfaceTransferSettings::MAP_OCCLUSION ) || ( m_isTuned && m_tuner.UsesOcclusion() ) )
        , m_needsCurvature( m_isTuned && m_tuner.UsesCurvature() )
        , m_frameCount( CSurfaceTransferSettings::TANGENTFRAME_AUTO == settings.m_tangentFrame ? 2 : 1 )
    {GUCEF_TRACE;
    }

    virtual ~CBakeWork() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    bool Prepare( CORE::CString& problem );

    virtual bool ProcessPiece( UInt32 index ) GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetPieceCount( void ) const { return ( m_side + 1 ) / 2; }

    /** Whether the normal map 'frame' is for the normalised frame */
    bool IsNormalisedFrame( UInt32 frame ) const { return m_frameCount > 1 ? 1 == frame : CSurfaceTransferSettings::TANGENTFRAME_NORMALISED == m_settings.m_tangentFrame; }

    void Finish( CSurfaceTransferBaker::CResult& result );

    /** Whether a triangle of the source can be the surface of a triangle of the target, seen along the direction */
    bool Fits( UInt32 sourceTriangle, UInt32 targetTriangle, const TVector3& direction, bool& isTurned ) const;

    CSurfaceTransferShape targetShape;
    CSurfaceTransferShape sourceShape;
    CSurfaceTransferShape occluderShape;
    CSurfaceTransferCage cage;

    private:

    friend class CClosestVisitor;

    CBakeWork( const CBakeWork& src );              /**< not implemented */
    CBakeWork& operator=( const CBakeWork& src );   /**< not implemented */

    const CAssetSubMesh& TargetOf( UInt32 triangle, const UInt32*& corners ) const;
    void GetUv( UInt32 triangle, UInt32 corner, Float32 uv[ 2 ] ) const;
    void FindOwners( UInt32 row, TUInt32Vector& owners, TFloatVector& weights ) const;
    void FindSurface( UInt32 triangle, Float32 u, Float32 v, CFound& found ) const;
    bool SearchAlong( const TVector3& from, const TVector3& towards, Float32 length, const TVector3& direction, UInt32 triangle, CFound& found, Float32& distance, CFound& transparent ) const;
    void ToHit( const CFound& found, Float32 footprint, CMaterialSurfaceSampler::CHit& hit ) const;
    TVector3 ToFrame( UInt32 triangle, Float32 u, Float32 v, bool isNormalised, const TVector3& normal ) const;
    Float32 GetOcclusion( const TVector3& point, const TVector3& normal ) const;
    Float32 GetCurvature( const TVector3& point, const TVector3& normal, Float32 texelSize ) const;
    bool HasSquare( size_t square ) const;
    Float32 GetSmooth( const TFloatVector& values, UInt32 x, UInt32 y ) const;
    void Tune( void );
    void FinishMasks( CSurfaceTransferBaker::CResult& result ) const;

    const CSurfaceTransferBaker::CInput& m_input;
    const CSurfaceTransferSettings& m_settings;
    const CAssetMesh& m_target;
    const CMaterialSurfaceSampler& m_source;
    UInt32 m_side;
    UInt32 m_perSide;
    Float32 m_skin;
    bool m_hasOccluders;
    bool m_hasOpacity;
    bool m_hasEmission;
    CSurfaceTuner m_tuner;
    bool m_isTuned;
    bool m_needsOcclusion;
    bool m_needsCurvature;
    UInt32 m_frameCount;                /**< 2: a normal map for both frames, the interpolated one first */
    TUInt32Vector m_targetJoints;
    TUInt32Vector m_sourceJoints;
    TFloatVector m_footprints;          /**< per triangle of the target the distance between samples */
    TUInt32Vector m_firstOfRow;         /**< per row of texels where its triangles begin in m_rowTriangles, and the end */
    TUInt32Vector m_rowTriangles;
    GUCEF::vector< TVector3 > m_rays;   /**< the directions of the occlusion around +Z */

    // per texel
    TByteVector m_isCovered;            /**< a sample is inside an island */
    TByteVector m_isSolid;              /**< a sample has a surface */
    TByteVector m_colour;               /**< RGBA */
    TByteVector m_normals[ 2 ];         /**< RGB, per frame */
    TByteVector m_surface;              /**< RGB */
    TByteVector m_missed;               /**< grey */
    TFloatVector m_emission;            /**< RGB, linear; empty without */
    TFloatVector m_untuned;             /**< RGB, linear, and the height; empty without tuning */
    GUCEF::vector< TByteVector > m_masks;   /**< RGBA, per mask */

    // per square of 2 x 2 texels
    TByteVector m_hasSquare;            /**< there is a point */
    TFloatVector m_occlusion;           /**< 1 without a point */
    TFloatVector m_curvature;           /**< 1 for an edge, -1 for a crease; empty without tuning */
    GUCEF::vector< TVector3 > m_occlusionPoints;
    GUCEF::vector< TVector3 > m_occlusionNormals;

    // per piece
    TUInt32Vector m_sampleCounts;
    TUInt32Vector m_missedCounts;
};

class CClosestVisitor
{
    public:

    CClosestVisitor( const CBakeWork& work, UInt32 targetTriangle, const TVector3& point, const TVector3& direction )
        : found()
        , squaredDistance( 0.0f )
        , closest()
        , m_work( work )
        , m_targetTriangle( targetTriangle )
        , m_point( point.x, point.y, point.z )
        , m_direction( direction )
    {GUCEF_TRACE;
    }

    bool Visit( UInt32 triangle )
    {GUCEF_TRACE;

        const CSurfaceTransferShape::TMesh::TPoint on = m_work.sourceShape.GetMesh().GetTriangle( triangle ).ClosestPoint( m_point );
        const Float32 distance = ( on - m_point ).GetSquaredLength();
        bool isTurned = false;
        // the lowest number of those at the same distance, so the order of the hierarchy does not show
        if ( ( found.isFound && ( distance > squaredDistance || ( distance == squaredDistance && triangle > found.triangle ) ) ) || !m_work.Fits( triangle, m_targetTriangle, m_direction, isTurned ) )
            return true;
        found.isFound = true;
        found.triangle = triangle;
        found.isTurned = isTurned;
        squaredDistance = distance;
        closest = TVector3( on.x, on.y, on.z );
        return true;
    }

    CBakeWork::CFound found;
    Float32 squaredDistance;
    TVector3 closest;

    private:

    CClosestVisitor& operator=( const CClosestVisitor& src );   /**< not implemented */

    const CBakeWork& m_work;
    UInt32 m_targetTriangle;
    CSurfaceTransferShape::TMesh::TPoint m_point;
    TVector3 m_direction;
};

/*-------------------------------------------------------------------------*/

const CAssetSubMesh&
CBakeWork::TargetOf( UInt32 triangle, const UInt32*& corners ) const
{GUCEF_TRACE;

    const CSurfaceTransferShape::COrigin& origin = targetShape.GetOrigin( triangle );
    const CAssetSubMesh& subMesh = m_target.subMeshes[ origin.subMesh ];
    corners = &subMesh.m_indices[ (size_t) origin.triangle * 3 ];
    return subMesh;
}

/*-------------------------------------------------------------------------*/

/** The texture coordinates in samples */
void
CBakeWork::GetUv( UInt32 triangle, UInt32 corner, Float32 uv[ 2 ] ) const
{GUCEF_TRACE;

    const UInt32* corners = GUCEF_NULL;
    const CAssetSubMesh& subMesh = TargetOf( triangle, corners );
    const UInt32 number = targetShape.GetOrigin( triangle ).subMesh;
    const CAssetSubMesh::TFloatVector& uvs = subMesh.m_uvSets[ number < m_input.uvSets.size() ? m_input.uvSets[ number ] : 0 ];
    const Float32 scale = (Float32) ( m_side * m_perSide );
    uv[ 0 ] = uvs[ (size_t) corners[ corner ] * 2 ] * scale;
    uv[ 1 ] = uvs[ (size_t) corners[ corner ] * 2 + 1 ] * scale;
}

/*-------------------------------------------------------------------------*/

bool
CBakeWork::Prepare( CORE::CString& problem )
{GUCEF_TRACE;

    const CAssetMesh* const sourceMesh = m_source.GetMesh();
    if ( GUCEF_NULL == sourceMesh )
    {
        problem = "there is no source";
        return false;
    }
    for ( size_t s=0; s<m_target.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = m_target.subMeshes[ s ];
        const size_t vertexCount = subMesh.m_positions.size() / 3;
        const UInt32 uvSet = s < m_input.uvSets.size() ? m_input.uvSets[ s ] : 0;
        if ( uvSet >= CAssetSubMesh::MaxUvSets || subMesh.m_uvSets[ uvSet ].size() < vertexCount * 2 || subMesh.m_normals.size() < vertexCount * 3 || subMesh.m_tangents.size() < vertexCount * 4 )
        {
            problem = "submesh " + CORE::ToString( (UInt32) s ) + " has no normals, tangents or texture coordinates";
            return false;
        }
    }
    if ( 0 == m_side || m_side > 8192 || 0 == m_perSide )
    {
        problem = "there is nothing to fill";
        return false;
    }
    const CSurfaceTransferShape::TBoolVector all;
    if ( !targetShape.Build( m_target, all, problem ) || !sourceShape.Build( *sourceMesh, all, problem ) )
        return false;
    if ( m_input.isSameTriangles && sourceShape.GetTriangleCount() != targetShape.GetTriangleCount() )
    {
        problem = "the two meshes do not have the same triangles";
        return false;
    }
    CORE::CString none;
    m_hasOccluders = GUCEF_NULL != m_input.occluders && occluderShape.Build( *m_input.occluders, m_input.isOccluder, none );
    m_skin = SkinPart * std::max( targetShape.GetLargestSide(), sourceShape.GetLargestSide() );
    if ( !m_input.isSameTriangles )
    {
        CSurfaceTransferCage::TBoolVector isLeftOut;
        for ( UInt32 t=0; t<sourceShape.GetTriangleCount() && !m_input.hiddenTriangles.empty(); ++t )
        {
            const CSurfaceTransferShape::COrigin& origin = sourceShape.GetOrigin( t );
            isLeftOut.push_back( origin.subMesh < m_input.hiddenTriangles.size() && origin.triangle < m_input.hiddenTriangles[ origin.subMesh ].size() && m_input.hiddenTriangles[ origin.subMesh ][ origin.triangle ] );
        }
        if ( !cage.Build( targetShape, sourceShape, isLeftOut, m_settings.m_maxDistance, m_input.threadCount ) )
        {
            problem = "the distances between the meshes could not be measured";
            return false;
        }
    }
    if ( !m_input.jointParents.empty() )
    {
        FindJoints( m_target, targetShape, m_targetJoints );
        FindJoints( *sourceMesh, sourceShape, m_sourceJoints );
    }
    for ( UInt32 s=0; s<(UInt32) sourceMesh->subMeshes.size(); ++s )
    {
        const CMaterialSurfaceSampler::CSurface& surface = m_source.GetSurface( s );
        m_hasOpacity = m_hasOpacity || ALPHAMODE_OPAQUE != surface.alphaMode;
        m_hasEmission = m_hasEmission || surface.emissionFactor[ 0 ] > 0.0f || surface.emissionFactor[ 1 ] > 0.0f || surface.emissionFactor[ 2 ] > 0.0f;
    }
    m_hasEmission = m_hasEmission && m_settings.HasMap( CSurfaceTransferSettings::MAP_EMISSION );

    // the rows that a triangle touches, and how far apart its samples are
    const UInt32 triangleCount = targetShape.GetTriangleCount();
    m_footprints.assign( triangleCount, 0.0f );
    TUInt32Vector low( triangleCount, 0 ), high( triangleCount, 0 );
    m_firstOfRow.assign( (size_t) m_side + 1, 0 );
    for ( UInt32 t=0; t<triangleCount; ++t )
    {
        Float32 uv[ 3 ][ 2 ];
        for ( UInt32 c=0; c<3; ++c )
            GetUv( t, c, uv[ c ] );
        const Float32 area = fabsf( ( uv[ 1 ][ 0 ] - uv[ 0 ][ 0 ] ) * ( uv[ 2 ][ 1 ] - uv[ 0 ][ 1 ] ) - ( uv[ 2 ][ 0 ] - uv[ 0 ][ 0 ] ) * ( uv[ 1 ][ 1 ] - uv[ 0 ][ 1 ] ) );
        if ( !( area > 0.0f ) )
            continue;
        m_footprints[ t ] = sqrtf( 2.0f * targetShape.GetMesh().GetTriangle( t ).GetArea() / area );
        const Float32 rows = (Float32) m_side;
        const Float32 lowest = std::min( uv[ 0 ][ 1 ], std::min( uv[ 1 ][ 1 ], uv[ 2 ][ 1 ] ) ) / (Float32) m_perSide;
        const Float32 highest = std::max( uv[ 0 ][ 1 ], std::max( uv[ 1 ][ 1 ], uv[ 2 ][ 1 ] ) ) / (Float32) m_perSide;
        low[ t ] = (UInt32) std::max( 0.0f, std::min( rows, floorf( lowest ) ) );
        high[ t ] = (UInt32) std::max( 0.0f, std::min( rows, floorf( highest ) + 1.0f ) );
        for ( UInt32 y=low[ t ]; y<high[ t ]; ++y )
            ++m_firstOfRow[ (size_t) y + 1 ];
    }
    for ( UInt32 y=0; y<m_side; ++y )
        m_firstOfRow[ (size_t) y + 1 ] += m_firstOfRow[ y ];
    m_rowTriangles.resize( m_firstOfRow[ m_side ] );
    TUInt32Vector next( m_firstOfRow );
    for ( UInt32 t=0; t<triangleCount; ++t )
        for ( UInt32 y=low[ t ]; y<high[ t ]; ++y )
            m_rowTriangles[ next[ y ]++ ] = t;

    // a sunflower on the disc, raised to the hemisphere: every ray has the same share of the light by its cosine
    for ( UInt32 r=0; r<CSurfaceTransferBaker::OcclusionRays; ++r )
    {
        const Float32 radius = sqrtf( ( (Float32) r + 0.5f ) / (Float32) CSurfaceTransferBaker::OcclusionRays );
        const Float32 turn = 2.39996323f * (Float32) r;
        m_rays.push_back( TVector3( radius * cosf( turn ), radius * sinf( turn ), sqrtf( std::max( 0.0f, 1.0f - radius * radius ) ) ) );
    }

    const size_t texels = (size_t) m_side * m_side;
    const size_t squares = (size_t) GetPieceCount() * GetPieceCount();
    m_isCovered.assign( texels, 0 );
    m_isSolid.assign( texels, 0 );
    m_colour.assign( texels * 4, 0 );
    for ( UInt32 f=0; f<m_frameCount; ++f )
        m_normals[ f ].assign( texels * 3, 128 );
    m_surface.assign( texels * 3, 255 );
    m_missed.assign( texels, 0 );
    if ( m_hasEmission )
        m_emission.assign( texels * 3, 0.0f );
    if ( m_isTuned )
        m_untuned.assign( texels * 4, 0.0f );
    m_masks.assign( m_input.masks.size(), TByteVector( texels * 4, 0 ) );
    m_hasSquare.assign( squares, 0 );
    m_occlusion.assign( squares, 1.0f );
    if ( m_needsCurvature )
        m_curvature.assign( squares, 0.0f );
    m_occlusionPoints.assign( squares, TVector3( 0.0f, 0.0f, 0.0f ) );
    m_occlusionNormals.assign( squares, TVector3( 0.0f, 0.0f, 0.0f ) );
    m_sampleCounts.assign( GetPieceCount(), 0 );
    m_missedCounts.assign( GetPieceCount(), 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The triangle that each sample of a row of texels is in, the one with the lowest number where they overlap, and its weights */
void
CBakeWork::FindOwners( UInt32 row, TUInt32Vector& owners, TFloatVector& weights ) const
{GUCEF_TRACE;

    const UInt32 width = m_side * m_perSide;
    owners.assign( (size_t) width * m_perSide, None );
    weights.resize( owners.size() * 2 );
    for ( UInt32 i=m_firstOfRow[ row ]; i<m_firstOfRow[ (size_t) row + 1 ]; ++i )
    {
        const UInt32 triangle = m_rowTriangles[ i ];
        Float32 a[ 2 ], b[ 2 ], c[ 2 ];
        GetUv( triangle, 0, a );
        GetUv( triangle, 1, b );
        GetUv( triangle, 2, c );
        const Float32 e1[ 2 ] = { b[ 0 ] - a[ 0 ], b[ 1 ] - a[ 1 ] }, e2[ 2 ] = { c[ 0 ] - a[ 0 ], c[ 1 ] - a[ 1 ] };
        const Float32 area = e1[ 0 ] * e2[ 1 ] - e2[ 0 ] * e1[ 1 ];
        if ( !( fabsf( area ) > 0.0f ) )
            continue;
        const Float32 left = std::max( 0.0f, floorf( std::min( a[ 0 ], std::min( b[ 0 ], c[ 0 ] ) ) ) );
        const Float32 right = std::min( (Float32) width, floorf( std::max( a[ 0 ], std::max( b[ 0 ], c[ 0 ] ) ) ) + 1.0f );
        for ( UInt32 line=0; line<m_perSide; ++line )
        {
            const Float32 y = (Float32) ( row * m_perSide + line ) + 0.5f - a[ 1 ];
            for ( UInt32 x=(UInt32) std::min( left, (Float32) width ); (Float32) x<right; ++x )
            {
                const size_t sample = (size_t) line * width + x;
                if ( None != owners[ sample ] )
                    continue;
                const Float32 dx = (Float32) x + 0.5f - a[ 0 ];
                const Float32 u = ( dx * e2[ 1 ] - e2[ 0 ] * y ) / area;
                const Float32 v = ( e1[ 0 ] * y - dx * e1[ 1 ] ) / area;
                if ( !( u >= 0.0f && v >= 0.0f && u + v <= 1.0f ) )
                    continue;
                owners[ sample ] = triangle;
                weights[ sample*2 ] = u;
                weights[ sample*2+1 ] = v;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CBakeWork::Fits( UInt32 sourceTriangle, UInt32 targetTriangle, const TVector3& direction, bool& isTurned ) const
{GUCEF_TRACE;

    const Float32 facing = sourceShape.GetFaceNormal( sourceTriangle ).Dot( direction );
    isTurned = facing < 0.0f;
    if ( 0.0f == facing || ( isTurned && !m_source.GetSurface( sourceShape.GetOrigin( sourceTriangle ).subMesh ).doubleSided ) )
        return false;
    if ( m_input.jointParents.empty() )
        return true;

    const UInt32* const mine = &m_targetJoints[ (size_t) targetTriangle * JointsPerTriangle ];
    const UInt32* const others = &m_sourceJoints[ (size_t) sourceTriangle * JointsPerTriangle ];
    if ( None == mine[ 0 ] || None == others[ 0 ] )
        return true;
    const CSurfaceTransferBaker::TInt32Vector& parents = m_input.jointParents;
    for ( UInt32 i=0; i<JointsPerTriangle && None != mine[ i ]; ++i )
        for ( UInt32 j=0; j<JointsPerTriangle && None != others[ j ]; ++j )
        {
            // the joint, the one above it and the one above that
            Int32 a[ 3 ] = { (Int32) mine[ i ], -1, -1 }, b[ 3 ] = { (Int32) others[ j ], -1, -1 };
            for ( UInt32 s=1; s<3; ++s )
            {
                a[ s ] = a[ s-1 ] >= 0 && (size_t) a[ s-1 ] < parents.size() ? parents[ (size_t) a[ s-1 ] ] : -1;
                b[ s ] = b[ s-1 ] >= 0 && (size_t) b[ s-1 ] < parents.size() ? parents[ (size_t) b[ s-1 ] ] : -1;
            }
            for ( UInt32 up=0; up<3; ++up )
                for ( UInt32 down=0; up + down<3; ++down )
                    if ( a[ up ] >= 0 && a[ up ] == b[ down ] )
                        return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

/** The first surface that fits from a point in a direction; 'distance' is measured from the point */
bool
CBakeWork::SearchAlong( const TVector3& from, const TVector3& towards, Float32 length, const TVector3& direction, UInt32 triangle, CFound& found, Float32& distance, CFound& transparent ) const
{GUCEF_TRACE;

    // it begins a little before the point, or a surface that is exactly there is missed
    Float32 travelled = -m_skin;
    for ( UInt32 layer=0; layer<MaxLayers && travelled<length; ++layer )
    {
        CSurfaceTransferShape::TBvh::TRayHit hit;
        if ( !sourceShape.RayCast( from + towards * travelled, towards, length - travelled, hit ) )
            return false;
        travelled += hit.distance;
        CFound here;
        here.triangle = (UInt32) hit.featureIndex;
        here.u = hit.u;
        here.v = hit.v;
        if ( Fits( here.triangle, triangle, direction, here.isTurned ) )
        {
            here.isFound = true;
            const CMaterialSurfaceSampler::CSurface& surface = m_source.GetSurface( sourceShape.GetOrigin( here.triangle ).subMesh );
            Float32 colour[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
            CMaterialSurfaceSampler::CHit at;
            ToHit( here, m_footprints[ triangle ], at );
            if ( ALPHAMODE_MASK != surface.alphaMode || !m_source.SampleColour( at, colour ) || colour[ 3 ] >= surface.alphaCutoff )
            {
                found = here;
                distance = fabsf( travelled );
                return true;
            }
            if ( !transparent.isFound )
            {
                transparent = here;
                transparent.isTransparent = true;
            }
        }
        travelled += m_skin;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CBakeWork::FindSurface( UInt32 triangle, Float32 u, Float32 v, CFound& found ) const
{GUCEF_TRACE;

    if ( m_input.isSameTriangles )
    {
        found.isFound = true;
        found.triangle = triangle;
        found.u = u;
        found.v = v;
        return;
    }
    const TVector3 point = targetShape.GetPoint( triangle, u, v );
    TVector3 direction;
    Float32 reach = 0.0f;
    cage.Get( triangle, u, v, direction, reach );

    // half way to the other side of the target, and to what is opposite of it
    Float32 inwards = reach, outwards = reach;
    CSurfaceTransferShape::TBvh::TRayHit wall;
    if ( targetShape.RayCast( point - direction * m_skin, -direction, 2.0f * reach, wall ) && 0 != ( wall.flags & GEOMETRY::RAYHIT_BACKFACE ) )
        inwards = std::max( 0.5f * wall.distance, 4.0f * m_skin );
    if ( targetShape.RayCast( point + direction * m_skin, direction, 2.0f * reach, wall ) && 0 == ( wall.flags & GEOMETRY::RAYHIT_BACKFACE ) )
        outwards = std::max( 0.5f * wall.distance, 4.0f * m_skin );

    CFound outer, inner, transparent;
    Float32 toOuter = 0.0f, toInner = 0.0f;
    if ( SearchAlong( point, direction, outwards, direction, triangle, outer, toOuter, transparent ) )
        inwards = std::min( inwards, toOuter );
    SearchAlong( point, -direction, inwards, direction, triangle, inner, toInner, transparent );
    if ( inner.isFound && ( !outer.isFound || toInner < toOuter ) )
        found = inner;
    else
    if ( outer.isFound )
        found = outer;
    else
    if ( transparent.isFound )
        found = transparent;
    if ( found.isFound )
        return;

    // the closest triangle that fits, in boxes that grow
    for ( Float32 size=reach; size<=ClosestReach * reach; size*=2.0f )
    {
        CClosestVisitor visitor( *this, triangle, point, direction );
        const CSurfaceTransferShape::TMesh::TPoint low( point.x - size, point.y - size, point.z - size ), high( point.x + size, point.y + size, point.z + size );
        sourceShape.GetBvh().QueryBox( CSurfaceTransferShape::TBvh::TBox( low, high ), visitor );
        if ( !visitor.found.isFound || visitor.squaredDistance > size * size )
            continue;
        found = visitor.found;
        sourceShape.GetWeights( found.triangle, visitor.closest, found.u, found.v );
        break;
    }
    found.isMissed = true;
}

/*-------------------------------------------------------------------------*/

void
CBakeWork::ToHit( const CFound& found, Float32 footprint, CMaterialSurfaceSampler::CHit& hit ) const
{GUCEF_TRACE;

    const CSurfaceTransferShape::COrigin& origin = sourceShape.GetOrigin( found.triangle );
    hit.subMesh = origin.subMesh;
    hit.triangle = origin.triangle;
    hit.u = found.u;
    hit.v = found.v;
    hit.footprint = footprint;
}

/*-------------------------------------------------------------------------*/

/** The normal of the texture that gives 'normal' in the pixel shader of the target, of unit length */
TVector3
CBakeWork::ToFrame( UInt32 triangle, Float32 u, Float32 v, bool isNormalised, const TVector3& normal ) const
{GUCEF_TRACE;

    const UInt32* corners = GUCEF_NULL;
    const CAssetSubMesh& subMesh = TargetOf( triangle, corners );
    const Float32 share[ 3 ] = { 1.0f - u - v, u, v };
    TVector3 n( 0.0f, 0.0f, 0.0f ), t( 0.0f, 0.0f, 0.0f );
    for ( UInt32 c=0; c<3; ++c )
    {
        n += VectorAt( subMesh.m_normals, (size_t) corners[ c ] * 3 ) * share[ c ];
        t += VectorAt( subMesh.m_tangents, (size_t) corners[ c ] * 4 ) * share[ c ];
    }
    const Float32 way = subMesh.m_tangents[ (size_t) corners[ 0 ] * 4 + 3 ] < 0.0f ? -1.0f : 1.0f;
    TVector3 b;
    if ( isNormalised )
    {
        n.TryNormalize( n, 1.0e-6f );
        t.TryNormalize( t, 1.0e-6f );
        b = n.Cross( t );
        b.TryNormalize( b, 1.0e-6f );
        b *= way;
    }
    else
        b = n.Cross( t ) * way;

    const TVector3 acrossT = b.Cross( n ), acrossB = n.Cross( t ), acrossN = t.Cross( b );
    const Float32 determinant = t.Dot( acrossT );
    if ( !( fabsf( determinant ) > 1.0e-6f ) )
        return TVector3( 0.0f, 0.0f, 1.0f );
    const Float32 sign = determinant < 0.0f ? -1.0f : 1.0f;
    TVector3 local = TVector3( normal.Dot( acrossT ), normal.Dot( acrossB ), normal.Dot( acrossN ) ) * sign;
    if ( !local.TryNormalize( local, 1.0e-12f ) )
        return TVector3( 0.0f, 0.0f, 1.0f );
    return local;
}

/*-------------------------------------------------------------------------*/

/** The part of the light from all sides that arrives */
Float32
CBakeWork::GetOcclusion( const TVector3& point, const TVector3& normal ) const
{GUCEF_TRACE;

    const Float32 length = CSurfaceTransferBaker::OcclusionReach * targetShape.GetLargestSide();
    TVector3 side = fabsf( normal.y ) < 0.9f ? TVector3( 0.0f, 1.0f, 0.0f ).Cross( normal ) : TVector3( 1.0f, 0.0f, 0.0f ).Cross( normal );
    if ( !side.TryNormalize( side, 1.0e-6f ) )
        return 1.0f;
    const TVector3 other = normal.Cross( side );
    const TVector3 from = point + normal * ( 10.0f * m_skin );
    UInt32 free = 0;
    for ( size_t r=0; r<m_rays.size(); ++r )
    {
        TVector3 direction = side * m_rays[ r ].x + other * m_rays[ r ].y + normal * m_rays[ r ].z;
        direction.TryNormalize( direction, 1.0e-6f );
        if ( !sourceShape.RayTest( from, direction, length ) && !( m_hasOccluders && occluderShape.RayTest( from, direction, length ) ) )
            ++free;
    }
    return (Float32) free / (Float32) m_rays.size();
}

/*-------------------------------------------------------------------------*/

/** 1 at an edge and -1 in a crease: short rays that leave the body just below the surface, and that hit something just above it */
Float32
CBakeWork::GetCurvature( const TVector3& point, const TVector3& normal, Float32 texelSize ) const
{GUCEF_TRACE;

    const Float32 length = std::max( CSurfaceTransferBaker::CurvatureReach * targetShape.GetLargestSide(), CurvatureTexels * texelSize );
    TVector3 side = fabsf( normal.y ) < 0.9f ? TVector3( 0.0f, 1.0f, 0.0f ).Cross( normal ) : TVector3( 1.0f, 0.0f, 0.0f ).Cross( normal );
    if ( !side.TryNormalize( side, 1.0e-6f ) )
        return 0.0f;
    const TVector3 other = normal.Cross( side );
    Int32 balance = 0;
    UInt32 count = 0;
    for ( size_t r=0; r<m_rays.size(); r+=CurvatureRayStep, ++count )
        for ( Int32 sign=-1; sign<=1; sign+=2 )
        {
            TVector3 direction = side * m_rays[ r ].x + other * m_rays[ r ].y + normal * ( (Float32) sign * m_rays[ r ].z );
            direction.TryNormalize( direction, 1.0e-6f );
            CSurfaceTransferShape::TBvh::TRayHit hit;
            if ( !sourceShape.RayCast( point + normal * ( (Float32) sign * 10.0f * m_skin ), direction, length, hit ) )
                continue;
            // the other side of a sheet is no edge, and neither is a surface that lies against this one
            const TVector3& face = sourceShape.GetFaceNormal( (UInt32) hit.featureIndex );
            const bool isBack = face.Dot( direction ) > 0.0f;
            if ( isBack == ( sign < 0 ) && face.Dot( normal ) > OppositeCosine )
                balance -= sign;
        }
    // at a straight edge of a right angle half of the rays leave
    return std::max( -1.0f, std::min( 1.0f, 2.0f * (Float32) balance / (Float32) count ) );
}

/*-------------------------------------------------------------------------*/

/** A value of the squares of 2 x 2 texels between them, without those of another surface. The square of the texel has a point */
Float32
CBakeWork::GetSmooth( const TFloatVector& values, UInt32 x, UInt32 y ) const
{GUCEF_TRACE;

    const UInt32 squares = GetPieceCount();
    const size_t own = (size_t) ( y / 2 ) * squares + x / 2;
    Float32 sum = 0.0f, weights = 0.0f;
    for ( UInt32 i=0; i<4; ++i )
    {
        // the neighbour on the side of the texel, with a quarter of the weight in each direction
        const Int32 nx = (Int32) ( x / 2 ) + ( 0 == ( i & 1 ) ? 0 : ( 0 == x % 2 ? -1 : 1 ) );
        const Int32 ny = (Int32) ( y / 2 ) + ( 0 == ( i & 2 ) ? 0 : ( 0 == y % 2 ? -1 : 1 ) );
        if ( nx < 0 || ny < 0 || nx >= (Int32) squares || ny >= (Int32) squares )
            continue;
        const size_t at = (size_t) ny * squares + (size_t) nx;
        if ( 0 == m_hasSquare[ at ] || m_occlusionNormals[ at ].Dot( m_occlusionNormals[ own ] ) < 0.7f ||
             ( m_occlusionPoints[ at ] - m_occlusionPoints[ own ] ).GetLength() > 0.05f * targetShape.GetLargestSide() )
            continue;
        const Float32 weight = ( 0 == ( i & 1 ) ? 0.75f : 0.25f ) * ( 0 == ( i & 2 ) ? 0.75f : 0.25f );
        sum += weight * values[ at ];
        weights += weight;
    }
    return sum / weights;
}

/*-------------------------------------------------------------------------*/

bool
CBakeWork::ProcessPiece( UInt32 index )
{GUCEF_TRACE;

    TUInt32Vector owners;
    TFloatVector weights;
    const UInt32 width = m_side * m_perSide;
    const bool needsSquares = m_needsOcclusion || m_needsCurvature;
    TFloatVector masks( m_masks.size() * 4 );
    for ( UInt32 row=index*2; row<index*2 + 2 && row<m_side; ++row )
    {
        FindOwners( row, owners, weights );
        for ( UInt32 x=0; x<m_side; ++x )
        {
            const size_t texel = (size_t) row * m_side + x;
            Float32 colour[ 3 ] = { 0.0f, 0.0f, 0.0f }, emission[ 3 ] = { 0.0f, 0.0f, 0.0f };
            Float32 opacity = 0.0f, roughness = 0.0f, metalness = 0.0f, occlusion = 0.0f, height = 0.0f;
            std::fill( masks.begin(), masks.end(), 0.0f );
            TVector3 even[ 2 ] = { TVector3( 0.0f, 0.0f, 0.0f ), TVector3( 0.0f, 0.0f, 0.0f ) }, sharp( 0.0f, 0.0f, 0.0f );
            UInt32 covered = 0, solid = 0, sampled = 0, missed = 0;
            for ( UInt32 s=0; s<m_perSide * m_perSide; ++s )
            {
                const size_t sample = (size_t) ( s / m_perSide ) * width + (size_t) x * m_perSide + s % m_perSide;
                const UInt32 triangle = owners[ sample ];
                if ( None == triangle )
                    continue;
                const Float32 u = weights[ sample*2 ], v = weights[ sample*2+1 ];
                CFound found;
                FindSurface( triangle, u, v, found );
                ++sampled;
                if ( found.isMissed )
                    ++missed;
                if ( !found.isFound )
                    continue;
                CMaterialSurfaceSampler::CHit hit;
                ToHit( found, m_footprints[ triangle ], hit );
                CMaterialSurfaceSampler::CSample values;
                if ( !m_source.Sample( hit, values ) )
                    continue;
                ++covered;
                opacity += Limited( values.opacity );
                if ( found.isTransparent )
                    continue;
                ++solid;
                for ( UInt32 c=0; c<3; ++c )
                {
                    colour[ c ] += std::max( 0.0f, values.colour[ c ] );
                    emission[ c ] += std::max( 0.0f, values.emission[ c ] );
                }
                const Float32 alpha = Limited( values.roughness ) * Limited( values.roughness );
                roughness += alpha * alpha;
                metalness += Limited( values.metalness );
                occlusion += Limited( values.occlusion );
                if ( m_isTuned )
                    height += targetShape.GetPoint( triangle, u, v ).Dot( m_input.up );
                for ( size_t m=0; m<m_masks.size(); ++m )
                {
                    Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
                    if ( hit.subMesh < m_input.masks[ m ].maps.size() )
                        m_source.SampleData( hit, m_input.masks[ m ].maps[ hit.subMesh ], value );
                    for ( UInt32 c=0; c<4; ++c )
                        masks[ m*4+c ] += value[ c ];
                }
                // the direction from the pictures as they are filtered, the spread from their texels
                TVector3 normal = values.normal;
                hit.footprint = 0.0f;
                m_source.SampleNormal( hit, normal );
                for ( UInt32 f=0; f<m_frameCount; ++f )
                    even[ f ] += ToFrame( triangle, u, v, IsNormalisedFrame( f ), found.isTurned ? -values.normal : values.normal );
                sharp += ToFrame( triangle, u, v, IsNormalisedFrame( 0 ), found.isTurned ? -normal : normal );

                const size_t square = (size_t) index * GetPieceCount() + x / 2;
                if ( needsSquares && 0 == m_hasSquare[ square ] )
                {
                    const TVector3 face = found.isTurned ? -sourceShape.GetFaceNormal( found.triangle ) : sourceShape.GetFaceNormal( found.triangle );
                    m_occlusionPoints[ square ] = sourceShape.GetPoint( found.triangle, found.u, found.v );
                    m_occlusionNormals[ square ] = face;
                    m_hasSquare[ square ] = 1;
                    if ( m_needsOcclusion )
                        m_occlusion[ square ] = GetOcclusion( m_occlusionPoints[ square ], face );
                    if ( m_needsCurvature )
                        m_curvature[ square ] = GetCurvature( m_occlusionPoints[ square ], face, m_footprints[ triangle ] * (Float32) m_perSide );
                }
            }
            m_sampleCounts[ index ] += sampled;
            m_missedCounts[ index ] += missed;
            if ( missed > 0 )
                m_missed[ texel ] = std::max( (UInt8) 1, MATH::NormalizedToByte( (Float32) missed / (Float32) sampled ) );
            if ( 0 == covered )
                continue;
            m_isCovered[ texel ] = 1;
            m_colour[ texel*4+3 ] = MATH::NormalizedToByte( opacity / (Float32) covered );
            if ( 0 == solid )
                continue;
            m_isSolid[ texel ] = 1;
            const Float32 share = 1.0f / (Float32) solid;
            for ( UInt32 c=0; c<3; ++c )
                m_colour[ texel*4+c ] = MATH::NormalizedToByte( MATH::LinearToSrgb( Limited( colour[ c ] * share ) ) );
            if ( m_isTuned )
            {
                for ( UInt32 c=0; c<3; ++c )
                    m_untuned[ texel*4+c ] = colour[ c ] * share;
                m_untuned[ texel*4+3 ] = height * share;
            }
            for ( size_t m=0; m<m_masks.size(); ++m )
                for ( UInt32 c=0; c<4; ++c )
                    m_masks[ m ][ texel*4+c ] = MATH::NormalizedToByte( masks[ m*4+c ] * share );
            if ( m_hasEmission )
                for ( UInt32 c=0; c<3; ++c )
                    m_emission[ texel*3+c ] = emission[ c ] * share;
            const Float32 length = sharp.GetLength() * share;
            m_surface[ texel*3 ] = MATH::NormalizedToByte( occlusion * share );
            m_surface[ texel*3+1 ] = MATH::NormalizedToByte( IMAGE::CNormalVariance::GetRoughness( sqrtf( sqrtf( Limited( roughness * share ) ) ), length < 1.0f ? length : 1.0f ) );
            m_surface[ texel*3+2 ] = MATH::NormalizedToByte( metalness * share );
            for ( UInt32 f=0; f<m_frameCount; ++f )
            {
                TVector3 normal( 0.0f, 0.0f, 1.0f );
                even[ f ].TryNormalize( normal, 1.0e-6f );
                if ( normal.z < LeastZ )
                {
                    normal.z = LeastZ;
                    normal.TryNormalize( normal, 1.0e-6f );
                }
                m_normals[ f ][ texel*3 ] = MATH::NormalizedToByte( 0.5f + 0.5f * normal.x );
                m_normals[ f ][ texel*3+1 ] = MATH::NormalizedToByte( 0.5f + 0.5f * normal.y );
                m_normals[ f ][ texel*3+2 ] = MATH::NormalizedToByte( 0.5f + 0.5f * normal.z );
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether a channel has the same value in all texels with one, within a step; the value in the middle */
bool
IsEven( const TByteVector& isSet, const TByteVector& texels, UInt32 channels, UInt32 channel, UInt8& value )
{GUCEF_TRACE;

    Int32 low = 256, high = -1;
    for ( size_t i=0; i<isSet.size(); ++i )
        if ( 0 != isSet[ i ] )
        {
            low = std::min( low, (Int32) texels[ i*channels + channel ] );
            high = std::max( high, (Int32) texels[ i*channels + channel ] );
        }
    value = high < 0 ? 255 : (UInt8) ( ( low + high + 1 ) / 2 );
    return high - low <= EvenSteps;
}

/*-------------------------------------------------------------------------*/

bool
CBakeWork::HasSquare( size_t texel ) const
{GUCEF_TRACE;

    return 0 != m_hasSquare[ texel / m_side / 2 * GetPieceCount() + texel % m_side / 2 ];
}

/*-------------------------------------------------------------------------*/

void
CBakeWork::Tune( void )
{GUCEF_TRACE;

    Float32 lowest = m_input.lowestHeight, highest = m_input.highestHeight;
    if ( !( highest > lowest ) )
        for ( UInt32 t=0; t<targetShape.GetTriangleCount(); ++t )
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32 height = targetShape.GetCorner( t, c ).Dot( m_input.up );
                lowest = 0 == t + c ? height : std::min( lowest, height );
                highest = 0 == t + c ? height : std::max( highest, height );
            }
    for ( size_t i=0; i<m_isSolid.size(); ++i )
    {
        if ( 0 == m_isSolid[ i ] )
            continue;
        const UInt32 x = (UInt32) ( i % m_side ), y = (UInt32) ( i / m_side );
        const bool hasSquare = HasSquare( i );
        // occlusion textures of the source count too
        Float32 occlusion = (Float32) m_surface[ i*3 ] / 255.0f;
        if ( hasSquare && m_needsOcclusion )
            occlusion = std::min( occlusion, GetSmooth( m_occlusion, x, y ) );
        const Float32 height = highest > lowest ? ( m_untuned[ i*4+3 ] - lowest ) / ( highest - lowest ) : 0.5f;
        const Float32 factor = m_tuner.GetFactor( occlusion, height, hasSquare && m_needsCurvature ? GetSmooth( m_curvature, x, y ) : 0.0f );
        for ( UInt32 c=0; c<3; ++c )
            m_colour[ i*4+c ] = MATH::NormalizedToByte( MATH::LinearToSrgb( Limited( m_untuned[ i*4+c ] * factor ) ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CBakeWork::FinishMasks( CSurfaceTransferBaker::CResult& result ) const
{GUCEF_TRACE;

    const CNearestFill fill( m_isSolid, m_side );
    for ( size_t m=0; m<m_masks.size(); ++m )
    {
        TByteVector texels( m_masks[ m ] );
        fill.Fill( m_isSolid, texels, 4, 0, 4 );
        bool hasFourth = false;
        for ( size_t i=0; i<m_isSolid.size() && !hasFourth; ++i )
            hasFourth = 0 != m_isSolid[ i ] && texels[ i*4+3 ] < 255;
        if ( !hasFourth )
        {
            for ( size_t i=0; i<m_isSolid.size() * 3; ++i )
                texels[ i ] = texels[ i / 3 * 4 + i % 3 ];
            texels.resize( m_isSolid.size() * 3 );
        }
        result.masks.push_back( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &texels[ 0 ], m_side, m_side, hasFourth ? IMAGE::PSF_RGBA : IMAGE::PSF_RGB, GUCEF::DATATYPE_UINT8 ) ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CBakeWork::Finish( CSurfaceTransferBaker::CResult& result )
{GUCEF_TRACE;

    UInt64 samples = 0, missed = 0;
    for ( size_t p=0; p<m_sampleCounts.size(); ++p )
    {
        samples += m_sampleCounts[ p ];
        missed += m_missedCounts[ p ];
    }
    result.missedPart = samples > 0 ? (Float32) ( (Float64) missed / (Float64) samples ) : 0.0f;
    if ( missed > 0 )
        result.missed = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &m_missed[ 0 ], m_side, m_side, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 ) );
    result.largestDeviation = cage.GetLargestDeviation();
    result.partBeyond = cage.GetPartBeyond();
    result.coveredTexels = 0;
    for ( size_t i=0; i<m_isCovered.size(); ++i )
        result.coveredTexels += m_isCovered[ i ];

    if ( m_isTuned )
        Tune();
    if ( m_settings.HasMap( CSurfaceTransferSettings::MAP_OCCLUSION ) )
    {
        for ( UInt32 y=0; y<m_side; ++y )
            for ( UInt32 x=0; x<m_side; ++x )
            {
                UInt8& value = m_surface[ ( (size_t) y * m_side + x ) * 3 ];
                if ( HasSquare( (size_t) y * m_side + x ) )
                    value = std::min( value, MATH::NormalizedToByte( GetSmooth( m_occlusion, x, y ) ) );
            }
    }
    FinishMasks( result );
    const CNearestFill fill( m_isSolid, m_side );
    fill.Fill( m_isSolid, m_colour, 4, 0, 3 );
    for ( UInt32 f=0; f<m_frameCount; ++f )
        fill.Fill( m_isSolid, m_normals[ f ], 3, 0, 3 );
    fill.Fill( m_isSolid, m_surface, 3, 0, 3 );
    if ( m_hasOpacity )
        CNearestFill( m_isCovered, m_side ).Fill( m_isCovered, m_colour, 4, 3, 4 );

    UInt8 value[ 4 ] = { 255, 255, 255, 255 };
    bool isEven = true;
    for ( UInt32 c=0; c<3; ++c )
        isEven = IsEven( m_isSolid, m_colour, 4, c, value[ c ] ) && isEven;
    if ( m_hasOpacity )
        isEven = IsEven( m_isCovered, m_colour, 4, 3, value[ 3 ] ) && isEven;
    if ( isEven || !m_settings.HasMap( CSurfaceTransferSettings::MAP_COLOUR ) )
    {
        for ( UInt32 c=0; c<3 && m_settings.HasMap( CSurfaceTransferSettings::MAP_COLOUR ); ++c )
            result.colourFactor[ c ] = MATH::SrgbToLinear( (Float32) value[ c ] / 255.0f );
        if ( m_hasOpacity )
            result.colourFactor[ 3 ] = (Float32) value[ 3 ] / 255.0f;
    }
    else
    if ( m_hasOpacity )
        result.colour = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &m_colour[ 0 ], m_side, m_side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    else
    {
        TByteVector opaque( (size_t) m_side * m_side * 3 );
        for ( size_t i=0; i<opaque.size(); ++i )
            opaque[ i ] = m_colour[ i / 3 * 4 + i % 3 ];
        result.colour = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &opaque[ 0 ], m_side, m_side, IMAGE::PSF_RGB, GUCEF::DATATYPE_UINT8 ) );
    }

    bool isFlat = true;
    for ( UInt32 f=0; f<m_frameCount; ++f )
    {
        for ( UInt32 c=0; c<3; ++c )
            isFlat = IsEven( m_isSolid, m_normals[ f ], 3, c, value[ c ] ) && isFlat;
        // an even normal is only flat when it is that of the target
        isFlat = isFlat && value[ 0 ] >= 127 && value[ 0 ] <= 129 && value[ 1 ] >= 127 && value[ 1 ] <= 129;
    }
    if ( !isFlat && m_settings.HasMap( CSurfaceTransferSettings::MAP_NORMAL ) )
    {
        result.normal = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &m_normals[ 0 ][ 0 ], m_side, m_side, IMAGE::PSF_RGB, GUCEF::DATATYPE_UINT8 ) );
        if ( m_frameCount > 1 )
            result.normalisedNormal = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &m_normals[ 1 ][ 0 ], m_side, m_side, IMAGE::PSF_RGB, GUCEF::DATATYPE_UINT8 ) );
    }

    static const CSurfaceTransferSettings::EMap maps[ 3 ] = { CSurfaceTransferSettings::MAP_OCCLUSION, CSurfaceTransferSettings::MAP_ROUGHNESS, CSurfaceTransferSettings::MAP_METALNESS };
    bool hasTexture = false;
    bool isChannelEven[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
    {
        isChannelEven[ c ] = IsEven( m_isSolid, m_surface, 3, c, value[ c ] );
        // an even occlusion is no light and shadow, but it still darkens
        if ( !m_settings.HasMap( maps[ c ] ) )
        {
            isChannelEven[ c ] = true;
            value[ c ] = 0 == c ? 255 : value[ c ];
        }
        else
        if ( 0 == c && value[ 0 ] < 254 )
            isChannelEven[ 0 ] = false;
        hasTexture = hasTexture || !isChannelEven[ c ];
    }
    result.hasOcclusion = !isChannelEven[ 0 ];
    if ( hasTexture )
    {
        for ( size_t i=0; i<m_isSolid.size(); ++i )
            for ( UInt32 c=0; c<3; ++c )
                if ( isChannelEven[ c ] )
                    m_surface[ i*3+c ] = 0 == c ? 255 : value[ c ];
        result.surface = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &m_surface[ 0 ], m_side, m_side, IMAGE::PSF_RGB, GUCEF::DATATYPE_UINT8 ) );
        result.roughnessFactor = 1.0f;
        result.metalnessFactor = 1.0f;
    }
    else
    {
        result.roughnessFactor = (Float32) value[ 1 ] / 255.0f;
        result.metalnessFactor = (Float32) value[ 2 ] / 255.0f;
    }

    if ( !m_hasEmission )
        return;
    Float32 peak = 0.0f;
    for ( size_t i=0; i<m_emission.size(); ++i )
        peak = std::max( peak, m_emission[ i ] );
    if ( !( peak > 0.0f ) )
        return;
    TByteVector light( m_emission.size() );
    for ( size_t i=0; i<light.size(); ++i )
        light[ i ] = MATH::NormalizedToByte( MATH::LinearToSrgb( Limited( m_emission[ i ] / peak ) ) );
    fill.Fill( m_isSolid, light, 3, 0, 3 );
    isEven = true;
    for ( UInt32 c=0; c<3; ++c )
        isEven = IsEven( m_isSolid, light, 3, c, value[ c ] ) && isEven;
    for ( UInt32 c=0; c<3; ++c )
        result.emissionFactor[ c ] = isEven ? peak * MATH::SrgbToLinear( (Float32) value[ c ] / 255.0f ) : peak;
    if ( !isEven )
        result.emission = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &light[ 0 ], m_side, m_side, IMAGE::PSF_RGB, GUCEF::DATATYPE_UINT8 ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CSurfaceTransferBaker::OcclusionReach = 0.2f;
const Float32 CSurfaceTransferBaker::CurvatureReach = 0.015f;

/*-------------------------------------------------------------------------*/

CSurfaceTransferBaker::CInput::CInput( void )
    : source( GUCEF_NULL )
    , target( GUCEF_NULL )
    , uvSets()
    , isSameTriangles( false )
    , hiddenTriangles()
    , occluders( GUCEF_NULL )
    , isOccluder()
    , jointParents()
    , masks()
    , up( 0.0f, 1.0f, 0.0f )
    , lowestHeight( 0.0f )
    , highestHeight( 0.0f )
    , side( 0 )
    , threadCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTransferBaker::CResult::CResult( void )
    : colour()
    , normal()
    , normalisedNormal()
    , surface()
    , emission()
    , missed()
    , roughnessFactor( 1.0f )
    , metalnessFactor( 0.0f )
    , hasOcclusion( false )
    , coveredTexels( 0 )
    , missedPart( 0.0f )
    , largestDeviation( 0.0f )
    , partBeyond( 0.0f )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
        colourFactor[ c ] = 1.0f;
    for ( UInt32 c=0; c<3; ++c )
        emissionFactor[ c ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferBaker::Bake( const CInput& input, const CSurfaceTransferSettings& settings, CResult& result, CORE::CString& problem )
{GUCEF_TRACE;

    result = CResult();
    if ( GUCEF_NULL == input.source || GUCEF_NULL == input.target )
    {
        problem = "there is no source or no target";
        return false;
    }
    CBakeWork work( input, settings );
    if ( !work.Prepare( problem ) )
        return false;
    if ( !CPieceWork( work, work.GetPieceCount() ).Run( input.threadCount ) )
    {
        problem = "a part of the texture could not be baked";
        return false;
    }
    work.Finish( result );
    if ( 0 == result.coveredTexels )
    {
        problem = "no texel is on the surface";
        return false;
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
