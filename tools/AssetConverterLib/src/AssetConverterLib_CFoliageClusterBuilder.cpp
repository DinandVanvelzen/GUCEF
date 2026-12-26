/*
 *  AssetConverterLib: makes the cluster cards of a tree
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

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_GEOMETRY_CONVEXHULL2D_H
#include "gucefGEOMETRY_ConvexHull2D.h"
#define GUCEF_GEOMETRY_CONVEXHULL2D_H
#endif /* GUCEF_GEOMETRY_CONVEXHULL2D_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_IMAGE_CCHANNELOPERATIONS_H
#include "gucefIMAGE_CChannelOperations.h"
#define GUCEF_IMAGE_CCHANNELOPERATIONS_H
#endif /* GUCEF_IMAGE_CCHANNELOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H
#include "AssetConverterLib_CFoliageCardReducer.h"
#define ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H
#endif /* ASSETCONVERTERLIB_CFOLIAGECARDREDUCER_H ? */

#ifndef ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#include "AssetConverterLib_CIPieceProcessor.h"
#define ASSETCONVERTERLIB_CIPIECEPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIPIECEPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#include "AssetConverterLib_CMeshSimplifyLevel.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYLEVEL_H ? */

#ifndef ASSETCONVERTERLIB_CPIECEWORK_H
#include "AssetConverterLib_CPieceWork.h"
#define ASSETCONVERTERLIB_CPIECEWORK_H
#endif /* ASSETCONVERTERLIB_CPIECEWORK_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "AssetConverterLib_CFoliageClusterBuilder.h"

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

const Float32 CFoliageClusterBuilder::AlphaCutoff = 0.5f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::TFloat32Vector3D TVec;
typedef CMaterialSurfaceSampler TSampler;
typedef CFoliageClusterBuilder::TUInt32Vector TUInt32Vector;
typedef CFoliageClusterBuilder::TBoolVector TBoolVector;
typedef MATH::CTPoint2D< Float32 > TPoint2D;
typedef GUCEF::vector< TPoint2D > TPoint2DVector;
typedef GUCEF::vector< Float32 > TFloatVector;

static const UInt32 DirectionCount = 32;        /**< of the silhouettes, all over the upper half */
static const UInt32 SilhouetteSide = 24;        /**< the rays along a side of a silhouette that is only measured */
static const UInt32 OutlineSide = 96;           /**< the same where the outline follows from it */
static const UInt32 SamplesPerSide = 4;         /**< of a texel */
static const UInt32 MeansSteps = 12;            /**< the rounds that group the cards */
static const UInt32 MaxLayers = 64;             /**< the surfaces that a ray passes at most */
static const UInt32 AtlasGap = 8;               /**< texels between two planes */
static const UInt32 AtlasBlock = 4;             /**< the planes start at whole blocks of the texture compression */
static const UInt32 SmallestAtlas = 128;

/** What the way that a card faces counts next to its place, when a group has about its mean size */
static const Float32 FacingWeight = 0.75f;

/** What the thickness of a group counts next to the error of its silhouette */
static const Float32 ThicknessWeight = 0.15f;

/** What it counts that a plane faces as the leaves of its group are lit: the side of a crown that is away from the light must not show leaves of the lit side */
static const Float32 LitWeight = 0.12f;

/** The error that is left when a group gets a second plane, as a part of the one before, for that to pay */
static const Float32 SplitGain = 0.8f;

/** The part of the triangles that the trunk gets */
static const Float32 TrunkPart = 0.2f;

/** A plane shows no more than this many times the area that its leaves cover from its front, for the views that see it at an angle */
static const Float32 MostGain = 1.6f;

/** The texels around one that its opacity goes by */
static const Int32 SpreadTexels = 2;

/** The elevations that cameras look from count most */
static const Float32 LowViewSine = 0.6428f, HighViewSine = 0.9659f, OtherViewWeight = 0.4f;

/** A part of the foliage that stays together: a card, or a triangle of what is no card */
class CElement
{
    public:

    UInt32 subMesh;                 /**< of the mesh with the leaves */
    UInt32 firstTriangle;
    UInt32 triangles;
    TVec centre;
    TVec normal;                    /**< of the shape; the sign has no meaning */
    TVec lit;                       /**< the mean of the normals that light it, as long as they agree */
    Float32 area;
    UInt32 group;
};
typedef GUCEF::vector< CElement > TElementVector;

/** The triangle of a submesh that a triangle of a hierarchy is */
class CTriangleReference
{
    public:

    UInt32 subMesh;
    UInt32 triangle;
};

/*-------------------------------------------------------------------------*/

TVec
ToUnit( const TVec& v, const TVec& other )
{GUCEF_TRACE;

    TVec unit( other );
    v.TryNormalize( unit, 1.0e-12f );
    return unit;
}

/*-------------------------------------------------------------------------*/

/** Directions that are spread evenly over the upper half */
void
MakeDirections( UInt32 count, Float32 lowestSine, GUCEF::vector< TVec >& directions )
{GUCEF_TRACE;

    const Float32 turn = 2.39996323f;
    for ( UInt32 d=0; d<count; ++d )
    {
        const Float32 y = lowestSine + ( 1.0f - lowestSine ) * ( (Float32) d + 0.5f ) / (Float32) count;
        const Float32 r = sqrtf( std::max( 0.0f, 1.0f - y * y ) );
        directions.push_back( TVec( r * cosf( turn * (Float32) d ), y, r * sinf( turn * (Float32) d ) ) );
    }
}

/*-------------------------------------------------------------------------*/

/** The axes of a plane: 'right' level, 'up' the way up */
void
MakeAxes( const TVec& normal, TVec& right, TVec& up )
{GUCEF_TRACE;

    right = ToUnit( TVec( 0.0f, 1.0f, 0.0f ).Cross( normal ), TVec( 1.0f, 0.0f, 0.0f ) );
    if ( normal.y > 0.9999f )
        right = TVec( 1.0f, 0.0f, 0.0f );
    up = normal.Cross( right );
}

/*-------------------------------------------------------------------------*/

/** Triangles that rays can be sent at, with what their materials let through */
class CRayTarget
{
    public:

    explicit CRayTarget( const TSampler& sampler );

    void Add( UInt32 subMesh, UInt32 firstTriangle, UInt32 triangles );

    bool Finish( void );

    /** The largest distance of a vertex from a place */
    Float32 GetReach( const TVec& from ) const;

    /** The nearest surface that is drawn for an eye where the ray starts; false for none */
    bool Find( TVec origin, const TVec& direction, Float32 length, TSampler::CHit& hit, bool& isBack ) const;

    private:

    CRayTarget( const CRayTarget& src );              /**< not implemented */
    CRayTarget& operator=( const CRayTarget& src );   /**< not implemented */

    const TSampler& m_sampler;
    GEOMETRY::TFloat32TriangleMesh m_triangles;
    GEOMETRY::TFloat32MeshBvh m_tree;
    GUCEF::vector< CTriangleReference > m_references;
};

/*-------------------------------------------------------------------------*/

CRayTarget::CRayTarget( const TSampler& sampler )
    : m_sampler( sampler )
    , m_triangles()
    , m_tree()
    , m_references()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRayTarget::Add( UInt32 subMesh, UInt32 firstTriangle, UInt32 triangles )
{GUCEF_TRACE;

    const CAssetSubMesh& source = m_sampler.GetMesh()->subMeshes[ subMesh ];
    for ( UInt32 t=firstTriangle; t<firstTriangle+triangles; ++t )
    {
        const UInt32 first = m_triangles.GetVertexCount();
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32* const p = &source.m_positions[ (size_t) source.m_indices[ (size_t) t*3+c ] * 3 ];
            m_triangles.AddVertex( GEOMETRY::TFloat32TriangleMesh::TPoint( p[ 0 ], p[ 1 ], p[ 2 ] ) );
        }
        m_triangles.AddTriangle( first, first + 1, first + 2 );
        CTriangleReference reference;
        reference.subMesh = subMesh;
        reference.triangle = t;
        m_references.push_back( reference );
    }
}

/*-------------------------------------------------------------------------*/

bool
CRayTarget::Finish( void )
{GUCEF_TRACE;

    return m_tree.Build( m_triangles );
}

/*-------------------------------------------------------------------------*/

Float32
CRayTarget::GetReach( const TVec& from ) const
{GUCEF_TRACE;

    Float32 most = 0.0f;
    for ( UInt32 v=0; v<m_triangles.GetVertexCount(); ++v )
    {
        const GEOMETRY::TFloat32TriangleMesh::TPoint& p = m_triangles.vertices[ v ];
        most = std::max( most, ( TVec( p.x, p.y, p.z ) - from ).GetSquaredLength() );
    }
    return sqrtf( most );
}

/*-------------------------------------------------------------------------*/

bool
CRayTarget::Find( TVec origin, const TVec& direction, Float32 length, TSampler::CHit& hit, bool& isBack ) const
{GUCEF_TRACE;

    const GEOMETRY::CTRay3D< Float32 >::TDirection unit = GEOMETRY::CTRay3D< Float32 >::TDirection::FromNormalized( direction );
    const Float32 step = length * 1.0e-5f;
    for ( UInt32 layer=0; layer<MaxLayers && length > 0.0f; ++layer )
    {
        GEOMETRY::TFloat32MeshBvh::TRayHit found;
        if ( !m_tree.RayCast( GEOMETRY::CTRay3D< Float32 >( GEOMETRY::CTRay3D< Float32 >::TPoint( origin.x, origin.y, origin.z ), unit ), length, found ) || found.featureIndex < 0 )
            return false;
        const CTriangleReference& reference = m_references[ (size_t) found.featureIndex ];
        const TSampler::CSurface& surface = m_sampler.GetSurface( reference.subMesh );
        hit.subMesh = reference.subMesh;
        hit.triangle = reference.triangle;
        hit.u = found.u;
        hit.v = found.v;
        hit.footprint = 0.0f;
        TVec face( 0.0f, 1.0f, 0.0f );
        m_sampler.GetFaceNormal( hit.subMesh, hit.triangle, face );
        isBack = face.Dot( direction ) > 0.0f;
        bool isDrawn = !isBack || surface.doubleSided;
        if ( isDrawn && ALPHAMODE_OPAQUE != surface.alphaMode )
        {
            Float32 colour[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
            m_sampler.SampleColour( hit, colour );
            isDrawn = colour[ 3 ] >= ( ALPHAMODE_MASK == surface.alphaMode ? surface.alphaCutoff : CFoliageClusterBuilder::AlphaCutoff );
        }
        if ( isDrawn )
            return true;
        origin += direction * ( found.distance + step );
        length -= found.distance + step;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** A group of leaves with its plane and its place in the atlas */
class CPlane
{
    public:

    explicit CPlane( const TSampler& sampler );

    /** Takes the elements over and finds their plane; false when there is nothing to see */
    bool Set( const TElementVector& elements, const TUInt32Vector& members, const GUCEF::vector< TVec >& directions );

    /** Finds the outline and turns the axes so that it fills its rectangle; false when nothing is covered */
    bool FindOutline( UInt32 maxCorners );

    /** The area that the outline gains when it loses the corner that costs least; below 0 when it can lose none */
    Float32 GetCornerCost( UInt32& corner ) const;

    void RemoveCorner( UInt32 corner );

    void MeasureOutline( void );

    CRayTarget target;
    TUInt32Vector members;              /**< the elements */
    TVec centre;                        /**< on the plane */
    TVec normal;
    TVec right;
    TVec up;
    Float32 radius;                     /**< around the centre, of all vertices */
    Float32 size;                       /**< the area of the silhouette in the direction of the normal */
    Float32 error;                      /**< of the silhouettes from all directions */
    Float32 gain;                       /**< the area that its leaves show from the directions of a camera above against what the plane shows of its own */
    bool isFinal;                       /**< a second plane does not pay */
    UInt32 sides;
    TPoint2DVector outline;             /**< in the axes, counter-clockwise */
    Float32 low[ 2 ];
    Float32 high[ 2 ];
    UInt32 texel[ 2 ];                  /**< the place in the atlas */
    UInt32 texels[ 2 ];

    private:

    CPlane( const CPlane& src );              /**< not implemented */
    CPlane& operator=( const CPlane& src );   /**< not implemented */

    /** The covered part of a picture along a direction, and which of its cells are covered */
    Float32 GetSilhouette( const TVec& direction, const TVec& x, const TVec& y, UInt32 side, TBoolVector* cells ) const;
};
typedef GUCEF::vector< CPlane* > TPlaneVector;

/*-------------------------------------------------------------------------*/

CPlane::CPlane( const TSampler& sampler )
    : target( sampler )
    , members()
    , centre( 0.0f, 0.0f, 0.0f )
    , normal( 0.0f, 1.0f, 0.0f )
    , right( 1.0f, 0.0f, 0.0f )
    , up( 0.0f, 0.0f, -1.0f )
    , radius( 0.0f )
    , size( 0.0f )
    , error( 0.0f )
    , gain( 1.0f )
    , isFinal( false )
    , sides( 1 )
    , outline()
{GUCEF_TRACE;

    low[ 0 ] = low[ 1 ] = high[ 0 ] = high[ 1 ] = 0.0f;
    texel[ 0 ] = texel[ 1 ] = texels[ 0 ] = texels[ 1 ] = 0;
}

/*-------------------------------------------------------------------------*/

Float32
CPlane::GetSilhouette( const TVec& direction, const TVec& x, const TVec& y, UInt32 side, TBoolVector* cells ) const
{GUCEF_TRACE;

    UInt32 covered = 0;
    if ( GUCEF_NULL != cells )
        cells->assign( (size_t) side * side, false );
    TSampler::CHit hit;
    bool isBack = false;
    for ( UInt32 row=0; row<side; ++row )
        for ( UInt32 column=0; column<side; ++column )
        {
            const Float32 a = ( ( (Float32) column + 0.5f ) / (Float32) side * 2.0f - 1.0f ) * radius, b = ( ( (Float32) row + 0.5f ) / (Float32) side * 2.0f - 1.0f ) * radius;
            if ( !target.Find( centre + x * a + y * b + direction * ( radius * 1.01f ), direction * -1.0f, radius * 2.02f, hit, isBack ) )
                continue;
            ++covered;
            if ( GUCEF_NULL != cells )
                (*cells)[ (size_t) row * side + column ] = true;
        }
    return 4.0f * radius * radius * (Float32) covered / (Float32) ( side * side );
}

/*-------------------------------------------------------------------------*/

bool
CPlane::Set( const TElementVector& elements, const TUInt32Vector& ofGroup, const GUCEF::vector< TVec >& directions )
{GUCEF_TRACE;

    members = ofGroup;
    Float32 area = 0.0f;
    TVec sum( 0.0f, 0.0f, 0.0f ), lit( 0.0f, 0.0f, 0.0f );
    for ( size_t m=0; m<members.size(); ++m )
    {
        const CElement& element = elements[ members[ m ] ];
        lit += element.lit * element.area;
        target.Add( element.subMesh, element.firstTriangle, element.triangles );
        sum += element.centre * element.area;
        area += element.area;
    }
    if ( !( area > 0.0f ) || !target.Finish() )
        return false;
    centre = sum / area;
    lit = lit / area;
    radius = target.GetReach( centre );
    if ( !( radius > 0.0f ) )
        return false;

    TFloatVector covers( directions.size(), 0.0f ), weights( directions.size(), 1.0f );
    Float32 all = 0.0f;
    for ( size_t d=0; d<directions.size(); ++d )
    {
        TVec x, y;
        MakeAxes( directions[ d ], x, y );
        covers[ d ] = GetSilhouette( directions[ d ], x, y, SilhouetteSide, GUCEF_NULL );
        weights[ d ] = directions[ d ].y >= LowViewSine && directions[ d ].y <= HighViewSine ? 1.0f : OtherViewWeight;
        all += covers[ d ] * weights[ d ];
    }
    if ( !( all > 0.0f ) )
        return false;
    size_t best = directions.size();
    Float32 bestCost = 0.0f;
    for ( size_t c=0; c<directions.size(); ++c )
    {
        if ( !( covers[ c ] > 0.0f ) )
            continue;
        Float32 different = 0.0f, thickness = 0.0f;
        for ( size_t d=0; d<directions.size(); ++d )
            different += weights[ d ] * fabsf( covers[ c ] * fabsf( directions[ c ].Dot( directions[ d ] ) ) - covers[ d ] );
        for ( size_t m=0; m<members.size(); ++m )
        {
            const Float32 off = ( elements[ members[ m ] ].centre - centre ).Dot( directions[ c ] );
            thickness += off * off * elements[ members[ m ] ].area;
        }
        const Float32 found = different / all, cost = found + ThicknessWeight * sqrtf( thickness / area ) / radius - LitWeight * lit.Dot( directions[ c ] );
        if ( best == directions.size() || cost < bestCost )
        {
            best = c;
            bestCost = cost;
            error = found;
        }
    }
    if ( best == directions.size() )
        return false;
    normal = directions[ best ];
    size = covers[ best ];
    Float32 wanted = 0.0f, shown = 0.0f;
    for ( size_t d=0; d<directions.size(); ++d )
        if ( directions[ d ].y >= LowViewSine && directions[ d ].y <= HighViewSine )
        {
            wanted += covers[ d ];
            shown += size * fabsf( normal.Dot( directions[ d ] ) );
        }
    gain = shown > 0.0f ? std::max( 1.0f, std::min( MostGain, wanted / shown ) ) : 1.0f;
    MakeAxes( normal, right, up );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPlane::FindOutline( UInt32 maxCorners )
{GUCEF_TRACE;

    TBoolVector cells;
    GetSilhouette( normal, right, up, OutlineSide, &cells );
    TPoint2DVector points;
    const Float32 cell = 2.0f * radius / (Float32) OutlineSide;
    for ( UInt32 row=0; row<OutlineSide; ++row )
        for ( UInt32 column=0; column<OutlineSide; ++column )
            if ( cells[ (size_t) row * OutlineSide + column ] )
                for ( UInt32 k=0; k<4; ++k )
                    points.push_back( TPoint2D( (Float32) ( column + ( k & 1 ) ) * cell - radius, (Float32) ( row + ( k >> 1 ) ) * cell - radius ) );
    TUInt32Vector hull;
    if ( points.empty() || GEOMETRY::ConvexHull2DIndices( &points[ 0 ], (UInt32) points.size(), hull ) < 3 )
        return false;

    // the axes along the side of the outline that gives the smallest rectangle
    Float32 bestArea = -1.0f, cosine = 1.0f, sine = 0.0f;
    for ( size_t h=0; h<hull.size(); ++h )
    {
        const TPoint2D& a = points[ hull[ h ] ];
        const TPoint2D& b = points[ hull[ ( h+1 ) % hull.size() ] ];
        const Float32 dx = b.x - a.x, dy = b.y - a.y, length = sqrtf( dx * dx + dy * dy );
        if ( !( length > 0.0f ) )
            continue;
        const Float32 c = dx / length, s = dy / length;
        Float32 least[ 2 ] = { 0.0f, 0.0f }, most[ 2 ] = { 0.0f, 0.0f };
        for ( size_t p=0; p<hull.size(); ++p )
        {
            const Float32 at[ 2 ] = { points[ hull[ p ] ].x * c + points[ hull[ p ] ].y * s, points[ hull[ p ] ].y * c - points[ hull[ p ] ].x * s };
            for ( UInt32 k=0; k<2; ++k )
            {
                least[ k ] = 0 == p ? at[ k ] : std::min( least[ k ], at[ k ] );
                most[ k ] = 0 == p ? at[ k ] : std::max( most[ k ], at[ k ] );
            }
        }
        const Float32 area = ( most[ 0 ] - least[ 0 ] ) * ( most[ 1 ] - least[ 1 ] );
        if ( bestArea < 0.0f || area < bestArea * 0.999f )
        {
            bestArea = area;
            cosine = c;
            sine = s;
        }
    }
    const TVec x = right * cosine + up * sine, y = up * cosine - right * sine;
    right = x;
    up = y;
    outline.clear();
    for ( size_t h=0; h<hull.size(); ++h )
        outline.push_back( TPoint2D( points[ hull[ h ] ].x * cosine + points[ hull[ h ] ].y * sine, points[ hull[ h ] ].y * cosine - points[ hull[ h ] ].x * sine ) );
    UInt32 corner = 0;
    while ( outline.size() > maxCorners && GetCornerCost( corner ) >= 0.0f )
        RemoveCorner( corner );
    MeasureOutline();
    return true;
}

/*-------------------------------------------------------------------------*/

/** Where the sides before and behind the side from corner 'c' on meet; false when they do not */
bool
FindMeeting( const TPoint2DVector& outline, size_t c, TPoint2D& meeting )
{GUCEF_TRACE;

    const size_t count = outline.size();
    const TPoint2D& a = outline[ ( c + count - 1 ) % count ];
    const TPoint2D& b = outline[ c ];
    const TPoint2D& d = outline[ ( c + 1 ) % count ];
    const TPoint2D& e = outline[ ( c + 2 ) % count ];
    const Float32 ux = b.x - a.x, uy = b.y - a.y, vx = d.x - e.x, vy = d.y - e.y;
    const Float32 crossing = ux * vy - uy * vx;
    if ( !( fabsf( crossing ) > 1.0e-6f * sqrtf( ( ux * ux + uy * uy ) * ( vx * vx + vy * vy ) ) ) )
        return false;
    const Float32 along = ( ( d.x - b.x ) * vy - ( d.y - b.y ) * vx ) / crossing, back = ( ( d.x - b.x ) * uy - ( d.y - b.y ) * ux ) / crossing;
    if ( !( along >= 0.0f ) || !( back >= 0.0f ) )
        return false;
    meeting = TPoint2D( b.x + ux * along, b.y + uy * along );
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CPlane::GetCornerCost( UInt32& corner ) const
{GUCEF_TRACE;

    Float32 least = -1.0f;
    if ( outline.size() <= 4 )
        return least;
    for ( size_t c=0; c<outline.size(); ++c )
    {
        TPoint2D meeting;
        if ( !FindMeeting( outline, c, meeting ) )
            continue;
        const TPoint2D& a = outline[ c ];
        const TPoint2D& b = outline[ ( c+1 ) % outline.size() ];
        const Float32 area = 0.5f * fabsf( ( b.x - a.x ) * ( meeting.y - a.y ) - ( b.y - a.y ) * ( meeting.x - a.x ) );
        if ( least < 0.0f || area < least )
        {
            least = area;
            corner = (UInt32) c;
        }
    }
    return least;
}

/*-------------------------------------------------------------------------*/

void
CPlane::RemoveCorner( UInt32 corner )
{GUCEF_TRACE;

    TPoint2D meeting;
    if ( !FindMeeting( outline, corner, meeting ) )
        return;
    outline[ corner ] = meeting;
    outline.erase( outline.begin() + ( corner + 1 ) % outline.size() );
}

/*-------------------------------------------------------------------------*/

void
CPlane::MeasureOutline( void )
{GUCEF_TRACE;

    for ( size_t p=0; p<outline.size(); ++p )
    {
        const Float32 at[ 2 ] = { outline[ p ].x, outline[ p ].y };
        for ( UInt32 k=0; k<2; ++k )
        {
            low[ k ] = 0 == p ? at[ k ] : std::min( low[ k ], at[ k ] );
            high[ k ] = 0 == p ? at[ k ] : std::max( high[ k ], at[ k ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The planes of a tree, taken down with it */
class CPlaneList
{
    public:

    CPlaneList( void ) : planes() {}
    ~CPlaneList();

    TPlaneVector planes;

    private:

    CPlaneList( const CPlaneList& src );              /**< not implemented */
    CPlaneList& operator=( const CPlaneList& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

CPlaneList::~CPlaneList()
{GUCEF_TRACE;

    for ( size_t p=0; p<planes.size(); ++p )
        GUCEF_DELETE planes[ p ];
}

/*-------------------------------------------------------------------------*/

/** From the largest to the smallest by a value, equal ones by their index */
class CLargerFirst
{
    public:

    explicit CLargerFirst( const TFloatVector& values ) : m_values( values ) {}

    bool operator()( UInt32 a, UInt32 b ) const { return m_values[ a ] != m_values[ b ] ? m_values[ a ] > m_values[ b ] : a < b; }

    private:

    const TFloatVector& m_values;
};

/*-------------------------------------------------------------------------*/

/** Puts the elements into groups by place and by the way they face */
void
GroupElements( TElementVector& elements, UInt32 count, GUCEF::vector< TUInt32Vector >& groups )
{GUCEF_TRACE;

    count = std::min( count, (UInt32) elements.size() );
    TVec middle( 0.0f, 0.0f, 0.0f );
    Float32 area = 0.0f, reach = 0.0f;
    for ( size_t e=0; e<elements.size(); ++e )
    {
        middle += elements[ e ].centre * elements[ e ].area;
        area += elements[ e ].area;
    }
    middle = area > 0.0f ? middle / area : elements[ 0 ].centre;

    // the first is the outermost, each next one the furthest from those there are
    TFloatVector distances( elements.size(), 0.0f );
    for ( size_t e=0; e<elements.size(); ++e )
    {
        distances[ e ] = ( elements[ e ].centre - middle ).GetSquaredLength();
        reach = std::max( reach, distances[ e ] );
    }
    reach = sqrtf( reach );
    const Float32 mean = std::max( 1.2f * reach / powf( (Float32) count, 1.0f / 3.0f ), 1.0e-6f ), scale = 1.0f / ( mean * mean );
    GUCEF::vector< TVec > centres, normals;
    for ( UInt32 g=0; g<count; ++g )
    {
        size_t furthest = 0;
        for ( size_t e=1; e<elements.size(); ++e )
            if ( distances[ e ] > distances[ furthest ] )
                furthest = e;
        centres.push_back( elements[ furthest ].centre );
        normals.push_back( elements[ furthest ].normal );
        for ( size_t e=0; e<elements.size(); ++e )
        {
            const Float32 away = ( elements[ e ].centre - centres.back() ).GetSquaredLength();
            distances[ e ] = 0 == g ? away : std::min( distances[ e ], away );
        }
    }
    for ( UInt32 step=0; step<MeansSteps; ++step )
    {
        bool isChanged = 0 == step;
        for ( size_t e=0; e<elements.size(); ++e )
        {
            UInt32 best = 0;
            Float32 least = 0.0f;
            for ( UInt32 g=0; g<count; ++g )
            {
                const Float32 facing = elements[ e ].normal.Dot( normals[ g ] );
                const Float32 cost = ( elements[ e ].centre - centres[ g ] ).GetSquaredLength() * scale + FacingWeight * ( 1.0f - facing * facing );
                if ( 0 == g || cost < least )
                {
                    least = cost;
                    best = g;
                }
            }
            isChanged = isChanged || best != elements[ e ].group;
            elements[ e ].group = best;
        }
        if ( !isChanged )
            break;
        GUCEF::vector< TVec > places( count, TVec( 0.0f, 0.0f, 0.0f ) ), facings( count, TVec( 0.0f, 0.0f, 0.0f ) );
        TFloatVector areas( count, 0.0f );
        for ( size_t e=0; e<elements.size(); ++e )
        {
            const CElement& element = elements[ e ];
            places[ element.group ] += element.centre * element.area;
            facings[ element.group ] += element.normal * ( element.normal.Dot( normals[ element.group ] ) < 0.0f ? -element.area : element.area );
            areas[ element.group ] += element.area;
        }
        for ( UInt32 g=0; g<count; ++g )
            if ( areas[ g ] > 0.0f )
            {
                centres[ g ] = places[ g ] / areas[ g ];
                normals[ g ] = ToUnit( facings[ g ], normals[ g ] );
            }
    }
    GUCEF::vector< TUInt32Vector > all( count );
    for ( size_t e=0; e<elements.size(); ++e )
        all[ elements[ e ].group ].push_back( (UInt32) e );
    for ( UInt32 g=0; g<count; ++g )
        if ( !all[ g ].empty() )
            groups.push_back( all[ g ] );
}

/*-------------------------------------------------------------------------*/

/** Splits a group into two by the way its elements face; false when they all face much the same way */
bool
SplitGroup( const TElementVector& elements, const TUInt32Vector& members, const GUCEF::vector< TVec >& directions, TUInt32Vector halves[ 2 ] )
{GUCEF_TRACE;

    size_t axes[ 2 ] = { 0, 0 };
    for ( UInt32 a=0; a<2; ++a )
    {
        Float32 most = -1.0f;
        for ( size_t d=0; d<directions.size(); ++d )
        {
            Float32 sum = 0.0f;
            for ( size_t m=0; m<members.size(); ++m )
            {
                const CElement& element = elements[ members[ m ] ];
                const Float32 facing = element.normal.Dot( directions[ d ] ), first = 0 == a ? 0.0f : element.normal.Dot( directions[ axes[ 0 ] ] );
                sum += element.area * std::max( 0.0f, facing * facing - first * first );
            }
            if ( sum > most )
            {
                most = sum;
                axes[ a ] = d;
            }
        }
    }
    Float32 areas[ 2 ] = { 0.0f, 0.0f };
    for ( size_t m=0; m<members.size(); ++m )
    {
        const CElement& element = elements[ members[ m ] ];
        const UInt32 half = fabsf( element.normal.Dot( directions[ axes[ 1 ] ] ) ) > fabsf( element.normal.Dot( directions[ axes[ 0 ] ] ) ) ? 1 : 0;
        halves[ half ].push_back( members[ m ] );
        areas[ half ] += element.area;
    }
    return std::min( areas[ 0 ], areas[ 1 ] ) > 0.1f * ( areas[ 0 ] + areas[ 1 ] );
}

/*-------------------------------------------------------------------------*/

/** Puts the planes into rows of the atlas; false when they do not fit */
bool
Pack( TPlaneVector& planes, UInt32 side, Float32 texelsPerUnit )
{GUCEF_TRACE;

    TFloatVector heights( planes.size() );
    TUInt32Vector order( planes.size() );
    for ( size_t p=0; p<planes.size(); ++p )
    {
        for ( UInt32 k=0; k<2; ++k )
        {
            const Float32 wanted = ceilf( ( planes[ p ]->high[ k ] - planes[ p ]->low[ k ] ) * texelsPerUnit ) + 1.0f;
            if ( !( wanted + (Float32) AtlasGap <= (Float32) side ) )
                return false;
            planes[ p ]->texels[ k ] = std::max( 4u, (UInt32) wanted );
        }
        heights[ p ] = (Float32) planes[ p ]->texels[ 1 ];
        order[ p ] = (UInt32) p;
    }
    std::sort( order.begin(), order.end(), CLargerFirst( heights ) );
    UInt32 x = AtlasGap / 2, y = AtlasGap / 2, row = 0;
    for ( size_t o=0; o<order.size(); ++o )
    {
        CPlane& plane = *planes[ order[ o ] ];
        if ( x + plane.texels[ 0 ] + AtlasGap / 2 > side )
        {
            x = AtlasGap / 2;
            y += row;
            row = 0;
        }
        if ( y + plane.texels[ 1 ] + AtlasGap / 2 > side )
            return false;
        plane.texel[ 0 ] = x;
        plane.texel[ 1 ] = y;
        x += ( plane.texels[ 0 ] + AtlasGap + AtlasBlock - 1 ) / AtlasBlock * AtlasBlock;
        row = std::max( row, ( plane.texels[ 1 ] + AtlasGap + AtlasBlock - 1 ) / AtlasBlock * AtlasBlock );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Bakes the planes, one per piece */
class CPlaneBake : public CIPieceProcessor
{
    public:

    CPlaneBake( const TSampler& sampler, const TPlaneVector& planes, UInt32 side, Float32 texelsPerUnit );
    virtual ~CPlaneBake() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ProcessPiece( UInt32 index ) GUCEF_VIRTUAL_OVERRIDE;

    /** The place of a point of a plane in the atlas, in texels */
    void GetTexel( const CPlane& plane, const TPoint2D& point, Float32& x, Float32& y ) const;

    void MakePictures( CFoliageClusterBuilder::CResult& result );

    const GUCEF::vector< TVec >& GetVertexNormals( UInt32 plane ) const { return m_vertexNormals[ plane ]; }
    const GUCEF::vector< TVec >& GetVertexTangents( UInt32 plane ) const { return m_vertexTangents[ plane ]; }

    private:

    CPlaneBake( const CPlaneBake& src );              /**< not implemented */
    CPlaneBake& operator=( const CPlaneBake& src );   /**< not implemented */

    /** Gives the texels of a plane their opacity, so that as many pass the alpha test as the plane has to show */
    void MakeOpacity( const CPlane& plane, const TFloatVector& covers );

    void MakeVertexFrames( UInt32 index, const GUCEF::vector< TVec >& normals, const TFloatVector& covers );

    /** The normal and the tangent that the graphics card has at a point: those of the triangle of the outline that the point is in or next to */
    void GetFrame( UInt32 index, const TPoint2D& point, TVec& normal, TVec& tangent ) const;

    const TSampler& m_sampler;
    const TPlaneVector& m_planes;
    UInt32 m_side;
    Float32 m_texelsPerUnit;
    GUCEF::vector< GUCEF::vector< TVec > > m_vertexNormals;
    GUCEF::vector< GUCEF::vector< TVec > > m_vertexTangents;
    GUCEF::vector< UInt8 > m_colour;        /**< RGBA */
    GUCEF::vector< UInt8 > m_normal;        /**< RGBA */
    GUCEF::vector< UInt8 > m_surface;       /**< RGBA */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CPlaneBake::CPlaneBake( const TSampler& sampler, const TPlaneVector& planes, UInt32 side, Float32 texelsPerUnit )
    : CIPieceProcessor()
    , m_sampler( sampler )
    , m_planes( planes )
    , m_side( side )
    , m_texelsPerUnit( texelsPerUnit )
    , m_vertexNormals( planes.size() )
    , m_vertexTangents( planes.size() )
    , m_colour( (size_t) side * side * 4, 0 )
    , m_normal( (size_t) side * side * 4, 0 )
    , m_surface( (size_t) side * side * 4, 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPlaneBake::~CPlaneBake()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPlaneBake::GetTexel( const CPlane& plane, const TPoint2D& point, Float32& x, Float32& y ) const
{GUCEF_TRACE;

    x = (Float32) plane.texel[ 0 ] + 0.5f + ( point.x - plane.low[ 0 ] ) * m_texelsPerUnit;
    y = (Float32) plane.texel[ 1 ] + 0.5f + ( plane.high[ 1 ] - point.y ) * m_texelsPerUnit;
}

/*-------------------------------------------------------------------------*/

void
CPlaneBake::MakeOpacity( const CPlane& plane, const TFloatVector& covers )
{GUCEF_TRACE;

    const Int32 width = (Int32) plane.texels[ 0 ], height = (Int32) plane.texels[ 1 ];
    TFloatVector values( covers.size(), 0.0f );
    Float32 covered = 0.0f;
    for ( Int32 y=0; y<height; ++y )
        for ( Int32 x=0; x<width; ++x )
        {
            Float32 around = 0.0f;
            for ( Int32 r=std::max( 0, y-SpreadTexels ); r<=std::min( height-1, y+SpreadTexels ); ++r )
                for ( Int32 c=std::max( 0, x-SpreadTexels ); c<=std::min( width-1, x+SpreadTexels ); ++c )
                    around += covers[ (size_t) ( r * width + c ) ];
            const size_t at = (size_t) ( y * width + x );
            values[ at ] = 0.5f * covers[ at ] + 0.5f * around / (Float32) ( ( 2 * SpreadTexels + 1 ) * ( 2 * SpreadTexels + 1 ) );
            covered += covers[ at ];
        }
    TFloatVector sorted( values );
    std::sort( sorted.begin(), sorted.end() );
    const size_t passing = std::max( (size_t) 1, std::min( sorted.size(), (size_t) ( covered * plane.gain + 0.5f ) ) );
    const Float32 least = std::max( 0.004f, sorted[ sorted.size() - passing ] );
    for ( Int32 y=0; y<height; ++y )
        for ( Int32 x=0; x<width; ++x )
        {
            const Float32 value = values[ (size_t) ( y * width + x ) ];
            // 128 of 255 passes, 127 does not
            const UInt32 opacity = value >= least ? std::min( 255u, 128u + (UInt32) ( 127.0f * ( value - least ) / least ) ) : std::min( 127u, (UInt32) ( 128.0f * value / least ) );
            m_colour[ ( (size_t) ( plane.texel[ 1 ] + (UInt32) y ) * m_side + plane.texel[ 0 ] + (UInt32) x ) * 4 + 3 ] = (UInt8) opacity;
        }
}

/*-------------------------------------------------------------------------*/

void
CPlaneBake::MakeVertexFrames( UInt32 index, const GUCEF::vector< TVec >& normals, const TFloatVector& covers )
{GUCEF_TRACE;

    const CPlane& plane = *m_planes[ index ];
    const Float32 reach = 0.35f * std::max( plane.high[ 0 ] - plane.low[ 0 ], plane.high[ 1 ] - plane.low[ 1 ] );
    for ( size_t v=0; v<plane.outline.size(); ++v )
    {
        TVec sum( 0.0f, 0.0f, 0.0f );
        for ( UInt32 row=0; row<plane.texels[ 1 ]; row+=2 )
            for ( UInt32 column=0; column<plane.texels[ 0 ]; column+=2 )
            {
                const size_t at = (size_t) row * plane.texels[ 0 ] + column;
                if ( !( covers[ at ] > 0.0f ) )
                    continue;
                const Float32 dx = plane.low[ 0 ] + (Float32) column / m_texelsPerUnit - plane.outline[ v ].x, dy = plane.high[ 1 ] - (Float32) row / m_texelsPerUnit - plane.outline[ v ].y;
                sum += normals[ at ] * ( covers[ at ] * expf( -( dx * dx + dy * dy ) / ( reach * reach ) ) );
            }
        // the plane has a part, so that leaves that face all ways leave a normal
        const TVec normal = ToUnit( ToUnit( sum, plane.normal ) + plane.normal * 0.25f, plane.normal );
        const TVec along = plane.right - normal * normal.Dot( plane.right );
        m_vertexNormals[ index ].push_back( normal );
        m_vertexTangents[ index ].push_back( ToUnit( along, ToUnit( plane.up - normal * normal.Dot( plane.up ), plane.up ) ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CPlaneBake::GetFrame( UInt32 index, const TPoint2D& point, TVec& normal, TVec& tangent ) const
{GUCEF_TRACE;

    const TPoint2DVector& outline = m_planes[ index ]->outline;
    Float32 best = -1.0e30f, weights[ 3 ] = { 1.0f, 0.0f, 0.0f };
    size_t triangle = 1;
    for ( size_t t=1; t+1<outline.size(); ++t )
    {
        const TPoint2D& a = outline[ 0 ];
        const TPoint2D& b = outline[ t ];
        const TPoint2D& c = outline[ t+1 ];
        const Float32 area = ( b.x - a.x ) * ( c.y - a.y ) - ( b.y - a.y ) * ( c.x - a.x );
        if ( !( area > 0.0f ) )
            continue;
        const Float32 v = ( ( point.x - a.x ) * ( c.y - a.y ) - ( point.y - a.y ) * ( c.x - a.x ) ) / area;
        const Float32 w = ( ( b.x - a.x ) * ( point.y - a.y ) - ( b.y - a.y ) * ( point.x - a.x ) ) / area;
        const Float32 inside = std::min( 1.0f - v - w, std::min( v, w ) );
        if ( inside > best )
        {
            best = inside;
            triangle = t;
            weights[ 0 ] = std::max( 0.0f, 1.0f - v - w );
            weights[ 1 ] = std::max( 0.0f, v );
            weights[ 2 ] = std::max( 0.0f, w );
        }
    }
    const GUCEF::vector< TVec >& normals = m_vertexNormals[ index ];
    const GUCEF::vector< TVec >& tangents = m_vertexTangents[ index ];
    normal = ToUnit( normals[ 0 ] * weights[ 0 ] + normals[ triangle ] * weights[ 1 ] + normals[ triangle+1 ] * weights[ 2 ], normals[ 0 ] );
    tangent = tangents[ 0 ] * weights[ 0 ] + tangents[ triangle ] * weights[ 1 ] + tangents[ triangle+1 ] * weights[ 2 ];
    tangent = ToUnit( tangent - normal * normal.Dot( tangent ), tangents[ 0 ] );
}

/*-------------------------------------------------------------------------*/

bool
CPlaneBake::ProcessPiece( UInt32 index )
{GUCEF_TRACE;

    const CPlane& plane = *m_planes[ index ];
    const size_t count = (size_t) plane.texels[ 0 ] * plane.texels[ 1 ];
    GUCEF::vector< TVec > normals( count, TVec( 0.0f, 0.0f, 0.0f ) );
    TFloatVector covers( count, 0.0f );
    const Float32 texel = 1.0f / m_texelsPerUnit, part = texel / (Float32) SamplesPerSide;
    TSampler::CHit hit;
    TSampler::CSample sample;
    for ( UInt32 row=0; row<plane.texels[ 1 ]; ++row )
        for ( UInt32 column=0; column<plane.texels[ 0 ]; ++column )
        {
            Float32 colour[ 3 ] = { 0.0f, 0.0f, 0.0f }, roughness = 0.0f, metalness = 0.0f;
            TVec normal( 0.0f, 0.0f, 0.0f );
            UInt32 met = 0;
            for ( UInt32 s=0; s<SamplesPerSide*SamplesPerSide; ++s )
            {
                const Float32 x = plane.low[ 0 ] + ( (Float32) column - 0.5f ) * texel + ( (Float32) ( s % SamplesPerSide ) + 0.5f ) * part;
                const Float32 y = plane.high[ 1 ] - ( (Float32) row - 0.5f ) * texel - ( (Float32) ( s / SamplesPerSide ) + 0.5f ) * part;
                bool isBack = false;
                if ( !plane.target.Find( plane.centre + plane.right * x + plane.up * y + plane.normal * ( plane.radius * 1.01f ), plane.normal * -1.0f, plane.radius * 2.02f, hit, isBack ) )
                    continue;
                hit.footprint = part;
                if ( !m_sampler.Sample( hit, sample ) )
                    continue;
                ++met;
                for ( UInt32 c=0; c<3; ++c )
                    colour[ c ] += sample.colour[ c ];
                roughness += sample.roughness;
                metalness += sample.metalness;
                normal += isBack ? sample.normal * -1.0f : sample.normal;
            }
            if ( 0 == met )
                continue;
            const size_t at = (size_t) row * plane.texels[ 0 ] + column, out = (size_t) ( plane.texel[ 1 ] + row ) * m_side + plane.texel[ 0 ] + column;
            const Float32 share = 1.0f / (Float32) met;
            covers[ at ] = (Float32) met / (Float32) ( SamplesPerSide * SamplesPerSide );
            normals[ at ] = ToUnit( normal, plane.normal );
            for ( UInt32 c=0; c<3; ++c )
                m_colour[ out*4+c ] = MATH::NormalizedToByte( MATH::LinearToSrgb( std::max( 0.0f, std::min( 1.0f, colour[ c ] * share ) ) ) );
            m_surface[ out*4 ] = 255;
            m_surface[ out*4+1 ] = MATH::NormalizedToByte( roughness * share );
            m_surface[ out*4+2 ] = MATH::NormalizedToByte( metalness * share );
            m_surface[ out*4+3 ] = m_normal[ out*4+3 ] = 255;
        }

    MakeOpacity( plane, covers );
    MakeVertexFrames( index, normals, covers );
    for ( UInt32 row=0; row<plane.texels[ 1 ]; ++row )
        for ( UInt32 column=0; column<plane.texels[ 0 ]; ++column )
        {
            const size_t at = (size_t) row * plane.texels[ 0 ] + column, out = (size_t) ( plane.texel[ 1 ] + row ) * m_side + plane.texel[ 0 ] + column;
            if ( !( covers[ at ] > 0.0f ) )
                continue;
            TVec normal, tangent;
            GetFrame( index, TPoint2D( plane.low[ 0 ] + (Float32) column * texel, plane.high[ 1 ] - (Float32) row * texel ), normal, tangent );
            // a texture of two channels gives only normals on the front side
            const TVec local = ToUnit( TVec( normals[ at ].Dot( tangent ), normals[ at ].Dot( normal.Cross( tangent ) ), std::max( 0.05f, normals[ at ].Dot( normal ) ) ), TVec( 0.0f, 0.0f, 1.0f ) );
            m_normal[ out*4 ] = MATH::NormalizedToByte( 0.5f + 0.5f * local.x );
            m_normal[ out*4+1 ] = MATH::NormalizedToByte( 0.5f + 0.5f * local.y );
            m_normal[ out*4+2 ] = MATH::NormalizedToByte( 0.5f + 0.5f * local.z );
        }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPlaneBake::MakePictures( CFoliageClusterBuilder::CResult& result )
{GUCEF_TRACE;

    // the colours spread from the texels that have one, with the opacity of the bake kept aside
    GUCEF::vector< UInt8 > opacity( (size_t) m_side * m_side );
    for ( size_t t=0; t<opacity.size(); ++t )
    {
        opacity[ t ] = m_colour[ t*4+3 ];
        m_colour[ t*4+3 ] = m_surface[ t*4+3 ];
    }
    IMAGE::TPixelMapPtr pictures[ 3 ] = { IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &m_colour[ 0 ], m_side, m_side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) ),
                                          IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &m_normal[ 0 ], m_side, m_side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) ),
                                          IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &m_surface[ 0 ], m_side, m_side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) ) };
    for ( UInt32 p=0; p<3; ++p )
        IMAGE::CChannelOperations::DilateColour( *pictures[ p ], m_side );
    UInt8* const colours = static_cast< UInt8* >( pictures[ 0 ]->GetDataPtr() );
    for ( size_t t=0; t<opacity.size(); ++t )
        colours[ t*4+3 ] = opacity[ t ];
    result.colour = pictures[ 0 ];
    IMAGE::CChannelOperations::Swizzle( *pictures[ 1 ], "RGB", result.normal );
    IMAGE::CChannelOperations::Swizzle( *pictures[ 2 ], "RGB", result.surface );
}

/*-------------------------------------------------------------------------*/

/** The reducer that knows the cards of a submesh of foliage, GUCEF_NULL when it is none. The caller deletes it */
CFoliageCardReducer*
FindCards( const CAssetScene& scene, const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    if ( subMesh.m_materialIndex < 0 || (size_t) subMesh.m_materialIndex >= scene.m_materials.size() || subMesh.m_positions.empty() || !subMesh.HasNormals() || subMesh.m_uvSets[ 0 ].empty() )
        return GUCEF_NULL;
    const CAssetMaterial& material = scene.m_materials[ (size_t) subMesh.m_materialIndex ];
    if ( ALPHAMODE_OPAQUE == material.m_alphaMode || CAssetMaterial::DOMAIN_SURFACE != material.m_domain )
        return GUCEF_NULL;
    const UInt32 vertices = subMesh.GetVertexCount();
    for ( size_t i=0; i<subMesh.m_indices.size(); ++i )
        if ( subMesh.m_indices[ i ] >= vertices )
            return GUCEF_NULL;
    CMeshSimplifySettings settings;
    TUInt32Vector places;
    CMeshSimplifier::FindPlaces( subMesh.m_positions, places );
    CFoliageCardReducer* cards = GUCEF_NEW CFoliageCardReducer( subMesh, subMesh.m_indices, places, settings, ALPHAMODE_BLEND == material.m_alphaMode ? CFoliageCardReducer::MATERIAL_BLENDED : CFoliageCardReducer::MATERIAL_CUT_OUT );
    if ( !cards->IsFoliage() )
    {
        GUCEF_DELETE cards;
        cards = GUCEF_NULL;
    }
    return cards;
}

/*-------------------------------------------------------------------------*/

/** Half the diagonal of the box of a mesh, and its middle */
Float32
GetRadius( const CAssetMesh& mesh, TVec& middle )
{GUCEF_TRACE;

    Float32 low[ 3 ] = { 0.0f, 0.0f, 0.0f }, high[ 3 ] = { 0.0f, 0.0f, 0.0f };
    bool isFirst = true;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        for ( size_t p=0; p+2<mesh.subMeshes[ s ].m_positions.size(); p+=3 )
        {
            for ( UInt32 a=0; a<3; ++a )
            {
                const Float32 value = mesh.subMeshes[ s ].m_positions[ p+a ];
                low[ a ] = isFirst ? value : std::min( low[ a ], value );
                high[ a ] = isFirst ? value : std::max( high[ a ], value );
            }
            isFirst = false;
        }
    middle = TVec( low[ 0 ] + high[ 0 ], low[ 1 ] + high[ 1 ], low[ 2 ] + high[ 2 ] ) * 0.5f;
    return ( TVec( high[ 0 ], high[ 1 ], high[ 2 ] ) - middle ).GetLength();
}

/*-------------------------------------------------------------------------*/

/** Adds the triangles as one element */
void
AddElement( const CAssetSubMesh& subMesh, UInt32 index, UInt32 firstTriangle, UInt32 triangles, TElementVector& elements )
{GUCEF_TRACE;

    CElement element;
    element.subMesh = index;
    element.firstTriangle = firstTriangle;
    element.triangles = triangles;
    element.area = 0.0f;
    element.group = 0;
    TVec sum( 0.0f, 0.0f, 0.0f ), facing( 0.0f, 0.0f, 0.0f ), lit( 0.0f, 0.0f, 0.0f );
    for ( UInt32 t=firstTriangle; t<firstTriangle+triangles; ++t )
    {
        TVec corners[ 3 ], normals( 0.0f, 0.0f, 0.0f );
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32* const p = &subMesh.m_positions[ (size_t) subMesh.m_indices[ (size_t) t*3+c ] * 3 ];
            corners[ c ] = TVec( p[ 0 ], p[ 1 ], p[ 2 ] );
            const Float32* const n = &subMesh.m_normals[ (size_t) subMesh.m_indices[ (size_t) t*3+c ] * 3 ];
            normals += TVec( n[ 0 ], n[ 1 ], n[ 2 ] ) / 3.0f;
        }
        const TVec cross = ( corners[ 1 ] - corners[ 0 ] ).Cross( corners[ 2 ] - corners[ 0 ] );
        const Float32 area = 0.5f * cross.GetLength();
        // the back of a card counts as its front
        facing += cross.Dot( facing ) < 0.0f ? cross * -1.0f : cross;
        sum += ( corners[ 0 ] + corners[ 1 ] + corners[ 2 ] ) * ( area / 3.0f );
        lit += normals * area;
        element.area += area;
    }
    if ( !( element.area > 0.0f ) )
        return;
    element.centre = sum / element.area;
    element.lit = lit / element.area;
    element.normal = ToUnit( facing, TVec( 0.0f, 1.0f, 0.0f ) );
    elements.push_back( element );
}

/*-------------------------------------------------------------------------*/

/** A copy of the foliage with the triangles of each element behind each other, and the elements */
void
FindElements( const CAssetScene& scene, const CAssetMesh& mesh, const TBoolVector& isFoliage, CAssetMesh& leaves, TElementVector& elements )
{GUCEF_TRACE;

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        if ( !isFoliage[ s ] )
            continue;
        CFoliageCardReducer* const cards = FindCards( scene, mesh.subMeshes[ s ] );
        if ( GUCEF_NULL == cards )
            continue;
        const UInt32 index = (UInt32) leaves.subMeshes.size();
        leaves.subMeshes.push_back( mesh.subMeshes[ s ] );
        CAssetSubMesh& subMesh = leaves.subMeshes.back();
        subMesh.m_indices.clear();
        for ( UInt32 c=0; c<cards->GetCardCount(); ++c )
        {
            const TUInt32Vector& indices = cards->GetCardIndices( c );
            const UInt32 first = subMesh.GetTriangleCount();
            subMesh.m_indices.insert( subMesh.m_indices.end(), indices.begin(), indices.end() );
            AddElement( subMesh, index, first, (UInt32) ( indices.size() / 3 ), elements );
        }
        const TUInt32Vector& others = cards->GetOtherIndices();
        for ( size_t i=0; i+2<others.size(); i+=3 )
        {
            const UInt32 first = subMesh.GetTriangleCount();
            subMesh.m_indices.insert( subMesh.m_indices.end(), others.begin() + i, others.begin() + i + 3 );
            AddElement( subMesh, index, first, 1, elements );
        }
        GUCEF_DELETE cards;
    }
}

/*-------------------------------------------------------------------------*/

/** Adds what is no foliage with fewer triangles; their number */
UInt32
AddTrunk( const CAssetScene& scene, const CAssetMesh& mesh, const TBoolVector& isFoliage, UInt32 triangles, CAssetMesh& level )
{GUCEF_TRACE;

    CAssetMesh trunk;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        if ( !isFoliage[ s ] && !mesh.subMeshes[ s ].m_indices.empty() )
            trunk.subMeshes.push_back( mesh.subMeshes[ s ] );
    if ( trunk.subMeshes.empty() )
        return 0;
    CMeshSimplifySettings settings;
    settings.m_foliage = CMeshSimplifySettings::FOLIAGE_OFF;
    CAssetMesh reduced;
    CMeshSimplifyLevel made;
    const bool isReduced = trunk.GetTriangleCount() > triangles && CMeshSimplifier::Simplify( scene, trunk, settings, triangles, reduced, made );
    const CAssetMesh& used = isReduced ? reduced : trunk;
    level.subMeshes.insert( level.subMeshes.end(), used.subMeshes.begin(), used.subMeshes.end() );
    return used.GetTriangleCount();
}

/*-------------------------------------------------------------------------*/

/** Adds the vertices and triangles of a plane, with a second side when it needs one */
void
AddPlane( const CPlane& plane, UInt32 index, const CPlaneBake& bake, UInt32 side, CAssetSubMesh& cards )
{GUCEF_TRACE;

    for ( UInt32 s=0; s<plane.sides; ++s )
    {
        const UInt32 first = cards.GetVertexCount();
        for ( size_t v=0; v<plane.outline.size(); ++v )
        {
            const TVec place = plane.centre + plane.right * plane.outline[ v ].x + plane.up * plane.outline[ v ].y;
            const TVec& normal = bake.GetVertexNormals( index )[ v ];
            const TVec& tangent = bake.GetVertexTangents( index )[ v ];
            const Float32 frame[ 10 ] = { place.x, place.y, place.z, normal.x, normal.y, normal.z, tangent.x, tangent.y, tangent.z, 1.0f };
            cards.m_positions.insert( cards.m_positions.end(), frame, frame + 3 );
            cards.m_normals.insert( cards.m_normals.end(), frame + 3, frame + 6 );
            cards.m_tangents.insert( cards.m_tangents.end(), frame + 6, frame + 10 );
            Float32 x = 0.0f, y = 0.0f;
            bake.GetTexel( plane, plane.outline[ v ], x, y );
            cards.m_uvSets[ 0 ].push_back( x / (Float32) side );
            cards.m_uvSets[ 0 ].push_back( y / (Float32) side );
        }
        for ( UInt32 t=1; t+1<(UInt32) plane.outline.size(); ++t )
        {
            cards.m_indices.push_back( first );
            cards.m_indices.push_back( first + ( 0 == s ? t : t + 1 ) );
            cards.m_indices.push_back( first + ( 0 == s ? t + 1 : t ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** A triangle by its vertices, to find its number */
class CNumberedTriangle
{
    public:

    UInt32 vertices[ 3 ];
    UInt32 number;

    CNumberedTriangle( const UInt32* corners, UInt32 index ) : number( index ) { vertices[ 0 ] = corners[ 0 ]; vertices[ 1 ] = corners[ 1 ]; vertices[ 2 ] = corners[ 2 ]; }

    bool operator<( const CNumberedTriangle& other ) const
    {
        for ( UInt32 c=0; c<3; ++c )
            if ( vertices[ c ] != other.vertices[ c ] )
                return vertices[ c ] < other.vertices[ c ];
        return false;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFoliageClusterBuilder::CResult::CResult( void )
    : mesh()
    , colour()
    , normal()
    , surface()
    , sourceTriangles( 0 )
    , clusters( 0 )
    , planes( 0 )
    , cardTriangles( 0 )
    , texelsPerUnit( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFoliageClusterBuilder::FindFoliage( const CAssetScene& scene, const CAssetMesh& mesh, Float32 minRadius, TBoolVector& isFoliage )
{GUCEF_TRACE;

    isFoliage.assign( mesh.subMeshes.size(), false );
    bool hasCutOut = false;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        if ( subMesh.IsSkinned() || !subMesh.m_morphTargets.empty() )
            return false;
        hasCutOut = hasCutOut || ( subMesh.m_materialIndex >= 0 && (size_t) subMesh.m_materialIndex < scene.m_materials.size() && ALPHAMODE_OPAQUE != scene.m_materials[ (size_t) subMesh.m_materialIndex ].m_alphaMode );
    }
    TVec middle;
    if ( !hasCutOut || GetRadius( mesh, middle ) < minRadius )
        return false;
    bool isTree = false;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        CFoliageCardReducer* const cards = FindCards( scene, mesh.subMeshes[ s ] );
        isFoliage[ s ] = GUCEF_NULL != cards;
        isTree = isTree || isFoliage[ s ];
        GUCEF_DELETE cards;
    }
    return isTree;
}

/*-------------------------------------------------------------------------*/

bool
CFoliageClusterBuilder::Build( const CAssetScene& scene, const CAssetMesh& mesh, const TBoolVector& isFoliage, const CFoliageLevelSettings& settings, CResult& result,
                               CConversionReport& report, CORE::CString& problem, UInt32 threadCount )
{GUCEF_TRACE;

    result = CResult();
    result.sourceTriangles = mesh.GetTriangleCount();
    CAssetMesh leaves;
    TElementVector elements;
    if ( isFoliage.size() == mesh.subMeshes.size() )
        FindElements( scene, mesh, isFoliage, leaves, elements );
    if ( elements.empty() )
    {
        problem = "it has no cards of foliage";
        return false;
    }
    TSampler sampler;
    if ( !sampler.SetMesh( scene, leaves, report, problem, TSampler::MAP_COLOUR | TSampler::MAP_NORMAL | TSampler::MAP_ROUGHNESS_METALNESS ) )
        return false;

    result.mesh.name = mesh.name;
    result.mesh.subMeshes.resize( 1 );
    const UInt32 trunkTriangles = AddTrunk( scene, mesh, isFoliage, std::max( 12u, (UInt32) ( TrunkPart * (Float32) settings.m_triangles ) ), result.mesh );
    const UInt32 cardBudget = settings.m_triangles > trunkTriangles + 16 ? settings.m_triangles - trunkTriangles : 16;

    // the groups, and a second plane where one shows too little of its group
    const UInt32 maxPlanes = std::max( 4u, std::min( cardBudget / 5, settings.m_maxClusters + settings.m_maxClusters / 2 ) );
    GUCEF::vector< TVec > directions;
    MakeDirections( DirectionCount, 0.0f, directions );
    GUCEF::vector< TUInt32Vector > groups;
    GroupElements( elements, std::max( 1u, std::min( settings.m_maxClusters, maxPlanes * 3 / 4 ) ), groups );
    CPlaneList list;
    TPlaneVector& planes = list.planes;
    for ( size_t g=0; g<groups.size(); ++g )
    {
        planes.push_back( GUCEF_NEW CPlane( sampler ) );
        if ( !planes.back()->Set( elements, groups[ g ], directions ) )
        {
            GUCEF_DELETE planes.back();
            planes.pop_back();
        }
    }
    result.clusters = (UInt32) planes.size();
    while ( planes.size() < maxPlanes )
    {
        size_t worst = planes.size();
        for ( size_t p=0; p<planes.size(); ++p )
            if ( !planes[ p ]->isFinal && planes[ p ]->members.size() > 1 && ( worst == planes.size() || planes[ p ]->error * planes[ p ]->size > planes[ worst ]->error * planes[ worst ]->size ) )
                worst = p;
        if ( worst == planes.size() )
            break;
        CPlane& whole = *planes[ worst ];
        whole.isFinal = true;
        TUInt32Vector halves[ 2 ];
        if ( !SplitGroup( elements, whole.members, directions, halves ) )
            continue;
        CPlaneList parts;
        bool isGood = true;
        Float32 error = 0.0f;
        for ( UInt32 h=0; h<2 && isGood; ++h )
        {
            parts.planes.push_back( GUCEF_NEW CPlane( sampler ) );
            isGood = parts.planes[ h ]->Set( elements, halves[ h ], directions );
            parts.planes[ h ]->isFinal = true;
            error += parts.planes[ h ]->error * parts.planes[ h ]->size;
        }
        if ( !isGood || error > SplitGain * whole.error * whole.size )
            continue;
        GUCEF_DELETE planes[ worst ];
        planes[ worst ] = parts.planes[ 0 ];
        planes.push_back( parts.planes[ 1 ] );
        parts.planes.clear();
    }

    // the outlines, with the triangles that there are
    const Float32 lowestSine = sinf( settings.m_lowestElevation * MATH::CTMathConstants< Float32 >::Pi() / 180.0f );
    UInt32 triangles = 0;
    for ( size_t p=0; p<planes.size(); )
    {
        CPlane& plane = *planes[ p ];
        if ( !plane.FindOutline( settings.m_maxCorners ) )
        {
            GUCEF_DELETE planes[ p ];
            planes.erase( planes.begin() + p );
            continue;
        }
        // the angle of the plane to the ground against that of the lowest view
        plane.sides = sqrtf( std::max( 0.0f, 1.0f - plane.normal.y * plane.normal.y ) ) > lowestSine ? 2 : 1;
        triangles += (UInt32) ( plane.outline.size() - 2 ) * plane.sides;
        ++p;
    }
    if ( planes.empty() )
    {
        problem = "its foliage covers nothing";
        return false;
    }
    while ( triangles > cardBudget )
    {
        size_t best = planes.size();
        UInt32 bestCorner = 0;
        Float32 least = 0.0f;
        for ( size_t p=0; p<planes.size(); ++p )
        {
            UInt32 corner = 0;
            const Float32 cost = planes[ p ]->GetCornerCost( corner ) / (Float32) planes[ p ]->sides;
            if ( cost >= 0.0f && ( best == planes.size() || cost < least ) )
            {
                best = p;
                bestCorner = corner;
                least = cost;
            }
        }
        if ( best == planes.size() )
            break;
        planes[ best ]->RemoveCorner( bestCorner );
        planes[ best ]->MeasureOutline();
        triangles -= planes[ best ]->sides;
    }

    // from the outside to the inside
    TVec middle;
    const Float32 radius = GetRadius( mesh, middle );
    TFloatVector places( planes.size() );
    TUInt32Vector order( planes.size() );
    for ( size_t p=0; p<planes.size(); ++p )
    {
        places[ p ] = ( planes[ p ]->centre - ( middle - TVec( 0.0f, 0.4f * radius, 0.0f ) ) ).GetLength();
        order[ p ] = (UInt32) p;
    }
    std::sort( order.begin(), order.end(), CLargerFirst( places ) );
    TPlaneVector sorted;
    for ( size_t p=0; p<planes.size(); ++p )
        sorted.push_back( planes[ order[ p ] ] );
    planes = sorted;

    UInt32 side = std::min( SmallestAtlas, settings.m_atlasSize );
    result.texelsPerUnit = settings.m_texelsPerUnit;
    while ( side < settings.m_atlasSize && !Pack( planes, side, result.texelsPerUnit ) )
        side *= 2;
    while ( !Pack( planes, side, result.texelsPerUnit ) )
    {
        result.texelsPerUnit *= 0.97f;
        if ( result.texelsPerUnit * radius < 1.0f )
        {
            problem = "the atlas is too small for its planes";
            return false;
        }
    }
    CPlaneBake bake( sampler, planes, side, result.texelsPerUnit );
    if ( !CPieceWork( bake, (UInt32) planes.size() ).Run( threadCount ) )
    {
        problem = "the bake of its planes failed";
        return false;
    }
    bake.MakePictures( result );
    if ( result.normal.IsNULL() || result.surface.IsNULL() )
    {
        problem = "the pictures of its planes cannot be made";
        return false;
    }
    for ( size_t p=0; p<planes.size(); ++p )
        AddPlane( *planes[ p ], (UInt32) p, bake, side, result.mesh.subMeshes[ 0 ] );
    result.planes = (UInt32) planes.size();
    result.cardTriangles = result.mesh.subMeshes[ 0 ].GetTriangleCount();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CFoliageClusterBuilder::FindUnseen( const CAssetScene& scene, const CAssetMesh& mesh, const TBoolVector& isFoliage, Float32 lowestElevation,
                                    GUCEF::vector< TBoolVector >& unseen, CConversionReport& report )
{GUCEF_TRACE;

    unseen.clear();
    unseen.resize( mesh.subMeshes.size() );
    TSampler sampler;
    CORE::CString problem;
    TVec middle;
    const Float32 reach = 2.0f * GetRadius( mesh, middle );
    if ( isFoliage.size() != mesh.subMeshes.size() || !( reach > 0.0f ) || !sampler.SetMesh( scene, mesh, report, problem, TSampler::MAP_COLOUR ) )
        return 0;
    CRayTarget target( sampler );
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        target.Add( (UInt32) s, 0, mesh.subMeshes[ s ].GetTriangleCount() );
    if ( !target.Finish() )
        return 0;
    GUCEF::vector< TVec > directions;
    MakeDirections( DirectionCount, sinf( lowestElevation * MATH::CTMathConstants< Float32 >::Pi() / 180.0f ), directions );
    static const Float32 points[ 6 ][ 2 ] = { { 0.33f, 0.33f }, { 0.1f, 0.1f }, { 0.8f, 0.1f }, { 0.1f, 0.8f }, { 0.45f, 0.1f }, { 0.1f, 0.45f } };
    UInt32 count = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        if ( !isFoliage[ s ] )
            continue;
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        CFoliageCardReducer* const cards = FindCards( scene, subMesh );
        if ( GUCEF_NULL == cards )
            continue;
        GUCEF::vector< CNumberedTriangle > numbers;
        for ( UInt32 t=0; t<subMesh.GetTriangleCount(); ++t )
            numbers.push_back( CNumberedTriangle( &subMesh.m_indices[ (size_t) t*3 ], t ) );
        std::sort( numbers.begin(), numbers.end() );
        unseen[ s ].assign( subMesh.GetTriangleCount(), false );
        UInt32 inSubMesh = 0;
        for ( UInt32 c=0; c<cards->GetCardCount(); ++c )
        {
            const TUInt32Vector& indices = cards->GetCardIndices( c );
            bool isSeen = false, isTested = false;
            for ( size_t i=0; i+2<indices.size() && !isSeen; i+=3 )
            {
                const Float32* corners[ 3 ];
                for ( UInt32 k=0; k<3; ++k )
                    corners[ k ] = &subMesh.m_positions[ (size_t) indices[ i+k ] * 3 ];
                const GUCEF::vector< CNumberedTriangle >::const_iterator known = std::lower_bound( numbers.begin(), numbers.end(), CNumberedTriangle( &indices[ i ], 0 ) );
                for ( UInt32 p=0; p<6 && !isSeen; ++p )
                {
                    TSampler::CHit at;
                    at.subMesh = (UInt32) s;
                    at.triangle = (*known).number;
                    at.u = points[ p ][ 0 ];
                    at.v = points[ p ][ 1 ];
                    Float32 colour[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
                    sampler.SampleColour( at, colour );
                    if ( colour[ 3 ] < sampler.GetSurface( (UInt32) s ).alphaCutoff )
                        continue;
                    isTested = true;
                    Float32 place[ 3 ];
                    for ( UInt32 a=0; a<3; ++a )
                        place[ a ] = corners[ 0 ][ a ] * ( 1.0f - at.u - at.v ) + corners[ 1 ][ a ] * at.u + corners[ 2 ][ a ] * at.v;
                    for ( size_t d=0; d<directions.size() && !isSeen; ++d )
                    {
                        // from the eye: what is one sided hides only from its front
                        TSampler::CHit met;
                        bool isBack = false;
                        const Float32 off = reach * 0.0005f;
                        isSeen = !target.Find( TVec( place[ 0 ], place[ 1 ], place[ 2 ] ) + directions[ d ] * reach, directions[ d ] * -1.0f, reach - off, met, isBack );
                    }
                }
            }
            if ( isSeen || !isTested )
                continue;
            for ( size_t i=0; i+2<indices.size(); i+=3 )
            {
                const CNumberedTriangle key( &indices[ i ], 0 );
                for ( GUCEF::vector< CNumberedTriangle >::const_iterator n=std::lower_bound( numbers.begin(), numbers.end(), key ); n != numbers.end() && !( key < *n ); ++n )
                    unseen[ s ][ (*n).number ] = true;
            }
            ++inSubMesh;
        }
        // a submesh keeps something
        if ( inSubMesh >= cards->GetCardCount() )
        {
            unseen[ s ].clear();
            inSubMesh = 0;
        }
        else
        if ( 0 == inSubMesh )
            unseen[ s ].clear();
        count += inSubMesh;
        GUCEF_DELETE cards;
    }
    return count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
