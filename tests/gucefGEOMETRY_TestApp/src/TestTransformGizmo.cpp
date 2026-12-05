/*
 *  gucefGEOMETRY_TestApp: GUCEF test application for the Geometry module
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

#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H
#include "gucefGEOMETRY_CTTransformGizmo.h"
#define GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H
#endif /* GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H ? */

#include "TestGeometryAllocationCounter.h"
#include "TestTransformGizmo.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATH;
using namespace GUCEF::GEOMETRY;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float64 Pi = 3.141592653589793;

/*-------------------------------------------------------------------------*/

template < typename T >
bool
Near( T a, Float64 b, Float64 tolerance )
{
    return fabs( (Float64) a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
NearVector( const CTVector3D< T >& v, Float64 x, Float64 y, Float64 z, Float64 tolerance )
{
    return Near( v.x, x, tolerance ) && Near( v.y, y, tolerance ) && Near( v.z, z, tolerance );
}

/*-------------------------------------------------------------------------*/

/** The ray from 'eye' through 'target' */
template < typename T >
CTRay3D< T >
RayThrough( const CTPoint3D< T >& eye, const CTPoint3D< T >& target )
{
    CTRay3D< T > ray;
    CTRay3D< T >::TryFromPoints( eye, target, ray );
    return ray;
}

/*-------------------------------------------------------------------------*/

/**
 *  The reference closest point parameter between a ray and a line, solved as the 2x2 normal equations in Float64 for
 *  general (not unit) directions: independent of the closed form used by the gizmo.
 */
template < typename T >
Float64
ReferenceLineParameter( const CTRay3D< T >& ray, const CTPoint3D< T >& point, const CTVector3D< T >& axis )
{
    const Float64 dx = ray.direction.AsVector().x, dy = ray.direction.AsVector().y, dz = ray.direction.AsVector().z;
    const Float64 ax = axis.x, ay = axis.y, az = axis.z;
    const Float64 wx = (Float64) ray.origin.x - point.x, wy = (Float64) ray.origin.y - point.y, wz = (Float64) ray.origin.z - point.z;
    /* minimise | w + d t - a s |^2: [ a.a  -a.d ; -a.d  d.d ] [ s ; t ] ... solved by Cramer's rule */
    const Float64 aa = ax * ax + ay * ay + az * az;
    const Float64 dd = dx * dx + dy * dy + dz * dz;
    const Float64 ad = ax * dx + ay * dy + az * dz;
    const Float64 aw = ax * wx + ay * wy + az * wz;
    const Float64 dw = dx * wx + dy * wy + dz * wz;
    /* d/ds: a.a s - a.d t - a.w = 0; d/dt: a.d s - d.d t - d.w = 0 */
    const Float64 det = -aa * dd + ad * ad;
    return ( -aw * dd + ad * dw ) / det;
}

/*-------------------------------------------------------------------------*/

/** A gizmo at 'pivot' seen by a camera at pivot + ( 0, 0, 10 ) looking down -Z, scale 1 */
template < typename T >
void
SetUpTopView( CTTransformGizmo< T >& gizmo, const CTPoint3D< T >& pivot )
{
    gizmo.SetTransform( pivot, CTQuaternion< T >() );
    gizmo.SetCamera( pivot + CTVector3D< T >( 0, 0, 10 ), CTVector3D< T >( 0, 0, -1 ), (T) 0 );
    gizmo.SetFixedScale( (T) 1 );
}

/*-------------------------------------------------------------------------*/

/** A camera above and in front of the pivot, looking at it */
template < typename T >
CTPoint3D< T >
ObliqueEye( const CTPoint3D< T >& pivot )
{
    return pivot + CTVector3D< T >( (T) 3, (T) 4, (T) 8 );
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
AxisAndPlaneDrags( const char* name, Float64 tolerance )
{
    bool ok = true;
    typedef CTTransformGizmo< T > TGizmo;
    const CTPoint3D< T > pivot( 1, 2, 3 );
    const CTPoint3D< T > eye = ObliqueEye( pivot );
    TGizmo gizmo;
    gizmo.SetTransform( pivot, CTQuaternion< T >() );
    gizmo.SetCamera( eye, pivot - eye, (T) ( 60.0 * Pi / 180.0 ) );
    gizmo.SetFixedScale( (T) 1 );

    /* hit test: the middle of each arrow, the middle of each plane square, the pivot */
    for ( UInt32 k=0; k<3; ++k )
    {
        const CTVector3D< T > axis = gizmo.GetAxis( k );
        if ( (typename TGizmo::EHandle) ( TGizmo::GIZMOHANDLE_TRANSLATE_X + k ) != gizmo.HitTest( RayThrough( eye, pivot + axis * (T) 0.7 ), GUCEF_NULL ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": arrow " << k << " not hit" );
            ok = false;
        }
        const CTVector3D< T > a1 = gizmo.GetAxis( ( k + 1 ) % 3 );
        const CTVector3D< T > a2 = gizmo.GetAxis( ( k + 2 ) % 3 );
        if ( (typename TGizmo::EHandle) ( TGizmo::GIZMOHANDLE_PLANE_YZ + k ) != gizmo.HitTest( RayThrough( eye, pivot + a1 * (T) 0.4 + a2 * (T) 0.4 ), GUCEF_NULL ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": plane " << k << " not hit" );
            ok = false;
        }
    }
    if ( TGizmo::GIZMOHANDLE_VIEW_PLANE != gizmo.HitTest( RayThrough( eye, pivot ), GUCEF_NULL ) ||
         TGizmo::GIZMOHANDLE_NONE != gizmo.HitTest( RayThrough( eye, pivot + CTVector3D< T >( -2, -2, 0 ) ), GUCEF_NULL ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": view disc or miss" );
        ok = false;
    }

    /* axis drag along X: the translation is the reference closest point minus the grab */
    const CTRay3D< T > grab = RayThrough( eye, pivot + CTVector3D< T >( (T) 0.7, 0, 0 ) );
    ok = ok && gizmo.BeginDrag( grab ) && TGizmo::GIZMOHANDLE_TRANSLATE_X == gizmo.GetActiveHandle();
    const Float64 s0 = ReferenceLineParameter( grab, pivot, CTVector3D< T >( 1, 0, 0 ) );
    const CTPoint3D< T > targets[ 3 ] = { pivot + CTVector3D< T >( 2, (T) 0.3, 0 ), pivot + CTVector3D< T >( -1, (T) -0.5, (T) 0.2 ), pivot + CTVector3D< T >( (T) 0.25, 1, 1 ) };
    for ( UInt32 i=0; i<3 && ok; ++i )
    {
        const CTRay3D< T > ray = RayThrough( eye, targets[ i ] );
        const Float64 expected = ReferenceLineParameter( ray, pivot, CTVector3D< T >( 1, 0, 0 ) ) - s0;
        if ( !gizmo.Drag( ray ) || !NearVector( gizmo.GetDelta().translation, expected, 0, 0, tolerance ) || !NearVector( gizmo.GetPivot() - pivot, expected, 0, 0, tolerance ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": axis drag " << i << " gave " << gizmo.GetDelta().translation.ToString() << " expected x " << expected );
            ok = false;
        }
    }
    const typename TGizmo::SDelta axisDelta = gizmo.EndDrag();
    ok = ok && !gizmo.IsDragging() && ( gizmo.GetPivot() - ( pivot + axisDelta.translation ) ).GetLength() <= (T) tolerance;

    /* plane drag on XY: the translation is the difference of the hits on the plane z = pivot.z */
    gizmo.SetTransform( pivot, CTQuaternion< T >() );
    const CTPoint3D< T > planeGrab = pivot + CTVector3D< T >( (T) 0.4, (T) 0.4, 0 );
    ok = ok && gizmo.BeginDrag( RayThrough( eye, planeGrab ) ) && TGizmo::GIZMOHANDLE_PLANE_XY == gizmo.GetActiveHandle();
    const CTPoint3D< T > planeTarget = pivot + CTVector3D< T >( (T) 1.5, (T) -0.75, 0 );
    ok = ok && gizmo.Drag( RayThrough( eye, planeTarget ) );
    if ( !NearVector( gizmo.GetDelta().translation, 1.1, -1.15, 0, tolerance ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": plane drag gave " << gizmo.GetDelta().translation.ToString() );
        ok = false;
    }
    gizmo.EndDrag();

    /* view-plane drag: the movement stays in the plane facing the camera */
    gizmo.SetTransform( pivot, CTQuaternion< T >() );
    ok = ok && gizmo.BeginDrag( RayThrough( eye, pivot ) ) && TGizmo::GIZMOHANDLE_VIEW_PLANE == gizmo.GetActiveHandle();
    const CTVector3D< T > forward = ( pivot - eye ).Normalized();
    const CTVector3D< T > side = forward.Cross( CTVector3D< T >( 0, 1, 0 ) ).Normalized();
    ok = ok && gizmo.Drag( RayThrough( eye, pivot + side * (T) 0.6 ) );
    if ( !NearVector( gizmo.GetDelta().translation, side.x * 0.6, side.y * 0.6, side.z * 0.6, tolerance ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": view drag gave " << gizmo.GetDelta().translation.ToString() );
        ok = false;
    }
    gizmo.EndDrag();

    /* a ray along the axis gives no solution: the delta is kept */
    gizmo.SetTransform( pivot, CTQuaternion< T >() );
    ok = ok && gizmo.BeginDrag( RayThrough( eye, pivot + CTVector3D< T >( (T) 0.7, 0, 0 ) ) );
    ok = ok && gizmo.Drag( RayThrough( eye, pivot + CTVector3D< T >( 1, 0, 0 ) ) );
    const CTVector3D< T > kept = gizmo.GetDelta().translation;
    ok = ok && !gizmo.Drag( CTRay3D< T >( pivot + CTVector3D< T >( -5, 0, 0 ), CTDirectionVector3D< T >::UnitX() ) );
    ok = ok && kept == gizmo.GetDelta().translation;
    gizmo.EndDrag();
    return ok;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
RotationDrags( const char* name, Float64 tolerance )
{
    bool ok = true;
    typedef CTTransformGizmo< T > TGizmo;
    const CTPoint3D< T > pivot( -1, (T) 0.5, 2 );
    const CTPoint3D< T > eye = pivot + CTVector3D< T >( 0, 0, 10 );
    TGizmo gizmo;
    gizmo.SetMode( TGizmo::GIZMOMODE_ROTATE );
    SetUpTopView( gizmo, pivot );

    /* the Z ring faces the camera: angles from the ray-plane hits, unwrapped past 180 degrees */
    /* the grab is off the X and Y axes: the X and Y rings pass through ( 1, 0, 0 ) and ( 0, 1, 0 ) too */
    const Float64 g0 = 0.3;
    ok = ok && gizmo.BeginDrag( RayThrough( eye, pivot + CTVector3D< T >( (T) cos( g0 ), (T) sin( g0 ), 0 ) ) ) && TGizmo::GIZMOHANDLE_ROTATE_Z == gizmo.GetActiveHandle();
    ok = ok && !gizmo.IsUsingEdgeOnFallback();
    const Float64 expected[ 4 ] = { 0.5 * Pi, Pi - 0.1, 1.5 * Pi, 2.0 * Pi - 0.2 };
    for ( UInt32 i=0; i<4 && ok; ++i )
    {
        const CTVector3D< T > towards( (T) ( 0.6 * cos( g0 + expected[ i ] ) ), (T) ( 0.6 * sin( g0 + expected[ i ] ) ), 0 );
        if ( !gizmo.Drag( RayThrough( eye, pivot + towards ) ) || !Near( gizmo.GetDelta().angle, expected[ i ], tolerance ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": ring Z step " << i << " angle " << gizmo.GetDelta().angle << " expected " << expected[ i ] );
            ok = false;
        }
    }
    /* the delta rotates about the pivot: the grab point lands where the ray points */
    const typename TGizmo::SDelta delta = gizmo.GetDelta();
    const CTPoint3D< T > moved = delta.Apply( pivot + CTVector3D< T >( (T) cos( g0 ), (T) sin( g0 ), 0 ) );
    ok = ok && NearVector( moved - pivot, cos( g0 + expected[ 3 ] ), sin( g0 + expected[ 3 ] ), 0, tolerance );
    ok = ok && NearVector( delta.rotationAxis, 0, 0, 1, tolerance );
    gizmo.EndDrag();
    ok = ok && NearVector( gizmo.GetOrientation().Rotate( CTVector3D< T >( 1, 0, 0 ) ), cos( expected[ 3 ] ), sin( expected[ 3 ] ), 0, tolerance );

    /* the X ring is edge-on: the screen-space arc gives the movement along the projected tangent over the radius */
    gizmo.SetTransform( pivot, CTQuaternion< T >() );
    const CTPoint3D< T > grabEye( pivot.x, pivot.y + (T) 0.5, pivot.z + (T) 10 );
    const CTRay3D< T > grab( grabEye, CTDirectionVector3D< T >( CTVector3D< T >( 0, 0, -1 ) ) );
    if ( !gizmo.BeginDrag( grab ) || TGizmo::GIZMOHANDLE_ROTATE_X != gizmo.GetActiveHandle() || !gizmo.IsUsingEdgeOnFallback() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": edge-on X ring grab " << (Int32) gizmo.GetActiveHandle() << " fallback " << gizmo.IsUsingEdgeOnFallback() );
        ok = false;
    }
    const CTRay3D< T > dragged( CTPoint3D< T >( pivot.x, pivot.y + (T) 0.3, pivot.z + (T) 10 ), CTDirectionVector3D< T >( CTVector3D< T >( 0, 0, -1 ) ) );
    if ( !gizmo.Drag( dragged ) || !Near( gizmo.GetDelta().angle, 0.2, tolerance ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": edge-on angle " << gizmo.GetDelta().angle << " expected 0.2" );
        ok = false;
    }
    gizmo.EndDrag();
    return ok;
}

/*-------------------------------------------------------------------------*/

template < typename T >
bool
SnappingScaleSpaceCancel( const char* name, Float64 tolerance )
{
    bool ok = true;
    typedef CTTransformGizmo< T > TGizmo;
    const CTPoint3D< T > pivot( 0, 0, 0 );
    const CTPoint3D< T > eye = pivot + CTVector3D< T >( 0, 0, 10 );
    TGizmo gizmo;
    SetUpTopView( gizmo, pivot );

    /* snapping: translation to 0.25, angle to 15 degrees */
    gizmo.SetSnapping( true );
    gizmo.SetSnapSteps( (T) 0.25, (T) ( 15.0 * Pi / 180.0 ) );
    ok = ok && gizmo.BeginDrag( RayThrough( eye, CTPoint3D< T >( (T) 0.6, 0, 0 ) ) ) && TGizmo::GIZMOHANDLE_TRANSLATE_X == gizmo.GetActiveHandle();
    ok = ok && gizmo.Drag( RayThrough( eye, CTPoint3D< T >( (T) 1.5, (T) 0.1, 0 ) ) );
    if ( !NearVector( gizmo.GetDelta().translation, 1.0, 0, 0, tolerance ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": snapped translation " << gizmo.GetDelta().translation.ToString() );
        ok = false;
    }
    gizmo.EndDrag();
    gizmo.SetTransform( pivot, CTQuaternion< T >() );
    gizmo.SetMode( TGizmo::GIZMOMODE_ROTATE );
    ok = ok && gizmo.BeginDrag( RayThrough( eye, CTPoint3D< T >( (T) cos( 0.3 ), (T) sin( 0.3 ), 0 ) ) ) && TGizmo::GIZMOHANDLE_ROTATE_Z == gizmo.GetActiveHandle();
    const Float64 raw = 0.3 + 40.0 * Pi / 180.0;
    ok = ok && gizmo.Drag( RayThrough( eye, CTPoint3D< T >( (T) cos( raw ), (T) sin( raw ), 0 ) ) );
    if ( !Near( gizmo.GetDelta().angle, 45.0 * Pi / 180.0, tolerance ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": snapped angle " << gizmo.GetDelta().angle );
        ok = false;
    }
    gizmo.EndDrag();
    gizmo.SetSnapping( false );
    ok = ok && Near( TGizmo::Snap( (T) 0.37, (T) 0.25 ), 0.25, tolerance ) && Near( TGizmo::Snap( (T) -0.38, (T) 0.25 ), -0.5, tolerance ) && Near( TGizmo::Snap( (T) 0.37, (T) 0 ), 0.37, tolerance );

    /* screen-constant scale: 2 depth tan( fov / 2 ) fraction, doubling with the depth */
    gizmo.SetFixedScale( (T) 0 );
    gizmo.SetScreenFraction( (T) 0.15 );
    gizmo.SetTransform( pivot, CTQuaternion< T >() );
    const T fov = (T) ( 60.0 * Pi / 180.0 );
    gizmo.SetCamera( CTPoint3D< T >( 0, 0, 10 ), CTVector3D< T >( 0, 0, -1 ), fov );
    const Float64 expectedScale = 2.0 * 10.0 * tan( 30.0 * Pi / 180.0 ) * 0.15;
    ok = ok && Near( gizmo.GetScale(), expectedScale, tolerance );
    gizmo.SetCamera( CTPoint3D< T >( 0, 0, 20 ), CTVector3D< T >( 0, 0, -1 ), fov );
    ok = ok && Near( gizmo.GetScale(), 2.0 * expectedScale, tolerance );
    /* the depth is measured along the view direction, not as the distance */
    gizmo.SetCamera( CTPoint3D< T >( 5, 0, 20 ), CTVector3D< T >( 0, 0, -1 ), fov );
    ok = ok && Near( gizmo.GetScale(), 2.0 * expectedScale, tolerance );
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": scale " << gizmo.GetScale() << " expected " << 2.0 * expectedScale );

    /* local space: rotated 90 degrees about Z, the local X arrow points along world Y and drags along it */
    SetUpTopView( gizmo, pivot );
    gizmo.SetMode( TGizmo::GIZMOMODE_TRANSLATE );
    const CTQuaternion< T > quarter = CTQuaternion< T >::FromAxisAngle( CTDirectionVector3D< T >::UnitZ(), CTRadian< T >( (T) ( 0.5 * Pi ) ) );
    gizmo.SetTransform( pivot, quarter );
    gizmo.SetSpace( TGizmo::GIZMOSPACE_LOCAL );
    ok = ok && NearVector( gizmo.GetAxis( 0 ), 0, 1, 0, tolerance );
    ok = ok && gizmo.BeginDrag( RayThrough( eye, CTPoint3D< T >( 0, (T) 0.7, 0 ) ) ) && TGizmo::GIZMOHANDLE_TRANSLATE_X == gizmo.GetActiveHandle();
    ok = ok && gizmo.Drag( RayThrough( eye, CTPoint3D< T >( 0, (T) 1.9, 0 ) ) );
    ok = ok && NearVector( gizmo.GetDelta().translation, 0, 1.2, 0, tolerance );
    gizmo.EndDrag();
    gizmo.SetTransform( pivot, quarter );
    gizmo.SetSpace( TGizmo::GIZMOSPACE_WORLD );
    ok = ok && NearVector( gizmo.GetAxis( 0 ), 1, 0, 0, tolerance );
    ok = ok && gizmo.BeginDrag( RayThrough( eye, CTPoint3D< T >( (T) 0.7, 0, 0 ) ) ) && TGizmo::GIZMOHANDLE_TRANSLATE_X == gizmo.GetActiveHandle();
    ok = ok && gizmo.Drag( RayThrough( eye, CTPoint3D< T >( (T) 1.9, 0, 0 ) ) );
    ok = ok && NearVector( gizmo.GetDelta().translation, 1.2, 0, 0, tolerance );
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": local/world drag " << gizmo.GetDelta().translation.ToString() );

    /* cancel restores the start state */
    gizmo.CancelDrag();
    ok = ok && !gizmo.IsDragging() && gizmo.GetPivot() == pivot && gizmo.GetOrientation() == quarter;
    ok = ok && gizmo.GetDelta().translation == CTVector3D< T >() && Near( gizmo.GetDelta().angle, 0, 0 );
    gizmo.SetMode( TGizmo::GIZMOMODE_ROTATE );
    ok = ok && gizmo.BeginDrag( RayThrough( eye, CTPoint3D< T >( (T) cos( 0.3 ), (T) sin( 0.3 ), 0 ) ) );
    ok = ok && gizmo.Drag( RayThrough( eye, CTPoint3D< T >( (T) cos( 1.3 ), (T) sin( 1.3 ), 0 ) ) );
    ok = ok && !( gizmo.GetOrientation() == quarter );
    gizmo.CancelDrag();
    ok = ok && gizmo.GetOrientation() == quarter && !gizmo.IsDragging();
    if ( !ok )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, name << ": cancel" );

    /* no transform change during a drag; off mode hits nothing */
    ok = ok && gizmo.BeginDrag( RayThrough( eye, CTPoint3D< T >( (T) cos( 0.3 ), (T) sin( 0.3 ), 0 ) ) );
    ok = ok && !gizmo.SetTransform( CTPoint3D< T >( 5, 5, 5 ), quarter );
    gizmo.EndDrag();
    gizmo.SetMode( TGizmo::GIZMOMODE_OFF );
    ok = ok && TGizmo::GIZMOHANDLE_NONE == gizmo.HitTest( RayThrough( eye, CTPoint3D< T >( 1, 0, 0 ) ), GUCEF_NULL );
    return ok;
}

/*-------------------------------------------------------------------------*/

/** A drag session of both modes with draw lists; returns a value that depends on the results */
template < typename T >
Float64
DragSession( CTTransformGizmo< T >& gizmo, CDebugDrawList& list )
{
    typedef CTTransformGizmo< T > TGizmo;
    const CTPoint3D< T > eye( 0, 0, 10 );
    Float64 sum = 0;
    gizmo.SetMode( TGizmo::GIZMOMODE_TRANSLATE );
    gizmo.SetTransform( CTPoint3D< T >(), CTQuaternion< T >() );
    gizmo.BeginDrag( RayThrough( eye, CTPoint3D< T >( (T) 0.6, 0, 0 ) ) );
    for ( UInt32 i=0; i<20; ++i )
    {
        gizmo.Drag( RayThrough( eye, CTPoint3D< T >( (T) ( 0.6 + 0.05 * i ), (T) 0.1, 0 ) ) );
        list.Clear();
        gizmo.BuildDrawList( list, 4, CDebugDrawList::DRAWFLAG_XRAY );
        sum += (Float64) gizmo.GetDelta().translation.x + list.GetSegmentCount();
    }
    gizmo.EndDrag();
    gizmo.SetMode( TGizmo::GIZMOMODE_ROTATE );
    gizmo.SetTransform( CTPoint3D< T >(), CTQuaternion< T >() );
    gizmo.BeginDrag( RayThrough( eye, CTPoint3D< T >( (T) cos( 0.3 ), (T) sin( 0.3 ), 0 ) ) );
    for ( UInt32 i=0; i<20; ++i )
    {
        const Float64 a = 0.3 + 0.1 * i;
        gizmo.Drag( RayThrough( eye, CTPoint3D< T >( (T) cos( a ), (T) sin( a ), 0 ) ) );
        list.Clear();
        gizmo.BuildDrawList( list, 4, CDebugDrawList::DRAWFLAG_XRAY );
        sum += (Float64) gizmo.GetDelta().angle + list.GetSegmentCount();
    }
    gizmo.CancelDrag();
    return sum;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTransformGizmoTests( void )
{
    GUCEF_TESTFW_TESTCASE( "TransformGizmo: hit tests; axis drag equals the analytic closest point; plane and view-plane drags; parallel ray keeps the delta" )
    try
    {
        ASSERT_TRUE( AxisAndPlaneDrags< Float64 >( "gizmo Float64", 1e-9 ) );
        ASSERT_TRUE( AxisAndPlaneDrags< Float32 >( "gizmo Float32", 2e-4 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransformGizmo: rotation angle on a facing ring, unwrapped past 180 degrees; edge-on ring uses the screen-space arc" )
    try
    {
        ASSERT_TRUE( RotationDrags< Float64 >( "gizmo rotation Float64", 1e-9 ) );
        ASSERT_TRUE( RotationDrags< Float32 >( "gizmo rotation Float32", 2e-4 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransformGizmo: snapping, screen-constant scale, local versus world space, cancel" )
    try
    {
        ASSERT_TRUE( SnappingScaleSpaceCancel< Float64 >( "gizmo modes Float64", 1e-9 ) );
        ASSERT_TRUE( SnappingScaleSpaceCancel< Float32 >( "gizmo modes Float32", 2e-4 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransformGizmo: the draw list holds the handles of the mode within GetDrawListSizes" )
    try
    {
        CTTransformGizmo< Float32 > gizmo;
        gizmo.SetFixedScale( 1.0f );
        UInt32 segments = 0;
        UInt32 triangles = 0;
        CTTransformGizmo< Float32 >::GetDrawListSizes( segments, triangles );
        CDebugDrawList list;
        gizmo.BuildDrawList( list, 2, 0 );
        ASSERT_TRUE( 3 + 12 + CTTransformGizmo< Float32 >::DiscSegments == list.GetSegmentCount() );
        ASSERT_TRUE( 3 * CTTransformGizmo< Float32 >::ConeSides + 6 == list.GetTriangleCount() );
        ASSERT_TRUE( list.GetSegmentCount() <= segments && list.GetTriangleCount() <= triangles );
        ASSERT_TRUE( ( 1u << 2 ) == list.GetLayerMask() );
        list.Clear();
        gizmo.SetMode( CTTransformGizmo< Float32 >::GIZMOMODE_ROTATE );
        gizmo.BuildDrawList( list, 2, 0 );
        ASSERT_TRUE( 4 * CTTransformGizmo< Float32 >::RingSegments == list.GetSegmentCount() && 0 == list.GetTriangleCount() );
        ASSERT_TRUE( list.GetSegmentCount() <= segments );
        list.Clear();
        gizmo.SetMode( CTTransformGizmo< Float32 >::GIZMOMODE_OFF );
        gizmo.BuildDrawList( list, 2, 0 );
        ASSERT_TRUE( list.IsEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransformGizmo: dragging and building the draw list do not allocate once the list is reserved" )
    GUCEF_TESTFW_SKIP_IF( !GeometryAllocationCounter::IsAvailable(), "no allocation counter with a sanitizer that replaces the allocator" );
    try
    {
        CTTransformGizmo< Float32 > gizmo32;
        CTTransformGizmo< Float64 > gizmo64;
        gizmo32.SetCamera( CTPoint3D< Float32 >( 0, 0, 10 ), CTVector3D< Float32 >( 0, 0, -1 ), 0.0f );
        gizmo64.SetCamera( CTPoint3D< Float64 >( 0, 0, 10 ), CTVector3D< Float64 >( 0, 0, -1 ), 0.0 );
        gizmo32.SetFixedScale( 1.0f );
        gizmo64.SetFixedScale( 1.0 );
        UInt32 segments = 0;
        UInt32 triangles = 0;
        CTTransformGizmo< Float32 >::GetDrawListSizes( segments, triangles );
        CDebugDrawList list;
        list.Reserve( segments, triangles, 0, 0, 0 );
        Float64 warm = DragSession( gizmo32, list ) + DragSession( gizmo64, list );
        GeometryAllocationCounter::StartCounting();
        const Float64 sum = DragSession( gizmo32, list ) + DragSession( gizmo64, list );
        const UInt32 allocations = GeometryAllocationCounter::StopCounting();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TransformGizmo: " << allocations << " allocations in the drag sessions (" << sum << ")" );
        ASSERT_TRUE( 0 == allocations );
        ASSERT_TRUE( fabs( sum - warm ) < 1e-6 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
