/*
 *  AssetWorkbenchLib: moving the joints of a rig in the 3D view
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

#include "gucefCORE_Logging.h"
#include "dvcppstringutils.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CRigEditDocument.h"
#ifndef GUCEF_MATH_CTEULERANGLES_H
#include "gucefMATH_CTEulerAngles.h"
#define GUCEF_MATH_CTEULERANGLES_H
#endif /* GUCEF_MATH_CTEULERANGLES_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#define ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H ? */

#include "AssetWorkbenchLib_CJointEditTool.h"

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

const CORE::CEvent CJointEditTool::JointEditedEvent = "GUCEF::ASSETWORKBENCH::CJointEditTool::JointEditedEvent";

namespace {

typedef MATH::CTVector3D< Float32 > TVec;
typedef MATH::CTQuaternion< Float32 > TQuat;
typedef MATH::CTTransform3D< Float32 > TJointTransform;

/** The components multiplied one by one */
TVec
Multiply( const TVec& a, const TVec& b )
{
    return TVec( a.x * b.x, a.y * b.y, a.z * b.z );
}

/** The components divided one by one */
TVec
Divide( const TVec& a, const TVec& b )
{
    return TVec( a.x / b.x, a.y / b.y, a.z / b.z );
}

/** A turn of an angle in degrees about an axis of any length but zero */
TQuat
MakeTurn( Float32 degrees, const TVec& axis )
{
    MATH::CTDirectionVector3D< Float32 > direction;
    if ( !MATH::CTDirectionVector3D< Float32 >::TryCreate( axis, direction ) )
        return TQuat();
    return TQuat::FromAxisAngle( direction, MATH::CTRadian< Float32 >( MATH::CTDegree< Float32 >( degrees ) ) );
}

/** "x, y, z" as three numbers; false when it is not that */
bool
ParseVector( const CORE::CString& text, MATH::CTVector3D< Float32 >& value )
{
    const CORE::CString::StringVector parts = text.ReplaceChar( ';', ',' ).ParseElements( ',', false );
    if ( parts.size() != 3 )
        return false;
    Float32 numbers[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
    {
        const CORE::CString part = parts[ i ].Trim( true ).Trim( false );
        if ( part.IsNULLOrEmpty() )
            return false;
        numbers[ i ] = (Float32) CORE::StringToDouble( part, 0.0 );
    }
    value = MATH::CTVector3D< Float32 >( numbers[ 0 ], numbers[ 1 ], numbers[ 2 ] );
    return true;
}

MATH::CTQuaternion< Float32 >
FromEulerDegrees( const MATH::CTVector3D< Float32 >& degrees )
{
    // X then Y then Z about the axes of the turning body
    const MATH::CTEulerAngles< Float32 > angles( MATH::CTRadian< Float32 >( MATH::CTDegree< Float32 >( degrees.x ) ), MATH::CTRadian< Float32 >( MATH::CTDegree< Float32 >( degrees.y ) ),
                                                 MATH::CTRadian< Float32 >( MATH::CTDegree< Float32 >( degrees.z ) ), MATH::EULERORDER_XYZ, MATH::EULERFRAME_INTRINSIC );
    return MATH::CTQuaternion< Float32 >::FromEuler( angles );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CJointEditTool::RegisterEvents( void )
{GUCEF_TRACE;

    JointEditedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CJointEditTool::CJointEditTool( CIWorkbenchStage& stage, const COrbitController& controller, CModelView& model, CRigSelection& selection, CRigEditSession& session )
    : CORE::CObservingNotifier()
    , GUI::CIViewportController()
    , m_stage( stage )
    , m_controller( controller )
    , m_model( model )
    , m_selection( selection )
    , m_session( session )
    , m_gizmo()
    , m_overlay( stage, "jointedit", false )
    , m_list()
    , m_built()
    , m_hasBuilt( false )
    , m_cookTarget( "ogre" )
    , m_builtTarget()
    , m_builtRevision( 0 )
    , m_builtStructure( 0 )
    , m_builtMesh( -1 )
    , m_builtSkin( -1 )
    , m_boundBuild( 0 )
    , m_suspended( false )
    , m_buildSerial( 0 )
    , m_materialCopies()
    , m_materialCopyGroups()
    , m_surfaceWidth( 0 )
    , m_surfaceHeight( 0 )
    , m_editJoint()
    , m_editStart()
    , m_editBind()
    , m_posed()
    , m_childrenFollow( false )
    , m_gizmoBindColours( false )
{GUCEF_TRACE;

    RegisterEvents();
    m_gizmo.SetEnabled( false );
    m_gizmo.SetMode( GUI::CTransformGizmoController::TGizmo::GIZMOMODE_ROTATE );
    TEventCallback sessionCallback( this, &CJointEditTool::OnSessionEvent );
    SubscribeTo( &m_session, CRigEditSession::LoadedEvent, sessionCallback );
    SubscribeTo( &m_session, CRigEditSession::ChangedEvent, sessionCallback );
    SubscribeTo( &m_session, CRigEditSession::EndedEvent, sessionCallback );
    TEventCallback gizmoCallback( this, &CJointEditTool::OnGizmoEvent );
    SubscribeTo( &m_gizmo, GUI::CTransformGizmoController::GizmoDragStartedEvent, gizmoCallback );
    SubscribeTo( &m_gizmo, GUI::CTransformGizmoController::GizmoDraggedEvent, gizmoCallback );
    SubscribeTo( &m_gizmo, GUI::CTransformGizmoController::GizmoDragEndedEvent, gizmoCallback );
    SubscribeTo( &m_gizmo, GUI::CTransformGizmoController::GizmoDragCancelledEvent, gizmoCallback );
}

/*-------------------------------------------------------------------------*/

CJointEditTool::~CJointEditTool()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::Shutdown( void )
{GUCEF_TRACE;

    m_list.Clear();
    m_overlay.Release();
    m_posed.clear();
    m_editJoint.Clear();
    m_editStart.clear();
    ReleaseDisplay();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::SetCookTarget( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    if ( !cookTarget.IsNULLOrEmpty() )
        m_cookTarget = cookTarget;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CJointEditTool::GetCookTarget( void ) const
{GUCEF_TRACE;

    return m_cookTarget;
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::ReleaseBuiltModel( void )
{GUCEF_TRACE;

    if ( !m_hasBuilt )
        return;
    // the cooker that built the model takes it back, whichever target the tool has now
    ASSETCONVERTER::CAssetConverterGlobal* global = ASSETCONVERTER::CAssetConverterGlobal::Instance();
    ASSETCONVERTER::TAssetCookerPtr cooker;
    if ( GUCEF_NULL != global && global->GetPluginRegistry().TryGetCooker( m_builtTarget, cooker ) )
        cooker->ReleaseInMemory( m_built );
    m_built.Clear();
    m_hasBuilt = false;
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::ReleaseDisplay( void )
{GUCEF_TRACE;

    ReleaseBuiltModel();
    ReleaseMaterialCopies();
    m_posed.clear();
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::IsDisplayBuilt( void ) const
{GUCEF_TRACE;

    return m_hasBuilt;
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::ReleaseMaterialCopies( void )
{GUCEF_TRACE;

    // the model that was shown kept its materials and textures for the built one: they go with it
    m_model.ReleaseHeld();
    m_materialCopies.clear();
    m_materialCopyGroups.clear();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::CopyMaterials( void )
{GUCEF_TRACE;

    // the materials of the model that is shown, for the materials of the scene: by name, else by the order of the submeshes. The model
    // view keeps that model, its materials and their textures in Ogre when the built model replaces it, until the display is released
    ReleaseMaterialCopies();
    const ASSETCONVERTER::CAssetScene& scene = m_session.GetScene();
    const CIStageModel& stageModel = m_model.GetStageModel();
    const size_t count = scene.m_materials.size();
    m_materialCopies.assign( count, CORE::CString::Empty );
    m_materialCopyGroups.assign( count, CORE::CString::Empty );
    if ( !stageModel.IsLoaded() )
        return;
    const UInt32 subMeshes = stageModel.GetSubMeshCount();
    // the material of the shown submesh in the order of the submeshes of the scene
    GUCEF::vector< Int32 > byOrder;
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
            byOrder.push_back( scene.m_meshes[ m ].subMeshes[ s ].m_materialIndex );
    for ( size_t i=0; i<count; ++i )
    {
        const CORE::CString wanted = scene.m_materials[ i ].m_name;
        Int32 found = -1;
        for ( UInt32 e=0; e<subMeshes && found < 0 && !wanted.IsNULLOrEmpty(); ++e )
        {
            const CORE::CString material = stageModel.GetSubMeshMaterial( e );
            if ( !material.IsNULLOrEmpty() && material.HasSubstr( wanted, true ) >= 0 )
                found = (Int32) e;
        }
        for ( UInt32 e=0; e<subMeshes && e<(UInt32) byOrder.size() && found < 0; ++e )
            if ( byOrder[ e ] == (Int32) i )
                found = (Int32) e;
        if ( found < 0 || stageModel.GetSubMeshMaterial( (UInt32) found ).IsNULLOrEmpty() )
            continue;
        m_materialCopies[ i ] = stageModel.GetSubMeshMaterial( (UInt32) found );
        m_materialCopyGroups[ i ] = stageModel.GetSubMeshMaterialGroup( (UInt32) found );
    }
    m_model.HoldOnUnload();
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::BuildFromScene( const ASSETCONVERTER::CAssetScene& scene, CORE::CString& problem )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetConverterGlobal* global = ASSETCONVERTER::CAssetConverterGlobal::Instance();
    ASSETCONVERTER::TAssetCookerPtr cooker;
    if ( GUCEF_NULL == global || !global->GetPluginRegistry().TryGetCooker( m_cookTarget, cooker ) )
    {
        problem = "The " + CCookedOutputResolver::GetCookTargetEngineName( m_cookTarget ) + " cooker plugin is not loaded: the edited rig cannot be shown";
        return false;
    }
    if ( !m_hasBuilt && m_materialCopies.empty() )
        CopyMaterials();

    CORE::CDataNode options;
    options.SetName( "options" );
    options.SetAttribute( "name", "rigedit" + CORE::UInt32ToString( ++m_buildSerial ) );
    CORE::CDataNode* materials = options.AddChild( "materials", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<scene.m_materials.size(); ++i )
        materials->AddChild( CORE::CString::Empty )->SetValue( i < m_materialCopies.size() ? m_materialCopies[ i ] : CORE::CString::Empty );

    CORE::CDataNode built;
    ASSETCONVERTER::CConversionReport report;
    report.SelectAsset( m_session.GetPlace().assetPath );
    const bool ok = cooker->BuildInMemory( scene, options, built, report );
    CORE::CString meshName;
    Int32 sceneMesh = -1;
    Int32 sceneSkin = -1;
    for ( const CORE::CDataNode* entry = built.GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        if ( "mesh" != entry->GetName() )
            continue;
        // the skinned mesh: the one with the rig
        const bool skinned = entry->GetAttributeValue( "skin" ).AsInt32( -1 ) >= 0;
        if ( meshName.IsNULLOrEmpty() || skinned )
        {
            meshName = entry->GetAttributeValue( "name" ).AsString();
            sceneMesh = entry->GetAttributeValue( "mesh" ).AsInt32( -1 );
            sceneSkin = entry->GetAttributeValue( "skin" ).AsInt32( -1 );
        }
        if ( skinned )
            break;
    }
    if ( !ok || meshName.IsNULLOrEmpty() )
    {
        cooker->ReleaseInMemory( built );
        problem = "The cooker cannot build the edited model: " + report.ToSummaryText();
        return false;
    }
    const CORE::CString group = built.GetAttributeValue( "resourceGroup" ).AsString();
    // a view of the skin weights stays a view of them when the model is built again
    const CModelView::EDisplayMode displayMode = m_model.GetDisplayMode();
    if ( !m_model.LoadMesh( group, meshName ) )
    {
        cooker->ReleaseInMemory( built );
        problem = "The edited model cannot be shown";
        return false;
    }
    // the copies of the materials of the model for the placeholders the cooker made of their names
    const CIStageModel& builtModel = m_model.GetStageModel();
    for ( UInt32 e=0; e<builtModel.GetSubMeshCount(); ++e )
    {
        const CORE::CString name = builtModel.GetSubMeshMaterial( e );
        for ( size_t i=0; i<m_materialCopies.size(); ++i )
            if ( !m_materialCopies[ i ].IsNULLOrEmpty() && name == m_materialCopies[ i ] )
                m_model.SetSubMeshMaterial( e, name, m_materialCopyGroups[ i ] );
    }
    // what the inspector tells of materials and textures is that of the copies, not of the placeholders
    m_model.RefreshMaterialStatistics();
    ReleaseBuiltModel();
    m_built = built;
    m_hasBuilt = true;
    m_builtTarget = m_cookTarget;
    m_builtMesh = sceneMesh;
    m_builtSkin = sceneSkin;
    if ( CModelView::IsWeightDisplayMode( displayMode ) )
        m_model.SetDisplayMode( displayMode );
    m_posed.clear();
    m_editJoint.Clear();
    m_editStart.clear();
    m_model.OnJointsMoved();
    m_stage.MarkDirty();
    NotifyObservers( JointEditedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::RebuildDisplay( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_session.IsActive() )
    {
        problem = "There is no rig edit session";
        return false;
    }
    if ( !BuildFromScene( m_session.GetScene(), problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CJointEditTool: " << problem );
        return false;
    }
    m_builtRevision = m_session.GetRevision();
    m_builtStructure = m_session.GetStructureRevision();
    if ( m_model.GetWeightDisplay().IsAttached() )
    {
        CORE::CString weights;
        if ( !BindWeightDisplay( weights ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CJointEditTool: The skin weights of the built model cannot be bound: " << weights );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CJointEditTool: The model is built from the rig edit scene (revision " << m_builtRevision << ", " << m_session.GetOperationCount() << " operations)" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::SyncDisplay( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_session.IsActive() )
        return false;
    if ( m_hasBuilt && m_builtRevision == m_session.GetRevision() )
        return true;
    if ( m_hasBuilt && m_builtStructure == m_session.GetStructureRevision() && m_model.GetWeightDisplay().IsAttached() )
    {
        // only weights changed: the display that shows them takes them, the model is not built again
        const bool bound = m_boundBuild == m_buildSerial && m_model.GetWeightDisplay().IsBound();
        if ( !BindWeightDisplay( problem ) )
            return RebuildDisplay( problem );
        if ( bound )
        {
            m_model.GetWeightDisplay().SyncFromScene( m_session.GetScene() );
            m_model.GetWeightDisplay().Flush();
        }
        m_builtRevision = m_session.GetRevision();
        m_stage.MarkDirty();
        NotifyObservers( JointEditedEvent );
        return true;
    }
    return RebuildDisplay( problem );
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::BindWeightDisplay( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_session.IsActive() || !m_hasBuilt )
    {
        problem = "There is no rig edit session";
        return false;
    }
    if ( m_builtMesh < 0 || m_builtSkin < 0 )
    {
        problem = "The model has no skin weights";
        return false;
    }
    CIStageSkinWeightDisplay& display = m_model.GetWeightDisplay();
    if ( display.IsAttached() && display.IsBound() && m_boundBuild == m_buildSerial )
        return true;
    const UInt64 start = MT::PrecisionTickCount();
    if ( !m_model.EnsureWeightDisplay( problem ) )
        return false;
    if ( !display.BindScene( m_session.GetScene(), (UInt32) m_builtMesh, (UInt32) m_builtSkin, problem ) )
        return false;
    m_boundBuild = m_buildSerial;
    display.SyncFromScene( m_session.GetScene() );
    display.Flush();
    m_stage.MarkDirty();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CJointEditTool: The skin weight display of " << display.GetVertexCount() << " vertices was made and bound to the rig edit scene in " <<
               MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) << " ms" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::GetDisplayedSkin( UInt32& mesh, UInt32& skin ) const
{GUCEF_TRACE;

    if ( !m_hasBuilt || m_builtMesh < 0 || m_builtSkin < 0 )
        return false;
    mesh = (UInt32) m_builtMesh;
    skin = (UInt32) m_builtSkin;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::SetSuspended( bool suspended )
{GUCEF_TRACE;

    if ( suspended == m_suspended )
        return;
    m_suspended = suspended;
    if ( suspended && m_gizmo.IsDragging() )
        m_gizmo.CancelDrag();
    Update();
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::IsSuspended( void ) const
{GUCEF_TRACE;

    return m_suspended;
}

/*-------------------------------------------------------------------------*/

UInt32
CJointEditTool::GetBuildCount( void ) const
{GUCEF_TRACE;

    return m_buildSerial;
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::ShowBaseScene( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_session.IsActive() || GUCEF_NULL == m_session.GetHistory() )
    {
        problem = "There is no rig edit session";
        return false;
    }
    if ( !BuildFromScene( m_session.GetHistory()->GetBaseScene(), problem ) )
        return false;
    // the display is not that of the scene of the session any more
    m_builtRevision = m_session.GetRevision() - 1;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::OnSessionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( CRigEditSession::EndedEvent == eventId )
    {
        if ( m_gizmo.IsDragging() )
            m_gizmo.CancelDrag();
        ResetPose();
        m_gizmo.SetEnabled( false );
        Draw();
        return;
    }
    if ( !m_session.IsActive() )
        return;
    // a joint moved in its rest pose is not posed any more: the pose is put back first
    if ( CRigEditSession::MODE_BIND == m_session.GetMode() && !m_posed.empty() )
        ResetPose();
    CORE::CString problem;
    SyncDisplay( problem );
    SetGizmoColours();
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::IsEditing( void ) const
{GUCEF_TRACE;

    return m_session.IsActive() && m_hasBuilt && m_model.GetStageModel().IsLoaded() && !m_model.GetStageModel().GetSkeletonDefinition().IsNULL();
}

/*-------------------------------------------------------------------------*/

Int32
CJointEditTool::FindJoint( const CORE::CString& name ) const
{GUCEF_TRACE;

    const CIStageModel& model = m_model.GetStageModel();
    if ( name.IsNULLOrEmpty() || !model.IsLoaded() )
        return -1;
    const ANIMATION::TSkeletonDefinitionPtr skeleton = model.GetSkeletonDefinition();
    return skeleton.IsNULL() ? -1 : skeleton->FindBone( name );
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::BeginEdit( const CORE::CString& joint )
{GUCEF_TRACE;

    m_editJoint.Clear();
    m_editStart.clear();
    if ( !IsEditing() )
        return false;
    const Int32 index = FindJoint( joint );
    if ( index < 0 )
        return false;
    CIStageModel& model = m_model.GetStageModel();
    SBoneStart start;
    start.name = joint;
    model.GetJointTransform( (UInt32) index, STAGEJOINTSPACE_POSED_LOCAL, start.local );
    model.GetJointTransform( (UInt32) index, STAGEJOINTSPACE_POSED_MODEL, start.derived );
    start.manual = model.IsJointPosedByHand( (UInt32) index );
    m_editStart.push_back( start );
    if ( CRigEditSession::MODE_BIND == m_session.GetMode() )
    {
        if ( !m_session.GetBindWorld( joint, m_editBind ) )
            return false;
        const ANIMATION::TSkeletonDefinitionPtr skeleton = model.GetSkeletonDefinition();
        for ( UInt32 c=0; c<skeleton->GetBoneCount(); ++c )
        {
            if ( skeleton->GetBone( c ).parent != index )
                continue;
            SBoneStart childStart;
            childStart.name = skeleton->GetBone( c ).name;
            model.GetJointTransform( c, STAGEJOINTSPACE_POSED_LOCAL, childStart.local );
            model.GetJointTransform( c, STAGEJOINTSPACE_POSED_MODEL, childStart.derived );
            childStart.manual = model.IsJointPosedByHand( c );
            m_editStart.push_back( childStart );
        }
    }
    m_editJoint = joint;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::PreviewEdit( const MATH::CTVector3D< Float32 >& translation, const MATH::CTQuaternion< Float32 >& rotation )
{GUCEF_TRACE;

    if ( m_editJoint.IsNULLOrEmpty() || m_editStart.empty() )
        return;
    const Int32 joint = FindJoint( m_editJoint );
    if ( joint < 0 )
        return;
    CIStageModel& model = m_model.GetStageModel();
    const SBoneStart& start = m_editStart[ 0 ];
    TJointTransform target = start.derived;
    target.rotation = rotation * start.derived.rotation;
    target.position = start.derived.position + translation;
    CSkeletonOverlay& overlay = m_model.GetSkeletonOverlay();
    if ( CRigEditSession::MODE_POSE == m_session.GetMode() )
    {
        // a bone of the pose: controlled by hand, the mesh deforms, the children follow
        model.SetJointPosedByHand( (UInt32) joint, true );
        model.SetJointTransform( (UInt32) joint, STAGEJOINTSPACE_POSED_MODEL, target );
        m_posed.insert( m_editJoint );
        overlay.Refresh();
    }
    else
    {
        // the rest pose: the joint moves, its children keep their place (or follow), and the skeleton is bound again as it is
        // now, so the mesh stays where it is
        model.SetJointTransform( (UInt32) joint, STAGEJOINTSPACE_BIND_MODEL, target );
        const TQuat inverse = target.rotation.Inverse();
        for ( size_t c=1; c<m_editStart.size(); ++c )
        {
            const Int32 child = FindJoint( m_editStart[ c ].name );
            if ( child < 0 )
                continue;
            TJointTransform local = m_editStart[ c ].local;
            if ( !m_childrenFollow )
            {
                local.rotation = inverse * m_editStart[ c ].derived.rotation;
                local.position = Divide( inverse.Rotate( m_editStart[ c ].derived.position - target.position ), start.derived.scale );
            }
            model.SetJointTransform( (UInt32) child, STAGEJOINTSPACE_BIND_LOCAL, local );
        }
        overlay.RefreshBind();
    }
    m_model.OnJointsMoved();
    m_stage.MarkDirty();
    NotifyObservers( JointEditedEvent );
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::CancelEdit( void )
{GUCEF_TRACE;

    if ( m_editJoint.IsNULLOrEmpty() )
        return;
    CIStageModel& model = m_model.GetStageModel();
    const bool bind = CRigEditSession::MODE_BIND == m_session.GetMode();
    for ( size_t i=0; i<m_editStart.size(); ++i )
    {
        const Int32 joint = FindJoint( m_editStart[ i ].name );
        if ( joint < 0 )
            continue;
        model.SetJointTransform( (UInt32) joint, bind ? STAGEJOINTSPACE_BIND_LOCAL : STAGEJOINTSPACE_POSED_LOCAL, m_editStart[ i ].local );
        model.SetJointPosedByHand( (UInt32) joint, m_editStart[ i ].manual );
        if ( !m_editStart[ i ].manual )
            m_posed.erase( m_editStart[ i ].name );
    }
    if ( bind && model.IsLoaded() )
        m_model.GetSkeletonOverlay().RefreshBind();
    else
        m_model.GetSkeletonOverlay().Refresh();
    m_editJoint.Clear();
    m_editStart.clear();
    m_model.OnJointsMoved();
    m_stage.MarkDirty();
    NotifyObservers( JointEditedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::CommitEdit( const MATH::CTVector3D< Float32 >& translation, const MATH::CTQuaternion< Float32 >& rotation, CORE::CString& message )
{GUCEF_TRACE;

    if ( m_editJoint.IsNULLOrEmpty() )
    {
        message = "No joint is being edited";
        return false;
    }
    if ( CRigEditSession::MODE_POSE == m_session.GetMode() )
    {
        PreviewEdit( translation, rotation );
        m_editJoint.Clear();
        m_editStart.clear();
        return true;
    }
    // the rest pose of the scene of the session: the same step applied to its bind transform, as a setBind operation
    MATH::TFloat32Transform3D transform;
    if ( !ASSETCONVERTER::CRigEditDocument::MatrixToTransform( m_editBind, transform ) )
    {
        message = "The bind transform of " + m_editJoint + " cannot be read";
        CancelEdit();
        return false;
    }
    transform.rotation = rotation * transform.rotation;
    transform.position += translation;
    const CORE::CString joint = m_editJoint;
    // the scene changes and the display is built from it again
    m_editJoint.Clear();
    if ( !m_session.SetBind( joint, transform.ToMatrix(), m_childrenFollow, message ) )
    {
        m_editJoint = joint;
        CancelEdit();
        return false;
    }
    m_editStart.clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::MoveJoint( const CORE::CString& joint, const MATH::CTVector3D< Float32 >& delta, CORE::CString& message )
{GUCEF_TRACE;

    if ( !BeginEdit( joint ) )
    {
        message = IsEditing() ? "There is no joint " + joint : CORE::CString( "Joint editing is off: set Skeleton to Pose or Bind (or Rig, Joint edit)" );
        return false;
    }
    return CommitEdit( delta, TQuat(), message );
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::RotateJoint( const CORE::CString& joint, const MATH::CTVector3D< Float32 >& axis, Float32 degrees, CORE::CString& message )
{GUCEF_TRACE;

    if ( axis.GetSquaredLength() < 1e-12f )
    {
        message = "The axis has no length";
        return false;
    }
    if ( !BeginEdit( joint ) )
    {
        message = IsEditing() ? "There is no joint " + joint : CORE::CString( "Joint editing is off: set Skeleton to Pose or Bind (or Rig, Joint edit)" );
        return false;
    }
    return CommitEdit( TVec(), MakeTurn( degrees, axis ), message );
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::GetEditFrames( MATH::CTVector3D< Float32 >& position, MATH::CTQuaternion< Float32 >& orientation, MATH::CTVector3D< Float32 >& parentPosition, MATH::CTQuaternion< Float32 >& parentOrientation, MATH::CTVector3D< Float32 >& parentScale ) const
{GUCEF_TRACE;

    if ( m_editStart.empty() )
        return false;
    parentPosition = TVec();
    parentOrientation = TQuat();
    parentScale = TVec( 1.0f, 1.0f, 1.0f );
    if ( CRigEditSession::MODE_BIND == m_session.GetMode() )
    {
        // the rest pose as the scene of the session has it: what the setBind is made of
        MATH::TFloat32Transform3D transform;
        if ( !ASSETCONVERTER::CRigEditDocument::MatrixToTransform( m_editBind, transform ) )
            return false;
        position = transform.position;
        orientation = transform.rotation;
        const CORE::CString parent = m_session.GetParentName( m_editJoint );
        MATH::TFloat32Matrix4D parentBind;
        if ( !parent.IsNULLOrEmpty() && m_session.GetBindWorld( parent, parentBind ) && ASSETCONVERTER::CRigEditDocument::MatrixToTransform( parentBind, transform ) )
        {
            parentPosition = transform.position;
            parentOrientation = transform.rotation;
            parentScale = transform.scale;
        }
        return true;
    }
    const SBoneStart& start = m_editStart[ 0 ];
    position = start.derived.position;
    orientation = start.derived.rotation;
    const CIStageModel& model = m_model.GetStageModel();
    const ANIMATION::TSkeletonDefinitionPtr skeleton = model.GetSkeletonDefinition();
    const Int32 joint = FindJoint( m_editJoint );
    const Int32 parent = !skeleton.IsNULL() && joint >= 0 ? skeleton->GetBone( (UInt32) joint ).parent : -1;
    TJointTransform parentTransform;
    if ( parent >= 0 && model.GetJointTransform( (UInt32) parent, STAGEJOINTSPACE_POSED_MODEL, parentTransform ) )
    {
        parentPosition = parentTransform.position;
        parentOrientation = parentTransform.rotation;
        parentScale = parentTransform.scale;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::SetJointModelPosition( const CORE::CString& joint, const MATH::CTVector3D< Float32 >& position, CORE::CString& message )
{GUCEF_TRACE;

    TVec start, parentPosition, parentScale;
    TQuat orientation, parentOrientation;
    if ( !BeginEdit( joint ) || !GetEditFrames( start, orientation, parentPosition, parentOrientation, parentScale ) )
    {
        message = IsEditing() ? "There is no joint " + joint : CORE::CString( "Joint editing is off: set Skeleton to Pose or Bind (or Rig, Joint edit)" );
        return false;
    }
    return CommitEdit( position - start, TQuat(), message );
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::SetJointLocal( const CORE::CString& joint, const MATH::CTVector3D< Float32 >* position, const MATH::CTQuaternion< Float32 >* rotation, CORE::CString& message )
{GUCEF_TRACE;

    TVec start, parentPosition, parentScale;
    TQuat orientation, parentOrientation;
    if ( !BeginEdit( joint ) || !GetEditFrames( start, orientation, parentPosition, parentOrientation, parentScale ) )
    {
        message = IsEditing() ? "There is no joint " + joint : CORE::CString( "Joint editing is off: set Skeleton to Pose or Bind (or Rig, Joint edit)" );
        return false;
    }
    // what is not given stays as it is, relative to the parent
    const TQuat inverse = parentOrientation.Inverse();
    const TVec local = GUCEF_NULL != position ? *position : Divide( inverse.Rotate( start - parentPosition ), parentScale );
    const TQuat localRotation = GUCEF_NULL != rotation ? *rotation : inverse * orientation;
    const TVec derivedPosition = parentPosition + parentOrientation.Rotate( Multiply( parentScale, local ) );
    const TQuat derivedOrientation = parentOrientation * localRotation;
    return CommitEdit( derivedPosition - start, derivedOrientation * orientation.Inverse(), message );
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::GetEditableJointProperties( CORE::CString::StringVector& paths ) const
{GUCEF_TRACE;

    if ( !IsEditing() )
        return;
    if ( CRigEditSession::MODE_POSE == m_session.GetMode() )
    {
        paths.push_back( "Joint/Pose@Position" );
        paths.push_back( "Joint/Pose@Rotation" );
    }
    else
    {
        paths.push_back( "Joint/Bind@Position" );
        paths.push_back( "Joint/Bind@Rotation" );
        paths.push_back( "Joint/Bind@ModelPosition" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::ApplyJointProperty( const CORE::CString& path, const CORE::CString& value, CORE::CString& message )
{GUCEF_TRACE;

    CORE::CString::StringVector editable;
    GetEditableJointProperties( editable );
    bool known = false;
    for ( size_t i=0; i<editable.size() && !known; ++i )
        known = editable[ i ] == path;
    if ( !known )
        return false;
    const CORE::CString joint = m_selection.GetPrimary();
    MATH::CTVector3D< Float32 > vector;
    if ( !ParseVector( value, vector ) )
    {
        message = "\"" + value + "\" is not three numbers x, y, z";
        return false;
    }
    if ( path.HasSubstr( "@ModelPosition" ) >= 0 )
        return SetJointModelPosition( joint, vector, message );
    if ( path.HasSubstr( "@Position" ) >= 0 )
        return SetJointLocal( joint, &vector, GUCEF_NULL, message );
    const MATH::CTQuaternion< Float32 > rotation = FromEulerDegrees( vector );
    return SetJointLocal( joint, GUCEF_NULL, &rotation, message );
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::ResetPose( void )
{GUCEF_TRACE;

    if ( m_posed.empty() )
        return;
    CIStageModel& model = m_model.GetStageModel();
    GUCEF::set< CORE::CString >::const_iterator i = m_posed.begin();
    for ( ; i != m_posed.end(); ++i )
    {
        const Int32 joint = FindJoint( *i );
        if ( joint < 0 )
            continue;
        TJointTransform rest;
        if ( model.GetJointTransform( (UInt32) joint, STAGEJOINTSPACE_BIND_LOCAL, rest ) )
            model.SetJointTransform( (UInt32) joint, STAGEJOINTSPACE_POSED_LOCAL, rest );
        model.SetJointPosedByHand( (UInt32) joint, false );
    }
    m_posed.clear();
    if ( m_model.GetSkeletonOverlay().IsAttached() )
        m_model.GetSkeletonOverlay().Refresh();
    m_model.OnJointsMoved();
    m_stage.MarkDirty();
    NotifyObservers( JointEditedEvent );
}

/*-------------------------------------------------------------------------*/

UInt32
CJointEditTool::GetPosedBoneCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_posed.size();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::GetPosedBones( CORE::CString::StringVector& bones ) const
{GUCEF_TRACE;

    bones.clear();
    GUCEF::set< CORE::CString >::const_iterator i = m_posed.begin();
    for ( ; i != m_posed.end(); ++i )
        bones.push_back( *i );
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::ForgetPosedBones( void )
{GUCEF_TRACE;

    m_posed.clear();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::SetChildrenFollow( bool follow )
{GUCEF_TRACE;

    m_childrenFollow = follow;
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::GetChildrenFollow( void ) const
{GUCEF_TRACE;

    return m_childrenFollow;
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::GetJointModelPosition( const CORE::CString& joint, MATH::CTVector3D< Float32 >& posed, MATH::CTVector3D< Float32 >& rest ) const
{GUCEF_TRACE;

    const Int32 index = FindJoint( joint );
    if ( index < 0 )
        return false;
    CIStageModel& model = m_model.GetStageModel();
    model.RefreshJoints();
    MATH::CTTransform3D< Float32 > posedTransform;
    MATH::CTTransform3D< Float32 > restTransform;
    if ( !model.GetJointTransform( (UInt32) index, STAGEJOINTSPACE_POSED_MODEL, posedTransform ) || !model.GetJointTransform( (UInt32) index, STAGEJOINTSPACE_BIND_MODEL, restTransform ) )
        return false;
    posed = posedTransform.position;
    // the rest pose: the initial transforms from the root down
    rest = restTransform.position;
    return true;
}

/*-------------------------------------------------------------------------*/

GUI::CTransformGizmoController&
CJointEditTool::GetGizmo( void )
{GUCEF_TRACE;

    return m_gizmo;
}

/*-------------------------------------------------------------------------*/

const GEOMETRY::CDebugDrawList&
CJointEditTool::GetDrawList( void ) const
{GUCEF_TRACE;

    return m_list;
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::SetGizmoColours( void )
{GUCEF_TRACE;

    const bool bind = CRigEditSession::MODE_BIND == m_session.GetMode();
    if ( bind == m_gizmoBindColours )
        return;
    m_gizmoBindColours = bind;
    GUI::CTransformGizmoController::TGizmo::SColours colours = GUI::CTransformGizmoController::TGizmo().GetColours();
    if ( bind )
    {
        // the rest pose is edited: warm colours, so it is not taken for a pose
        colours.axis[ 0 ] = GEOMETRY::CDebugDrawList::MakeColour( 255, 110, 40, 255 );
        colours.axis[ 1 ] = GEOMETRY::CDebugDrawList::MakeColour( 240, 200, 40, 255 );
        colours.axis[ 2 ] = GEOMETRY::CDebugDrawList::MakeColour( 220, 80, 200, 255 );
        colours.view = GEOMETRY::CDebugDrawList::MakeColour( 255, 150, 50, 255 );
        colours.highlight = GEOMETRY::CDebugDrawList::MakeColour( 255, 255, 255, 255 );
    }
    m_gizmo.SetColours( colours );
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::GetPerspectiveView( UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const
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
CJointEditTool::ToViewPixel( Int32 surfaceX, Int32 surfaceY, Int32& viewX, Int32& viewY ) const
{GUCEF_TRACE;

    UInt32 left = 0, top = 0, width = 0, height = 0;
    if ( 0 == m_surfaceWidth || 0 == m_surfaceHeight || !GetPerspectiveView( left, top, width, height ) )
        return false;
    const Float32 x = ( (Float32) surfaceX + 0.5f ) * (Float32) m_stage.GetWidth() / (Float32) m_surfaceWidth;
    const Float32 y = ( (Float32) surfaceY + 0.5f ) * (Float32) m_stage.GetHeight() / (Float32) m_surfaceHeight;
    viewX = (Int32) floorf( x - (Float32) left );
    viewY = (Int32) floorf( y - (Float32) top );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::GetGizmoSurfacePoint( Int32& x, Int32& y ) const
{GUCEF_TRACE;

    UInt32 left = 0, top = 0, width = 0, height = 0;
    if ( !m_gizmo.GetEnabled() || 0 == m_surfaceWidth || 0 == m_surfaceHeight || !GetPerspectiveView( left, top, width, height ) )
        return false;
    // the pivot seen with the camera of the gizmo
    const GUI::CViewportCamera& camera = m_gizmo.GetCamera();
    const MATH::CTPoint3D< Float32 >& pivot = m_gizmo.GetGizmo().GetPivot();
    const TVec offset( pivot.x - camera.GetEye().x, pivot.y - camera.GetEye().y, pivot.z - camera.GetEye().z );
    const TVec forward( camera.GetForward().x, camera.GetForward().y, camera.GetForward().z );
    const TVec right( camera.GetRight().x, camera.GetRight().y, camera.GetRight().z );
    const TVec up( camera.GetUp().x, camera.GetUp().y, camera.GetUp().z );
    const Float32 depth = offset.Dot( forward );
    if ( depth <= 0.0f )
        return false;
    const Float32 halfHeight = depth * tanf( camera.GetVerticalFov() * 0.5f );
    const Float32 halfWidth = halfHeight * camera.GetAspect();
    const Float32 viewX = ( offset.Dot( right ) / halfWidth * 0.5f + 0.5f ) * (Float32) width;
    const Float32 viewY = ( 0.5f - offset.Dot( up ) / halfHeight * 0.5f ) * (Float32) height;
    x = (Int32) ( ( viewX + (Float32) left ) * (Float32) m_surfaceWidth / (Float32) m_stage.GetWidth() );
    y = (Int32) ( ( viewY + (Float32) top ) * (Float32) m_surfaceHeight / (Float32) m_stage.GetHeight() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::PlaceGizmo( void )
{GUCEF_TRACE;

    UInt32 left = 0, top = 0, width = 0, height = 0;
    if ( !GetPerspectiveView( left, top, width, height ) )
        return;
    // the camera of the perspective view, in pixels of that view
    GUI::CViewportCamera camera;
    const COrbitController::SVector3 eye = m_controller.GetEye();
    COrbitController::SVector3 forward, right, up;
    m_controller.GetBasis( forward, right, up );
    camera.SetEye( MATH::CTPoint3D< Float32 >( eye.x, eye.y, eye.z ) );
    camera.SetForward( MATH::CTVector3D< Float32 >( forward.x, forward.y, forward.z ) );
    camera.SetRight( MATH::CTVector3D< Float32 >( right.x, right.y, right.z ) );
    camera.SetUp( MATH::CTVector3D< Float32 >( up.x, up.y, up.z ) );
    camera.SetVerticalFov( m_controller.GetFieldOfView() * 3.14159265f / 180.0f );
    camera.SetAspectOverride( (Float32) width / (Float32) height );
    camera.SetSurfaceWidth( width );
    camera.SetSurfaceHeight( height );
    m_gizmo.SetCamera( camera );

    if ( m_gizmo.IsDragging() )
        return;
    const Int32 joint = FindJoint( m_selection.GetPrimary() );
    TJointTransform derived;
    if ( joint < 0 || !m_model.GetStageModel().GetJointTransform( (UInt32) joint, STAGEJOINTSPACE_POSED_MODEL, derived ) )
        return;
    TJointTransform content;
    m_stage.GetContentToWorld( content );
    const TVec pivot = content.rotation.Rotate( Multiply( content.scale, derived.position ) ) + content.position;
    const TQuat orientation = content.rotation * derived.rotation;
    m_gizmo.SetTargetTransform( MATH::CTPoint3D< Float32 >( pivot.x, pivot.y, pivot.z ), orientation );
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::Draw( void )
{GUCEF_TRACE;

    m_list.Clear();
    if ( m_gizmo.GetEnabled() )
        m_gizmo.BuildDrawList( m_list, (UInt8) GizmoLayer, (UInt8) GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY );
    if ( m_list.IsEmpty() )
    {
        if ( m_overlay.IsMade() )
        {
            m_overlay.Clear();
            m_stage.MarkDirty();
        }
        return;
    }
    m_overlay.Draw( m_list );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::Update( void )
{GUCEF_TRACE;

    const bool wanted = !m_suspended && IsEditing() && FindJoint( m_selection.GetPrimary() ) >= 0;
    if ( wanted != m_gizmo.GetEnabled() )
    {
        m_gizmo.SetEnabled( wanted );
        Draw();
    }
    if ( !wanted )
        return;
    SetGizmoColours();
    PlaceGizmo();
    if ( m_gizmo.ConsumeChanged() )
        Draw();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::ToModel( const GUI::CTransformGizmoController::TGizmoDrag& drag, MATH::CTVector3D< Float32 >& translation, MATH::CTQuaternion< Float32 >& rotation ) const
{GUCEF_TRACE;

    // the delta of the gizmo is in the world; the joints are in the space of the content node
    TJointTransform content;
    m_stage.GetContentToWorld( content );
    const TQuat inverse = content.rotation.Inverse();
    translation = Divide( inverse.Rotate( drag.delta.translation ), content.scale );
    rotation = inverse * drag.delta.rotation * content.rotation;
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::OnGizmoEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CTransformGizmoController::TGizmoDragEventData* data = static_cast< const GUI::CTransformGizmoController::TGizmoDragEventData* >( eventData );
    if ( GUI::CTransformGizmoController::GizmoDragStartedEvent == eventId )
    {
        BeginEdit( m_selection.GetPrimary() );
        return;
    }
    if ( GUI::CTransformGizmoController::GizmoDragCancelledEvent == eventId )
    {
        CancelEdit();
        return;
    }
    if ( GUCEF_NULL == data )
        return;
    TVec translation;
    TQuat rotation;
    ToModel( data->GetData(), translation, rotation );
    if ( GUI::CTransformGizmoController::GizmoDraggedEvent == eventId )
    {
        PreviewEdit( translation, rotation );
        return;
    }
    if ( GUI::CTransformGizmoController::GizmoDragEndedEvent == eventId )
    {
        CORE::CString message;
        if ( !data->GetData().changed )
            CancelEdit();
        else
        if ( !CommitEdit( translation, rotation, message ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CJointEditTool: The joint edit was not applied: " << message );
    }
}

/*-------------------------------------------------------------------------*/

bool
CJointEditTool::Forward( void )
{GUCEF_TRACE;

    if ( m_gizmo.IsEventConsumed() )
    {
        ConsumeEvent();
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers )
{GUCEF_TRACE;

    Int32 viewX = 0, viewY = 0;
    if ( !m_gizmo.GetEnabled() || !ToViewPixel( x, y, viewX, viewY ) )
        return;
    m_gizmo.ClearEventConsumed();
    m_gizmo.OnPointerMove( viewX, viewY, buttonStates, modifiers );
    Forward();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::OnPointerButton( Int32 x, Int32 y, GUI::TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers )
{GUCEF_TRACE;

    Int32 viewX = 0, viewY = 0;
    if ( !m_gizmo.GetEnabled() || !ToViewPixel( x, y, viewX, viewY ) )
        return;
    m_gizmo.ClearEventConsumed();
    m_gizmo.OnPointerButton( viewX, viewY, button, pressed, clickCount, modifiers );
    Forward();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::OnWheel( Int32 x, Int32 y, Int32 delta, UInt32 modifiers )
{GUCEF_TRACE;

    Int32 viewX = 0, viewY = 0;
    if ( !m_gizmo.GetEnabled() || !ToViewPixel( x, y, viewX, viewY ) )
        return;
    m_gizmo.ClearEventConsumed();
    m_gizmo.OnWheel( viewX, viewY, delta, modifiers );
    Forward();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !m_gizmo.GetEnabled() )
        return;
    m_gizmo.ClearEventConsumed();
    m_gizmo.OnKey( keyCode, pressed, modifiers );
    if ( Forward() )
        Draw();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::OnPointerCaptureLost( void )
{GUCEF_TRACE;

    m_gizmo.OnPointerCaptureLost();
}

/*-------------------------------------------------------------------------*/

void
CJointEditTool::OnSurfaceResized( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_surfaceWidth = width;
    m_surfaceHeight = height;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CJointEditTool::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::ASSETWORKBENCH::CJointEditTool";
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
