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

#ifndef GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H
#define GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#ifndef GUCEF_GEOMETRY_CTSEGMENT3D_H
#include "gucefGEOMETRY_CTSegment3D.h"
#define GUCEF_GEOMETRY_CTSEGMENT3D_H
#endif /* GUCEF_GEOMETRY_CTSEGMENT3D_H ? */

#ifndef GUCEF_GEOMETRY_SEGMENTQUERIES_H
#include "gucefGEOMETRY_SegmentQueries.h"
#define GUCEF_GEOMETRY_SEGMENTQUERIES_H
#endif /* GUCEF_GEOMETRY_SEGMENTQUERIES_H ? */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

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
 *  The math of a translate / rotate gizmo: handle geometry, hit testing against a pick ray, drag solving, local or
 *  world space, snapping and a constant screen size. No rendering and no input handling: BuildDrawList describes the
 *  handles in a CDebugDrawList for a renderer, and a viewport controller feeds pick rays.
 *
 *  Transform and camera
 *  - The gizmo sits at a pivot with an orientation (the rotation of the edited object, local to world). In world space
 *    its axes are the world axes; in local space the axes of the orientation.
 *  - SetCamera( eye, forward, verticalFov ) gives the view: the view plane faces the camera, and the size of the
 *    handles is 'screen fraction' (default 0.15) of the view height at the depth of the pivot:
 *    scale = 2 depth tan( fov / 2 ) fraction. SetFixedScale( s > 0 ) overrides it (orthographic views).
 *
 *  Handles (lengths in units of the scale s)
 *  - Translate: three axis arrows (0 .. 1 s, picked within 0.08 s), three plane squares (0.25 .. 0.55 s on the two
 *    axes of the plane) and a view-plane disc (radius 0.12 s).
 *  - Rotate: three rings (radius 1 s) and a view ring (radius 1.2 s) around the view direction, picked within 0.07 s.
 *  - HitTest returns the handle hit nearest along the ray.
 *
 *  Drag
 *  - BeginDrag( ray ) picks a handle and records the start state; Drag( ray ) solves the delta from the start state
 *    (no accumulation of rounding), EndDrag commits it, CancelDrag restores the start state (Esc, capture lost).
 *  - Axis drag: the closest point between the ray and the axis line through the start pivot; false (delta kept) when
 *    the ray runs along the axis. Plane drag: the ray-plane intersection. View-plane drag: the same in the plane
 *    through the pivot facing the camera.
 *  - Rotation: the angle between the grab and the current ray-plane hit around the ring axis, unwrapped so that
 *    turns past 180 degrees continue. When the ring is edge-on at the start of the drag (the ray within about 8.6
 *    degrees of the ring plane) the screen-space arc is used instead: the movement in the view plane along the ring
 *    tangent at the grab point, divided by the ring radius.
 *  - Snapping (SetSnapping): the translation along each gizmo axis rounds to the translation step (for the view-plane
 *    drag too, so a snapped view drag can leave the view plane), the angle to the angle step. Steps of 0 do not snap.
 *  - The delta: translation, rotation (a quaternion about the start pivot) and the signed angle about the axis.
 *    Apply( point ) moves a point as the drag moves the object: pivot + rotation ( point - pivot ) + translation.
 *  - BeginDrag, Drag, EndDrag, CancelDrag, HitTest and BuildDrawList (into a list with reserved space, see
 *    GetDrawListSizes) do not allocate.
 *
 *  Kinds: Float32 and Float64 are exported. Not thread-safe; a value type.
 */
template < typename T >
class GUCEF_GEOMETRY_TEMPLATE_PUBLIC CTTransformGizmo
{
    public:

    typedef T TValue;
    typedef MATH::CTNumericTraits< T > TTraits;
    typedef MATH::CTPoint3D< T > TPoint;
    typedef MATH::CTVector3D< T > TVector;
    typedef MATH::CTDirectionVector3D< T > TDirection;
    typedef MATH::CTQuaternion< T > TQuaternion;
    typedef CTRay3D< T > TRay;
    typedef CTSegment3D< T > TSegment;

    enum EMode
    {
        GIZMOMODE_OFF = 0 ,
        GIZMOMODE_TRANSLATE ,
        GIZMOMODE_ROTATE
    };

    enum ESpace
    {
        GIZMOSPACE_WORLD = 0 ,
        GIZMOSPACE_LOCAL
    };

    enum EHandle
    {
        GIZMOHANDLE_NONE = 0 ,
        GIZMOHANDLE_TRANSLATE_X ,
        GIZMOHANDLE_TRANSLATE_Y ,
        GIZMOHANDLE_TRANSLATE_Z ,
        GIZMOHANDLE_PLANE_YZ ,          /**< moves along Y and Z (normal X) */
        GIZMOHANDLE_PLANE_ZX ,          /**< moves along Z and X (normal Y) */
        GIZMOHANDLE_PLANE_XY ,          /**< moves along X and Y (normal Z) */
        GIZMOHANDLE_VIEW_PLANE ,
        GIZMOHANDLE_ROTATE_X ,
        GIZMOHANDLE_ROTATE_Y ,
        GIZMOHANDLE_ROTATE_Z ,
        GIZMOHANDLE_ROTATE_VIEW
    };

    class SDelta
    {
        public:

        TVector translation;
        TQuaternion rotation;           /**< about 'pivot' */
        TVector rotationAxis;           /**< unit; zero for a translation */
        T angle;                        /**< radians about rotationAxis, right-handed */
        TPoint pivot;                   /**< the pivot at the start of the drag */

        SDelta( void ) : translation(), rotation(), rotationAxis(), angle( TTraits::Zero() ), pivot() {}

        /** Moves a point as the drag moves the object */
        TPoint Apply( const TPoint& point ) const { return pivot + rotation.Rotate( point - pivot ) + translation; }
    };

    struct SColours
    {
        UInt32 axis[ 3 ];               /**< X, Y, Z */
        UInt32 view;
        UInt32 highlight;               /**< hovered or dragged handle */
        UInt8 planeAlpha;               /**< alpha of the plane squares */
    };

    CTTransformGizmo( void );

    void SetMode( EMode mode );
    GUCEF_GEOMETRY_FORCE_INLINE EMode GetMode( void ) const { return m_mode; }

    void SetSpace( ESpace space );
    GUCEF_GEOMETRY_FORCE_INLINE ESpace GetSpace( void ) const { return m_space; }

    /** Pivot and orientation of the edited object; false (unchanged) during a drag */
    bool SetTransform( const TPoint& pivot, const TQuaternion& orientation );
    GUCEF_GEOMETRY_FORCE_INLINE const TPoint& GetPivot( void ) const { return m_pivot; }
    GUCEF_GEOMETRY_FORCE_INLINE const TQuaternion& GetOrientation( void ) const { return m_orientation; }

    /** The camera (see the class comment); verticalFov in radians, a non-positive fov keeps the current scale */
    void SetCamera( const TPoint& eye, const TVector& forward, const T& verticalFov );
    void SetScreenFraction( const T& fraction );
    void SetFixedScale( const T& scale );
    GUCEF_GEOMETRY_FORCE_INLINE const T& GetScale( void ) const { return m_scale; }

    void SetSnapping( bool enabled );
    GUCEF_GEOMETRY_FORCE_INLINE bool GetSnapping( void ) const { return m_snapping; }
    void SetSnapSteps( const T& translationStep, const T& angleStep );

    void SetColours( const SColours& colours );
    GUCEF_GEOMETRY_FORCE_INLINE const SColours& GetColours( void ) const { return m_colours; }

    GUCEF_GEOMETRY_FORCE_INLINE void SetHovered( EHandle handle ) { m_hovered = handle; }
    GUCEF_GEOMETRY_FORCE_INLINE EHandle GetHovered( void ) const { return m_hovered; }

    /** Axis 0 (X), 1 (Y) or 2 (Z) of the gizmo as it is now (world or local) */
    TVector GetAxis( UInt32 axis ) const;

    /** The handle of the current mode hit nearest along the ray, GIZMOHANDLE_NONE without one; 'distance' gets the ray distance */
    EHandle HitTest( const TRay& ray, T* distance ) const;

    /** Picks a handle and starts a drag; false when no handle is hit */
    bool BeginDrag( const TRay& ray );

    /** Starts a drag on a given handle (of the current mode); false when the ray cannot grab it */
    bool BeginDrag( const TRay& ray, EHandle handle );

    /** Updates the drag; false (delta unchanged) when the ray gives no solution */
    bool Drag( const TRay& ray );

    /** Commits the drag and returns its delta */
    SDelta EndDrag( void );

    /** Restores the state of the start of the drag */
    void CancelDrag( void );

    GUCEF_GEOMETRY_FORCE_INLINE bool IsDragging( void ) const { return GIZMOHANDLE_NONE != m_active; }
    GUCEF_GEOMETRY_FORCE_INLINE EHandle GetActiveHandle( void ) const { return m_active; }
    GUCEF_GEOMETRY_FORCE_INLINE const SDelta& GetDelta( void ) const { return m_delta; }

    /** True when the running rotation drag uses the screen-space arc (the ring was edge-on) */
    GUCEF_GEOMETRY_FORCE_INLINE bool IsUsingEdgeOnFallback( void ) const { return m_edgeOn; }

    /** Appends the handles of the current mode to 'list' */
    void BuildDrawList( CDebugDrawList& list, UInt8 layer, UInt8 flags ) const;

    /** Upper bounds of what BuildDrawList adds, for CDebugDrawList::Reserve */
    static void GetDrawListSizes( UInt32& segments, UInt32& triangles );

    /** 2 depth tan( fov / 2 ) fraction */
    static T ComputeScreenConstantScale( const T& depth, const T& verticalFov, const T& fraction );

    /** 'value' rounded to a multiple of 'step' (unchanged for a step of 0 or less) */
    static T Snap( const T& value, const T& step );

    /** The parameter s of the point on the line point + s axis (unit) closest to the ray; false when they are parallel */
    static bool ClosestLineParameter( const TRay& ray, const TPoint& point, const TVector& axis, T& s );

    /** The hit of the ray with the plane through 'point' with normal 'normal' (unit), in front of the ray origin */
    static bool IntersectPlane( const TRay& ray, const TPoint& point, const TVector& normal, TPoint& hit );

    enum { RingSegments = 64, ConeSides = 8, DiscSegments = 24 };

    private:

    void UpdateScale( void );
    void ApplyDelta( void );
    TVector GetHandleAxis( EHandle handle ) const;
    T RayDistanceToSegment( const TRay& ray, const TPoint& a, const TPoint& b, T& along ) const;
    bool HitRing( const TRay& ray, const TVector& axis, const T& radius, const T& tolerance, T& along ) const;
    bool NearestRingDirection( const TRay& ray, const TVector& axis, const T& radius, TVector& radial ) const;

    EMode m_mode;
    ESpace m_space;
    TPoint m_pivot;
    TQuaternion m_orientation;
    TPoint m_eye;
    TVector m_forward;
    T m_fov;
    T m_fraction;
    T m_fixedScale;
    T m_scale;
    bool m_snapping;
    T m_translationStep;
    T m_angleStep;
    SColours m_colours;
    EHandle m_hovered;

    /* drag state */
    EHandle m_active;
    TPoint m_startPivot;
    TQuaternion m_startOrientation;
    TVector m_dragAxis;             /* axis of an axis drag or a ring; normal of a plane drag */
    TVector m_dragAxis2;            /* second plane axis */
    TVector m_dragAxis3;            /* third axis (view-plane snapping) */
    TPoint m_grab;                  /* plane hit at the start, or the view-plane anchor of the edge-on fallback */
    TVector m_grabVector;           /* from the pivot to the ring grab */
    TVector m_tangent;              /* ring tangent at the grab (fallback) */
    T m_grabParameter;
    T m_ringRadius;
    T m_lastRawAngle;
    T m_accumulatedAngle;
    bool m_edgeOn;
    SDelta m_delta;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < typename T >
CTTransformGizmo< T >::CTTransformGizmo( void )
    : m_mode( GIZMOMODE_TRANSLATE )
    , m_space( GIZMOSPACE_WORLD )
    , m_pivot()
    , m_orientation()
    , m_eye( TTraits::Zero(), TTraits::Zero(), TTraits::FromInt32( 10 ) )
    , m_forward( TVector::Forward() )
    , m_fov( TTraits::Zero() )
    , m_fraction( (T) 0.15 )
    , m_fixedScale( TTraits::Zero() )
    , m_scale( TTraits::One() )
    , m_snapping( false )
    , m_translationStep( TTraits::Zero() )
    , m_angleStep( TTraits::Zero() )
    , m_colours()
    , m_hovered( GIZMOHANDLE_NONE )
    , m_active( GIZMOHANDLE_NONE )
    , m_startPivot()
    , m_startOrientation()
    , m_dragAxis()
    , m_dragAxis2()
    , m_dragAxis3()
    , m_grab()
    , m_grabVector()
    , m_tangent()
    , m_grabParameter( TTraits::Zero() )
    , m_ringRadius( TTraits::One() )
    , m_lastRawAngle( TTraits::Zero() )
    , m_accumulatedAngle( TTraits::Zero() )
    , m_edgeOn( false )
    , m_delta()
{
    m_colours.axis[ 0 ] = CDebugDrawList::MakeColour( 224, 64, 64, 255 );
    m_colours.axis[ 1 ] = CDebugDrawList::MakeColour( 80, 192, 64, 255 );
    m_colours.axis[ 2 ] = CDebugDrawList::MakeColour( 64, 112, 232, 255 );
    m_colours.view = CDebugDrawList::MakeColour( 200, 200, 200, 255 );
    m_colours.highlight = CDebugDrawList::MakeColour( 255, 224, 0, 255 );
    m_colours.planeAlpha = 96;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::SetMode( EMode mode )
{
    if ( IsDragging() )
        CancelDrag();
    m_mode = mode;
    m_hovered = GIZMOHANDLE_NONE;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::SetSpace( ESpace space )
{
    if ( !IsDragging() )
        m_space = space;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTransformGizmo< T >::SetTransform( const TPoint& pivot, const TQuaternion& orientation )
{
    if ( IsDragging() )
        return false;
    m_pivot = pivot;
    m_orientation = orientation;
    UpdateScale();
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::SetCamera( const TPoint& eye, const TVector& forward, const T& verticalFov )
{
    m_eye = eye;
    TVector unit;
    if ( forward.TryNormalize( unit, TTraits::Zero() ) )
        m_forward = unit;
    m_fov = verticalFov;
    UpdateScale();
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::SetScreenFraction( const T& fraction )
{
    if ( TTraits::Zero() < fraction )
        m_fraction = fraction;
    UpdateScale();
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::SetFixedScale( const T& scale )
{
    m_fixedScale = TTraits::Zero() < scale ? scale : TTraits::Zero();
    UpdateScale();
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::SetSnapping( bool enabled )
{
    m_snapping = enabled;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::SetSnapSteps( const T& translationStep, const T& angleStep )
{
    m_translationStep = translationStep;
    m_angleStep = angleStep;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::SetColours( const SColours& colours )
{
    m_colours = colours;
}

/*-------------------------------------------------------------------------*/

template < typename T >
T
CTTransformGizmo< T >::ComputeScreenConstantScale( const T& depth, const T& verticalFov, const T& fraction )
{
    return TTraits::Two() * depth * TTraits::Tan( TTraits::Half() * verticalFov ) * fraction;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::UpdateScale( void )
{
    if ( TTraits::Zero() < m_fixedScale )
    {
        m_scale = m_fixedScale;
        return;
    }
    if ( !( TTraits::Zero() < m_fov ) )
        return;
    T depth = m_forward.Dot( m_pivot - m_eye );
    if ( !( TTraits::Zero() < depth ) )
        depth = ( m_pivot - m_eye ).GetLength();
    const T scale = ComputeScreenConstantScale( depth, m_fov, m_fraction );
    if ( TTraits::Zero() < scale )
        m_scale = scale;
}

/*-------------------------------------------------------------------------*/

template < typename T >
T
CTTransformGizmo< T >::Snap( const T& value, const T& step )
{
    if ( !( TTraits::Zero() < step ) )
        return value;
    return TTraits::Floor( value / step + TTraits::Half() ) * step;
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTTransformGizmo< T >::TVector
CTTransformGizmo< T >::GetAxis( UInt32 axis ) const
{
    const TVector unit = 0 == axis ? TVector::UnitX() : ( 1 == axis ? TVector::UnitY() : TVector::UnitZ() );
    if ( GIZMOSPACE_LOCAL == m_space )
        return m_orientation.Rotate( unit );
    return unit;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTransformGizmo< T >::ClosestLineParameter( const TRay& ray, const TPoint& point, const TVector& axis, T& s )
{
    const TVector d = ray.direction.AsVector();
    const TVector w0 = ray.origin - point;
    const T b = axis.Dot( d );
    const T denominator = TTraits::One() - b * b;
    if ( denominator < (T) 1e-6 )
        return false;
    s = ( axis.Dot( w0 ) - b * d.Dot( w0 ) ) / denominator;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTransformGizmo< T >::IntersectPlane( const TRay& ray, const TPoint& point, const TVector& normal, TPoint& hit )
{
    const TVector d = ray.direction.AsVector();
    const T facing = normal.Dot( d );
    if ( TTraits::Abs( facing ) < (T) 1e-6 )
        return false;
    const T t = normal.Dot( point - ray.origin ) / facing;
    if ( t < TTraits::Zero() )
        return false;
    hit = ray.GetPoint( t );
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
T
CTTransformGizmo< T >::RayDistanceToSegment( const TRay& ray, const TPoint& a, const TPoint& b, T& along ) const
{
    /* the ray as a segment long enough to pass the gizmo */
    const T reach = ( m_pivot - ray.origin ).GetLength() + TTraits::FromInt32( 4 ) * m_scale;
    const TSegment raySegment( ray.origin, ray.GetPoint( reach ) );
    TPoint onRay;
    TPoint onSegment;
    ClosestPoints( raySegment, TSegment( a, b ), onRay, onSegment );
    along = ( onRay - ray.origin ).GetLength();
    return ( onRay - onSegment ).GetLength();
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTransformGizmo< T >::HitRing( const TRay& ray, const TVector& axis, const T& radius, const T& tolerance, T& along ) const
{
    const TVector u = axis.Cross( TTraits::Abs( axis.x ) < (T) 0.9 ? TVector::UnitX() : TVector::UnitY() ).Normalized();
    const TVector v = axis.Cross( u );
    const T step = TTraits::TwoPi() / TTraits::FromInt32( RingSegments );
    bool hit = false;
    TPoint previous = m_pivot + u * radius;
    for ( UInt32 i=1; i<=RingSegments; ++i )
    {
        const T angle = step * TTraits::FromInt32( (Int32) ( i % RingSegments ) );
        const TPoint next = m_pivot + u * ( radius * TTraits::Cos( angle ) ) + v * ( radius * TTraits::Sin( angle ) );
        T t = TTraits::Zero();
        if ( RayDistanceToSegment( ray, previous, next, t ) <= tolerance && ( !hit || t < along ) )
        {
            along = t;
            hit = true;
        }
        previous = next;
    }
    return hit;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTransformGizmo< T >::NearestRingDirection( const TRay& ray, const TVector& axis, const T& radius, TVector& radial ) const
{
    const TVector u = axis.Cross( TTraits::Abs( axis.x ) < (T) 0.9 ? TVector::UnitX() : TVector::UnitY() ).Normalized();
    const TVector v = axis.Cross( u );
    const T step = TTraits::TwoPi() / TTraits::FromInt32( RingSegments );
    const T reach = ( m_pivot - ray.origin ).GetLength() + TTraits::FromInt32( 4 ) * m_scale;
    const TSegment raySegment( ray.origin, ray.GetPoint( reach ) );
    T bestDistance = TTraits::Max();
    T bestAlong = TTraits::Max();
    TPoint best = m_pivot;
    TPoint previous = m_pivot + u * radius;
    for ( UInt32 i=1; i<=RingSegments; ++i )
    {
        const T angle = step * TTraits::FromInt32( (Int32) ( i % RingSegments ) );
        const TPoint next = m_pivot + u * ( radius * TTraits::Cos( angle ) ) + v * ( radius * TTraits::Sin( angle ) );
        TPoint onRay;
        TPoint onRing;
        ClosestPoints( raySegment, TSegment( previous, next ), onRay, onRing );
        const T distance = ( onRay - onRing ).GetLength();
        const T along = ( onRay - ray.origin ).GetLength();
        /* within a small tolerance the nearer one along the ray wins */
        const T slack = (T) 1e-3 * radius;
        if ( distance + slack < bestDistance || ( distance <= bestDistance + slack && along < bestAlong ) )
        {
            if ( distance < bestDistance )
                bestDistance = distance;
            bestAlong = along;
            best = onRing;
        }
        previous = next;
    }
    const TVector offset = best - m_pivot;
    return ( offset - axis * axis.Dot( offset ) ).TryNormalize( radial, TTraits::Zero() );
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTTransformGizmo< T >::TVector
CTTransformGizmo< T >::GetHandleAxis( EHandle handle ) const
{
    switch ( handle )
    {
        case GIZMOHANDLE_TRANSLATE_X: case GIZMOHANDLE_PLANE_YZ: case GIZMOHANDLE_ROTATE_X: return GetAxis( 0 );
        case GIZMOHANDLE_TRANSLATE_Y: case GIZMOHANDLE_PLANE_ZX: case GIZMOHANDLE_ROTATE_Y: return GetAxis( 1 );
        case GIZMOHANDLE_TRANSLATE_Z: case GIZMOHANDLE_PLANE_XY: case GIZMOHANDLE_ROTATE_Z: return GetAxis( 2 );
        default: return m_forward;
    }
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTTransformGizmo< T >::EHandle
CTTransformGizmo< T >::HitTest( const TRay& ray, T* distance ) const
{
    EHandle best = GIZMOHANDLE_NONE;
    T bestAlong = TTraits::Max();
    const T s = m_scale;

    if ( GIZMOMODE_TRANSLATE == m_mode )
    {
        /* plane squares first: they are small targets and win ties with the arrows */
        for ( UInt32 k=0; k<3; ++k )
        {
            const TVector normal = GetAxis( k );
            const TVector a1 = GetAxis( ( k + 1 ) % 3 );
            const TVector a2 = GetAxis( ( k + 2 ) % 3 );
            TPoint hit;
            if ( !IntersectPlane( ray, m_pivot, normal, hit ) )
                continue;
            const T c1 = a1.Dot( hit - m_pivot );
            const T c2 = a2.Dot( hit - m_pivot );
            const T low = (T) 0.25 * s;
            const T high = (T) 0.55 * s;
            if ( c1 < low || c1 > high || c2 < low || c2 > high )
                continue;
            const T along = ( hit - ray.origin ).GetLength();
            if ( along < bestAlong )
            {
                bestAlong = along;
                best = (EHandle) ( GIZMOHANDLE_PLANE_YZ + k );
            }
        }
        for ( UInt32 k=0; k<3; ++k )
        {
            T along = TTraits::Zero();
            if ( RayDistanceToSegment( ray, m_pivot, m_pivot + GetAxis( k ) * s, along ) <= (T) 0.08 * s && along < bestAlong )
            {
                bestAlong = along;
                best = (EHandle) ( GIZMOHANDLE_TRANSLATE_X + k );
            }
        }
        TPoint hit;
        if ( IntersectPlane( ray, m_pivot, m_forward, hit ) && ( hit - m_pivot ).GetLength() <= (T) 0.12 * s )
        {
            /* the disc sits at the pivot, where the arrows start: it wins there */
            bestAlong = ( hit - ray.origin ).GetLength();
            best = GIZMOHANDLE_VIEW_PLANE;
        }
    }
    else if ( GIZMOMODE_ROTATE == m_mode )
    {
        const T tolerance = (T) 0.07 * s;
        for ( UInt32 k=0; k<3; ++k )
        {
            T along = TTraits::Zero();
            if ( HitRing( ray, GetAxis( k ), s, tolerance, along ) && along < bestAlong )
            {
                bestAlong = along;
                best = (EHandle) ( GIZMOHANDLE_ROTATE_X + k );
            }
        }
        T along = TTraits::Zero();
        if ( HitRing( ray, m_forward, (T) 1.2 * s, tolerance, along ) && along < bestAlong )
        {
            bestAlong = along;
            best = GIZMOHANDLE_ROTATE_VIEW;
        }
    }
    if ( GUCEF_NULL != distance )
        *distance = bestAlong;
    return best;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTransformGizmo< T >::BeginDrag( const TRay& ray )
{
    const EHandle handle = HitTest( ray, GUCEF_NULL );
    if ( GIZMOHANDLE_NONE == handle )
        return false;
    return BeginDrag( ray, handle );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTransformGizmo< T >::BeginDrag( const TRay& ray, EHandle handle )
{
    if ( IsDragging() || GIZMOHANDLE_NONE == handle )
        return false;
    const bool translateHandle = handle <= GIZMOHANDLE_VIEW_PLANE;
    if ( ( GIZMOMODE_TRANSLATE == m_mode ) != translateHandle || GIZMOMODE_OFF == m_mode )
        return false;

    m_edgeOn = false;
    m_dragAxis = GetHandleAxis( handle );
    switch ( handle )
    {
        case GIZMOHANDLE_TRANSLATE_X:
        case GIZMOHANDLE_TRANSLATE_Y:
        case GIZMOHANDLE_TRANSLATE_Z:
        {
            if ( !ClosestLineParameter( ray, m_pivot, m_dragAxis, m_grabParameter ) )
                return false;
            break;
        }
        case GIZMOHANDLE_PLANE_YZ:
        case GIZMOHANDLE_PLANE_ZX:
        case GIZMOHANDLE_PLANE_XY:
        {
            const UInt32 k = (UInt32) ( handle - GIZMOHANDLE_PLANE_YZ );
            m_dragAxis2 = GetAxis( ( k + 1 ) % 3 );
            m_dragAxis3 = GetAxis( ( k + 2 ) % 3 );
            if ( !IntersectPlane( ray, m_pivot, m_dragAxis, m_grab ) )
                return false;
            break;
        }
        case GIZMOHANDLE_VIEW_PLANE:
        {
            if ( !IntersectPlane( ray, m_pivot, m_dragAxis, m_grab ) )
                return false;
            break;
        }
        default:
        {
            /* rings */
            m_ringRadius = GIZMOHANDLE_ROTATE_VIEW == handle ? (T) 1.2 * m_scale : m_scale;
            const T facing = TTraits::Abs( m_dragAxis.Dot( ray.direction.AsVector() ) );
            m_edgeOn = facing < (T) 0.15;
            if ( !m_edgeOn )
            {
                if ( !IntersectPlane( ray, m_pivot, m_dragAxis, m_grab ) )
                    return false;
                m_grabVector = m_grab - m_pivot;
                if ( !( TTraits::Zero() < m_grabVector.GetLength() ) )
                    return false;
            }
            else
            {
                /* the grab: the ring point nearest to the ray (the front one on ties) */
                TVector radial;
                if ( !NearestRingDirection( ray, m_dragAxis, m_ringRadius, radial ) )
                    return false;
                m_grabVector = radial * m_ringRadius;

                /* the ring tangent at the grab as seen on screen: projected into the view plane */
                const TVector tangent = m_dragAxis.Cross( radial );
                if ( !( tangent - m_forward * m_forward.Dot( tangent ) ).TryNormalize( m_tangent, (T) 1e-6 ) &&
                     !m_dragAxis.Cross( m_forward ).TryNormalize( m_tangent, (T) 1e-6 ) )
                    return false;
                if ( !IntersectPlane( ray, m_pivot + m_grabVector, m_forward, m_grab ) )
                    return false;
            }
            m_lastRawAngle = TTraits::Zero();
            m_accumulatedAngle = TTraits::Zero();
            break;
        }
    }

    m_active = handle;
    m_startPivot = m_pivot;
    m_startOrientation = m_orientation;
    m_delta = SDelta();
    m_delta.pivot = m_startPivot;
    if ( !translateHandle )
        m_delta.rotationAxis = m_dragAxis;
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::ApplyDelta( void )
{
    m_pivot = m_startPivot + m_delta.translation;
    m_orientation = m_delta.rotation * m_startOrientation;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
CTTransformGizmo< T >::Drag( const TRay& ray )
{
    if ( !IsDragging() )
        return false;
    const bool snap = m_snapping;
    switch ( m_active )
    {
        case GIZMOHANDLE_TRANSLATE_X:
        case GIZMOHANDLE_TRANSLATE_Y:
        case GIZMOHANDLE_TRANSLATE_Z:
        {
            T s = TTraits::Zero();
            if ( !ClosestLineParameter( ray, m_startPivot, m_dragAxis, s ) )
                return false;
            T moved = s - m_grabParameter;
            if ( snap )
                moved = Snap( moved, m_translationStep );
            m_delta.translation = m_dragAxis * moved;
            break;
        }
        case GIZMOHANDLE_PLANE_YZ:
        case GIZMOHANDLE_PLANE_ZX:
        case GIZMOHANDLE_PLANE_XY:
        {
            TPoint hit;
            if ( !IntersectPlane( ray, m_startPivot, m_dragAxis, hit ) )
                return false;
            const TVector moved = hit - m_grab;
            T c2 = m_dragAxis2.Dot( moved );
            T c3 = m_dragAxis3.Dot( moved );
            if ( snap )
            {
                c2 = Snap( c2, m_translationStep );
                c3 = Snap( c3, m_translationStep );
            }
            m_delta.translation = m_dragAxis2 * c2 + m_dragAxis3 * c3;
            break;
        }
        case GIZMOHANDLE_VIEW_PLANE:
        {
            TPoint hit;
            if ( !IntersectPlane( ray, m_startPivot, m_dragAxis, hit ) )
                return false;
            TVector moved = hit - m_grab;
            if ( snap )
            {
                TVector snapped = TVector::Zero();
                for ( UInt32 k=0; k<3; ++k )
                {
                    const TVector axis = GIZMOSPACE_LOCAL == m_space ? m_startOrientation.Rotate( 0 == k ? TVector::UnitX() : ( 1 == k ? TVector::UnitY() : TVector::UnitZ() ) )
                                                                     : ( 0 == k ? TVector::UnitX() : ( 1 == k ? TVector::UnitY() : TVector::UnitZ() ) );
                    snapped += axis * Snap( axis.Dot( moved ), m_translationStep );
                }
                moved = snapped;
            }
            m_delta.translation = moved;
            break;
        }
        default:
        {
            T angle = TTraits::Zero();
            if ( m_edgeOn )
            {
                TPoint hit;
                if ( !IntersectPlane( ray, m_startPivot + m_grabVector, m_forward, hit ) )
                    return false;
                angle = m_tangent.Dot( hit - m_grab ) / m_ringRadius;
                m_accumulatedAngle = angle;
            }
            else
            {
                TPoint hit;
                if ( !IntersectPlane( ray, m_startPivot, m_dragAxis, hit ) )
                    return false;
                const TVector current = hit - m_startPivot;
                if ( !( TTraits::Zero() < current.GetLength() ) )
                    return false;
                const T raw = TTraits::Atan2( m_dragAxis.Dot( m_grabVector.Cross( current ) ), m_grabVector.Dot( current ) );
                T step = raw - m_lastRawAngle;
                if ( step > TTraits::Pi() )
                    step -= TTraits::TwoPi();
                else if ( step < -TTraits::Pi() )
                    step += TTraits::TwoPi();
                m_accumulatedAngle += step;
                m_lastRawAngle = raw;
                angle = m_accumulatedAngle;
            }
            if ( snap )
                angle = Snap( angle, m_angleStep );
            m_delta.angle = angle;
            m_delta.rotation = TQuaternion::FromAxisAngle( TDirection::FromNormalized( m_dragAxis ), MATH::CTRadian< T >( angle ) );
            break;
        }
    }
    ApplyDelta();
    return true;
}

/*-------------------------------------------------------------------------*/

template < typename T >
typename CTTransformGizmo< T >::SDelta
CTTransformGizmo< T >::EndDrag( void )
{
    const SDelta delta = m_delta;
    m_active = GIZMOHANDLE_NONE;
    m_edgeOn = false;
    UpdateScale();
    return delta;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::CancelDrag( void )
{
    if ( !IsDragging() )
        return;
    m_pivot = m_startPivot;
    m_orientation = m_startOrientation;
    m_delta = SDelta();
    m_delta.pivot = m_startPivot;
    m_active = GIZMOHANDLE_NONE;
    m_edgeOn = false;
    UpdateScale();
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::GetDrawListSizes( UInt32& segments, UInt32& triangles )
{
    /* translate: 3 shafts + 3 x 4 square outlines + the disc; rotate: 4 rings + 2 drag spokes */
    const UInt32 translateSegments = 3 + 12 + DiscSegments;
    const UInt32 rotateSegments = 4 * RingSegments + 2;
    segments = translateSegments > rotateSegments ? translateSegments : rotateSegments;
    triangles = 3 * ConeSides + 6;
}

/*-------------------------------------------------------------------------*/

template < typename T >
void
CTTransformGizmo< T >::BuildDrawList( CDebugDrawList& list, UInt8 layer, UInt8 flags ) const
{
    typedef CDebugDrawList::TPoint TListPoint;
    typedef CDebugDrawList::TVector TListVector;
    if ( GIZMOMODE_OFF == m_mode )
        return;

    const T s = m_scale;
    const TListPoint pivot( (Float32) m_pivot.x, (Float32) m_pivot.y, (Float32) m_pivot.z );
    const EHandle lit = IsDragging() ? m_active : m_hovered;

    if ( GIZMOMODE_TRANSLATE == m_mode )
    {
        for ( UInt32 k=0; k<3; ++k )
        {
            const TVector axis = GetAxis( k );
            const UInt32 colour = lit == (EHandle) ( GIZMOHANDLE_TRANSLATE_X + k ) ? m_colours.highlight : m_colours.axis[ k ];
            const TPoint shaftEnd = m_pivot + axis * ( (T) 0.8 * s );
            const TPoint tip = m_pivot + axis * s;
            const TListPoint listShaftEnd( (Float32) shaftEnd.x, (Float32) shaftEnd.y, (Float32) shaftEnd.z );
            const TListPoint listTip( (Float32) tip.x, (Float32) tip.y, (Float32) tip.z );
            list.AddSegment( pivot, listShaftEnd, colour, layer, flags );

            /* the cone */
            const TVector u = axis.Cross( TTraits::Abs( axis.x ) < (T) 0.9 ? TVector::UnitX() : TVector::UnitY() ).Normalized();
            const TVector v = axis.Cross( u );
            const T coneRadius = (T) 0.06 * s;
            const T step = TTraits::TwoPi() / TTraits::FromInt32( ConeSides );
            TPoint previous = shaftEnd + u * coneRadius;
            for ( UInt32 i=1; i<=ConeSides; ++i )
            {
                const T angle = step * TTraits::FromInt32( (Int32) ( i % ConeSides ) );
                const TPoint next = shaftEnd + u * ( coneRadius * TTraits::Cos( angle ) ) + v * ( coneRadius * TTraits::Sin( angle ) );
                list.AddTriangle( TListPoint( (Float32) previous.x, (Float32) previous.y, (Float32) previous.z ),
                                  TListPoint( (Float32) next.x, (Float32) next.y, (Float32) next.z ), listTip, colour, layer, flags );
                previous = next;
            }
        }
        for ( UInt32 k=0; k<3; ++k )
        {
            const TVector a1 = GetAxis( ( k + 1 ) % 3 );
            const TVector a2 = GetAxis( ( k + 2 ) % 3 );
            const EHandle handle = (EHandle) ( GIZMOHANDLE_PLANE_YZ + k );
            const UInt32 base = lit == handle ? m_colours.highlight : m_colours.axis[ k ];
            const UInt32 fillColour = ( base & 0xFFFFFF00 ) | m_colours.planeAlpha;
            const T low = (T) 0.25 * s;
            const T high = (T) 0.55 * s;
            const TPoint c[ 4 ] = { m_pivot + a1 * low + a2 * low, m_pivot + a1 * high + a2 * low, m_pivot + a1 * high + a2 * high, m_pivot + a1 * low + a2 * high };
            TListPoint lc[ 4 ];
            for ( UInt32 i=0; i<4; ++i )
                lc[ i ] = TListPoint( (Float32) c[ i ].x, (Float32) c[ i ].y, (Float32) c[ i ].z );
            list.AddTriangle( lc[ 0 ], lc[ 1 ], lc[ 2 ], fillColour, layer, flags );
            list.AddTriangle( lc[ 0 ], lc[ 2 ], lc[ 3 ], fillColour, layer, flags );
            for ( UInt32 i=0; i<4; ++i )
                list.AddSegment( lc[ i ], lc[ ( i + 1 ) % 4 ], base, layer, flags );
        }
        const UInt32 discColour = GIZMOHANDLE_VIEW_PLANE == lit ? m_colours.highlight : m_colours.view;
        list.AddCircle( pivot, TListVector( (Float32) m_forward.x, (Float32) m_forward.y, (Float32) m_forward.z ), (Float32) ( (T) 0.12 * s ), DiscSegments, discColour, layer, flags );
    }
    else
    {
        for ( UInt32 k=0; k<3; ++k )
        {
            const TVector axis = GetAxis( k );
            const UInt32 colour = lit == (EHandle) ( GIZMOHANDLE_ROTATE_X + k ) ? m_colours.highlight : m_colours.axis[ k ];
            list.AddCircle( pivot, TListVector( (Float32) axis.x, (Float32) axis.y, (Float32) axis.z ), (Float32) s, RingSegments, colour, layer, flags );
        }
        const UInt32 viewColour = GIZMOHANDLE_ROTATE_VIEW == lit ? m_colours.highlight : m_colours.view;
        list.AddCircle( pivot, TListVector( (Float32) m_forward.x, (Float32) m_forward.y, (Float32) m_forward.z ), (Float32) ( (T) 1.2 * s ), RingSegments, viewColour, layer, flags );
        if ( IsDragging() )
        {
            const TPoint start = m_pivot + m_grabVector.Normalized() * m_ringRadius;
            const TPoint now = m_pivot + m_delta.rotation.Rotate( m_grabVector.Normalized() ) * m_ringRadius;
            list.AddSegment( pivot, TListPoint( (Float32) start.x, (Float32) start.y, (Float32) start.z ), m_colours.view, layer, flags );
            list.AddSegment( pivot, TListPoint( (Float32) now.x, (Float32) now.y, (Float32) now.z ), m_colours.highlight, layer, flags );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      EXPORTED INSTANTIATIONS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_GEOMETRY_EXTERN_TEMPLATE_CLASS( CTTransformGizmo< Float32 > )
GUCEF_GEOMETRY_EXTERN_TEMPLATE_CLASS( CTTransformGizmo< Float64 > )

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GEOMETRY */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H ? */
