/*
 *  AssetWorkbenchLib: the weight paint brush of the 3D view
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#include "gucefGUI_CPropertyRowDescriptor.h"
#define GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#endif /* GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CJOINTEDITTOOL_H
#include "AssetWorkbenchLib_CJointEditTool.h"
#define ASSETWORKBENCHLIB_CJOINTEDITTOOL_H
#endif /* ASSETWORKBENCHLIB_CJOINTEDITTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#include "AssetWorkbenchLib_CRigEditSession.h"
#define ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSION_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSELECTION_H
#include "AssetWorkbenchLib_CRigSelection.h"
#define ASSETWORKBENCHLIB_CRIGSELECTION_H
#endif /* ASSETWORKBENCHLIB_CRIGSELECTION_H ? */

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTPREPAREJOB_H
#include "AssetWorkbenchLib_CWeightPaintPrepareJob.h"
#define ASSETWORKBENCHLIB_CWEIGHTPAINTPREPAREJOB_H
#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTPREPAREJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H ? */

#include "AssetWorkbenchLib_CWeightPaintTool.h"

#include <OgreBone.h>
#include <OgreSceneNode.h>
#include <OgreSkeletonInstance.h>
#include <OgreSceneManager.h>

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

const CORE::CEvent CWeightPaintTool::StateChangedEvent = "GUCEF::ASSETWORKBENCH::CWeightPaintTool::StateChangedEvent";
const CORE::CEvent CWeightPaintTool::StrokeCommittedEvent = "GUCEF::ASSETWORKBENCH::CWeightPaintTool::StrokeCommittedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The distance of the dabs of a stroke, as a part of the radius */
const Float32 DabSpacing = 0.25f;

/** The part of the size of a model the brush is by default, and its range */
const Float32 DefaultRadiusPart = 0.04f;
const Float32 MinimumRadiusPart = 0.003f;
const Float32 MaximumRadiusPart = 0.35f;

Float64
ElapsedInMs( UInt64 since )
{
    return MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - since );
}

CORE::CString
Number( Float32 value, Int32 decimals )
{
    return GUI::CPropertyRowDescriptor::NumberToText( value, decimals );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWeightPaintTool::SStatistics::SStatistics( void )
    : dabs( 0 )
    , strokes( 0 )
    , lastDabVertices( 0 )
    , lastStrokeVertices( 0 )
    , prepareInMs( 0.0 )
    , lastDabInMs( 0.0 )
    , maxDabInMs( 0.0 )
    , lastFlushInMs( 0.0 )
    , maxFlushInMs( 0.0 )
    , lastCommitInMs( 0.0 )
    , maxUpdateInMs( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::RegisterEvents( void )
{GUCEF_TRACE;

    StateChangedEvent.Initialize();
    StrokeCommittedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CWeightPaintTool::CWeightPaintTool( CWorkbenchStage& stage, const COrbitController& controller, CModelView& model, CRigSelection& selection,
                                    CRigEditSession& session, CJointEditTool& jointEdit, GUI::CActivityService* activity )
    : CORE::CObservingNotifier()
    , GUI::CIViewportController()
    , m_stage( stage )
    , m_controller( controller )
    , m_model( model )
    , m_selection( selection )
    , m_session( session )
    , m_jointEdit( jointEdit )
    , m_loader( activity )
    , m_jobPtr()
    , m_job( GUCEF_NULL )
    , m_state( STATE_OFF )
    , m_surface( GUCEF_NULL )
    , m_buffer()
    , m_settings()
    , m_tester()
    , m_boneNames()
    , m_parentJoints()
    , m_bone()
    , m_problem()
    , m_notice()
    , m_lastStroke()
    , m_statistics()
    , m_skin( 0 )
    , m_syncedRevision( 0 )
    , m_syncedStructure( 0 )
    , m_syncedBuild( 0 )
    , m_committing( false )
    , m_pendingFirst( 0 )
    , m_pendingCount( 0 )
    , m_stroking( false )
    , m_strokeByPointer( false )
    , m_lastX( 0 )
    , m_lastY( 0 )
    , m_lastPoint()
    , m_pointerX( 0 )
    , m_pointerY( 0 )
    , m_modifiers( 0 )
    , m_pointerKnown( false )
    , m_orbiting( false )
    , m_poseStale( true )
    , m_cursorStale( false )
    , m_hasHit( false )
    , m_hit()
    , m_surfaceWidth( 0 )
    , m_surfaceHeight( 0 )
    , m_boneOffsets()
    , m_renderer()
    , m_list()
{GUCEF_TRACE;

    RegisterEvents();
    for ( UInt32 i=0; i<7; ++i )
        m_cursorCamera[ i ] = 0.0f;
    TEventCallback loadCallback( this, &CWeightPaintTool::OnPrepared );
    SubscribeTo( &m_loader, CAssetLoader::LoadFinishedEvent, loadCallback );
    TEventCallback sessionCallback( this, &CWeightPaintTool::OnSessionEvent );
    SubscribeTo( &m_session, CRigEditSession::ChangedEvent, sessionCallback );
    SubscribeTo( &m_session, CRigEditSession::EndedEvent, sessionCallback );
    SubscribeTo( &m_jointEdit, CJointEditTool::JointEditedEvent, sessionCallback );
    TEventCallback selectionCallback( this, &CWeightPaintTool::OnSelectionChanged );
    SubscribeTo( &m_selection, CRigSelection::SelectionChangedEvent, selectionCallback );
}

/*-------------------------------------------------------------------------*/

CWeightPaintTool::~CWeightPaintTool()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_loader.Cancel();
    m_job = GUCEF_NULL;
    m_jobPtr = TAssetLoadJobPtr();
    if ( m_renderer.IsInitialized() )
        m_renderer.Shutdown();
    GUCEF_DELETE m_surface;
    m_surface = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::Shutdown( void )
{GUCEF_TRACE;

    Stop();
    m_list.Clear();
    if ( m_renderer.IsInitialized() )
        m_renderer.Shutdown();
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::SetJobRegistry( CWorkbenchJobRegistry* registry )
{GUCEF_TRACE;

    m_loader.SetJobRegistry( registry, "rigedit" );
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::Start( CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    if ( STATE_OFF != m_state )
        return true;
    if ( !m_session.IsActive() || m_session.IsBusy() )
    {
        problem = m_session.IsBusy() ? CORE::CString( "The rig edit session is busy: wait for it" ) : CORE::CString( "Weight painting needs a joint edit" );
        return false;
    }
    if ( !m_jointEdit.SyncDisplay( problem ) )
        return false;
    UInt32 mesh = 0, skin = 0;
    bool skinned = false;
    if ( m_jointEdit.GetDisplayedSkin( mesh, skin ) )
    {
        const ASSETCONVERTER::CAssetScene& scene = m_session.GetScene();
        for ( size_t s=0; mesh<scene.meshes.size() && s<scene.meshes[ mesh ].subMeshes.size(); ++s )
            skinned = skinned || scene.meshes[ mesh ].subMeshes[ s ].IsSkinned();
    }
    if ( !skinned )
    {
        problem = "The model has no skin weights yet: select its bones and run Rig, Automatic weights first";
        return false;
    }
    if ( !m_jointEdit.BindWeightDisplay( problem ) )
        return false;
    CWeightPaintSurface* surface = GUCEF_NEW CWeightPaintSurface();
    if ( !surface->Capture( m_session.GetScene(), mesh, problem ) )
    {
        GUCEF_DELETE surface;
        return false;
    }
    CWeightPaintPrepareJob* job = GUCEF_NEW CWeightPaintPrepareJob( surface );
    m_jobPtr = TAssetLoadJobPtr( job );
    m_job = job;
    m_skin = skin;
    m_statistics = SStatistics();
    m_problem.Clear();
    m_notice.Clear();
    m_lastStroke.Clear();
    m_state = STATE_PREPARING;
    m_jointEdit.SetSuspended( true );
    m_model.SetDisplayMode( CModelView::DISPLAYMODE_BONE_WEIGHTS );
    ReadBones();
    const CORE::CString primary = m_selection.GetPrimary();
    m_bone = FindJoint( primary ) >= 0 ? primary : CORE::CString::Empty;
    if ( !m_bone.IsNULLOrEmpty() )
        m_model.SetHeatBones( CORE::CString::StringVector( 1, m_bone ) );
    m_loader.DescribeNext( "rigedit", "paint", m_session.GetPlace().sourceVfsPath );
    if ( m_loader.Begin( m_jobPtr, "Preparing the model for weight painting" ).HasNoFuture() )
    {
        Stop();
        problem = "Weight painting cannot start: no thread to prepare the model";
        return false;
    }
    NotifyObservers( StateChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::OnPrepared( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( STATE_PREPARING != m_state || GUCEF_NULL == m_job )
        return;
    CWeightPaintPrepareJob* job = m_job;
    TAssetLoadJobPtr keep = m_jobPtr;
    m_job = GUCEF_NULL;
    m_jobPtr = TAssetLoadJobPtr();
    CORE::CString problem;
    GUCEF_DELETE m_surface;
    m_surface = CAssetLoader::OUTCOME_SUCCEEDED == m_loader.GetLastOutcome() ? job->TakeSurface() : GUCEF_NULL;
    if ( GUCEF_NULL == m_surface )
        problem = job->GetProblem().IsNULLOrEmpty() ? CORE::CString( "the preparation was cancelled" ) : job->GetProblem();
    else
        m_buffer.Load( m_session.GetScene(), m_skin, *m_surface, problem );
    if ( !problem.IsNULLOrEmpty() || !m_buffer.IsLoaded() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CWeightPaintTool: Weight painting cannot start: " << problem );
        Stop();
        m_problem = "Weight painting cannot start: " + problem;
        NotifyObservers( StateChangedEvent );
        return;
    }
    m_statistics.prepareInMs = job->GetDurationInMs();
    m_state = STATE_PAINTING;
    if ( m_settings.radius < GetMinimumRadius() || m_settings.radius > GetMaximumRadius() )
        m_settings.radius = GetDefaultRadius();
    m_syncedRevision = m_session.GetRevision() - 1;
    m_syncedStructure = m_session.GetStructureRevision();
    m_syncedBuild = m_jointEdit.GetBuildCount();
    m_poseStale = true;
    m_cursorStale = true;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWeightPaintTool: Ready to paint " << m_surface->GetVertexCount() << " vertices (" << m_surface->GetWeldCount() <<
               " welded, " << m_surface->GetTriangleCount() << " triangles); the surface took " << m_statistics.prepareInMs << " ms" );
    Resync();
    NotifyObservers( StateChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::Stop( void )
{GUCEF_TRACE;

    if ( STATE_OFF == m_state )
    {
        ResetTest();
        return;
    }
    CancelStroke();
    ResetTest();
    m_state = STATE_OFF;
    m_job = GUCEF_NULL;
    if ( m_loader.IsBusy() )
        m_loader.Cancel();
    m_jobPtr = TAssetLoadJobPtr();
    GUCEF_DELETE m_surface;
    m_surface = GUCEF_NULL;
    m_buffer.Clear();
    m_boneNames.clear();
    m_parentJoints.clear();
    m_bone.Clear();
    m_notice.Clear();
    m_hasHit = false;
    m_pointerKnown = false;
    m_jointEdit.SetSuspended( false );
    m_model.SetHeatBones( CORE::CString::StringVector() );
    if ( CModelView::IsWeightDisplayMode( m_model.GetDisplayMode() ) )
        m_model.SetDisplayMode( CModelView::DISPLAYMODE_SHADED );
    DrawCursor();
    NotifyObservers( StateChangedEvent );
}

/*-------------------------------------------------------------------------*/

CWeightPaintTool::EState
CWeightPaintTool::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::IsActive( void ) const
{GUCEF_TRACE;

    return STATE_OFF != m_state;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::IsReady( void ) const
{GUCEF_TRACE;

    return STATE_PAINTING == m_state;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWeightPaintTool::GetInstruction( void ) const
{GUCEF_TRACE;

    if ( STATE_OFF == m_state )
        return CORE::CString::Empty;
    if ( STATE_PREPARING == m_state )
        return "Weight paint: preparing the model ...";
    if ( !m_notice.IsNULLOrEmpty() )
        return "Weight paint: " + m_notice;
    if ( m_bone.IsNULLOrEmpty() )
        return "Weight paint: click the model to pick the bone that owns that spot, or pick one in the panel";
    CORE::CString text = "Painting " + m_bone + " (" + SWeightBrushSettings::GetModeName( m_settings.mode ) + ")";
    // short enough for a window of 1280 pixels; the help of the workbench has the rest of the keys
    if ( m_session.IsModified() )
        text += " *";
    text += " | Shift smooths, Ctrl subtracts, [ ] size, B pick, Esc ends";
    return text;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWeightPaintTool::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::SetNotice( const CORE::CString& notice )
{GUCEF_TRACE;

    if ( notice == m_notice )
        return;
    m_notice = notice;
    NotifyObservers( StateChangedEvent );
}

/*-------------------------------------------------------------------------*/

const SWeightBrushSettings&
CWeightPaintTool::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::SetSettings( const SWeightBrushSettings& settings )
{GUCEF_TRACE;

    SWeightBrushSettings wanted = settings;
    wanted.Clamp();
    if ( GUCEF_NULL != m_surface )
    {
        if ( !( wanted.radius > 0.0f ) )
            wanted.radius = GetDefaultRadius();
        if ( wanted.radius < GetMinimumRadius() )
            wanted.radius = GetMinimumRadius();
        if ( wanted.radius > GetMaximumRadius() )
            wanted.radius = GetMaximumRadius();
    }
    if ( wanted.IsEqual( m_settings ) )
        return;
    m_settings = wanted;
    m_notice.Clear();
    m_cursorStale = true;
    NotifyObservers( StateChangedEvent );
}

/*-------------------------------------------------------------------------*/

Float32
CWeightPaintTool::GetDefaultRadius( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_surface ? m_surface->GetSize() * DefaultRadiusPart : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CWeightPaintTool::GetMinimumRadius( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_surface ? m_surface->GetSize() * MinimumRadiusPart : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CWeightPaintTool::GetMaximumRadius( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_surface ? m_surface->GetSize() * MaximumRadiusPart : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::ReadBones( void )
{GUCEF_TRACE;

    m_boneNames.clear();
    m_parentJoints.clear();
    const ASSETCONVERTER::CAssetScene& scene = m_session.GetScene();
    if ( m_skin >= (UInt32) scene.skins.size() )
        return;
    const ASSETCONVERTER::CAssetSkin& skin = scene.skins[ m_skin ];
    GUCEF::vector< Int32 > jointOfNode( scene.nodes.size(), -1 );
    for ( size_t j=0; j<skin.joints.size(); ++j )
        if ( skin.joints[ j ] < scene.nodes.size() )
            jointOfNode[ skin.joints[ j ] ] = (Int32) j;
    for ( size_t j=0; j<skin.joints.size(); ++j )
    {
        CORE::CString name;
        Int32 parent = -1;
        if ( skin.joints[ j ] < scene.nodes.size() )
        {
            name = scene.nodes[ skin.joints[ j ] ].name;
            Int32 node = scene.nodes[ skin.joints[ j ] ].parent;
            while ( node >= 0 && (size_t) node < scene.nodes.size() && parent < 0 )
            {
                parent = jointOfNode[ node ];
                node = scene.nodes[ node ].parent;
            }
        }
        m_boneNames.push_back( name );
        m_parentJoints.push_back( parent );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CWeightPaintTool::FindJoint( const CORE::CString& name ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return -1;
    for ( size_t j=0; j<m_boneNames.size(); ++j )
        if ( m_boneNames[ j ] == name )
            return (Int32) j;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CWeightPaintTool::FindParentJoint( UInt32 joint ) const
{GUCEF_TRACE;

    if ( joint < (UInt32) m_parentJoints.size() && m_parentJoints[ joint ] >= 0 )
        return m_parentJoints[ joint ];
    // a root: what it loses goes to its first child
    for ( size_t j=0; j<m_parentJoints.size(); ++j )
        if ( m_parentJoints[ j ] == (Int32) joint )
            return (Int32) j;
    return -1;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWeightPaintTool::GetBone( void ) const
{GUCEF_TRACE;

    return m_bone;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::SetBone( const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !IsActive() )
    {
        problem = "Weight painting is off";
        return false;
    }
    if ( FindJoint( name ) < 0 )
    {
        problem = "The skin has no joint " + name;
        return false;
    }
    m_selection.Select( name );
    OnSelectionChanged( &m_selection, CRigSelection::SelectionChangedEvent, GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::GetBoneNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names = m_boneNames;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::OnSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !IsActive() )
        return;
    const CORE::CString primary = m_selection.GetPrimary();
    const CORE::CString bone = FindJoint( primary ) >= 0 ? primary : CORE::CString::Empty;
    if ( bone == m_bone )
        return;
    // a stroke under way is of the joint it started on: it ends first
    if ( m_stroking )
    {
        CORE::CString message;
        EndStroke( message );
    }
    m_bone = bone;
    m_notice.Clear();
    if ( m_bone.IsNULLOrEmpty() )
        m_model.SetHeatBones( CORE::CString::StringVector() );
    else
        m_model.SetHeatBones( CORE::CString::StringVector( 1, m_bone ) );
    m_cursorStale = true;
    NotifyObservers( StateChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::OnSessionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CJointEditTool::JointEditedEvent == eventId )
    {
        m_poseStale = true;
        return;
    }
    if ( CRigEditSession::EndedEvent == eventId )
    {
        // the model of the session goes: the pose goes with it
        m_tester.Reset( GUCEF_NULL );
        Stop();
        return;
    }
    // a change of someone else (undo, redo, a bone tool): the stroke under way was made on weights that are gone
    if ( !m_committing && m_stroking )
    {
        m_stroking = false;
        m_pendingCount = 0;
        m_buffer.CancelStroke();
        PushChanged();
    }
    if ( !m_committing && IsReady() )
    {
        // a change of the mode or of the saved state is no change of weights
        if ( IsOutOfDate() )
            Resync();
        else
            NotifyObservers( StateChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::IsOutOfDate( void ) const
{GUCEF_TRACE;

    return m_session.GetRevision() != m_syncedRevision || m_jointEdit.GetBuildCount() != m_syncedBuild;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::Resync( void )
{GUCEF_TRACE;

    if ( !IsReady() || GUCEF_NULL == m_surface )
        return false;
    CORE::CString problem;
    UInt32 mesh = 0, skin = 0;
    bool ok = m_session.IsActive() && m_jointEdit.SyncDisplay( problem ) && m_jointEdit.GetDisplayedSkin( mesh, skin ) && mesh == m_surface->GetMeshIndex();
    if ( ok )
        ok = m_jointEdit.BindWeightDisplay( problem );
    if ( ok )
    {
        const bool rebuilt = m_jointEdit.GetBuildCount() != m_syncedBuild;
        if ( rebuilt )
        {
            // a new model: the pose is gone with the old one
            m_tester.Reset( GUCEF_NULL );
            m_model.SetDisplayMode( CModelView::DISPLAYMODE_BONE_WEIGHTS );
        }
        if ( m_session.GetStructureRevision() != m_syncedStructure || skin != m_skin )
        {
            m_skin = skin;
            ok = m_buffer.Load( m_session.GetScene(), m_skin, *m_surface, problem );
            ReadBones();
        }
        else
        {
            ok = m_buffer.Reload( m_session.GetScene(), *m_surface, problem );
            if ( ok )
                PushChanged();
        }
        m_syncedRevision = m_session.GetRevision();
        m_syncedStructure = m_session.GetStructureRevision();
        m_syncedBuild = m_jointEdit.GetBuildCount();
        m_poseStale = true;
        m_cursorStale = true;
    }
    if ( ok )
    {
        if ( FindJoint( m_bone ) < 0 )
        {
            m_bone.Clear();
            OnSelectionChanged( &m_selection, CRigSelection::SelectionChangedEvent, GUCEF_NULL );
        }
        NotifyObservers( StateChangedEvent );
        return true;
    }
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWeightPaintTool: Weight painting ends, the model cannot be painted any more: " << problem );
    Stop();
    m_problem = "Weight painting ended: " + ( problem.IsNULLOrEmpty() ? CORE::CString( "the model has no skin weights" ) : problem );
    NotifyObservers( StateChangedEvent );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::GetPerspectiveView( UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const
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
CWeightPaintTool::GetModelRay( Int32 surfaceX, Int32 surfaceY, TRay& ray ) const
{GUCEF_TRACE;

    GEOMETRY::CTRay3D< Float32 > worldRay;
    if ( !m_stage.IsInitialized() || !m_stage.GetPickRay( m_controller, surfaceX, surfaceY, m_surfaceWidth, m_surfaceHeight, worldRay ) )
        return false;
    // the ray of the world in the space of the content node, where the model is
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
    return TRay::TryFromPoints( TPoint( origin.x, origin.y, origin.z ), TPoint( origin.x + direction.x, origin.y + direction.y, origin.z + direction.z ), ray );
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::GetSurfacePoint( const TPoint& modelPoint, Int32& surfaceX, Int32& surfaceY ) const
{GUCEF_TRACE;

    UInt32 left = 0, top = 0, width = 0, height = 0;
    if ( 0 == m_surfaceWidth || 0 == m_surfaceHeight || !m_stage.IsInitialized() || !GetPerspectiveView( left, top, width, height ) )
        return false;
    Ogre::Vector3 world( modelPoint.x, modelPoint.y, modelPoint.z );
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

void
CWeightPaintTool::FollowPose( void )
{GUCEF_TRACE;

    if ( !m_poseStale || m_stroking || GUCEF_NULL == m_surface )
        return;
    m_poseStale = false;
    Ogre::Entity* entity = m_model.GetEntity();
    bool posed = false;
    if ( GUCEF_NULL != entity && entity->hasSkeleton() )
    {
        const Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
        for ( unsigned short b=0; b<skeleton->getNumBones() && !posed; ++b )
            posed = skeleton->getBone( b )->isManuallyControlled();
    }
    if ( !posed )
    {
        m_surface->ResetPositions();
        return;
    }
    // the surface in the shape the skinning gives it, from the weights and the bones
    Ogre::SkeletonInstance* skeleton = entity->getSkeleton();
    // reading the bones must not take away the mark the entity skins moved bones by
    const bool moved = skeleton->getManualBonesDirty();
    skeleton->_updateTransforms();
    if ( moved )
        skeleton->_notifyManualBonesDirty();
    m_boneOffsets.assign( m_boneNames.size(), Ogre::Affine3::IDENTITY );
    for ( size_t j=0; j<m_boneNames.size(); ++j )
    {
        const Ogre::String name = m_boneNames[ j ].STL_String();
        if ( skeleton->hasBone( name ) )
            skeleton->getBone( name )->_getOffsetTransform( m_boneOffsets[ j ] );
    }
    for ( UInt32 w=0; w<m_surface->GetWeldCount(); ++w )
    {
        const UInt32 vertex = m_surface->GetWeldVertices( w )[ 0 ];
        const TPoint& rest = m_surface->GetRestPosition( w );
        const Ogre::Vector3 from( rest.x, rest.y, rest.z );
        const UInt16* joints = m_buffer.GetJoints( vertex );
        const Float32* weights = m_buffer.GetWeights( vertex );
        Ogre::Vector3 to = Ogre::Vector3::ZERO;
        Float32 sum = 0.0f;
        for ( UInt32 k=0; k<CWeightPaintBuffer::Influences; ++k )
        {
            if ( !( weights[ k ] > 0.0f ) || joints[ k ] >= m_boneOffsets.size() )
                continue;
            to += ( m_boneOffsets[ joints[ k ] ] * from ) * weights[ k ];
            sum += weights[ k ];
        }
        if ( sum > 0.0f )
            to /= sum;
        else
            to = from;
        m_surface->SetPosition( w, TPoint( to.x, to.y, to.z ) );
    }
    m_surface->Refit();
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::PickModel( Int32 surfaceX, Int32 surfaceY, CWeightPaintSurface::SHit& hit )
{GUCEF_TRACE;

    if ( !IsReady() )
        return false;
    FollowPose();
    TRay ray;
    return GetModelRay( surfaceX, surfaceY, ray ) && m_surface->Pick( ray, hit );
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::PushChanged( void )
{GUCEF_TRACE;

    COgreSkinWeightDisplay& display = m_model.GetWeightDisplay();
    if ( !display.IsBound() )
        return;
    for ( UInt32 i=0; i<m_buffer.GetChangedCount(); ++i )
    {
        const UInt32 vertex = m_buffer.GetChanged( i );
        display.SetSceneVertex( vertex, m_buffer.GetJoints( vertex ), m_buffer.GetWeights( vertex ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::FlushDisplay( void )
{GUCEF_TRACE;

    const UInt64 start = MT::PrecisionTickCount();
    if ( 0 == m_model.GetWeightDisplay().Flush() )
        return;
    m_statistics.lastFlushInMs = ElapsedInMs( start );
    if ( m_statistics.lastFlushInMs > m_statistics.maxFlushInMs )
        m_statistics.maxFlushInMs = m_statistics.lastFlushInMs;
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::MakeDab( const CWeightPaintSurface::SHit& hit )
{GUCEF_TRACE;

    const UInt64 start = MT::PrecisionTickCount();
    const Float32 radius = m_buffer.GetStrokeSettings().radius;
    m_statistics.lastDabVertices = m_surface->Query( hit, radius, m_buffer.GetStrokeSettings().alongSurface );
    m_buffer.Dab( *m_surface, radius );
    PushChanged();
    ++m_statistics.dabs;
    m_statistics.lastDabInMs = ElapsedInMs( start );
    if ( m_statistics.lastDabInMs > m_statistics.maxDabInMs )
        m_statistics.maxDabInMs = m_statistics.lastDabInMs;
    m_hit = hit;
    m_hasHit = true;
    m_lastPoint = hit.point;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::StartStroke( const CWeightPaintSurface::SHit& hit, UInt32 modifiers, CORE::CString& message )
{GUCEF_TRACE;

    const Int32 joint = FindJoint( m_bone );
    if ( joint < 0 )
    {
        message = "Select the joint to paint first";
        return false;
    }
    if ( m_session.IsBusy() )
    {
        message = "The rig edit session is busy: wait for it";
        return false;
    }
    SWeightBrushSettings settings = m_settings;
    if ( 0 != ( modifiers & INPUT::KEYMOD_SHIFT ) )
        settings.mode = SWeightBrushSettings::MODE_SMOOTH;
    else if ( 0 != ( modifiers & INPUT::KEYMOD_CTRL ) )
        settings.mode = SWeightBrushSettings::MODE_SUBTRACT == settings.mode ? SWeightBrushSettings::MODE_ADD : SWeightBrushSettings::MODE_SUBTRACT;
    m_modifiers = modifiers;
    m_notice.Clear();
    m_buffer.BeginStroke( settings, (UInt32) joint, FindParentJoint( (UInt32) joint ) );
    if ( !m_buffer.IsStroking() )
    {
        message = "The joint cannot be painted";
        return false;
    }
    m_pendingFirst = 0;
    m_pendingCount = 0;
    m_stroking = true;
    m_strokeByPointer = false;
    MakeDab( hit );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::BeginStrokeAt( Int32 surfaceX, Int32 surfaceY, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !IsReady() || m_stroking )
        return false;
    if ( IsOutOfDate() && !Resync() )
        return false;
    CWeightPaintSurface::SHit hit;
    if ( !PickModel( surfaceX, surfaceY, hit ) )
        return false;
    CORE::CString message;
    if ( m_bone.IsNULLOrEmpty() )
    {
        // nothing to paint yet: the click picks the bone that owns the spot
        PickBoneAtSurface( surfaceX, surfaceY, message );
        return true;
    }
    if ( !StartStroke( hit, modifiers, message ) )
    {
        SetNotice( message );
        return true;
    }
    m_lastX = (Float32) surfaceX;
    m_lastY = (Float32) surfaceY;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::MoveStrokeTo( Int32 surfaceX, Int32 surfaceY )
{GUCEF_TRACE;

    if ( !m_stroking )
        return;
    SPending point;
    point.x = surfaceX;
    point.y = surfaceY;
    if ( m_pendingCount > 0 )
    {
        const SPending& last = m_pending[ ( m_pendingFirst + m_pendingCount - 1 ) % PendingCapacity ];
        if ( last.x == surfaceX && last.y == surfaceY )
            return;
    }
    if ( m_pendingCount < PendingCapacity )
        ++m_pendingCount;       // full: the last point is replaced, the dabs run straight to the new one
    m_pending[ ( m_pendingFirst + m_pendingCount - 1 ) % PendingCapacity ] = point;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::ProcessPending( Float64 budgetInMs )
{GUCEF_TRACE;

    const UInt64 start = MT::PrecisionTickCount();
    const Float32 spacing = m_buffer.GetStrokeSettings().radius * DabSpacing;
    while ( m_stroking && m_pendingCount > 0 )
    {
        const SPending target = m_pending[ m_pendingFirst ];
        CWeightPaintSurface::SHit hit;
        bool reached = true;
        if ( PickModel( target.x, target.y, hit ) )
        {
            const Float32 distance = ( hit.point - m_lastPoint ).GetLength();
            if ( !( distance < spacing ) )
            {
                // a quarter of a radius further along the way of the pointer
                Float32 part = spacing / distance;
                part = part < 0.02f ? 0.02f : part;
                if ( part < 0.999f )
                {
                    const Float32 x = m_lastX + ( (Float32) target.x - m_lastX ) * part;
                    const Float32 y = m_lastY + ( (Float32) target.y - m_lastY ) * part;
                    CWeightPaintSurface::SHit between;
                    if ( PickModel( (Int32) ( x + 0.5f ), (Int32) ( y + 0.5f ), between ) )
                    {
                        MakeDab( between );
                        m_lastX = x;
                        m_lastY = y;
                        reached = false;
                    }
                }
                if ( reached )
                {
                    MakeDab( hit );
                    m_lastX = (Float32) target.x;
                    m_lastY = (Float32) target.y;
                }
            }
        }
        if ( reached )
        {
            m_pendingFirst = ( m_pendingFirst + 1 ) % PendingCapacity;
            --m_pendingCount;
        }
        if ( budgetInMs > 0.0 && ElapsedInMs( start ) >= budgetInMs )
            break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::Commit( CORE::CString& message )
{GUCEF_TRACE;

    CWeightPaintBuffer::TWeightSetVector sets;
    if ( !m_buffer.MakeWeightSets( m_session.GetScene(), *m_surface, sets, message ) )
        return false;
    const SWeightBrushSettings stroke = m_buffer.GetStrokeSettings();
    const CORE::CString bone = m_buffer.GetStrokeJoint() < (UInt32) m_boneNames.size() ? m_boneNames[ m_buffer.GetStrokeJoint() ] : CORE::CString::Empty;
    const CORE::CString mode = CORE::CString( SWeightBrushSettings::GetModeName( stroke.mode ) ).Lowercase();
    CRigEditHistory::TOperationVector operations;
    CRigEditHistory::TWeightSetPtrVector pointers;
    UInt32 vertices = 0;
    for ( size_t i=0; i<sets.size(); ++i )
    {
        CORE::CDataNode operation( GUCEF_DATATYPE_OBJECT );
        operation.SetAttribute( "op", ASSETCONVERTER::CRigEditDocument::OpPaintWeights );
        operation.SetAttribute( "bone", bone );
        operation.SetAttribute( "mode", mode );
        operations.push_back( operation );
        pointers.push_back( &sets[ i ] );
        vertices += sets[ i ].GetVertexCount();
    }
    const UInt64 start = MT::PrecisionTickCount();
    m_committing = true;
    const bool committed = m_session.CommitGroup( operations, pointers, message );
    m_committing = false;
    m_statistics.lastCommitInMs = ElapsedInMs( start );
    // the weights as the applier made them
    Resync();
    if ( !committed )
        return false;
    ++m_statistics.strokes;
    m_statistics.lastStrokeVertices = vertices;
    m_lastStroke = "Painted " + bone + ": " + CORE::UInt32ToString( vertices ) + " vertices (" + mode + ", radius " + Number( stroke.radius, 3 ) +
                   " m, strength " + Number( stroke.strength * 100.0f, 0 ) + "%)";
    message = m_lastStroke;
    NotifyObservers( StrokeCommittedEvent );
    NotifyObservers( StateChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::EndStroke( CORE::CString& message )
{GUCEF_TRACE;

    if ( !m_stroking )
    {
        message = "No stroke is under way";
        return false;
    }
    ProcessPending( 0.0 );
    m_stroking = false;
    m_strokeByPointer = false;
    m_cursorStale = true;
    if ( !m_buffer.EndStroke() )
    {
        message = "The stroke changed no weights";
        return false;
    }
    const bool committed = Commit( message );
    if ( !committed )
    {
        m_problem = message;
        SetNotice( "the stroke was not kept: " + message );
    }
    m_poseStale = true;
    FlushDisplay();
    return committed;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::CancelStroke( void )
{GUCEF_TRACE;

    if ( !m_stroking )
        return;
    m_stroking = false;
    m_strokeByPointer = false;
    m_pendingCount = 0;
    m_buffer.CancelStroke();
    PushChanged();
    FlushDisplay();
    m_cursorStale = true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::IsStroking( void ) const
{GUCEF_TRACE;

    return m_stroking;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::DabAt( const TPoint& point, UInt32 modifiers, CORE::CString& message )
{GUCEF_TRACE;

    return StrokeAlong( TPointVector( 1, point ), modifiers, message );
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::StrokeAlong( const TPointVector& points, UInt32 modifiers, CORE::CString& message )
{GUCEF_TRACE;

    if ( !IsReady() || m_stroking )
    {
        message = !IsActive() ? CORE::CString( "Weight painting is off" ) : ( m_stroking ? CORE::CString( "A stroke is under way" ) : CORE::CString( "The model is still being prepared" ) );
        return false;
    }
    if ( IsOutOfDate() && !Resync() )
    {
        message = m_problem;
        return false;
    }
    if ( points.empty() )
    {
        message = "There is no point";
        return false;
    }
    FollowPose();
    CWeightPaintSurface::SHit hit;
    if ( !m_surface->FindNearest( points[ 0 ], hit ) || !StartStroke( hit, modifiers, message ) )
        return false;
    const Float32 spacing = m_buffer.GetStrokeSettings().radius * DabSpacing;
    TPoint at = points[ 0 ];
    for ( size_t i=1; i<points.size(); ++i )
    {
        const CWeightPaintSurface::TVector way = points[ i ] - at;
        const Float32 length = way.GetLength();
        const UInt32 steps = (UInt32) ( length / spacing ) + 1;
        for ( UInt32 k=1; k<=steps; ++k )
        {
            const TPoint between = at + way * ( (Float32) k / (Float32) steps );
            if ( m_surface->FindNearest( between, hit ) )
                MakeDab( hit );
        }
        at = points[ i ];
    }
    return EndStroke( message );
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::PickBoneAtSurface( Int32 surfaceX, Int32 surfaceY, CORE::CString& message )
{GUCEF_TRACE;

    CWeightPaintSurface::SHit hit;
    if ( !PickModel( surfaceX, surfaceY, hit ) )
    {
        message = "The model is not there";
        return false;
    }
    return PickBoneAt( hit.point, message );
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::PickBoneAt( const TPoint& point, CORE::CString& message )
{GUCEF_TRACE;

    if ( !IsReady() )
    {
        message = "Weight painting is not ready";
        return false;
    }
    FollowPose();
    CWeightPaintSurface::SHit hit;
    if ( !m_surface->FindNearest( point, hit ) )
    {
        message = "The model is not there";
        return false;
    }
    UInt32 best = 0;
    Float32 bestDistance = -1.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        const UInt32 weld = m_surface->GetTriangleWeld( hit.triangle, c );
        const Float32 distance = ( m_surface->GetPosition( weld ) - hit.point ).GetLength();
        if ( bestDistance < 0.0f || distance < bestDistance )
        {
            bestDistance = distance;
            best = m_surface->GetWeldVertices( weld )[ 0 ];
        }
    }
    const UInt16 joint = m_buffer.GetJoints( best )[ 0 ];
    if ( !( m_buffer.GetWeights( best )[ 0 ] > 0.0f ) || joint >= m_boneNames.size() )
    {
        message = "No bone has a weight there";
        return false;
    }
    if ( !SetBone( m_boneNames[ joint ], message ) )
        return false;
    message = "The strongest bone there is " + m_boneNames[ joint ] + " (" + Number( m_buffer.GetWeights( best )[ 0 ], 2 ) + ")";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::GetWeightAt( const TPoint& point, Float32& weight, UInt32& vertex ) const
{GUCEF_TRACE;

    const Int32 joint = FindJoint( m_bone );
    if ( !IsReady() || joint < 0 )
        return false;
    CWeightPaintSurface::SHit hit;
    if ( !m_surface->FindNearest( point, hit ) )
        return false;
    Float32 bestDistance = -1.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        const UInt32 weld = m_surface->GetTriangleWeld( hit.triangle, c );
        const Float32 distance = ( m_surface->GetPosition( weld ) - hit.point ).GetLength();
        if ( bestDistance < 0.0f || distance < bestDistance )
        {
            bestDistance = distance;
            vertex = m_surface->GetWeldVertices( weld )[ 0 ];
        }
    }
    weight = m_buffer.GetWeight( vertex, (UInt32) joint );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::HoverAt( Int32 surfaceX, Int32 surfaceY )
{GUCEF_TRACE;

    m_pointerX = surfaceX;
    m_pointerY = surfaceY;
    m_pointerKnown = true;
    m_orbiting = false;
    m_cursorStale = true;
}

/*-------------------------------------------------------------------------*/

bool
CWeightPaintTool::ApplyTest( const CRigPoseTester::SSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::Entity* entity = m_model.GetEntity();
    if ( !m_session.IsActive() || !m_jointEdit.SyncDisplay( problem ) || GUCEF_NULL == m_model.GetEntity() )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "The deformation test needs a joint edit";
        return false;
    }
    entity = m_model.GetEntity();
    // the joint of the test that runs stays while nothing else is selected
    CORE::CString joint = m_selection.GetPrimary();
    if ( joint.IsNULLOrEmpty() )
        joint = m_tester.GetJoint();
    const bool applied = m_tester.Apply( *entity, joint, settings, problem );
    m_poseStale = true;
    m_cursorStale = true;
    if ( m_model.GetSkeletonOverlay().IsAttached() )
        m_model.GetSkeletonOverlay().Refresh();
    m_stage.MarkDirty();
    NotifyObservers( StateChangedEvent );
    return applied;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::ResetTest( void )
{GUCEF_TRACE;

    if ( !m_tester.IsPosed() )
        return;
    m_tester.Reset( m_model.GetEntity() );
    m_poseStale = true;
    m_cursorStale = true;
    if ( m_model.GetSkeletonOverlay().IsAttached() )
        m_model.GetSkeletonOverlay().Refresh();
    m_stage.MarkDirty();
    NotifyObservers( StateChangedEvent );
}

/*-------------------------------------------------------------------------*/

const CRigPoseTester&
CWeightPaintTool::GetTester( void ) const
{GUCEF_TRACE;

    return m_tester;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::DrawCursor( void )
{GUCEF_TRACE;

    m_list.Clear();
    if ( IsReady() && m_hasHit )
    {
        SWeightBrushSettings::EMode mode = m_stroking ? m_buffer.GetStrokeSettings().mode : m_settings.mode;
        if ( !m_stroking && 0 != ( m_modifiers & INPUT::KEYMOD_SHIFT ) )
            mode = SWeightBrushSettings::MODE_SMOOTH;
        else if ( !m_stroking && 0 != ( m_modifiers & INPUT::KEYMOD_CTRL ) )
            mode = SWeightBrushSettings::MODE_SUBTRACT == mode ? SWeightBrushSettings::MODE_ADD : SWeightBrushSettings::MODE_SUBTRACT;
        UInt32 colour = GEOMETRY::CDebugDrawList::MakeColour( 255, 70, 60, 255 );
        if ( SWeightBrushSettings::MODE_SUBTRACT == mode )
            colour = GEOMETRY::CDebugDrawList::MakeColour( 90, 170, 255, 255 );
        else if ( SWeightBrushSettings::MODE_SMOOTH == mode )
            colour = GEOMETRY::CDebugDrawList::MakeColour( 120, 255, 140, 255 );
        else if ( SWeightBrushSettings::MODE_SET == mode )
            colour = GEOMETRY::CDebugDrawList::MakeColour( 255, 225, 80, 255 );
        const UInt32 white = GEOMETRY::CDebugDrawList::MakeColour( 255, 255, 255, 255 );
        const Float32 radius = m_settings.radius;
        const TPoint centre = m_hit.point + m_hit.normal * ( radius * 0.05f );
        // a white and a coloured ring side by side: seen on every colour of the heat map
        m_list.AddCircle( centre, m_hit.normal, radius, 48, white, (UInt8) CursorLayer, (UInt8) GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY );
        m_list.AddCircle( centre, m_hit.normal, radius * 0.96f, 48, colour, (UInt8) CursorLayer, (UInt8) GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY );
        m_list.AddCircle( centre, m_hit.normal, radius * 0.92f, 48, colour, (UInt8) CursorLayer, (UInt8) GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY );
        m_list.AddCircle( centre, m_hit.normal, radius * 0.5f, 32, colour, (UInt8) CursorLayer, (UInt8) GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY );
        m_list.AddSegment( m_hit.point, m_hit.point + m_hit.normal * ( radius * 0.6f ), white, (UInt8) CursorLayer, (UInt8) GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY );
    }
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
        m_renderer.SetLayerXRayAlpha( (UInt8) CursorLayer, 0.55f );
    }
    m_renderer.SetVisible( true );
    m_renderer.Render( m_list );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::Update( void )
{GUCEF_TRACE;

    const UInt64 start = MT::PrecisionTickCount();
    m_loader.Update();
    if ( !IsReady() )
        return;
    if ( !m_stroking && IsOutOfDate() && !Resync() )
        return;
    const bool stroking = m_stroking;
    if ( m_stroking )
        ProcessPending( (Float64) DabBudgetInMs );
    // the ring follows the camera under a resting pointer
    const COrbitController::SVector3 eye = m_controller.GetEye();
    COrbitController::SVector3 f, r, u;
    m_controller.GetBasis( f, r, u );
    const Float32 camera[ 7 ] = { eye.x, eye.y, eye.z, f.x, f.y, f.z, m_controller.GetFieldOfView() };
    for ( UInt32 i=0; i<7; ++i )
    {
        if ( camera[ i ] != m_cursorCamera[ i ] )
        {
            m_cursorCamera[ i ] = camera[ i ];
            m_cursorStale = true;
        }
    }
    if ( m_cursorStale )
    {
        m_cursorStale = false;
        if ( !m_stroking && m_pointerKnown )
            m_hasHit = !m_orbiting && PickModel( m_pointerX, m_pointerY, m_hit );
        DrawCursor();
    }
    else if ( m_stroking )
        DrawCursor();
    FlushDisplay();
    if ( stroking )
    {
        const Float64 took = ElapsedInMs( start );
        if ( took > m_statistics.maxUpdateInMs )
            m_statistics.maxUpdateInMs = took;
    }
}

/*-------------------------------------------------------------------------*/

const CWeightPaintTool::SStatistics&
CWeightPaintTool::GetStatistics( void ) const
{GUCEF_TRACE;

    return m_statistics;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWeightPaintTool::GetLastStrokeSummary( void ) const
{GUCEF_TRACE;

    return m_lastStroke;
}

/*-------------------------------------------------------------------------*/

const CWeightPaintSurface*
CWeightPaintTool::GetSurface( void ) const
{GUCEF_TRACE;

    return m_surface;
}

/*-------------------------------------------------------------------------*/

const CWeightPaintBuffer&
CWeightPaintTool::GetBuffer( void ) const
{GUCEF_TRACE;

    return m_buffer;
}

/*-------------------------------------------------------------------------*/

const GEOMETRY::CDebugDrawList&
CWeightPaintTool::GetDrawList( void ) const
{GUCEF_TRACE;

    return m_list;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !IsReady() )
        return;
    m_pointerX = x;
    m_pointerY = y;
    m_pointerKnown = true;
    m_modifiers = modifiers;
    m_cursorStale = true;
    if ( m_stroking && m_strokeByPointer )
    {
        MoveStrokeTo( x, y );
        ConsumeEvent();
        return;
    }
    m_orbiting = 0 != buttonStates;
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::OnPointerButton( Int32 x, Int32 y, GUI::TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !IsReady() || GUI::MOUSEBUTTON_LEFT != button )
        return;
    m_pointerX = x;
    m_pointerY = y;
    m_pointerKnown = true;
    m_modifiers = modifiers;
    m_cursorStale = true;
    if ( pressed )
    {
        // Alt keeps the button for the camera
        if ( 0 != ( modifiers & INPUT::KEYMOD_ALT ) || !BeginStrokeAt( x, y, modifiers ) )
        {
            m_orbiting = true;
            return;
        }
        m_strokeByPointer = true;
        ConsumeEvent();
        return;
    }
    m_orbiting = false;
    if ( !m_strokeByPointer )
        return;
    m_strokeByPointer = false;
    ConsumeEvent();
    if ( m_stroking )
    {
        MoveStrokeTo( x, y );
        CORE::CString message;
        EndStroke( message );
    }
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::OnWheel( Int32 x, Int32 y, Int32 delta, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !IsReady() || 0 == ( modifiers & ( INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT ) ) || 0 == delta )
        return;
    SWeightBrushSettings settings = m_settings;
    if ( 0 != ( modifiers & INPUT::KEYMOD_CTRL ) )
        settings.radius *= powf( 1.15f, (Float32) delta );
    else
        settings.strength += 0.05f * (Float32) delta;
    SetSettings( settings );
    ConsumeEvent();
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !IsActive() )
        return;
    // Shift and Ctrl change the colour of the ring as they go down and up
    if ( modifiers != m_modifiers )
    {
        m_modifiers = modifiers;
        m_cursorStale = true;
    }
    if ( !pressed )
        return;
    if ( INPUT::KEYCODE_ESCAPE == keyCode )
    {
        if ( m_stroking )
            CancelStroke();
        else
            Stop();
        ConsumeEvent();
        return;
    }
    if ( !IsReady() || 0 != ( modifiers & ( INPUT::KEYMOD_CTRL | INPUT::KEYMOD_ALT ) ) )
        return;
    const bool shift = 0 != ( modifiers & INPUT::KEYMOD_SHIFT );
    SWeightBrushSettings settings = m_settings;
    if ( INPUT::KEYCODE_LBRACKET == keyCode || INPUT::KEYCODE_RBRACKET == keyCode )
    {
        const bool up = INPUT::KEYCODE_RBRACKET == keyCode;
        if ( shift )
            settings.strength += up ? 0.05f : -0.05f;
        else
            settings.radius *= up ? 1.2f : 1.0f / 1.2f;
        SetSettings( settings );
        ConsumeEvent();
    }
    else
    if ( INPUT::KEYCODE_M == keyCode )
    {
        settings.mode = static_cast< SWeightBrushSettings::EMode >( ( (Int32) settings.mode + 1 ) % (Int32) SWeightBrushSettings::MODE_COUNT );
        SetSettings( settings );
        ConsumeEvent();
    }
    else
    if ( INPUT::KEYCODE_B == keyCode && m_pointerKnown )
    {
        CORE::CString message;
        PickBoneAtSurface( m_pointerX, m_pointerY, message );
        SetNotice( message );
        ConsumeEvent();
    }
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::OnPointerCaptureLost( void )
{GUCEF_TRACE;

    m_orbiting = false;
    if ( m_stroking && m_strokeByPointer )
    {
        CORE::CString message;
        EndStroke( message );
    }
}

/*-------------------------------------------------------------------------*/

void
CWeightPaintTool::OnSurfaceResized( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_surfaceWidth = width;
    m_surfaceHeight = height;
    m_cursorStale = true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWeightPaintTool::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::ASSETWORKBENCH::CWeightPaintTool";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
