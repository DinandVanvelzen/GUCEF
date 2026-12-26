/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CTTUBECENTRELINEFITTER_H
#define GUCEF_GEOMETRY_CTTUBECENTRELINEFITTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_GEOMETRY_CTPOLYLINE3D_H
#include "gucefGEOMETRY_CTPolyline3D.h"
#define GUCEF_GEOMETRY_CTPOLYLINE3D_H
#endif /* GUCEF_GEOMETRY_CTPOLYLINE3D_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#include "gucefGEOMETRY_CTMeshGeodesicDistance.h"
#define GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H
#endif /* GUCEF_GEOMETRY_CTMESHGEODESICDISTANCE_H ? */

/* near and far are macros of the Windows headers, undefine them so they can be used as identifiers */
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Fits the centre line of a tube-shaped part of a mesh (a tail, a tentacle, a rope) between an attach joint inside
 *  the mesh and a tip point on its surface, and places a bone chain along it.
 *
 *  Prepare
 *  - Copies the mesh, welds it by position (weldTolerance), builds the edge graph (CTMeshGeodesicDistance), a
 *    CTMeshBvh and the area of every vertex (a third of the area of its triangles). Allocates; one Prepare per mesh,
 *    then any number of Fit and FindVolumeCentre calls. The workspace is reused across calls: one call at a time.
 *
 *  Fit (geodesic bands)
 *  1. The tip vertex is the welded vertex nearest to params.tip. The anchor ring is the connected set of welded
 *     vertices within anchorRadiusFactor times the local radius (distance from the attach joint to the surface) of the
 *     attach joint that contains the vertex nearest to the joint; a curl or another part that comes close to the joint
 *     is not part of it.
 *  2. Geodesic distance from the tip until every anchor ring vertex is final; the anchor distance is the mean over the
 *     ring.
 *  3. K = max( 4 N, 24 ) bands (or params.bandCount) of equal geodesic width from tip to anchor. For each band the
 *     connected components of its slab (the band and its two neighbours; a band narrower than the mesh edges falls
 *     apart into fragments by itself) are found, and the component with most vertices in or next to the previous
 *     kept component is kept (on the first band: the one holding the tip). This keeps the fit on the tube when a curl
 *     touches the body or the tube touches itself. The band point is the area-weighted centroid of the band's vertices
 *     in the kept component; its radius the area-weighted mean distance to that centroid.
 *  4. Polyline: attach joint, band points from anchor to tip, tip vertex; smoothingPasses Laplacian passes on the
 *     interior points (endpoints fixed).
 *  5. Refinement (refinementPasses, default 2): every interior point moves to the area centroid of the closed
 *     cross-section loop of the plane through it perpendicular to the local polyline direction, choosing the loop
 *     whose centroid is nearest to the point within 2.5 local radii. A loop is not used when its radius is outside
 *     0.5 .. 2 local radii (a cut into another part) or its centroid is more than a local radius away; the point then
 *     keeps its place. Geodesic iso-bands lean on bends (the inner wall is shorter than the outer wall), which moves
 *     band centroids off the axis by a sizeable part of the radius on curls; the planar cut through the selected tube
 *     part removes that bias, and the band step keeps the cut on the right part. The smoothing passes run again after
 *     the refinement.
 *  6. Inside check (insideCheck, closed meshes only): a point outside the mesh (positive GetSignedDistance) is moved to
 *     the volume centre of its closest surface point (FindVolumeCentre).
 *  7. Bone lengths: even (length / N) or tapered (proportional to the local tube radius at the bone middle,
 *     clamped to 0.5 .. 1.5 times the even length, normalised to the total length); joints are placed by arc length
 *     along the polyline. joints[ 0 ] is the attach joint, joints[ N ] the tip; a tool that keeps the existing attach
 *     joint adds joints 1 .. N.
 *  8. Frames: the primary axis of a joint points to its child (the leaf: the direction of its bone); the up axis is
 *     params.attachUp made perpendicular to the first bone, then parallel transported along the chain (the minimal
 *     rotation between consecutive bone directions), so a curled chain has no roll flips.
 *
 *  FindVolumeCentre (a joint inside the volume under a surface click)
 *  - A ray from slightly inside surfacePoint along -surfaceNormal; with an exit q within 3 local radii, the centre is
 *    the middle of surfacePoint and q.
 *  - Otherwise, the area centroid of the cross-section loop through surfacePoint of the plane through it perpendicular
 *    to ( surfacePoint - parentJoint ), among the triangles within 2 local radii of the point one local radius under the
 *    surface; the loop that passes nearest to surfacePoint is used.
 *  - localRadius <= 0 means: a quarter of the distance from the surface point to the parent joint.
 *
 *  Kinds: Float32 and Float64 are exported. Not realtime-safe.
 */
template < typename T >
class GUCEF_GEOMETRY_TEMPLATE_PUBLIC CTTubeCentreLineFitter
{
    public:

    typedef T TValue;
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;
    typedef MATH::CTDirectionVector3D< T > TDirection;
    typedef CTTriangleMesh< T > TMesh;
    typedef CTMeshBvh< T > TBvh;
    typedef CTMeshGeodesicDistance< T > TGeodesic;
    typedef CTPolyline3D< T > TPolyline;
    typedef CTAxisAlignedBox3D< T > TBox;

    enum ESpacing
    {
        SPACING_EVEN = 0 ,
        SPACING_TAPERED
    };

    enum EFitStatus
    {
        FITSTATUS_OK = 0 ,
        FITSTATUS_NOT_PREPARED ,
        FITSTATUS_INVALID_PARAMETERS ,
        FITSTATUS_NO_PATH ,             /**< the anchor ring cannot be reached from the tip over the surface */
        FITSTATUS_DEGENERATE            /**< the centre line has no length */
    };

    class SParameters
    {
        public:

        TPoint attachJoint;             /**< the joint the chain hangs from, inside the mesh */
        TVector attachUp;               /**< the up axis of the attach bone, transported along the chain */
        TPoint tip;                     /**< the clicked chain end on the surface */
        UInt32 boneCount;               /**< N: the chain has N + 1 joints (1 .. 1024) */
        ESpacing spacing;
        UInt32 bandCount;               /**< 0: max( 4 N, 24 ) */
        UInt32 smoothingPasses;
        UInt32 refinementPasses;
        bool insideCheck;
        T anchorRadiusFactor;

        SParameters( void )
            : attachJoint(), attachUp( TVector::UnitY() ), tip(), boneCount( 10 ), spacing( SPACING_TAPERED ), bandCount( 0 )
            , smoothingPasses( 2 ), refinementPasses( 2 ), insideCheck( true ), anchorRadiusFactor( (T) 1.5 )
        {
        }
    };

    class SResult
    {
        public:

        EFitStatus status;
        GUCEF::vector< TPoint > joints;         /**< N + 1 joints, attach joint first, tip last */
        GUCEF::vector< TVector > primaryAxes;   /**< per joint, unit, towards the child */
        GUCEF::vector< TVector > upAxes;        /**< per joint, unit, perpendicular to the primary axis */
        GUCEF::vector< T > radii;               /**< per joint, the local tube radius */
        GUCEF::vector< T > boneLengths;         /**< N bone lengths */
        TPolyline centreLine;                   /**< the fitted centre line, attach joint to tip */
        T length;                               /**< of the centre line */
        T anchorDistance;                       /**< geodesic distance from the tip to the anchor ring */
        UInt32 tipVertex;                       /**< in the welded mesh */
        UInt32 bandCount;                       /**< bands used */
        UInt32 bandPoints;                      /**< bands that gave a point */
        UInt32 refinedPoints;                   /**< points moved by the last refinement pass */
        UInt32 pulledInside;                    /**< points moved by the inside check */

        SResult( void )
            : status( FITSTATUS_NOT_PREPARED ), joints(), primaryAxes(), upAxes(), radii(), boneLengths(), centreLine()
            , length( TTraits::Zero() ), anchorDistance( TTraits::Zero() ), tipVertex( 0 ), bandCount( 0 ), bandPoints( 0 )
            , refinedPoints( 0 ), pulledInside( 0 )
        {
        }
    };

    class SVolumeCentre
    {
        public:

        TPoint centre;
        T localRadius;                  /**< half the inward chord, or the radius of the cross-section loop (sqrt( area / pi )) */
        bool usedCrossSection;

        SVolumeCentre( void ) : centre(), localRadius( TTraits::Zero() ), usedCrossSection( false ) {}
    };

    CTTubeCentreLineFitter( void );

    /** Copies and welds the mesh and builds the search structures (see the class comment); false for an invalid or empty mesh */
    bool Prepare( const TMesh& mesh, const T& weldTolerance );

    GUCEF_GEOMETRY_FORCE_INLINE bool IsPrepared( void ) const { return m_prepared; }
    GUCEF_GEOMETRY_FORCE_INLINE const TMesh& GetWeldedMesh( void ) const { return m_mesh; }
    GUCEF_GEOMETRY_FORCE_INLINE const TBvh& GetBvh( void ) const { return m_bvh; }
    GUCEF_GEOMETRY_FORCE_INLINE const TGeodesic& GetGeodesic( void ) const { return m_geodesic; }
    GUCEF_GEOMETRY_FORCE_INLINE bool IsWeldedMeshClosed( void ) const { return m_closed; }

    /** Fits the chain (see the class comment); also stored in result.status */
    EFitStatus Fit( const SParameters& params, SResult& result );

    /** The volume centre under a surface point (see the class comment); false when neither the chord nor a cross-section gives one */
    bool FindVolumeCentre( const TPoint& surfacePoint, const TVector& surfaceNormal, const TPoint& parentJoint, const T& localRadius, SVolumeCentre& result );

    /**
     *  The area centroid of a closed cross-section loop of the plane ( planePoint, planeNormal ) among the triangles
     *  within searchRadius of 'near': the loop whose centroid is nearest to 'near' (byCurve false) or that passes
     *  nearest to it (byCurve true). 'radius' is sqrt( area / pi ). False when no closed loop is found.
     */
    bool GetCrossSectionCentroid( const TPoint& planePoint, const TVector& planeNormal, const TPoint& near, const T& searchRadius, bool byCurve, TPoint& centroid, T& radius );

    /**
     *  Bone lengths for a polyline whose local radius is sampled at arc positions 'arc' (increasing, the last one is
     *  the total length) with radii 'radii': even, or tapered (see the class comment).
     */
    static void ComputeBoneLengths( const T* arc, const T* radii, UInt32 sampleCount, UInt32 boneCount, ESpacing spacing, T* lengths );

    /** Joints at the cumulative 'lengths' along 'line' from its first point: count + 1 joints */
    static void PlaceJointsByArcLength( const TPolyline& line, const T* lengths, UInt32 count, TPoint* joints );

    /** Primary and up axes per joint by parallel transport of 'firstUp' (see the class comment) */
    static void ComputeParallelTransportFrames( const TPoint* joints, UInt32 count, const TVector& firstUp, TVector* primaryAxes, TVector* upAxes );

    private:

    struct SCut
    {
        TPoint a;
        TPoint b;
        UInt64 keyA;
        UInt64 keyB;
    };

    struct SKeyRef
    {
        UInt64 key;
        UInt32 cut;
        bool operator<( const SKeyRef& other ) const { return key < other.key || ( key == other.key && cut < other.cut ); }
    };

    struct STriangleCollector
    {
        GUCEF::vector< UInt32 >* triangles;
        bool Visit( UInt32 triangle ) { triangles->push_back( triangle ); return true; }
    };

    UInt32 FindNearestVertex( const TPoint& point ) const;
    static UInt32 FindRoot( GUCEF::vector< UInt32 >& parent, UInt32 i );
    void SmoothInterior( GUCEF::vector< TPoint >& points, UInt32 passes );
    static TVector AnyPerpendicular( const TVector& v );

    bool m_prepared;
    bool m_closed;
    TMesh m_mesh;
    TBvh m_bvh;
    TGeodesic m_geodesic;
    GUCEF::vector< T > m_vertexArea;

    /* workspace, reused across calls */
    GUCEF::vector< UInt32 > m_list;
    GUCEF::vector< UInt32 > m_queue;
    GUCEF::vector< UInt32 > m_vertexBand;
    GUCEF::vector< UInt32 > m_component;
    GUCEF::vector< UInt32 > m_keptBand;
    GUCEF::vector< UInt32 > m_bandStart;
    GUCEF::vector< UInt32 > m_bandVertices;
    GUCEF::vector< UInt32 > m_componentStart;
    GUCEF::vector< UInt32 > m_triangles;
    GUCEF::vector< SCut > m_cuts;
    GUCEF::vector< SKeyRef > m_keys;
    GUCEF::vector< UInt32 > m_parent;
    GUCEF::vector< TPoint > m_points;
    GUCEF::vector< TPoint > m_scratch;
    GUCEF::vector< T > m_pointRadii;
    GUCEF::vector< T > m_arc;
    GUCEF::vector< UInt8 > m_cutOpen;
    GUCEF::vector< UInt8 > m_loopOpen;
    GUCEF::vector< TPoint > m_loopSums;
    GUCEF::vector< T > m_loopDistance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
CTTubeCentreLineFitter< T >::CTTubeCentreLineFitter( void )
    : m_prepared( false )
    , m_closed( false )
    , m_mesh()
    , m_bvh()
    , m_geodesic()
    , m_vertexArea()
{
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTubeCentreLineFitter< T >::Prepare( const TMesh& mesh, const T& weldTolerance )
{
    m_prepared = false;
    m_closed = false;
    m_bvh.Clear();
    m_geodesic.Clear();
    if ( mesh.IsEmpty() || !mesh.IsValid() )
        return false;

    m_mesh = mesh;
    m_mesh.Weld( weldTolerance );
    if ( m_mesh.IsEmpty() || !m_bvh.Build( m_mesh ) || !m_geodesic.Build( m_mesh ) )
        return false;
    m_closed = m_mesh.IsClosed();

    const UInt32 vertexCount = m_mesh.GetVertexCount();
    m_vertexArea.assign( vertexCount, TTraits::Zero() );
    const T third = TTraits::One() / TTraits::FromInt32( 3 );
    for ( UInt32 t=0; t<m_mesh.GetTriangleCount(); ++t )
    {
        const UInt32 a = m_mesh.indices[ 3 * (size_t) t ];
        const UInt32 b = m_mesh.indices[ 3 * (size_t) t + 1 ];
        const UInt32 c = m_mesh.indices[ 3 * (size_t) t + 2 ];
        const T area = TTraits::Half() * ( m_mesh.vertices[ b ] - m_mesh.vertices[ a ] ).Cross( m_mesh.vertices[ c ] - m_mesh.vertices[ a ] ).GetLength();
        m_vertexArea[ a ] += area * third;
        m_vertexArea[ b ] += area * third;
        m_vertexArea[ c ] += area * third;
    }
    m_vertexBand.assign( vertexCount, 0 );
    m_component.assign( vertexCount, 0 );
    m_keptBand.assign( vertexCount, 0 );
    m_queue.reserve( vertexCount );
    m_list.reserve( vertexCount );
    m_bandVertices.reserve( vertexCount );
    m_prepared = true;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTTubeCentreLineFitter< T >::FindNearestVertex( const TPoint& point ) const
{
    typename TBvh::TClosestPoint closest;
    if ( m_bvh.GetClosestPoint( point, TTraits::Max(), closest ) )
    {
        UInt32 best = m_mesh.indices[ 3 * (size_t) closest.triangle ];
        T bestDistance = ( m_mesh.vertices[ best ] - point ).GetSquaredLength();
        for ( UInt32 e=1; e<3; ++e )
        {
            const UInt32 v = m_mesh.indices[ 3 * (size_t) closest.triangle + e ];
            const T d = ( m_mesh.vertices[ v ] - point ).GetSquaredLength();
            if ( d < bestDistance )
            {
                best = v;
                bestDistance = d;
            }
        }
        return best;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

template < typename T >
UInt32
CTTubeCentreLineFitter< T >::FindRoot( GUCEF::vector< UInt32 >& parent, UInt32 i )
{
    while ( parent[ i ] != i )
    {
        parent[ i ] = parent[ parent[ i ] ];
        i = parent[ i ];
    }
    return i;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTubeCentreLineFitter< T >::SmoothInterior( GUCEF::vector< TPoint >& points, UInt32 passes )
{
    /* Laplacian passes: every interior point halfway towards the mean of its neighbours, endpoints fixed */
    const size_t count = points.size();
    for ( UInt32 pass=0; pass<passes; ++pass )
    {
        m_scratch.assign( points.begin(), points.end() );
        for ( size_t i=1; i+1<count; ++i )
        {
            const TVector neighbourMean = ( m_scratch[ i - 1 ].ToPositionVector() + m_scratch[ i + 1 ].ToPositionVector() ) * TTraits::Half();
            points[ i ] = TPoint( m_scratch[ i ].ToPositionVector() * TTraits::Half() + neighbourMean * TTraits::Half() );
        }
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTTubeCentreLineFitter< T >::TVector
CTTubeCentreLineFitter< T >::AnyPerpendicular( const TVector& v )
{
    const T ax = TTraits::Abs( v.x );
    const T ay = TTraits::Abs( v.y );
    const T az = TTraits::Abs( v.z );
    TVector helper = TVector::UnitX();
    if ( ay < ax && ay <= az )
        helper = TVector::UnitY();
    else if ( az < ax )
        helper = TVector::UnitZ();
    TVector p = v.Cross( helper );
    const T length = p.GetLength();
    return TTraits::Zero() < length ? p / length : TVector::UnitY();
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTubeCentreLineFitter< T >::GetCrossSectionCentroid( const TPoint& planePoint, const TVector& planeNormal, const TPoint& near, const T& searchRadius, bool byCurve, TPoint& centroid, T& radius )
{
    if ( !m_prepared )
        return false;
    const T normalLength = planeNormal.GetLength();
    if ( !( TTraits::Zero() < normalLength ) || !( TTraits::Zero() < searchRadius ) )
        return false;
    const TVector n = planeNormal / normalLength;
    const TVector u = AnyPerpendicular( n );
    const TVector v = n.Cross( u );

    /* the triangles near the point */
    m_triangles.clear();
    STriangleCollector collector;
    collector.triangles = &m_triangles;
    const TVector half( searchRadius, searchRadius, searchRadius );
    m_bvh.QueryBox( TBox::FromCentreHalfExtents( near, half ), collector );

    /* cut every triangle by the plane: corners with a signed distance >= 0 are on the positive side */
    m_cuts.clear();
    for ( size_t i=0; i<m_triangles.size(); ++i )
    {
        const UInt32 t = m_triangles[ i ];
        UInt32 idx[ 3 ];
        T s[ 3 ];
        for ( UInt32 e=0; e<3; ++e )
        {
            idx[ e ] = m_mesh.indices[ 3 * (size_t) t + e ];
            s[ e ] = n.Dot( m_mesh.vertices[ idx[ e ] ] - planePoint );
        }
        TPoint points[ 2 ];
        UInt64 keys[ 2 ];
        UInt32 found = 0;
        for ( UInt32 e=0; e<3 && found<2; ++e )
        {
            const UInt32 f = ( e + 1 ) % 3;
            const bool pe = !( s[ e ] < TTraits::Zero() );
            const bool pf = !( s[ f ] < TTraits::Zero() );
            if ( pe == pf )
                continue;
            const T w = s[ e ] / ( s[ e ] - s[ f ] );
            points[ found ] = TPoint::Lerp( m_mesh.vertices[ idx[ e ] ], m_mesh.vertices[ idx[ f ] ], w );
            const UInt64 low = idx[ e ] < idx[ f ] ? idx[ e ] : idx[ f ];
            const UInt64 high = idx[ e ] < idx[ f ] ? idx[ f ] : idx[ e ];
            keys[ found ] = ( low << 32 ) | high;
            ++found;
        }
        if ( 2 != found )
            continue;

        /* orient the cut counter-clockwise around n for an outward facing triangle */
        const TVector faceNormal = m_bvh.GetFaceNormal( t );
        SCut cut;
        if ( n.Cross( faceNormal ).Dot( points[ 1 ] - points[ 0 ] ) < TTraits::Zero() )
        {
            cut.a = points[ 1 ];
            cut.b = points[ 0 ];
            cut.keyA = keys[ 1 ];
            cut.keyB = keys[ 0 ];
        }
        else
        {
            cut.a = points[ 0 ];
            cut.b = points[ 1 ];
            cut.keyA = keys[ 0 ];
            cut.keyB = keys[ 1 ];
        }
        m_cuts.push_back( cut );
    }
    if ( m_cuts.empty() )
        return false;

    /* loops: cuts that share a mesh edge join; a key used once is an open end */
    const UInt32 cutCount = (UInt32) m_cuts.size();
    m_keys.resize( 2 * (size_t) cutCount );
    for ( UInt32 i=0; i<cutCount; ++i )
    {
        m_keys[ 2 * i ].key = m_cuts[ i ].keyA;
        m_keys[ 2 * i ].cut = i;
        m_keys[ 2 * i + 1 ].key = m_cuts[ i ].keyB;
        m_keys[ 2 * i + 1 ].cut = i;
    }
    std::sort( m_keys.begin(), m_keys.end() );
    m_parent.resize( cutCount );
    for ( UInt32 i=0; i<cutCount; ++i )
        m_parent[ i ] = i;
    m_cutOpen.assign( cutCount, 0 );
    size_t k = 0;
    while ( k < m_keys.size() )
    {
        size_t end = k + 1;
        while ( end < m_keys.size() && m_keys[ end ].key == m_keys[ k ].key )
            ++end;
        if ( 1 == end - k )
        {
            m_cutOpen[ m_keys[ k ].cut ] = 1;
        }
        for ( size_t j=k+1; j<end; ++j )
        {
            const UInt32 ra = FindRoot( m_parent, m_keys[ k ].cut );
            const UInt32 rb = FindRoot( m_parent, m_keys[ j ].cut );
            if ( ra != rb )
                m_parent[ rb ] = ra;
        }
        k = end;
    }

    /* per loop (root): Green's theorem sums in the plane basis ( u, v ), and the curve distance to 'near' */
    m_loopSums.assign( cutCount, TPoint() );       /* x: twice the area, y: sum for cx, z: sum for cy */
    m_loopDistance.assign( cutCount, TTraits::Max() );
    m_loopOpen.assign( cutCount, 0 );
    for ( UInt32 i=0; i<cutCount; ++i )
    {
        const UInt32 root = FindRoot( m_parent, i );
        if ( 0 != m_cutOpen[ i ] )
            m_loopOpen[ root ] = 1;
        const TVector da = m_cuts[ i ].a - planePoint;
        const TVector db = m_cuts[ i ].b - planePoint;
        const T x0 = u.Dot( da );
        const T y0 = v.Dot( da );
        const T x1 = u.Dot( db );
        const T y1 = v.Dot( db );
        const T cross = x0 * y1 - x1 * y0;
        m_loopSums[ root ].x += cross;
        m_loopSums[ root ].y += ( x0 + x1 ) * cross;
        m_loopSums[ root ].z += ( y0 + y1 ) * cross;
        if ( byCurve )
        {
            const CTSegment3D< T > segment( m_cuts[ i ].a, m_cuts[ i ].b );
            const T d = ( segment.ClosestPoint( near ) - near ).GetSquaredLength();
            if ( d < m_loopDistance[ root ] )
                m_loopDistance[ root ] = d;
        }
    }

    bool found = false;
    T best = TTraits::Max();
    for ( UInt32 i=0; i<cutCount; ++i )
    {
        if ( m_parent[ i ] != i || 0 != m_loopOpen[ i ] )
            continue;
        const T twiceArea = m_loopSums[ i ].x;
        if ( !( TTraits::Zero() < twiceArea ) )
            continue;
        const T cx = m_loopSums[ i ].y / ( TTraits::FromInt32( 3 ) * twiceArea );
        const T cy = m_loopSums[ i ].z / ( TTraits::FromInt32( 3 ) * twiceArea );
        const TPoint c = planePoint + u * cx + v * cy;
        const T score = byCurve ? m_loopDistance[ i ] : ( c - near ).GetSquaredLength();
        if ( score < best )
        {
            best = score;
            centroid = c;
            radius = TTraits::Sqrt( TTraits::Half() * twiceArea / TTraits::Pi() );
            found = true;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTubeCentreLineFitter< T >::FindVolumeCentre( const TPoint& surfacePoint, const TVector& surfaceNormal, const TPoint& parentJoint, const T& localRadius, SVolumeCentre& result )
{
    result = SVolumeCentre();
    result.centre = surfacePoint;
    if ( !m_prepared )
        return false;

    T radius = localRadius;
    if ( !( TTraits::Zero() < radius ) )
        radius = ( surfacePoint - parentJoint ).GetLength() / TTraits::FromInt32( 4 );
    if ( !( TTraits::Zero() < radius ) )
        return false;

    /* the inward chord */
    TDirection inward;
    bool haveChord = false;
    if ( TDirection::TryCreate( -surfaceNormal, inward ) )
    {
        const TBox bounds = m_bvh.GetBounds();
        const T epsilon = bounds.GetExtents().GetLength() * (T) 1e-5 + (T) 1e-9;
        const CTRay3D< T > ray( surfacePoint + inward.AsVector() * epsilon, inward );
        typename TBvh::TRayHit hit;
        if ( m_bvh.RayCast( ray, TTraits::Max(), hit ) )
        {
            const T chord = ( hit.point - surfacePoint ).GetLength();
            result.centre = TPoint::Midpoint( surfacePoint, hit.point );
            result.localRadius = TTraits::Half() * chord;
            haveChord = true;
            if ( chord <= TTraits::FromInt32( 3 ) * radius )
                return true;
        }
    }

    /* the cross-section loop through the surface point */
    TPoint centroid;
    T loopRadius = TTraits::Zero();
    const TVector axis = surfacePoint - parentJoint;
    TPoint near = surfacePoint;
    TVector n;
    if ( surfaceNormal.TryNormalize( n, TTraits::Zero() ) )
        near = surfacePoint - n * radius;
    if ( GetCrossSectionCentroid( surfacePoint, axis, near, TTraits::Two() * radius, true, centroid, loopRadius ) )
    {
        result.centre = centroid;
        result.localRadius = loopRadius;
        result.usedCrossSection = true;
        return true;
    }
    return haveChord;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTubeCentreLineFitter< T >::ComputeBoneLengths( const T* arc, const T* radii, UInt32 sampleCount, UInt32 boneCount, ESpacing spacing, T* lengths )
{
    if ( 0 == boneCount || 0 == sampleCount )
        return;
    const T total = arc[ sampleCount - 1 ];
    const T even = total / TTraits::FromInt32( (Int32) boneCount );
    for ( UInt32 i=0; i<boneCount; ++i )
        lengths[ i ] = even;
    if ( SPACING_TAPERED != spacing || !( TTraits::Zero() < total ) )
        return;

    /* the radius at an arc position, linear between the samples */
    T meanRadius = TTraits::Zero();
    for ( UInt32 i=0; i+1<sampleCount; ++i )
        meanRadius += TTraits::Half() * ( radii[ i ] + radii[ i + 1 ] ) * ( arc[ i + 1 ] - arc[ i ] );
    meanRadius /= total;
    if ( !( TTraits::Zero() < meanRadius ) )
        return;

    const T low = TTraits::Half();
    const T high = (T) 1.5;
    for ( UInt32 pass=0; pass<8; ++pass )
    {
        /* weights: the radius at the middle of each bone as currently placed, over the mean radius */
        T position = TTraits::Zero();
        for ( UInt32 i=0; i<boneCount; ++i )
        {
            const T middle = position + TTraits::Half() * lengths[ i ];
            position += lengths[ i ];
            UInt32 k = 0;
            while ( k + 2 < sampleCount && arc[ k + 1 ] < middle )
                ++k;
            const T span = 1 < sampleCount ? arc[ k + 1 ] - arc[ k ] : TTraits::Zero();
            T w = TTraits::Zero() < span ? ( middle - arc[ k ] ) / span : TTraits::Zero();
            w = TTraits::Min( TTraits::One(), TTraits::Max( TTraits::Zero(), w ) );
            const T r = 1 < sampleCount ? radii[ k ] + ( radii[ k + 1 ] - radii[ k ] ) * w : radii[ 0 ];
            /* the weight goes into the length slot; the scale below turns it into a length */
            lengths[ i ] = r / meanRadius;
        }

        /*
         *  the scale s with sum( clamp( s w, 0.5, 1.5 ) ) = boneCount: the sum grows with s from at most
         *  0.5 boneCount to at least 1.5 boneCount, so bisection finds it
         */
        T lowScale = TTraits::Zero();
        T highScale = TTraits::One();
        bool bracketed = false;
        for ( UInt32 grow=0; grow<64 && !bracketed; ++grow )
        {
            T sum = TTraits::Zero();
            for ( UInt32 i=0; i<boneCount; ++i )
                sum += TTraits::Min( high, TTraits::Max( low, highScale * lengths[ i ] ) );
            bracketed = !( sum < TTraits::FromInt32( (Int32) boneCount ) );
            if ( !bracketed )
                highScale = highScale * TTraits::Two();
        }
        if ( !bracketed )
        {
            /* no radius along the bones: even spacing */
            for ( UInt32 i=0; i<boneCount; ++i )
                lengths[ i ] = even;
            return;
        }
        for ( UInt32 step=0; step<64; ++step )
        {
            const T middleScale = TTraits::Half() * ( lowScale + highScale );
            T sum = TTraits::Zero();
            for ( UInt32 i=0; i<boneCount; ++i )
                sum += TTraits::Min( high, TTraits::Max( low, middleScale * lengths[ i ] ) );
            if ( sum < TTraits::FromInt32( (Int32) boneCount ) )
                lowScale = middleScale;
            else
                highScale = middleScale;
        }
        for ( UInt32 i=0; i<boneCount; ++i )
            lengths[ i ] = TTraits::Min( high, TTraits::Max( low, highScale * lengths[ i ] ) ) * even;
    }

    /* remove the rounding the bisection leaves */
    T sum = TTraits::Zero();
    for ( UInt32 i=0; i<boneCount; ++i )
        sum += lengths[ i ];
    for ( UInt32 i=0; i<boneCount; ++i )
        lengths[ i ] = lengths[ i ] * total / sum;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTubeCentreLineFitter< T >::PlaceJointsByArcLength( const TPolyline& line, const T* lengths, UInt32 count, TPoint* joints )
{
    if ( line.points.empty() )
        return;
    T position = TTraits::Zero();
    joints[ 0 ] = line.points[ 0 ];
    for ( UInt32 i=0; i<count; ++i )
    {
        position += lengths[ i ];
        joints[ i + 1 ] = line.GetPointAtDistance( position );
    }
    joints[ count ] = line.points[ line.points.size() - 1 ];
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTubeCentreLineFitter< T >::ComputeParallelTransportFrames( const TPoint* joints, UInt32 count, const TVector& firstUp, TVector* primaryAxes, TVector* upAxes )
{
    if ( 0 == count )
        return;
    if ( 1 == count )
    {
        primaryAxes[ 0 ] = TVector::UnitY();
        upAxes[ 0 ] = AnyPerpendicular( primaryAxes[ 0 ] );
        return;
    }

    /* bone directions; a zero length bone keeps the previous direction */
    TVector previous = TVector::UnitY();
    for ( UInt32 i=0; i+1<count; ++i )
    {
        TVector d;
        if ( !( joints[ i + 1 ] - joints[ i ] ).TryNormalize( d, TTraits::Zero() ) )
            d = previous;
        primaryAxes[ i ] = d;
        previous = d;
    }
    primaryAxes[ count - 1 ] = primaryAxes[ count - 2 ];

    /* the first up: firstUp without its component along the first bone */
    TVector up;
    if ( !( firstUp - primaryAxes[ 0 ] * primaryAxes[ 0 ].Dot( firstUp ) ).TryNormalize( up, (T) 1e-6 ) )
        up = AnyPerpendicular( primaryAxes[ 0 ] );
    upAxes[ 0 ] = up;
    for ( UInt32 i=1; i<count; ++i )
    {
        TDirection from;
        TDirection to;
        if ( TDirection::TryCreate( primaryAxes[ i - 1 ], from ) && TDirection::TryCreate( primaryAxes[ i ], to ) )
            up = MATH::CTQuaternion< T >::FromTo( from, to ).Rotate( up );
        const TVector projected = up - primaryAxes[ i ] * primaryAxes[ i ].Dot( up );
        if ( !projected.TryNormalize( up, (T) 1e-6 ) )
            up = AnyPerpendicular( primaryAxes[ i ] );
        upAxes[ i ] = up;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTTubeCentreLineFitter< T >::EFitStatus
CTTubeCentreLineFitter< T >::Fit( const SParameters& params, SResult& result )
{
    result = SResult();
    if ( !m_prepared )
    {
        result.status = FITSTATUS_NOT_PREPARED;
        return result.status;
    }
    if ( 0 == params.boneCount || params.boneCount > 1024 || !( TTraits::Zero() < params.anchorRadiusFactor ) )
    {
        result.status = FITSTATUS_INVALID_PARAMETERS;
        return result.status;
    }
    const UInt32 vertexCount = m_mesh.GetVertexCount();
    const UInt32 boneCount = params.boneCount;

    /* 1. tip vertex and anchor ring */
    const UInt32 tipVertex = FindNearestVertex( params.tip );
    result.tipVertex = tipVertex;
    typename TBvh::TClosestPoint attachClosest;
    if ( !m_bvh.GetClosestPoint( params.attachJoint, TTraits::Max(), attachClosest ) )
    {
        result.status = FITSTATUS_INVALID_PARAMETERS;
        return result.status;
    }
    const T attachRadius = TTraits::Sqrt( attachClosest.squaredDistance );
    const T ringRadius = params.anchorRadiusFactor * attachRadius;
    const T ringRadiusSquared = ringRadius * ringRadius;
    const UInt32 ringStart = FindNearestVertex( params.attachJoint );

    /* flood the vertices within the ring radius from the vertex nearest to the joint; m_component marks visited */
    for ( UInt32 v=0; v<vertexCount; ++v )
        m_component[ v ] = 0;
    m_list.clear();
    m_list.push_back( ringStart );
    m_component[ ringStart ] = 1;
    for ( size_t i=0; i<m_list.size(); ++i )
    {
        const UInt32 v = m_list[ i ];
        const UInt32* neighbours = m_geodesic.GetNeighbours( v );
        const UInt32 neighbourCount = m_geodesic.GetNeighbourCount( v );
        for ( UInt32 j=0; j<neighbourCount; ++j )
        {
            const UInt32 w = neighbours[ j ];
            if ( 0 != m_component[ w ] || ringRadiusSquared < ( m_mesh.vertices[ w ] - params.attachJoint ).GetSquaredLength() )
                continue;
            m_component[ w ] = 1;
            m_list.push_back( w );
        }
    }

    /* 2. geodesic distance from the tip to the ring */
    m_geodesic.ComputeUntilReached( &tipVertex, 1, &m_list[ 0 ], (UInt32) m_list.size(), TTraits::Zero() );
    T anchorDistance = TTraits::Zero();
    for ( size_t i=0; i<m_list.size(); ++i )
    {
        if ( !m_geodesic.IsReached( m_list[ i ] ) )
        {
            result.status = FITSTATUS_NO_PATH;
            return result.status;
        }
        anchorDistance += m_geodesic.GetDistance( m_list[ i ] );
    }
    anchorDistance /= TTraits::FromInt32( (Int32) m_list.size() );
    result.anchorDistance = anchorDistance;
    if ( !( TTraits::Zero() < anchorDistance ) )
    {
        result.status = FITSTATUS_DEGENERATE;
        return result.status;
    }

    /* 3. bands: counting sort of the vertices closer than the anchor distance */
    const UInt32 bandCount = 0 != params.bandCount ? params.bandCount : ( 4 * boneCount > 24 ? 4 * boneCount : 24 );
    result.bandCount = bandCount;
    const T bandWidth = anchorDistance / TTraits::FromInt32( (Int32) bandCount );
    const UInt32 noBand = 0xFFFFFFFF;
    m_bandStart.assign( (size_t) bandCount + 1, 0 );
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        m_vertexBand[ v ] = noBand;
        m_keptBand[ v ] = 0;
        const T d = m_geodesic.GetDistance( v );
        if ( !( d < anchorDistance ) )
            continue;
        UInt32 band = (UInt32) TTraits::ToFloat64( d / bandWidth );
        if ( band >= bandCount )
            band = bandCount - 1;
        m_vertexBand[ v ] = band;
        ++m_bandStart[ band + 1 ];
    }
    for ( UInt32 b=0; b<bandCount; ++b )
        m_bandStart[ b + 1 ] += m_bandStart[ b ];
    m_bandVertices.resize( m_bandStart[ bandCount ] );
    m_list.assign( m_bandStart.begin(), m_bandStart.end() - 1 );
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        if ( noBand != m_vertexBand[ v ] )
            m_bandVertices[ m_list[ m_vertexBand[ v ] ]++ ] = v;
    }

    /*
     *  band points from the tip outwards. The connectivity of a band is taken in its slab (the band and its two
     *  neighbours): a band narrower than the mesh edges falls apart into fragments by itself, its slab does not.
     *  m_component stamps the vertices visited for the current slab.
     */
    for ( UInt32 v=0; v<vertexCount; ++v )
        m_component[ v ] = 0;
    m_points.clear();
    m_pointRadii.clear();
    UInt32 lastKept = 0;        /* band + 1 of the last kept slab component, 0 before the first */
    for ( UInt32 b=0; b<bandCount; ++b )
    {
        /* slab components seeded from the band, flood filled; m_componentStart holds the start of each in m_queue */
        m_queue.clear();
        m_componentStart.clear();
        for ( UInt32 i=m_bandStart[ b ]; i<m_bandStart[ b + 1 ]; ++i )
        {
            const UInt32 seed = m_bandVertices[ i ];
            if ( b + 1 == m_component[ seed ] )
                continue;
            const UInt32 id = (UInt32) m_componentStart.size();
            m_componentStart.push_back( (UInt32) m_queue.size() );
            m_component[ seed ] = b + 1;
            m_queue.push_back( seed );
            for ( size_t q=m_componentStart[ id ]; q<m_queue.size(); ++q )
            {
                const UInt32 v = m_queue[ q ];
                const UInt32* neighbours = m_geodesic.GetNeighbours( v );
                const UInt32 neighbourCount = m_geodesic.GetNeighbourCount( v );
                for ( UInt32 j=0; j<neighbourCount; ++j )
                {
                    const UInt32 w = neighbours[ j ];
                    const UInt32 band = m_vertexBand[ w ];
                    if ( noBand == band || band + 1 < b || band > b + 1 || b + 1 == m_component[ w ] )
                        continue;
                    m_component[ w ] = b + 1;
                    m_queue.push_back( w );
                }
            }
        }
        const UInt32 componentCount = (UInt32) m_componentStart.size();
        if ( 0 == componentCount )
            continue;
        m_componentStart.push_back( (UInt32) m_queue.size() );

        /* the component with most vertices in or next to the last kept one, or the one holding the tip on the first band */
        UInt32 chosen = noBand;
        UInt32 bestScore = 0;
        for ( UInt32 c=0; c<componentCount; ++c )
        {
            UInt32 score = 0;
            for ( UInt32 q=m_componentStart[ c ]; q<m_componentStart[ c + 1 ]; ++q )
            {
                const UInt32 v = m_queue[ q ];
                if ( 0 == lastKept )
                {
                    if ( v == tipVertex )
                        ++score;
                    continue;
                }
                /* in the last kept component or next to it (an empty band in between leaves no shared vertices) */
                bool touches = m_keptBand[ v ] == lastKept;
                const UInt32* neighbours = m_geodesic.GetNeighbours( v );
                const UInt32 neighbourCount = m_geodesic.GetNeighbourCount( v );
                for ( UInt32 j=0; j<neighbourCount && !touches; ++j )
                    touches = m_keptBand[ neighbours[ j ] ] == lastKept;
                if ( touches )
                    ++score;
            }
            if ( score > bestScore )
            {
                bestScore = score;
                chosen = c;
            }
        }
        if ( noBand == chosen )
            continue;
        for ( UInt32 q=m_componentStart[ chosen ]; q<m_componentStart[ chosen + 1 ]; ++q )
            m_keptBand[ m_queue[ q ] ] = b + 1;
        lastKept = b + 1;

        /* area-weighted centroid and mean radius of the band's vertices in the kept slab component */
        T area = TTraits::Zero();
        TVector sum = TVector::Zero();
        for ( UInt32 q=m_componentStart[ chosen ]; q<m_componentStart[ chosen + 1 ]; ++q )
        {
            const UInt32 v = m_queue[ q ];
            if ( m_vertexBand[ v ] != b )
                continue;
            area += m_vertexArea[ v ];
            sum += m_mesh.vertices[ v ].ToPositionVector() * m_vertexArea[ v ];
        }
        if ( !( TTraits::Zero() < area ) )
            continue;
        const TPoint centroid( sum / area );
        T radius = TTraits::Zero();
        for ( UInt32 q=m_componentStart[ chosen ]; q<m_componentStart[ chosen + 1 ]; ++q )
        {
            const UInt32 v = m_queue[ q ];
            if ( m_vertexBand[ v ] == b )
                radius += ( m_mesh.vertices[ v ] - centroid ).GetLength() * m_vertexArea[ v ];
        }
        m_points.push_back( centroid );
        m_pointRadii.push_back( radius / area );
    }
    result.bandPoints = (UInt32) m_points.size();

    /* 4. the polyline from the attach joint to the tip, smoothed */
    TPolyline& line = result.centreLine;
    line.points.clear();
    line.points.reserve( m_points.size() + 2 );
    GUCEF::vector< T > lineRadii;
    lineRadii.reserve( m_points.size() + 2 );
    line.points.push_back( params.attachJoint );
    lineRadii.push_back( attachRadius );
    for ( size_t i=m_points.size(); i>0; --i )
    {
        line.points.push_back( m_points[ i - 1 ] );
        lineRadii.push_back( m_pointRadii[ i - 1 ] );
    }
    line.points.push_back( m_mesh.vertices[ tipVertex ] );
    lineRadii.push_back( TTraits::Zero() );
    const UInt32 pointCount = (UInt32) line.points.size();

    SmoothInterior( line.points, params.smoothingPasses );

    /* 5. refinement by planar cross-sections through the selected tube part */
    for ( UInt32 pass=0; pass<params.refinementPasses; ++pass )
    {
        m_scratch.assign( line.points.begin(), line.points.end() );
        GUCEF::vector< T > refinedRadii( lineRadii );
        UInt32 refined = 0;
        for ( UInt32 i=1; i+1<pointCount; ++i )
        {
            const TVector tangent = m_scratch[ i + 1 ] - m_scratch[ i - 1 ];
            const T estimate = TTraits::Zero() < lineRadii[ i ] ? lineRadii[ i ] : attachRadius;
            if ( !( TTraits::Zero() < estimate ) )
                continue;
            TPoint centroid;
            T loopRadius = TTraits::Zero();
            if ( !GetCrossSectionCentroid( m_scratch[ i ], tangent, m_scratch[ i ], (T) 2.5 * estimate, false, centroid, loopRadius ) )
                continue;
            /* a cut into another part (much larger or smaller loop) or a jump away from the point is not used */
            if ( loopRadius > TTraits::Two() * estimate || loopRadius < TTraits::Half() * estimate || ( centroid - m_scratch[ i ] ).GetLength() > estimate )
                continue;
            line.points[ i ] = centroid;
            refinedRadii[ i ] = loopRadius;
            ++refined;
        }
        lineRadii.swap( refinedRadii );
        result.refinedPoints = refined;
    }

    /* the cuts move points within their planes; smoothing again removes the small back and forth this leaves */
    if ( 0 < params.refinementPasses )
        SmoothInterior( line.points, params.smoothingPasses );

    /* 6. inside check */
    if ( params.insideCheck && m_closed )
    {
        for ( UInt32 i=1; i+1<pointCount; ++i )
        {
            T signedDistance = TTraits::Zero();
            typename TBvh::TClosestPoint closest;
            if ( !m_bvh.GetSignedDistance( line.points[ i ], TTraits::Max(), signedDistance, &closest ) || !( TTraits::Zero() < signedDistance ) )
                continue;
            SVolumeCentre centre;
            if ( FindVolumeCentre( closest.point, m_bvh.GetFaceNormal( closest.triangle ), line.points[ i - 1 ], lineRadii[ i ], centre ) )
            {
                line.points[ i ] = centre.centre;
                ++result.pulledInside;
            }
        }
    }

    /* 7. bone lengths and joints by arc length */
    m_arc.resize( pointCount );
    m_arc[ 0 ] = TTraits::Zero();
    for ( UInt32 i=1; i<pointCount; ++i )
        m_arc[ i ] = m_arc[ i - 1 ] + ( line.points[ i ] - line.points[ i - 1 ] ).GetLength();
    result.length = m_arc[ pointCount - 1 ];
    if ( !( TTraits::Zero() < result.length ) )
    {
        result.status = FITSTATUS_DEGENERATE;
        return result.status;
    }
    result.boneLengths.resize( boneCount );
    ComputeBoneLengths( &m_arc[ 0 ], &lineRadii[ 0 ], pointCount, boneCount, params.spacing, &result.boneLengths[ 0 ] );
    result.joints.resize( (size_t) boneCount + 1 );
    PlaceJointsByArcLength( line, &result.boneLengths[ 0 ], boneCount, &result.joints[ 0 ] );

    /* the radius at every joint, linear in arc length */
    result.radii.resize( (size_t) boneCount + 1 );
    T position = TTraits::Zero();
    UInt32 k = 0;
    for ( UInt32 j=0; j<=boneCount; ++j )
    {
        if ( 0 < j )
            position += result.boneLengths[ j - 1 ];
        while ( k + 2 < pointCount && m_arc[ k + 1 ] < position )
            ++k;
        const T span = m_arc[ k + 1 ] - m_arc[ k ];
        T w = TTraits::Zero() < span ? ( position - m_arc[ k ] ) / span : TTraits::Zero();
        w = TTraits::Min( TTraits::One(), TTraits::Max( TTraits::Zero(), w ) );
        result.radii[ j ] = lineRadii[ k ] + ( lineRadii[ k + 1 ] - lineRadii[ k ] ) * w;
    }

    /* 8. frames */
    result.primaryAxes.resize( (size_t) boneCount + 1 );
    result.upAxes.resize( (size_t) boneCount + 1 );
    ComputeParallelTransportFrames( &result.joints[ 0 ], boneCount + 1, params.attachUp, &result.primaryAxes[ 0 ], &result.upAxes[ 0 ] );

    result.status = FITSTATUS_OK;
    return result.status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_GEOMETRY_EXTERN_TEMPLATE_CLASS( CTTubeCentreLineFitter< Float32 > )
GUCEF_GEOMETRY_EXTERN_TEMPLATE_CLASS( CTTubeCentreLineFitter< Float64 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GEOMETRY */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CTTUBECENTRELINEFITTER_H ? */
