/*
 *  AssetWorkbenchLib: what the viewport tools that add bones have in common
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
#include <stdlib.h>

#include <OgreSceneNode.h>

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#include "AssetWorkbenchLib_COrbitController.h"
#include "AssetWorkbenchLib_CWorkbenchViewLayout.h"
#include "AssetWorkbenchLib_CRigEditOperations.h"
#include "AssetWorkbenchLib_CRigAuthoringTool.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CRigAuthoringTool::StateChangedEvent = "GUCEF::ASSETWORKBENCH::CRigAuthoringTool::StateChangedEvent";
const CORE::CEvent CRigAuthoringTool::CommittedEvent = "GUCEF::ASSETWORKBENCH::CRigAuthoringTool::CommittedEvent";

const UInt32 CRigAuthoringTool::PreviewJointColour = GEOMETRY::CDebugDrawList::MakeColour( 90, 230, 120, 255 );
const UInt32 CRigAuthoringTool::PreviewBoneColour = GEOMETRY::CDebugDrawList::MakeColour( 150, 255, 170, 255 );
const UInt32 CRigAuthoringTool::PreviewMarkColour = GEOMETRY::CDebugDrawList::MakeColour( 255, 210, 80, 255 );

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CRigAuthoringTool::RegisterEvents( void )
{GUCEF_TRACE;

    StateChangedEvent.Initialize();
    CommittedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CRigAuthoringTool::CRigAuthoringTool( CWorkbenchStage& stage, const COrbitController& controller, CRigSelection& selection, CRigEditSession& session )
    : CORE::CNotifier()
    , GUI::CIViewportController()
    , m_stage( stage )
    , m_controller( controller )
    , m_selection( selection )
    , m_session( session )
    , m_renderer()
    , m_list()
    , m_instruction()
    , m_lastCommitted()
    , m_surfaceWidth( 0 )
    , m_surfaceHeight( 0 )
    , m_pressX( 0 )
    , m_pressY( 0 )
    , m_armed( false )
    , m_active( false )
    , m_previewDirty( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CRigAuthoringTool::~CRigAuthoringTool()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::Shutdown( void )
{GUCEF_TRACE;

    m_list.Clear();
    if ( m_renderer.IsInitialized() )
        m_renderer.Shutdown();
    m_active = false;
    m_instruction.Clear();
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::Activate( const CORE::CString& instruction )
{GUCEF_TRACE;

    m_active = true;
    m_armed = false;
    m_instruction = instruction;
    m_previewDirty = true;
    NotifyObservers( StateChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::SetInstruction( const CORE::CString& instruction )
{GUCEF_TRACE;

    m_instruction = instruction;
    m_previewDirty = true;
    NotifyObservers( StateChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::InvalidatePreview( void )
{GUCEF_TRACE;

    m_previewDirty = true;
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::Cancel( void )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    m_active = false;
    m_armed = false;
    m_instruction.Clear();
    OnEnded();
    m_previewDirty = true;
    Draw();
    NotifyObservers( StateChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::FinishCommitted( const CORE::CString::StringVector& added )
{GUCEF_TRACE;

    m_lastCommitted = added;
    m_active = false;
    m_armed = false;
    m_instruction.Clear();
    OnEnded();
    m_previewDirty = true;
    Draw();
    // the first new bone is selected: the next tool or the gizmo works on it
    if ( !added.empty() )
        m_selection.Select( added[ 0 ] );
    NotifyObservers( CommittedEvent );
    NotifyObservers( StateChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CRigAuthoringTool::IsActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigAuthoringTool::GetInstruction( void ) const
{GUCEF_TRACE;

    return m_instruction;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CRigAuthoringTool::GetLastCommitted( void ) const
{GUCEF_TRACE;

    return m_lastCommitted;
}

/*-------------------------------------------------------------------------*/

const GEOMETRY::CDebugDrawList&
CRigAuthoringTool::GetDrawList( void ) const
{GUCEF_TRACE;

    return m_list;
}

/*-------------------------------------------------------------------------*/

bool
CRigAuthoringTool::GetPerspectiveView( UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_stage.GetViewCount(); ++i )
    {
        if ( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE != m_stage.GetViewLayout().GetCell( i ).projection )
            continue;
        if ( m_stage.GetViewRect( i, left, top, width, height ) && width > 0 && height > 0 )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CRigAuthoringTool::GetModelRay( Int32 surfaceX, Int32 surfaceY, TRay& ray ) const
{GUCEF_TRACE;

    GEOMETRY::CTRay3D< Float32 > worldRay;
    if ( !m_stage.IsInitialized() || !m_stage.GetPickRay( m_controller, surfaceX, surfaceY, m_surfaceWidth, m_surfaceHeight, worldRay ) )
        return false;
    // the ray of the world in the space of the content node, where the model and its joints are
    Ogre::Quaternion inverse = Ogre::Quaternion::IDENTITY;
    Ogre::Vector3 offset = Ogre::Vector3::ZERO;
    Float32 scale = 1.0f;
    const Ogre::SceneNode* content = m_stage.GetContentNode();
    if ( GUCEF_NULL != content )
    {
        inverse = content->_getDerivedOrientation().Inverse();
        offset = content->_getDerivedPosition();
        scale = content->_getDerivedScale().x;
        if ( !( scale > 0.0f ) )
            scale = 1.0f;
    }
    const Ogre::Vector3 origin = inverse * ( Ogre::Vector3( worldRay.origin.x, worldRay.origin.y, worldRay.origin.z ) - offset ) / scale;
    const MATH::CTVector3D< Float32 > d = worldRay.direction.AsVector();
    const Ogre::Vector3 direction = inverse * Ogre::Vector3( d.x, d.y, d.z );
    return TRay::TryFromPoints( TPoint( origin.x, origin.y, origin.z ),
                                TPoint( (Float64) origin.x + direction.x, (Float64) origin.y + direction.y, (Float64) origin.z + direction.z ), ray );
}

/*-------------------------------------------------------------------------*/

bool
CRigAuthoringTool::GetSurfacePoint( const TPoint& modelPoint, Int32& surfaceX, Int32& surfaceY ) const
{GUCEF_TRACE;

    UInt32 left = 0, top = 0, width = 0, height = 0;
    if ( 0 == m_surfaceWidth || 0 == m_surfaceHeight || !m_stage.IsInitialized() || !GetPerspectiveView( left, top, width, height ) )
        return false;
    Ogre::Vector3 world( (Float32) modelPoint.x, (Float32) modelPoint.y, (Float32) modelPoint.z );
    const Ogre::SceneNode* content = m_stage.GetContentNode();
    if ( GUCEF_NULL != content )
        world = content->_getDerivedOrientation() * ( content->_getDerivedScale() * world ) + content->_getDerivedPosition();
    const COrbitController::SVector3 eye = m_controller.GetEye();
    COrbitController::SVector3 f, r, u;
    m_controller.GetBasis( f, r, u );
    const Ogre::Vector3 offset = world - Ogre::Vector3( eye.x, eye.y, eye.z );
    const Float32 depth = offset.dotProduct( Ogre::Vector3( f.x, f.y, f.z ) );
    if ( depth <= 0.0f )
        return false;
    const Float32 halfHeight = depth * tanf( 0.5f * m_controller.GetFieldOfView() * 3.14159265f / 180.0f );
    const Float32 halfWidth = halfHeight * (Float32) width / (Float32) height;
    const Float32 viewX = ( offset.dotProduct( Ogre::Vector3( r.x, r.y, r.z ) ) / halfWidth * 0.5f + 0.5f ) * (Float32) width;
    const Float32 viewY = ( 0.5f - offset.dotProduct( Ogre::Vector3( u.x, u.y, u.z ) ) / halfHeight * 0.5f ) * (Float32) height;
    surfaceX = (Int32) ( ( viewX + (Float32) left ) * (Float32) m_surfaceWidth / (Float32) m_stage.GetWidth() );
    surfaceY = (Int32) ( ( viewY + (Float32) top ) * (Float32) m_surfaceHeight / (Float32) m_stage.GetHeight() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigAuthoringTool::ClickAt( Int32 surfaceX, Int32 surfaceY, CORE::CString& message )
{GUCEF_TRACE;

    if ( !m_active )
    {
        message = "The tool is not active";
        return false;
    }
    CRigSurfaceProbe* probe = m_session.GetSurfaceProbe();
    if ( GUCEF_NULL == probe )
    {
        message = "The surface of the model is not known";
        return false;
    }
    TRay ray;
    if ( !GetModelRay( surfaceX, surfaceY, ray ) )
    {
        message = "That is not a point of the 3D view";
        return false;
    }
    TPoint point;
    TVector normal;
    if ( !probe->Pick( ray, point, normal ) )
    {
        message = "There is no model under the pointer: click on the model";
        return false;
    }
    return PickSurface( point, normal, message );
}

/*-------------------------------------------------------------------------*/

bool
CRigAuthoringTool::GetJointPosition( const CORE::CString& bone, TPoint& position ) const
{GUCEF_TRACE;

    if ( !m_session.IsActive() )
        return false;
    CRigEditOperations::TMatrix bind;
    if ( !CRigEditOperations::GetBindWorld( m_session.GetScene(), bone, bind ) )
        return false;
    position = TPoint( bind( 0, 3 ), bind( 1, 3 ), bind( 2, 3 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CRigAuthoringTool::TVector
CRigAuthoringTool::GetJointUp( const CORE::CString& bone ) const
{GUCEF_TRACE;

    CRigEditOperations::TMatrix bind;
    if ( m_session.IsActive() && CRigEditOperations::GetBindWorld( m_session.GetScene(), bone, bind ) )
    {
        const TVector z( bind( 0, 2 ), bind( 1, 2 ), bind( 2, 2 ) );
        TVector unit;
        if ( z.TryNormalize( unit, 1e-9 ) )
            return unit;
    }
    return TVector( 0.0, 0.0, 1.0 );
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::Update( void )
{GUCEF_TRACE;

    if ( m_previewDirty )
        Draw();
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::Draw( void )
{GUCEF_TRACE;

    m_previewDirty = false;
    m_list.Clear();
    if ( m_active )
        BuildPreview( m_list );
    if ( m_list.IsEmpty() )
    {
        if ( m_renderer.IsInitialized() )
        {
            m_renderer.Clear();
            m_stage.MarkDirty();
        }
        return;
    }
    if ( !m_renderer.IsInitialized() )
    {
        if ( !m_stage.IsInitialized() || GUCEF_NULL == m_stage.GetSceneManager() || !m_renderer.Initialize( m_stage.GetSceneManager(), m_stage.GetContentNode() ) )
            return;
        // the preview lies inside the model: it is seen through it
        m_renderer.SetLayerXRayAlpha( (UInt8) PreviewLayer, 0.85f );
    }
    m_renderer.SetVisible( true );
    m_renderer.Render( m_list );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers )
{GUCEF_TRACE;

    if ( m_armed && ( abs( x - m_pressX ) > ClickSlop || abs( y - m_pressY ) > ClickSlop ) )
        m_armed = false;
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::OnPointerButton( Int32 x, Int32 y, GUI::TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !m_active || GUI::MOUSEBUTTON_LEFT != button )
    {
        if ( pressed )
            m_armed = false;
        return;
    }
    if ( pressed )
    {
        m_armed = 0 == ( modifiers & ( INPUT::KEYMOD_ALT | INPUT::KEYMOD_SHIFT | INPUT::KEYMOD_CTRL ) );
        m_pressX = x;
        m_pressY = y;
        return;
    }
    const bool clicked = m_armed && abs( x - m_pressX ) <= ClickSlop && abs( y - m_pressY ) <= ClickSlop;
    m_armed = false;
    if ( !clicked )
        return;
    CORE::CString message;
    if ( !ClickAt( x, y, message ) )
        SetInstruction( message );
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !m_active || !pressed )
        return;
    if ( INPUT::KEYCODE_ESCAPE == keyCode )
    {
        Cancel();
        ConsumeEvent();
        return;
    }
    if ( INPUT::KEYCODE_RETURN == keyCode || INPUT::KEYCODE_NUMPADENTER == keyCode )
    {
        CORE::CString message;
        if ( !Accept( message ) )
            SetInstruction( message );
        ConsumeEvent();
    }
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::OnPointerCaptureLost( void )
{GUCEF_TRACE;

    m_armed = false;
}

/*-------------------------------------------------------------------------*/

void
CRigAuthoringTool::OnSurfaceResized( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_surfaceWidth = width;
    m_surfaceHeight = height;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
