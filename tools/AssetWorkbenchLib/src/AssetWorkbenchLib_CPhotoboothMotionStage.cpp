/*
 *  AssetWorkbenchLib: brings a stage into the frames of a motion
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

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#include "AssetWorkbenchLib_CPhotoboothSceneSetup.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H ? */

#include "AssetWorkbenchLib_CPhotoboothMotionStage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float64 RadiansToDegrees = 57.295779513082320876798154814105;

/** A mesh with more vertices than this is framed by boxes around runs of its vertices */
const UInt32 MaxVertexPoints = 8192;

typedef MATH::CTVector3D< Float32 > TVector;
typedef MATH::CTPoint3D< Float32 > TPoint;

void
AddCorners( const TVector& minimum, const TVector& maximum, GUCEF::vector< TVector >& points )
{
    for ( UInt32 c=0; c<8; ++c )
        points.push_back( TVector( 0 != ( c & 1 ) ? maximum.x : minimum.x, 0 != ( c & 2 ) ? maximum.y : minimum.y, 0 != ( c & 4 ) ? maximum.z : minimum.z ) );
}

void
Grow( const TVector& point, bool& used, TVector& minimum, TVector& maximum )
{
    if ( !used )
    {
        used = true;
        minimum = point;
        maximum = point;
        return;
    }
    minimum = TVector( point.x < minimum.x ? point.x : minimum.x, point.y < minimum.y ? point.y : minimum.y, point.z < minimum.z ? point.z : minimum.z );
    maximum = TVector( point.x > maximum.x ? point.x : maximum.x, point.y > maximum.y ? point.y : maximum.y, point.z > maximum.z ? point.z : maximum.z );
}

/** An azimuth of a light, brought back to -180 to 180 degrees */
Float32
WrapDegrees( Float32 degrees )
{
    const Float64 turns = floor( ( (Float64) degrees + 180.0 ) / 360.0 );
    return (Float32) ( (Float64) degrees - 360.0 * turns );
}

COrbitController::SVector3
ToOrbit( const TVector& v )
{
    return COrbitController::SVector3( v.x, v.y, v.z );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothMotionStage::CPhotoboothMotionStage( CIWorkbenchStage& stage )
    : m_stage( stage )
    , m_model( GUCEF_NULL )
    , m_motion()
    , m_rest()
    , m_rig()
    , m_points()
    , m_jointBoxes()
    , m_pivot()
    , m_radius( 1.0f )
    , m_yaw( 0.0f )
    , m_restClip( -1 )
    , m_restClipTimeMs( 0 )
    , m_clipLengthMs( 0 )
    , m_clipSelected( false )
    , m_pivotX( 0.0f )
    , m_pivotY( 0.0f )
    , m_hasPivot( false )
    , m_active( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhotoboothMotionStage::~CPhotoboothMotionStage()
{GUCEF_TRACE;

    End();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotionStage::ToStageAngles( const MATH::CTQuaternion< Float32 >& rotation, Float32 degrees[ 3 ] )
{GUCEF_TRACE;

    // the columns of the rotation: where it takes the axes. The stage turns about x, then y, then z
    const TVector x = rotation.Rotate( TVector( 1.0f, 0.0f, 0.0f ) );
    const TVector y = rotation.Rotate( TVector( 0.0f, 1.0f, 0.0f ) );
    const TVector z = rotation.Rotate( TVector( 0.0f, 0.0f, 1.0f ) );
    const Float64 cosine = sqrt( (Float64) x.x * x.x + (Float64) x.y * x.y );
    degrees[ 1 ] = (Float32) ( atan2( -(Float64) x.z, cosine ) * RadiansToDegrees );
    if ( cosine > 1e-5 )
    {
        degrees[ 0 ] = (Float32) ( atan2( (Float64) y.z, (Float64) z.z ) * RadiansToDegrees );
        degrees[ 2 ] = (Float32) ( atan2( (Float64) x.y, (Float64) x.x ) * RadiansToDegrees );
        return;
    }
    // x points up or down: turning about x and about z is the same then
    degrees[ 0 ] = 0.0f;
    degrees[ 2 ] = (Float32) ( atan2( -(Float64) y.x, (Float64) y.y ) * RadiansToDegrees );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotionStage::SelectClip( CORE::CString& problem )
{GUCEF_TRACE;

    if ( CPhotoboothMotion::KIND_CLIP != m_motion.kind )
        return m_motion.Resolve( 0, problem );
    if ( GUCEF_NULL == m_model || !m_model->IsLoaded() || m_model->GetClips().empty() )
    {
        problem = "What is photographed has no clips to play";
        return false;
    }
    const CModelView::TClipVector& clips = m_model->GetClips();
    Int32 index = m_model->GetSelectedClip();
    if ( !m_motion.clip.IsNULLOrEmpty() )
    {
        index = -1;
        for ( size_t i=0; i<clips.size() && index < 0; ++i )
            if ( clips[ i ].name == m_motion.clip )
                index = (Int32) i;
        if ( index < 0 )
        {
            problem = "The model has no clip " + m_motion.clip + ", it has";
            for ( size_t i=0; i<clips.size(); ++i )
                problem += ( 0 == i ? " " : ", " ) + clips[ i ].name;
            return false;
        }
    }
    if ( index < 0 || index >= (Int32) clips.size() )
        index = 0;
    m_motion.clip = clips[ (size_t) index ].name;
    if ( !m_motion.Resolve( clips[ (size_t) index ].lengthInMs, problem ) )
        return false;
    m_clipLengthMs = clips[ (size_t) index ].lengthInMs;
    m_restClip = m_model->GetSelectedClip();
    m_restClipTimeMs = (UInt32) ( m_model->GetAnimator().GetTime() * 1000.0 + 0.5 );
    m_clipSelected = true;
    if ( index != m_restClip && !m_model->SelectClip( index ) )
    {
        problem = "The clip " + m_motion.clip + " cannot be played";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotionStage::CollectModel( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_model || !m_model->IsLoaded() )
        return;
    const CIStageModel& model = m_model->GetStageModel();
    const MATH::CTQuaternion< Float32 >& orientation = m_model->GetPresentationOrientation();
    const TVector& offset = m_model->GetPresentationOffset();
    const bool skinned = model.HasSkeleton();
    for ( UInt32 s=0; s<model.GetSubMeshCount(); ++s )
    {
        SSubMeshGeometry geometry;
        if ( !m_model->IsSubMeshVisible( s ) || !model.ReadSubMesh( s, geometry ) )
            continue;
        const UInt32 count = (UInt32) ( geometry.positions.size() / 3 );
        CStageBoneAssignments assignments;
        const bool weighted = skinned && model.ReadBoneAssignments( s, assignments ) && assignments.GetVertexCount() == count;
        const UInt32 run = count > MaxVertexPoints ? count / ( MaxVertexPoints / 8 ) + 1 : 1;
        SJointBox box;
        for ( UInt32 v=0; v<count; ++v )
        {
            const TVector position( geometry.positions[ v * 3 ], geometry.positions[ v * 3 + 1 ], geometry.positions[ v * 3 + 2 ] );
            bool moved = false;
            for ( UInt32 i=0; weighted && i<assignments.GetInfluencesPerVertex(); ++i )
            {
                // a vertex is between the places its joints take it to: the boxes of all of them have it inside
                if ( !( assignments.GetWeight( v, i ) > 0.0f ) )
                    continue;
                const UInt32 joint = assignments.GetJoint( v, i );
                while ( (UInt32) m_jointBoxes.size() <= joint )
                {
                    m_jointBoxes.push_back( SJointBox() );
                    m_jointBoxes.back().joint = (UInt32) m_jointBoxes.size() - 1;
                }
                SJointBox& jointBox = m_jointBoxes[ joint ];
                Grow( position, jointBox.used, jointBox.minimum, jointBox.maximum );
                moved = true;
            }
            if ( !moved )
            {
                const TVector placed = orientation.Rotate( position ) + offset;
                if ( 1 == run )
                    m_points.push_back( placed );
                else
                    Grow( placed, box.used, box.minimum, box.maximum );
            }
            if ( box.used && ( v + 1 == count || 0 == ( v + 1 ) % run ) )
            {
                AddCorners( box.minimum, box.maximum, m_points );
                box = SJointBox();
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotionStage::CollectBounds( void )
{GUCEF_TRACE;

    GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
    m_stage.GetContentBounds( bounds );
    if ( !( bounds.max.x >= bounds.min.x && bounds.max.y >= bounds.min.y && bounds.max.z >= bounds.min.z ) )
        return;
    TPointVector corners;
    AddCorners( TVector( bounds.min.x, bounds.min.y, bounds.min.z ), TVector( bounds.max.x, bounds.max.y, bounds.max.z ), corners );
    for ( size_t i=0; i<corners.size(); ++i )
    {
        const TPoint local = m_rest.InverseTransformPoint( TPoint( corners[ i ].x, corners[ i ].y, corners[ i ].z ) );
        m_points.push_back( TVector( local.x, local.y, local.z ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotionStage::GetPoints( TPointVector& points ) const
{GUCEF_TRACE;

    points = m_points;
    if ( m_jointBoxes.empty() )
        return;
    const MATH::CTQuaternion< Float32 >& orientation = m_model->GetPresentationOrientation();
    const TVector& offset = m_model->GetPresentationOffset();
    GUCEF::vector< MATH::CTMatrix4D< Float32 > > matrices;
    if ( !m_model->GetStageModel().GetSkinningMatrices( matrices ) )
        matrices.clear();
    for ( size_t b=0; b<m_jointBoxes.size(); ++b )
    {
        if ( !m_jointBoxes[ b ].used )
            continue;
        TPointVector corners;
        AddCorners( m_jointBoxes[ b ].minimum, m_jointBoxes[ b ].maximum, corners );
        for ( size_t i=0; i<corners.size(); ++i )
        {
            TPoint point( corners[ i ].x, corners[ i ].y, corners[ i ].z );
            if ( b < matrices.size() )
                point = matrices[ b ].TransformPoint( point );
            points.push_back( orientation.Rotate( TVector( point.x, point.y, point.z ) ) + offset );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotionStage::GetPlacement( const CPhotoboothMotion::SPose& pose, MATH::CTQuaternion< Float32 >& rotation, TVector& position ) const
{GUCEF_TRACE;

    const TVector rest( m_rest.position.x, m_rest.position.y, m_rest.position.z );
    rotation = pose.rotation * m_rest.rotation;
    position = m_pivot + pose.offset * m_radius + pose.rotation.Rotate( rest - m_pivot );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotionStage::ShowClipTime( UInt32 timeMs )
{GUCEF_TRACE;

    m_model->SetClipTime( m_clipLengthMs > 0 && timeMs >= m_clipLengthMs ? m_clipLengthMs - 1 : timeMs );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotionStage::SetPlacement( const MATH::CTQuaternion< Float32 >& rotation, const TVector& position )
{GUCEF_TRACE;

    Float32 angles[ 3 ] = { 0.0f, 0.0f, 0.0f };
    ToStageAngles( rotation, angles );
    const Float32 offset[ 3 ] = { position.x, position.y, position.z };
    const Float32 pivot[ 3 ] = { 0.0f, 0.0f, 0.0f };
    m_stage.SetContentTransform( angles, offset, m_rest.scale.x, pivot );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotionStage::AddMotion( CPhotoboothFraming& framing )
{GUCEF_TRACE;

    const bool poses = CPhotoboothMotion::KIND_CLIP == m_motion.kind;
    TPointVector points;
    for ( UInt32 f=0; f<m_motion.frames; ++f )
    {
        CPhotoboothMotion::SPose pose;
        if ( poses )
        {
            m_motion.Evaluate( f, 0, m_yaw, pose );
            ShowClipTime( pose.clipTimeMs );
        }
        if ( poses || 0 == f )
            GetPoints( points );
        for ( UInt32 d=0; d<m_motion.directions; ++d )
        {
            m_motion.Evaluate( f, d, m_yaw, pose );
            MATH::CTQuaternion< Float32 > rotation;
            TVector position;
            GetPlacement( pose, rotation, position );
            for ( size_t i=0; i<points.size(); ++i )
                framing.AddPoint( ToOrbit( rotation.Rotate( points[ i ] * m_rest.scale.x ) + position ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotionStage::Begin( CModelView* model, CPhotoboothSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    End();
    if ( !m_stage.IsInitialized() )
    {
        problem = "The stage is not initialized";
        return false;
    }
    m_model = GUCEF_NULL != model && model->IsLoaded() ? model : GUCEF_NULL;
    m_motion = settings.motion;
    m_points.clear();
    m_jointBoxes.clear();
    m_clipSelected = false;
    m_hasPivot = false;
    m_stage.GetContentToWorld( m_rest );
    m_rig = m_stage.GetLightRig();
    m_active = true;        // from here End() has something to give back
    if ( !SelectClip( problem ) )
    {
        End();
        return false;
    }
    CollectModel();
    if ( m_points.empty() && m_jointBoxes.empty() )
        CollectBounds();

    // the content at rest: the bind pose of a model with a clip, so that the pivot does not depend on where the clip starts
    TPointVector resting( m_points );
    for ( size_t b=0; b<m_jointBoxes.size(); ++b )
    {
        if ( !m_jointBoxes[ b ].used )
            continue;
        TPointVector corners;
        AddCorners( m_jointBoxes[ b ].minimum, m_jointBoxes[ b ].maximum, corners );
        for ( size_t i=0; i<corners.size(); ++i )
            resting.push_back( m_model->GetPresentationOrientation().Rotate( corners[ i ] ) + m_model->GetPresentationOffset() );
    }
    if ( resting.empty() )
    {
        problem = "There is nothing in the stage to photograph";
        End();
        return false;
    }
    SJointBox bounds;
    for ( size_t i=0; i<resting.size(); ++i )
        Grow( resting[ i ], bounds.used, bounds.minimum, bounds.maximum );
    const TVector middle = ( bounds.minimum + bounds.maximum ) * 0.5f;
    const TVector half = ( bounds.maximum - bounds.minimum ) * 0.5f;
    const Float32 scale = m_rest.scale.x;
    m_radius = sqrtf( half.x * half.x + half.y * half.y + half.z * half.z ) * scale;
    if ( !( m_radius > 0.0f ) )
        m_radius = 1.0f;
    const TVector rest( m_rest.position.x, m_rest.position.y, m_rest.position.z );
    m_pivot = CPhotoboothMotion::PIVOT_ORIGIN == m_motion.pivot ? rest : rest + m_rest.rotation.Rotate( middle * scale );

    // one camera for all pictures
    const Float32 aspect = (Float32) settings.width / (Float32) ( settings.height > 0 ? settings.height : 1 );
    COrbitController controller;
    CPhotoboothSceneSetup::ApplyCamera( settings, controller );
    m_yaw = controller.GetYaw();
    const Float32 pitch = controller.GetPitch();
    CPhotoboothFraming framing( m_yaw, pitch, settings.cameraFieldOfView, aspect, CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == settings.projection, m_motion.fill );
    AddMotion( framing );
    COrbitController::SVector3 minimum, maximum;
    COrbitController::SVector3 target( settings.cameraTarget[ 0 ], settings.cameraTarget[ 1 ], settings.cameraTarget[ 2 ] );
    Float32 distance = settings.cameraDistance;
    if ( !framing.GetBounds( minimum, maximum ) || ( CPhotoboothSettings::CAMERAFRAME_KEEP != settings.cameraFrame && !framing.Solve( target, distance ) ) )
    {
        problem = "The motion cannot be framed";
        End();
        return false;
    }
    // the bounds of the whole motion give the clip distances and the place of the lights
    controller.SetBoundsBox( minimum, maximum, m_motion.fill );
    controller.SetAngles( m_yaw, pitch );
    controller.SetTarget( target );
    controller.SetDistance( distance );
    m_stage.SetMainProjection( settings.projection, 0.0f );
    m_stage.ApplyController( controller );
    const CPhotoboothSettings::ECameraFrame cameraFrame = settings.cameraFrame;
    CPhotoboothSceneSetup::StoreCamera( controller, settings );
    settings.cameraFrame = cameraFrame;
    settings.motion = m_motion;
    m_hasPivot = framing.Project( ToOrbit( m_pivot ), target, distance, m_pivotX, m_pivotY );
    Apply( 0, 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotionStage::Apply( UInt32 frame, UInt32 direction )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    CPhotoboothMotion::SPose pose;
    m_motion.Evaluate( frame, direction, m_yaw, pose );
    if ( CPhotoboothMotion::KIND_CLIP == m_motion.kind )
        ShowClipTime( pose.clipTimeMs );
    MATH::CTQuaternion< Float32 > rotation;
    TVector position;
    GetPlacement( pose, rotation, position );
    SetPlacement( rotation, position );
    if ( CPhotoboothMotion::KIND_LIGHT_SWEEP == m_motion.kind )
    {
        CStageLightRig rig( m_rig );
        for ( size_t i=0; i<rig.lights.size(); ++i )
            rig.lights[ i ].azimuthDegrees = WrapDegrees( rig.lights[ i ].azimuthDegrees + pose.lightAzimuthDegrees );
        m_stage.SetLightRig( rig );
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothMotionStage::End( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    m_active = false;
    if ( m_stage.IsInitialized() )
    {
        SetPlacement( m_rest.rotation, TVector( m_rest.position.x, m_rest.position.y, m_rest.position.z ) );
        if ( CPhotoboothMotion::KIND_LIGHT_SWEEP == m_motion.kind )
            m_stage.SetLightRig( m_rig );
        if ( m_clipSelected && m_model->IsLoaded() )
        {
            if ( m_model->GetSelectedClip() != m_restClip )
                m_model->SelectClip( m_restClip );
            m_model->SetClipTime( m_restClipTimeMs );
        }
    }
    m_clipSelected = false;
    m_model = GUCEF_NULL;
    m_points.clear();
    m_jointBoxes.clear();
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotionStage::IsActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothMotionStage::GetPivot( Float32& x, Float32& y ) const
{GUCEF_TRACE;

    x = m_pivotX;
    y = m_pivotY;
    return m_hasPivot;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
