/*
 *  AssetWorkbenchLib: the typed automation facade of the workbench session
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#include "AssetWorkbenchLib_CPhotoboothMode.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHMODE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHCAPTURE_H
#include "AssetWorkbenchLib_CPhotoboothCapture.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHCAPTURE_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHCAPTURE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H
#include "AssetWorkbenchLib_CPhotoboothJob.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHJOB_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#include "AssetWorkbenchLib_CWorkbenchAnimation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#include "AssetWorkbenchLib_CPhotoboothSceneSetup.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSCENESETUP_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#include "AssetConverterLib_CRigMappingLookup.h"
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef GUCEF_GUI_CTIMELINEFORM_H
#include "gucefGUI_CTimelineForm.h"
#define GUCEF_GUI_CTIMELINEFORM_H
#endif /* GUCEF_GUI_CTIMELINEFORM_H ? */

#include "AssetConverterLib_CVfsPaths.h"
#include "AssetWorkbenchLib_CWorkbenchChangesController.h"
#include "AssetWorkbenchLib_CChangesPanelForm.h"
#include "AssetWorkbenchLib_CAssetHistoryForm.h"
#ifndef ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#include "AssetWorkbenchLib_CWorkbenchCapabilityGate.h"
#define ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHCAPABILITYGATE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTARTTARGETRESOLVER_H
#include "AssetWorkbenchLib_CWorkbenchStartTargetResolver.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTARTTARGETRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTARTTARGETRESOLVER_H ? */

#include "AssetWorkbenchLib_CWorkbenchAutomation.h"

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

typedef CWorkbenchAutomationResult TResult;

/** Gives the undo stacks of the session the author of the facade for the time of one call, and back */
class CStackAuthorScope
{
    public:

    CStackAuthorScope( CWorkbenchShell& shell, const CORE::CString& author )
        : m_session( shell.GetRigEditSession() )
        , m_authoring( GUCEF_NULL == shell.GetAnimation() ? GUCEF_NULL : &shell.GetAnimation()->GetAuthoring() )
        , m_previousRig( m_session.GetAuthor() )
        , m_previousClip()
    {
        m_session.SetAuthor( author );
        if ( GUCEF_NULL != m_authoring )
        {
            m_previousClip = m_authoring->GetAuthor();
            m_authoring->SetAuthor( author );
        }
    }

    ~CStackAuthorScope()
    {
        m_session.SetAuthor( m_previousRig );
        if ( GUCEF_NULL != m_authoring )
            m_authoring->SetAuthor( m_previousClip );
    }

    private:

    CStackAuthorScope( const CStackAuthorScope& src );
    CStackAuthorScope& operator=( const CStackAuthorScope& src );

    CRigEditSession& m_session;
    CClipAuthoring* m_authoring;
    CORE::CString m_previousRig;
    CORE::CString m_previousClip;
};

const char* const AuthoredClipId = "authored";
const char* const SourceClipPrefix = "source:";
const char* const LibraryClipPrefix = "library:";

/** Half the room around a time that finds a key at it */
const Float32 KeyMargin = 0.0005f;

/** The chain of bones from 'first' down to 'last', both included; false when 'last' is not below 'first' */
bool
ChainDown( const ANIMATION::CSkeletonDefinition& skeleton, const CORE::CString& first, const CORE::CString& last, CORE::CString::StringVector& chain )
{
    chain.clear();
    const Int32 top = skeleton.FindBone( first );
    Int32 bone = skeleton.FindBone( last );
    if ( top < 0 || bone < 0 )
        return false;
    CORE::CString::StringVector upwards;
    while ( bone >= 0 )
    {
        upwards.push_back( skeleton.GetBone( (UInt32) bone ).name );
        if ( bone == top )
            break;
        bone = skeleton.GetBone( (UInt32) bone ).parent;
    }
    if ( bone != top )
        return false;
    chain.assign( upwards.rbegin(), upwards.rend() );
    return true;
}

/** The bones of a role in a mapping: the role of a bone role, the chain of a chain role */
bool
BonesOfRole( const ANIMATION::CRigMapping::SBinding& binding, const CORE::CString& role, CORE::CString::StringVector& bones )
{
    bones.clear();
    ANIMATION::CRigMapping::TRoleToBoneMap::const_iterator r = binding.roles.find( role );
    if ( r != binding.roles.end() )
    {
        bones.push_back( (*r).second );
        return true;
    }
    ANIMATION::CRigMapping::TChainMap::const_iterator c = binding.chains.find( role );
    if ( c != binding.chains.end() && !(*c).second.empty() )
    {
        bones = (*c).second;
        return true;
    }
    return false;
}

bool
ParseChannel( const CORE::CString& name, ANIMATION::TAnimationTrackChannel& channel )
{
    if ( name.IsNULLOrEmpty() || "rotation" == name )
        channel = ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION;
    else
    if ( "position" == name || "translation" == name )
        channel = ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION;
    else
    if ( "scale" == name )
        channel = ANIMATION::ANIMATIONTRACKCHANNEL_SCALE;
    else
        return false;
    return true;
}

bool
HasTagPrefix( const CORE::CString::StringVector& tags, const CORE::CString& prefix )
{
    const CORE::CString wanted = prefix.Lowercase();
    for ( size_t i=0; i<tags.size(); ++i )
    {
        const CORE::CString tag = tags[ i ].Lowercase();
        if ( tag == wanted || 0 == tag.HasSubstr( wanted + "/", true ) || tag.HasSubstr( "/" + wanted, true ) >= 0 )
            return true;
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchAutomation::SRigEditState::SRigEditState( void )
    : active( false )
    , loading( false )
    , busy( false )
    , mode( CRigEditSession::MODE_POSE )
    , revision( 0 )
    , appliedCount( 0 )
    , historyCount( 0 )
    , modified( false )
    , canUndo( false )
    , canRedo( false )
    , undoAuthor()
    , redoAuthor()
    , documentLocation()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SSessionInfo::SSessionInfo( void )
    : openAsset()
    , mode()
    , modes()
    , busy( false )
    , rigDirty( false )
    , clipDirty( false )
    , hasSkeleton( false )
    , jointCount( 0 )
    , boneCount( -1 )
    , selectedJoints()
    , rig()
    , author()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SJointInfo::SJointInfo( void )
    : name()
    , parent()
    , childCount( 0 )
    , position()
    , bindPosition()
    , influencedVertices( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SRigEditEntry::SRigEditEntry( void )
    : op()
    , bone()
    , author()
    , applied( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::CAuthorScope::CAuthorScope( CWorkbenchAutomation& automation, const CORE::CString& author )
    : m_automation( automation )
    , m_previous( automation.GetAuthor() )
{GUCEF_TRACE;

    m_automation.SetAuthor( author );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::CAuthorScope::~CAuthorScope()
{GUCEF_TRACE;

    m_automation.SetAuthor( m_previous );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SMappingEntry::SMappingEntry( void )
    : profile()
    , role()
    , bones()
    , confidence( 0.0f )
    , source()
    , required( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SMappingInfo::SMappingInfo( void )
    : mapped( false )
    , description()
    , entries()
    , unmappedRequired()
    , warnings()
    , fit( 0.0f )
    , document()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SMappingChange::SMappingChange( void )
    : role()
    , bone()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SMappingChange::SMappingChange( const CORE::CString& roleName, const CORE::CString& boneName )
    : role( roleName )
    , bone( boneName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SClipInfo::SClipInfo( void )
    : id()
    , name()
    , source()
    , seconds( 0.0f )
    , loop( false )
    , rootMotion( false )
    , tags()
    , profile()
    , licence()
    , origin()
    , path()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SClipQuery::SClipQuery( void )
    : text()
    , tags()
    , profile()
    , loop( -1 )
    , minSeconds( -1.0f )
    , maxSeconds( -1.0f )
    , source()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SClipEdit::SClipEdit( void )
    : kind( KIND_SET_KEY )
    , bone()
    , channel()
    , time( 0.0f )
    , from( -1.0f )
    , to( -1.0f )
    , offset( 0.0f )
    , sourceTime( 0.0f )
    , valueCount( 0 )
    , text()
    , bones()
    , tags()
    , hasTags( false )
    , seconds( 0.0f )
    , loop( -1 )
    , index( 0 )
{GUCEF_TRACE;

    values[ 0 ] = values[ 1 ] = values[ 2 ] = 0.0f;
    values[ 3 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::CWorkbenchAutomation( CWorkbenchShell& shell )
    : m_shell( shell )
    , m_mainThreadId( MT::GetCurrentThreadID() )
    , m_author( CRigEditHistory::UserAuthor )
    , m_mappingAuthors()
    , m_mappingSerial( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::~CWorkbenchAutomation()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchShell&
CWorkbenchAutomation::GetShell( void )
{GUCEF_TRACE;

    return m_shell;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAutomation::IsOnMainThread( void ) const
{GUCEF_TRACE;

    return MT::GetCurrentThreadID() == m_mainThreadId;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAutomation::RefuseOffMainThread( CORE::CString& message ) const
{GUCEF_TRACE;

    if ( IsOnMainThread() )
        return false;
    message = "The automation of the workbench works on the main thread only: post a command to its inbox";
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CWorkbenchAutomation: " << message );
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::Answer( bool done )
{GUCEF_TRACE;

    return done ? TResult::STATUS_OK : TResult::STATUS_FAILED;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAutomation::SetAuthor( const CORE::CString& author )
{GUCEF_TRACE;

    m_author = author.IsNULLOrEmpty() ? CRigEditHistory::UserAuthor : author;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAutomation::GetAuthor( void ) const
{GUCEF_TRACE;

    return m_author;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAutomation::IsAgent( void ) const
{GUCEF_TRACE;

    return CRigEditHistory::IsAgentAuthor( m_author );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAutomation::MakeAgentAuthor( const CORE::CString& clientName )
{GUCEF_TRACE;

    return CRigEditHistory::AgentAuthorPrefix + ( clientName.IsNULLOrEmpty() ? CORE::CString( "unnamed" ) : clientName );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetSessionInfo( SSessionInfo& info, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    info = SSessionInfo();
    info.openAsset = m_shell.GetShownPath();
    CWorkbenchFrame* frame = m_shell.GetFrame();
    if ( GUCEF_NULL != frame )
    {
        GUI::CWorkspaceManager& workspaces = frame->GetWorkspaces();
        info.mode = workspaces.GetActiveId();
        for ( UInt32 i=0; i<workspaces.GetCount(); ++i )
            info.modes.push_back( workspaces.GetAt( i )->GetId() );
    }
    info.busy = m_shell.IsBusy();
    const CWorkbenchAssetContext& context = m_shell.GetAssetContext();
    info.rigDirty = context.IsDirty( CWorkbenchAssetContext::DOCUMENT_RIG );
    info.clipDirty = context.IsDirty( CWorkbenchAssetContext::DOCUMENT_CLIP );
    const CSkeletonOverlay& overlay = m_shell.GetModelView().GetSkeletonOverlay();
    info.hasSkeleton = overlay.IsAttached();
    info.jointCount = overlay.IsAttached() ? overlay.GetJointCount() : 0;
    info.boneCount = -1;
    if ( m_shell.GetRigEditSession().IsActive() )
    {
        // the joints of every skin that deforms a mesh, as the rig checks count them
        const ASSETCONVERTER::CAssetScene& scene = m_shell.GetRigEditSession().GetScene();
        GUCEF::vector< UInt8 > counted( scene.skins.size(), 0 );
        info.boneCount = 0;
        for ( size_t n=0; n<scene.nodes.size(); ++n )
        {
            const ASSETCONVERTER::CAssetNode& node = scene.nodes[ n ];
            if ( node.mesh < 0 || node.skin < 0 || (size_t) node.skin >= scene.skins.size() || 0 != counted[ node.skin ] )
                continue;
            counted[ node.skin ] = 1;
            info.boneCount += (Int32) scene.skins[ node.skin ].joints.size();
        }
    }
    info.selectedJoints = m_shell.GetRigSelection().GetSelected();
    GetRigEditState( info.rig, message );
    info.author = m_author;
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::OpenAsset( const CORE::CString& vfsPath, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( vfsPath.IsNULLOrEmpty() )
    {
        message = "No asset is named";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    if ( !m_shell.OpenAsset( vfsPath ) )
    {
        message = "Cannot open " + vfsPath + " (the report of the workbench says why)";
        return TResult::STATUS_FAILED;
    }
    message = "Opened " + vfsPath;
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::ShowInTarget( const CORE::CString& cookTarget, const CORE::CString& vfsPath, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( !CWorkbenchStartTargetResolver::IsKnownTarget( cookTarget.Trim( true ).Trim( false ) ) )
    {
        message = "The cook target " + cookTarget + " is not one of ogre, ogrenext";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    if ( !m_shell.ShowInTarget( cookTarget, vfsPath, message ) )
        return TResult::STATUS_FAILED;
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::OpenLocation( const CORE::CString& diskPath, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( diskPath.IsNULLOrEmpty() )
    {
        message = "No location is named";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    if ( !m_shell.OpenLocation( diskPath ) )
    {
        message = "Cannot open " + diskPath + " (the report of the workbench says why)";
        return TResult::STATUS_FAILED;
    }
    message = "Opened " + diskPath;
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::SetMode( const CORE::CString& modeId, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchFrame* frame = m_shell.GetFrame();
    if ( GUCEF_NULL == frame )
    {
        message = "The window has no frame yet";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    GUI::CWorkspaceManager& workspaces = frame->GetWorkspaces();
    if ( GUCEF_NULL == workspaces.Find( modeId ) )
    {
        // a mode that the target of the window lacks a capability for is named as such
        if ( !CWorkbenchCapabilityGate::IsWorkspaceAvailable( m_shell.GetBackend(), modeId, message ) )
            return TResult::STATUS_NOT_POSSIBLE;
        message = "There is no workspace " + modeId;
        return TResult::STATUS_NOT_FOUND;
    }
    if ( !workspaces.SwitchTo( modeId, CORE::CString::Empty ) )
    {
        message = "The workspace " + modeId + " cannot be shown now";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    message = "Workspace: " + workspaces.GetActiveId();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetSelection( CORE::CString::StringVector& joints, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    joints = m_shell.GetRigSelection().GetSelected();
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::SetSelection( const CORE::CString::StringVector& joints, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    const CSkeletonOverlay& overlay = m_shell.GetModelView().GetSkeletonOverlay();
    for ( size_t i=0; i<joints.size(); ++i )
    {
        if ( overlay.FindJoint( joints[ i ] ) < 0 )
        {
            message = "The skeleton has no joint " + joints[ i ];
            return TResult::STATUS_NOT_FOUND;
        }
    }
    if ( joints.empty() )
        m_shell.GetRigSelection().Clear();
    else
        m_shell.GetRigSelection().SelectAll( joints );
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetJoints( TJointInfoVector& joints, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    joints.clear();
    CSkeletonOverlay& overlay = m_shell.GetModelView().GetSkeletonOverlay();
    if ( !overlay.IsAttached() )
    {
        message = "The model that is shown has no skeleton";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    overlay.Refresh();
    for ( UInt32 i=0; i<overlay.GetJointCount(); ++i )
    {
        const CSkeletonOverlay::SJoint& joint = overlay.GetJoint( i );
        SJointInfo info;
        info.name = joint.name;
        if ( joint.parent >= 0 && (UInt32) joint.parent < overlay.GetJointCount() )
            info.parent = overlay.GetJoint( (UInt32) joint.parent ).name;
        info.childCount = joint.childCount;
        info.position = TPoint( joint.position.x, joint.position.y, joint.position.z );
        info.bindPosition = TPoint( joint.bindPosition.x, joint.bindPosition.y, joint.bindPosition.z );
        info.influencedVertices = joint.influencedVertices;
        joints.push_back( info );
    }
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetJointPosition( const CORE::CString& joint, TPoint& posed, TPoint& rest, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    TVector posedVector, restVector;
    if ( m_shell.GetJointEditTool().GetJointModelPosition( joint, posedVector, restVector ) )
    {
        posed = TPoint( posedVector.x, posedVector.y, posedVector.z );
        rest = TPoint( restVector.x, restVector.y, restVector.z );
        message.Clear();
        return TResult::STATUS_OK;
    }
    // without a joint edit the skeleton of the overlay says it
    CSkeletonOverlay& overlay = m_shell.GetModelView().GetSkeletonOverlay();
    const Int32 index = overlay.IsAttached() ? overlay.FindJoint( joint ) : -1;
    if ( index < 0 )
    {
        message = "The skeleton has no joint " + joint;
        return TResult::STATUS_NOT_FOUND;
    }
    overlay.Refresh();
    const CSkeletonOverlay::SJoint& found = overlay.GetJoint( (UInt32) index );
    posed = TPoint( found.position.x, found.position.y, found.position.z );
    rest = TPoint( found.bindPosition.x, found.bindPosition.y, found.bindPosition.z );
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetRigEditState( SRigEditState& state, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    const CRigEditSession& session = m_shell.GetRigEditSession();
    state = SRigEditState();
    state.active = session.IsActive();
    state.loading = session.IsLoading();
    state.busy = session.IsBusy();
    state.mode = session.GetMode();
    state.revision = session.GetRevision();
    state.appliedCount = session.GetOperationCount();
    state.historyCount = GUCEF_NULL != session.GetHistory() && session.IsActive() ? session.GetHistory()->GetOperationCount() : 0;
    state.modified = session.IsModified();
    state.canUndo = session.CanUndo();
    state.canRedo = session.CanRedo();
    state.undoAuthor = session.GetUndoAuthor();
    state.redoAuthor = session.GetRedoAuthor();
    state.documentLocation = session.GetPlace().documentLocation;
    message = session.IsActive() || session.IsLoading() ? session.DescribeState() : CORE::CString( "There is no joint edit" );
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::StartRigEdit( CRigEditSession::EMode mode, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CRigEditSession& session = m_shell.GetRigEditSession();
    if ( !m_shell.StartJointEdit( mode ) )
    {
        message = session.GetProblem();
        return TResult::STATUS_FAILED;
    }
    message = session.GetPlace().documentLocation;
    return session.IsLoading() ? TResult::STATUS_STARTED : TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::StopRigEdit( bool discard, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( !discard && m_shell.GetRigEditSession().IsModified() )
    {
        message = "The rig edits are not saved: rig save, or rig discard to drop them";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    m_shell.StopJointEdit( false );
    message = discard ? "The rig edits that were not saved are dropped; joint edit is off" : "Joint edit is off";
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::MoveJoint( const CORE::CString& joint, const TVector& offset, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CStackAuthorScope author( m_shell, m_author );
    return Answer( m_shell.GetJointEditTool().MoveJoint( joint, offset, message ) );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::RotateJoint( const CORE::CString& joint, const TVector& axis, Float32 degrees, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CStackAuthorScope author( m_shell, m_author );
    return Answer( m_shell.GetJointEditTool().RotateJoint( joint, axis, degrees, message ) );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::PlaceJoint( const CORE::CString& joint, const TPoint& position, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CStackAuthorScope author( m_shell, m_author );
    return Answer( m_shell.GetJointEditTool().SetJointModelPosition( joint, TVector( position.x, position.y, position.z ), message ) );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::ResetPose( CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    m_shell.GetJointEditTool().ResetPose();
    message = "The pose is reset: every joint is in its rest pose";
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::SetBind( const CORE::CString& bone, const MATH::TFloat32Matrix4D& bindWorld, bool childrenFollow, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CStackAuthorScope author( m_shell, m_author );
    return Answer( m_shell.GetRigEditSession().SetBind( bone, bindWorld, childrenFollow, message ) );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::ApplyRigOperations( const CRigEditHistory::TOperationVector& operations, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( operations.empty() )
    {
        message = "There is no operation";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    CRigEditSession& session = m_shell.GetRigEditSession();
    if ( !session.IsActive() )
    {
        message = "There is no rig edit session";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    CStackAuthorScope author( m_shell, m_author );
    if ( !session.CommitGroup( operations, CRigEditHistory::TWeightSetPtrVector(), message ) )
        return TResult::STATUS_FAILED;
    message = session.DescribeState();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::InsertBone( const CORE::CString& bone, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CStackAuthorScope author( m_shell, m_author );
    return Answer( m_shell.InsertBone( bone, message ) );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::DeleteBones( const CORE::CString::StringVector& bones, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( bones.empty() )
    {
        message = "No bone is named";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    CStackAuthorScope author( m_shell, m_author );
    return Answer( m_shell.DeleteBones( bones, message ) );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::RenameBone( const CORE::CString& from, const CORE::CString& to, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CStackAuthorScope author( m_shell, m_author );
    return Answer( m_shell.RenameBone( from, to, message ) );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::ReparentBone( const CORE::CString& bone, const CORE::CString& parent, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CStackAuthorScope author( m_shell, m_author );
    return Answer( m_shell.ReparentBone( bone, parent, message ) );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::MirrorBones( const CORE::CString::StringVector& bones, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( bones.empty() )
    {
        message = "No bone is named";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    CStackAuthorScope author( m_shell, m_author );
    return Answer( m_shell.MirrorBones( bones, message ) );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::AutoWeights( const CORE::CString::StringVector& bones, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CStackAuthorScope author( m_shell, m_author );
    if ( !m_shell.AutoWeights( bones.empty() ? m_shell.GetRigSelection().GetSelected() : bones, message ) )
        return TResult::STATUS_FAILED;
    return m_shell.GetRigEditSession().IsSolvingWeights() ? TResult::STATUS_STARTED : TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::AutoWeights( const CORE::CString::StringVector& bones, const CORE::CString& attach, CORE::CString& message )
{GUCEF_TRACE;

    if ( attach.IsNULLOrEmpty() )
        return AutoWeights( bones, message );
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CRigEditSession& session = m_shell.GetRigEditSession();
    const CORE::CString::StringVector& targets = bones.empty() ? m_shell.GetRigSelection().GetSelected() : bones;
    if ( targets.empty() )
    {
        message = "Select the bones to weight first";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    if ( !session.IsActive() )
    {
        message = "Start joint edit (Bind) first";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    if ( session.GetScene().FindNode( attach ) < 0 )
    {
        message = "There is no joint " + attach;
        return TResult::STATUS_NOT_FOUND;
    }
    CStackAuthorScope author( m_shell, m_author );
    if ( !session.StartAutoWeights( targets, attach ) )
    {
        message = "Automatic weights did not start: " + session.GetProblem();
        return TResult::STATUS_FAILED;
    }
    message = "Automatic weights for " + CORE::UInt32ToString( (UInt32) targets.size() ) + ( 1 == targets.size() ? " bone" : " bones" ) + ", blended into " + attach + ", are being computed";
    return session.IsSolvingWeights() ? TResult::STATUS_STARTED : TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::CancelAutoWeights( CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( !m_shell.GetRigEditSession().CancelAutoWeights() )
    {
        message = "No automatic weights run";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    message = "The automatic weights were cancelled";
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::UndoRig( UInt32 steps, UInt32& done, CORE::CString& message )
{GUCEF_TRACE;

    done = 0;
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CRigEditSession& session = m_shell.GetRigEditSession();
    const bool agent = IsAgent();
    while ( done < steps && session.CanUndo() )
    {
        if ( agent && session.GetUndoAuthor() != m_author )
        {
            if ( 0 == done )
            {
                message = "The step on top is a change of " + session.GetUndoAuthor() + ", not of " + m_author;
                return TResult::STATUS_NOT_OWN_CHANGE;
            }
            break;
        }
        if ( !session.Undo() )
            break;
        ++done;
    }
    if ( 0 == done && 0 < steps )
    {
        message = "Nothing to undo";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    message = "undo done; " + session.DescribeState();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::RedoRig( UInt32 steps, UInt32& done, CORE::CString& message )
{GUCEF_TRACE;

    done = 0;
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CRigEditSession& session = m_shell.GetRigEditSession();
    const bool agent = IsAgent();
    while ( done < steps && session.CanRedo() )
    {
        if ( agent && session.GetRedoAuthor() != m_author )
        {
            if ( 0 == done )
            {
                message = "The step to redo is a change of " + session.GetRedoAuthor() + ", not of " + m_author;
                return TResult::STATUS_NOT_OWN_CHANGE;
            }
            break;
        }
        if ( !session.Redo() )
            break;
        ++done;
    }
    if ( 0 == done && 0 < steps )
    {
        message = "Nothing to redo";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    message = "redo done; " + session.DescribeState();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::SaveRig( CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    const CRigEditSession& session = m_shell.GetRigEditSession();
    if ( !m_shell.SaveRigEdits() )
    {
        message = session.GetProblem();
        return TResult::STATUS_FAILED;
    }
    message = session.GetPlace().documentLocation;
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::CookRig( CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( !m_shell.CookRigEdits() )
    {
        message = "Apply and cook did not start: see the report";
        return TResult::STATUS_FAILED;
    }
    message = "Apply and cook is started: the cooked output is shown when it is done";
    return TResult::STATUS_STARTED;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetRigEdits( TRigEditEntryVector& entries, CORE::CString& message )
{GUCEF_TRACE;

    entries.clear();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    const CRigEditSession& session = m_shell.GetRigEditSession();
    const CRigEditHistory* history = session.GetHistory();
    if ( GUCEF_NULL == history || !session.IsActive() )
    {
        message = "There is no joint edit";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    for ( UInt32 i=0; i<history->GetOperationCount(); ++i )
    {
        const CORE::CDataNode* op = history->GetOperation( i );
        SRigEditEntry entry;
        entry.op = op->GetAttributeValueOrChildValueByName( "op" ).AsString();
        entry.bone = op->GetAttributeValueOrChildValueByName( "bone" ).AsString();
        entry.author = history->GetAuthor( i );
        entry.applied = i < history->GetCursor();
        entries.push_back( entry );
    }
    message = session.DescribeState();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CPhotoboothMode*
CWorkbenchAutomation::GetPhotobooth( CORE::CString& message ) const
{GUCEF_TRACE;

    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    if ( GUCEF_NULL == photobooth )
        message = "The window has no photobooth";
    return photobooth;
}

/*-------------------------------------------------------------------------*/

CPhotoboothSettings
CWorkbenchAutomation::MakeCaptureSettings( UInt32 width, UInt32 height ) const
{GUCEF_TRACE;

    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    CPhotoboothSettings settings = GUCEF_NULL == photobooth ? CPhotoboothSettings() : photobooth->GetSettings();
    settings.width = width;
    settings.height = height;
    settings.supersample = 1;
    settings.motion = CPhotoboothMotion();      // a capture is one picture of what is shown
    return settings;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::CaptureView( const CPhotoboothSettings& settings, CPhotoboothResult& result, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( m_shell.GetShownPath().IsNULLOrEmpty() )
    {
        message = "Nothing is open";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    CPhotoboothMode* photobooth = m_shell.GetPhotobooth();
    if ( GUCEF_NULL != photobooth && photobooth->GetJob()->IsBusy() )
    {
        message = "A photo is being taken";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    CAssetCapture* capture = m_shell.GetCapture();
    CIWorkbenchStageBackend* backend = m_shell.GetBackend();
    if ( GUCEF_NULL == backend )
    {
        message = "The window has no stage backend";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    CPhotoboothCapture camera( m_shell.GetStage(), GUCEF_NULL == capture ? GUI::TWindowContextPtr() : capture->GetWindow(), *backend );
    if ( !camera.Run( settings, result ) )
    {
        message = result.problem;
        return TResult::STATUS_FAILED;
    }
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::TakePhoto( const CPhotoboothSettings& settings, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CPhotoboothMode* photobooth = GetPhotobooth( message );
    if ( GUCEF_NULL == photobooth )
        return TResult::STATUS_NOT_POSSIBLE;
    if ( !photobooth->TakePicture( settings ) )
    {
        message = photobooth->GetStatus();
        return TResult::STATUS_FAILED;
    }
    message = "taking picture ...";
    return TResult::STATUS_STARTED;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::CaptureCamera( const CPhotoboothSettings& settings, CPhotoboothResult& result, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    COrbitController& controller = m_shell.GetController();
    CModelView& model = m_shell.GetModelView();
    CIWorkbenchStage& stage = m_shell.GetStage();
    const COrbitController::SVector3 target = controller.GetTarget();
    const Float32 yaw = controller.GetYaw();
    const Float32 pitch = controller.GetPitch();
    const Float32 distance = controller.GetDistance();
    const Float32 fieldOfView = controller.GetFieldOfView();
    const Float32 aspect = controller.GetAspectRatio();

    // the handle of the selected joint follows a pose set since the last frame of the view
    m_shell.GetJointEditTool().Update();

    CPhotoboothSceneSetup::ApplyCamera( settings, controller );
    model.Update( controller );
    // the names of the joints are sized for the picture
    if ( settings.includeOverlays && model.GetSkeletonOverlay().IsAttached() )
        model.GetSkeletonOverlay().SetCamera( controller, settings.height );
    // the gizmo of the joints faces the camera of the picture
    if ( settings.includeOverlays )
        m_shell.GetJointEditTool().Update();
    stage.ApplyController( controller );
    const TStatus status = CaptureView( settings, result, message );

    controller.SetFieldOfView( fieldOfView );
    controller.SetAspectRatio( aspect );
    controller.SetAngles( yaw, pitch );
    controller.SetTarget( target );
    controller.SetDistance( distance );
    model.Update( controller );
    if ( settings.includeOverlays )
        m_shell.GetJointEditTool().Update();
    stage.ApplyController( controller );
    stage.MarkDirty();
    return status;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAnimation*
CWorkbenchAutomation::GetAnimation( CORE::CString& message ) const
{GUCEF_TRACE;

    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    if ( GUCEF_NULL == animation )
    {
        message = "The window has no animation";
        return GUCEF_NULL;
    }
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || !m_shell.GetModelView().GetAnimator().IsAttached() )
    {
        message = "No model with a skeleton is shown";
        return GUCEF_NULL;
    }
    return animation;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAutomation::ForgetMappingAuthorsOfOtherModels( void )
{GUCEF_TRACE;

    const UInt32 serial = m_shell.GetModelView().GetAnimator().GetAttachSerial();
    if ( serial != m_mappingSerial )
    {
        m_mappingAuthors.clear();
        m_mappingSerial = serial;
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetRigMapping( SMappingInfo& info, CORE::CString& message )
{GUCEF_TRACE;

    info = SMappingInfo();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = GetAnimation( message );
    if ( GUCEF_NULL == animation )
        return TResult::STATUS_NOT_POSSIBLE;
    ForgetMappingAuthorsOfOtherModels();
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const ANIMATION::CRigMappingProposal& proposal = animator.GetProposal();
    info.warnings = proposal.warnings;
    info.fit = proposal.fit;
    CORE::CString location;
    animation->GetMappingDocument( info.document, location );
    const ANIMATION::TRigMappingPtr& mapping = animator.GetMapping();
    info.mapped = !mapping.IsNULL();
    info.description = animator.DescribeMapping();
    if ( mapping.IsNULL() )
    {
        message = "The model has no rig mapping: the auto mapper found no profile that fits";
        return TResult::STATUS_OK;
    }
    const ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    for ( size_t b=0; b<mapping->bindings.size(); ++b )
    {
        const ANIMATION::CRigMapping::SBinding& binding = mapping->bindings[ b ];
        ANIMATION::TRigProfilePtr profile;
        if ( !profiles.TryGetProfile( binding.profileId, profile ) )
            continue;
        for ( UInt32 r=0; r<profile->GetRoleCount(); ++r )
        {
            const ANIMATION::CRigRole& role = profile->GetRole( r );
            SMappingEntry entry;
            entry.profile = binding.profileId;
            entry.role = role.id;
            entry.required = role.required && !binding.partial;
            if ( !BonesOfRole( binding, role.id, entry.bones ) )
            {
                if ( role.required )
                    info.unmappedRequired.push_back( binding.profileId + "." + role.id );
                continue;
            }
            const CORE::CString key = binding.profileId + "." + role.id;
            CORE::CString::StringMap::const_iterator author = m_mappingAuthors.find( key );
            const ANIMATION::CRigMappingProposal::SRole* proposed = proposal.FindRole( binding.profileId, role.id );
            if ( author != m_mappingAuthors.end() )
            {
                entry.source = CRigEditHistory::IsAgentAuthor( (*author).second ) ? "agent" : "user";
                entry.confidence = 1.0f;
                if ( GUCEF_NULL != proposed && proposed->bones == entry.bones )
                    entry.confidence = proposed->confidence;
            }
            else
            if ( GUCEF_NULL != proposed && proposed->bones == entry.bones )
            {
                entry.source = "auto";
                entry.confidence = proposed->confidence;
            }
            else
            {
                entry.source = "user";
                entry.confidence = 1.0f;
            }
            info.entries.push_back( entry );
        }
    }
    message = info.description;
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::ProposeRigMapping( const CORE::CString& profile, ANIMATION::CRigMappingProposal& proposal, CORE::CString& message )
{GUCEF_TRACE;

    proposal.Clear();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( GUCEF_NULL == GetAnimation( message ) )
        return TResult::STATUS_NOT_POSSIBLE;
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    if ( profile.IsNULLOrEmpty() )
    {
        if ( !ASSETCONVERTER::CRigMappingLookup::Propose( *animator.GetSkeleton(), profiles, proposal ) )
        {
            message = "No rig profile fits the skeleton";
            return TResult::STATUS_NOT_POSSIBLE;
        }
    }
    else
    {
        ANIMATION::TRigProfilePtr found;
        if ( !profiles.TryGetProfile( profile, found ) )
        {
            message = "There is no rig profile " + profile;
            return TResult::STATUS_NOT_FOUND;
        }
        if ( !ANIMATION::CRigAutoMapper( profiles ).ProposeForProfile( *animator.GetSkeleton(), profile, proposal ) || proposal.mapping.bindings.empty() )
        {
            message = "The profile " + profile + " does not fit the skeleton";
            return TResult::STATUS_NOT_POSSIBLE;
        }
        if ( !ANIMATION::CReferencePoseSolver().Solve( *animator.GetSkeleton(), profiles, proposal.mapping ) )
            proposal.warnings.push_back( "the reference corrections of the mapping cannot be solved" );
    }
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::SetRigMapping( const CORE::CString& profile, bool acceptProposal, const TMappingChangeVector& changes, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = GetAnimation( message );
    if ( GUCEF_NULL == animation )
        return TResult::STATUS_NOT_POSSIBLE;
    if ( !acceptProposal && changes.empty() )
    {
        message = "Neither the proposal nor a change is given";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    ForgetMappingAuthorsOfOtherModels();
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const ANIMATION::CSkeletonDefinition& skeleton = *animator.GetSkeleton();
    const ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    ANIMATION::CRigMapping mapping;
    if ( acceptProposal )
    {
        if ( profile.IsNULLOrEmpty() )
            mapping = animator.GetProposal().mapping;
        else
        {
            ANIMATION::CRigMappingProposal proposal;
            const TStatus status = ProposeRigMapping( profile, proposal, message );
            if ( TResult::STATUS_OK != status )
                return status;
            mapping = proposal.mapping;
        }
    }
    else
        mapping = animator.GetMapping().IsNULL() ? animator.GetProposal().mapping : *animator.GetMapping();
    if ( mapping.bindings.empty() && changes.empty() )
    {
        message = "The proposal has no mapping: no profile fits the skeleton";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    mapping.SetSkeleton( skeleton );

    CORE::CString::StringVector changed;
    for ( size_t c=0; c<changes.size(); ++c )
    {
        const SMappingChange& change = changes[ c ];
        const Int32 dot = change.role.HasChar( '.', true );
        const CORE::CString profileId = dot > 0 ? change.role.SubstrFromRange( 0, (UInt32) dot ) : CORE::CString::Empty;
        const CORE::CString roleId = dot > 0 ? change.role.SubstrFromRange( (UInt32) dot + 1, change.role.Length() ) : CORE::CString::Empty;
        ANIMATION::TRigProfilePtr found;
        if ( profileId.IsNULLOrEmpty() || !profiles.TryGetProfile( profileId, found ) || found->FindRole( roleId ) < 0 )
        {
            message = "Change " + CORE::UInt32ToString( (UInt32) c ) + ": there is no role " + change.role + " (name it as <profile>.<role>)";
            return TResult::STATUS_INVALID_ARGUMENT;
        }
        const ANIMATION::CRigRole& role = found->GetRole( (UInt32) found->FindRole( roleId ) );
        ANIMATION::CRigMapping::SBinding& binding = mapping.GetOrAddBinding( profileId );
        binding.roles.erase( roleId );
        binding.chains.erase( roleId );
        if ( !change.bone.IsNULLOrEmpty() )
        {
            if ( ANIMATION::ROLEKIND_CHAIN == role.kind )
            {
                const Int32 dots = change.bone.HasSubstr( ".." );
                const CORE::CString first = dots > 0 ? change.bone.SubstrFromRange( 0, (UInt32) dots ).Trim( true ).Trim( false ) : change.bone;
                const CORE::CString last = dots > 0 ? change.bone.SubstrFromRange( (UInt32) dots + 2, change.bone.Length() ).Trim( true ).Trim( false ) : change.bone;
                CORE::CString::StringVector chain;
                if ( !ChainDown( skeleton, first, last, chain ) )
                {
                    message = "Change " + CORE::UInt32ToString( (UInt32) c ) + ": the chain must run down the hierarchy from " + first + " to " + last;
                    return TResult::STATUS_INVALID_ARGUMENT;
                }
                binding.chains[ roleId ] = chain;
            }
            else
            {
                if ( skeleton.FindBone( change.bone ) < 0 )
                {
                    message = "Change " + CORE::UInt32ToString( (UInt32) c ) + ": the skeleton has no bone " + change.bone;
                    return TResult::STATUS_NOT_FOUND;
                }
                // a bone has one role: it leaves the role it had
                for ( size_t b=0; b<mapping.bindings.size(); ++b )
                {
                    ANIMATION::CRigMapping::TRoleToBoneMap& roles = mapping.bindings[ b ].roles;
                    for ( ANIMATION::CRigMapping::TRoleToBoneMap::iterator r = roles.begin(); r != roles.end(); )
                    {
                        if ( (*r).second == change.bone && !( mapping.bindings[ b ].profileId == profileId && (*r).first == roleId ) )
                            roles.erase( r++ );
                        else
                            ++r;
                    }
                }
                binding.roles[ roleId ] = change.bone;
            }
        }
        changed.push_back( change.role );
    }
    if ( !changes.empty() )
    {
        // roles left without a bone by the changes do not stop the mapping from being used
        for ( size_t b=0; b<mapping.bindings.size(); ++b )
            mapping.bindings[ b ].partial = true;
    }
    ANIMATION::CRigMapping::TStringVector problems;
    if ( !mapping.ValidateAgainst( profiles, skeleton, &problems ) )
    {
        message = "The mapping does not fit the skeleton";
        for ( size_t i=0; i<problems.size() && i<3; ++i )
            message += ( 0 == i ? CORE::CString( ": " ) : CORE::CString( "; " ) ) + problems[ i ];
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    mapping.referenceCorrections.clear();
    ANIMATION::CReferencePoseSolver().Solve( skeleton, profiles, mapping );
    if ( !animation->SetMapping( mapping, message ) )
        return TResult::STATUS_FAILED;
    if ( acceptProposal )
    {
        // the proposal is the mapper's: its roles are no one's changes
        m_mappingAuthors.clear();
    }
    for ( size_t i=0; i<changed.size(); ++i )
        m_mappingAuthors[ changed[ i ] ] = m_author;
    message = "Mapping: " + animator.DescribeMapping();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::SaveRigMapping( CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = GetAnimation( message );
    if ( GUCEF_NULL == animation )
        return TResult::STATUS_NOT_POSSIBLE;
    CORE::CString vfsPath, location;
    if ( !animation->GetMappingDocument( vfsPath, location ) )
    {
        message = "The model has no place for a mapping file";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    CORE::CString problem;
    if ( !animation->SaveMapping( problem ) )
    {
        message = problem;
        return TResult::STATUS_FAILED;
    }
    message = vfsPath;
    return animation->IsBusy() ? TResult::STATUS_STARTED : TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::SearchClips( const SClipQuery& query, TClipInfoVector& clips, CORE::CString& message )
{GUCEF_TRACE;

    clips.clear();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    if ( GUCEF_NULL == animation )
    {
        message = "The window has no animation";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    const CORE::CString::StringVector words = query.text.Lowercase().ParseElements( ' ', false );
    TClipInfoVector found;
    // the authored clips of the asset as its working copy and its published revision have them now
    animation->RefreshAssetClips();

    // the sources of the time line that are clips, and the clip being authored
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( ( query.source.IsNULLOrEmpty() || "model" == query.source || "placeholder" == query.source || "draft" == query.source ) && animator.IsAttached() )
    {
        const CModelAnimator::TSourceVector& sources = animator.GetSources();
        for ( size_t i=0; i<sources.size(); ++i )
        {
            if ( sources[ i ].clip.IsNULL() || CModelAnimator::SOURCEKIND_LIBRARY_CLIP == sources[ i ].kind )
                continue;
            const bool authored = CModelAnimator::SOURCEKIND_AUTHORED == sources[ i ].kind;
            const CORE::CString sourceName = authored ? "draft" : ( CModelAnimator::SOURCEKIND_PLACEHOLDER == sources[ i ].kind ? "placeholder" : "model" );
            if ( !query.source.IsNULLOrEmpty() && query.source != sourceName )
                continue;
            SClipInfo info;
            ANIMATION::TAnimationClipPtr clip;
            CORE::CString ignored;
            if ( TResult::STATUS_OK != GetClip( authored ? CORE::CString( AuthoredClipId ) : CORE::CString( SourceClipPrefix ) + sources[ i ].name, clip, info, ignored ) )
                continue;
            found.push_back( info );
        }
    }
    // the clip library
    if ( query.source.IsNULLOrEmpty() || "library" == query.source )
    {
        // mounted and read here: a session in which nobody opened the library form has it too, with what was saved since
        CORE::CString scanned;
        animation->RescanLibrary( scanned );
        ANIMATION::CAnimationClipLibrary::TEntryVector entries;
        animation->GetLibrary().Query( query.profile, CORE::CString::Empty, 0, CORE::CString::Empty, entries );
        for ( size_t e=0; e<entries.size(); ++e )
        {
            const ANIMATION::CAnimationClipLibraryEntry& entry = *entries[ e ];
            SClipInfo info;
            info.id = LibraryClipPrefix + entry.path;
            info.name = entry.info.name;
            info.source = "library";
            info.seconds = entry.info.duration;
            info.loop = entry.info.loop;
            info.rootMotion = entry.HasRootMotion();
            info.tags = entry.tagPaths;
            info.profile = entry.IsRoleSpace() ? entry.info.profileId : CORE::CString::Empty;
            info.licence = entry.info.licence;
            info.origin = entry.info.source;
            info.path = entry.path;
            found.push_back( info );
        }
    }
    for ( size_t i=0; i<found.size(); ++i )
    {
        const SClipInfo& info = found[ i ];
        if ( !query.profile.IsNULLOrEmpty() && info.profile != query.profile )
            continue;
        if ( ( 0 == query.loop && info.loop ) || ( 1 == query.loop && !info.loop ) )
            continue;
        if ( ( query.minSeconds >= 0.0f && info.seconds < query.minSeconds ) || ( query.maxSeconds >= 0.0f && info.seconds > query.maxSeconds ) )
            continue;
        bool tagsMatch = true;
        for ( size_t t=0; t<query.tags.size() && tagsMatch; ++t )
            tagsMatch = HasTagPrefix( info.tags, query.tags[ t ] );
        if ( !tagsMatch )
            continue;
        CORE::CString haystack = ( info.name + " " + info.path + " " + info.origin ).Lowercase();
        for ( size_t t=0; t<info.tags.size(); ++t )
            haystack += " " + info.tags[ t ].Lowercase();
        bool wordsMatch = true;
        for ( size_t w=0; w<words.size() && wordsMatch; ++w )
            wordsMatch = haystack.HasSubstr( words[ w ], true ) >= 0;
        if ( wordsMatch )
            clips.push_back( info );
    }
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetClip( const CORE::CString& id, ANIMATION::TAnimationClipPtr& clip, SClipInfo& info, CORE::CString& message )
{GUCEF_TRACE;

    clip.Unlink();
    info = SClipInfo();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    if ( GUCEF_NULL == animation )
    {
        message = "The window has no animation";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const CClipAuthoring& authoring = animation->GetAuthoring();
    if ( AuthoredClipId == id || ( authoring.IsOpen() && id == authoring.GetEditor().GetInfo().name ) )
    {
        if ( !authoring.IsOpen() || authoring.GetClip().IsNULL() )
        {
            message = "No clip is being authored: clip_generate, clip_retarget or a copy makes one";
            return TResult::STATUS_NOT_FOUND;
        }
        clip = authoring.GetClip();
        info.id = AuthoredClipId;
        info.source = "draft";
    }
    else
    if ( 0 == id.HasSubstr( LibraryClipPrefix, true ) )
    {
        info.path = id.CutChars( (UInt32) strlen( LibraryClipPrefix ), true );
        CORE::CString reason;
        if ( !ANIMATION::CAnimationResourceLoader().LoadClip( info.path, clip, &reason ) )
        {
            message = "The clip " + info.path + " cannot be read: " + reason;
            return TResult::STATUS_NOT_FOUND;
        }
        info.id = id;
        info.source = "library";
    }
    else
    {
        const CORE::CString name = 0 == id.HasSubstr( SourceClipPrefix, true ) ? id.CutChars( (UInt32) strlen( SourceClipPrefix ), true ) : id;
        const Int32 index = animator.IsAttached() ? animator.FindSource( name ) : -1;
        if ( index < 0 )
        {
            message = "There is no clip " + id + " (clip_search lists them)";
            return TResult::STATUS_NOT_FOUND;
        }
        const CModelAnimator::SSource& source = animator.GetSources()[ index ];
        if ( source.clip.IsNULL() )
        {
            message = source.name + " is a graph or procedural motion, not a clip";
            return TResult::STATUS_NOT_POSSIBLE;
        }
        clip = source.clip;
        if ( CModelAnimator::SOURCEKIND_AUTHORED == source.kind )
        {
            info.id = AuthoredClipId;
            info.source = "draft";
        }
        else
        {
            info.id = SourceClipPrefix + source.name;
            info.source = CModelAnimator::SOURCEKIND_PLACEHOLDER == source.kind ? "placeholder" : "model";
            if ( CModelAnimator::SOURCEKIND_MODEL_CLIP == source.kind )
                info.path = source.origin;
        }
    }
    const ANIMATION::CAnimationClipInfo& clipInfo = clip->GetInfo();
    info.name = clipInfo.name;
    info.seconds = clipInfo.duration;
    info.loop = clipInfo.loop;
    info.rootMotion = !clip->GetRootMotion().IsEmpty();
    info.tags = clipInfo.tags;
    info.profile = ANIMATION::ANIMATIONCLIPSPACE_ROLE == clipInfo.space ? clipInfo.profileId : CORE::CString::Empty;
    info.licence = clipInfo.licence;
    info.origin = clipInfo.source;
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::ShowClip( const CORE::CString& id, Float32 seconds, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = GetAnimation( message );
    if ( GUCEF_NULL == animation )
        return TResult::STATUS_NOT_POSSIBLE;
    CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    CORE::CString problem;
    bool shown = false;
    if ( id.IsNULLOrEmpty() || "none" == id )
        shown = animation->Play( "none", problem );
    else
    if ( AuthoredClipId == id )
    {
        const Int32 index = animator.GetAuthoredIndex();
        if ( index < 0 )
        {
            message = "No clip is being authored";
            return TResult::STATUS_NOT_FOUND;
        }
        shown = animation->Play( animator.GetSources()[ index ].name, problem );
    }
    else
    if ( 0 == id.HasSubstr( LibraryClipPrefix, true ) )
        shown = animation->PreviewLibraryClip( id.CutChars( (UInt32) strlen( LibraryClipPrefix ), true ), problem );
    else
    {
        const CORE::CString name = 0 == id.HasSubstr( SourceClipPrefix, true ) ? id.CutChars( (UInt32) strlen( SourceClipPrefix ), true ) : id;
        if ( animator.FindSource( name ) < 0 )
        {
            message = "There is no clip " + id + " (clip_search lists them)";
            return TResult::STATUS_NOT_FOUND;
        }
        shown = animation->Play( name, problem );
    }
    if ( !shown )
    {
        message = problem;
        return TResult::STATUS_FAILED;
    }
    const UInt32 timeInMs = seconds > 0.0f ? (UInt32) ( seconds * 1000.0f + 0.5f ) : 0;
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL != timeline )
    {
        timeline->Pause();
        if ( animator.GetSelected() >= 0 )
            timeline->SetTime( timeInMs );
    }
    if ( animator.GetSelected() >= 0 )
        m_shell.GetModelView().SetClipTime( timeInMs, false );
    CSkeletonOverlay& overlay = m_shell.GetModelView().GetSkeletonOverlay();
    if ( overlay.IsAttached() )
        overlay.Refresh();
    m_shell.GetStage().MarkDirty();
    message = animator.DescribeState();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetShownClip( CORE::CString& id, Float32& seconds, CORE::CString& message )
{GUCEF_TRACE;

    id = "none";
    seconds = 0.0f;
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const Int32 selected = animator.IsAttached() ? animator.GetSelected() : -1;
    if ( selected >= 0 )
    {
        const CModelAnimator::SSource& source = animator.GetSources()[ selected ];
        if ( CModelAnimator::SOURCEKIND_AUTHORED == source.kind )
            id = AuthoredClipId;
        else
        if ( CModelAnimator::SOURCEKIND_LIBRARY_CLIP == source.kind && !source.origin.IsNULLOrEmpty() )
            id = LibraryClipPrefix + source.origin;
        else
            id = SourceClipPrefix + source.name;
        seconds = (Float32) animator.GetTime();
    }
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::RetargetClip( const CORE::CString& sourceId, const CORE::CString& name, const CORE::CString& rootMotion,
                                    CORE::CString::StringVector& unmapped, CORE::CString& message )
{GUCEF_TRACE;

    unmapped.clear();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = GetAnimation( message );
    if ( GUCEF_NULL == animation )
        return TResult::STATUS_NOT_POSSIBLE;
    if ( !rootMotion.IsNULLOrEmpty() && "keep" != rootMotion && "inplace" != rootMotion )
    {
        message = "rootMotion is keep or inplace";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    // a draft of the caller's own is replaced; changes of another author that are not saved are kept
    if ( animation->GetAuthoring().IsModified() && animation->GetAuthoring().HasStepsOfOtherAuthors( m_author ) )
    {
        message = "The clip being authored has changes of another author that are not saved: they are saved (clip_save) or undone first";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    ANIMATION::TAnimationClipPtr clip;
    SClipInfo info;
    TStatus status = GetClip( sourceId, clip, info, message );
    if ( TResult::STATUS_OK != status )
        return status;
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const ANIMATION::CSkeletonDefinition& skeleton = *animator.GetSkeleton();
    const ANIMATION::CAnimationClipInfo& clipInfo = clip->GetInfo();
    ANIMATION::CAnimationClip baked;
    if ( ANIMATION::ANIMATIONCLIPSPACE_ROLE == clipInfo.space )
    {
        const ANIMATION::TRigMappingPtr& mapping = animator.GetMapping();
        const ANIMATION::CRigMapping::SBinding* binding = mapping.IsNULL() ? GUCEF_NULL : mapping->FindBinding( clipInfo.profileId );
        if ( GUCEF_NULL == binding )
        {
            message = "The clip is for the profile " + clipInfo.profileId + ", which the rig mapping does not bind: rig_mapping_set first";
            return TResult::STATUS_NOT_POSSIBLE;
        }
        // the roles the clip moves that have no bone on this skeleton
        CORE::CString::StringSet missing;
        for ( UInt32 e=0; e<clip->GetTrackCount(); ++e )
        {
            const ANIMATION::CAnimationClip::STrackEntry& entry = clip->GetTrackEntry( e );
            CORE::CString::StringVector bones;
            if ( ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR != entry.channel && !BonesOfRole( *binding, entry.target, bones ) )
                missing.insert( clipInfo.profileId + "." + entry.target );
        }
        unmapped.assign( missing.begin(), missing.end() );
        const ANIMATION::CRetargeter retargeter( ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        if ( !retargeter.Bake( *clip, skeleton, *mapping, baked, CClipAuthoring::RoleSpaceSampleRate ) )
        {
            message = "The clip cannot be baked onto the skeleton through the rig mapping";
            return TResult::STATUS_FAILED;
        }
    }
    else
    {
        // a clip of the skeleton space of another skeleton has bones this one may not have
        UInt32 found = 0, tracks = 0;
        for ( UInt32 e=0; e<clip->GetTrackCount(); ++e )
        {
            const ANIMATION::CAnimationClip::STrackEntry& entry = clip->GetTrackEntry( e );
            if ( ANIMATION::ANIMATIONTRACKCHANNEL_SCALAR == entry.channel )
                continue;
            ++tracks;
            if ( skeleton.FindBone( entry.target ) >= 0 )
                ++found;
            else
                unmapped.push_back( entry.target );
        }
        if ( 0 == found && 0 < tracks )
        {
            message = "The clip is of another skeleton and moves none of the bones of this one; retarget a role space clip of the library";
            return TResult::STATUS_NOT_POSSIBLE;
        }
        baked = *clip;
    }
    if ( "inplace" == rootMotion )
        baked.GetRootMotion().Clear();
    baked.GetInfo().name = clipInfo.name;
    CStackAuthorScope author( m_shell, m_author );
    CORE::CString problem;
    if ( !animation->EditCopyOfClip( baked, name.IsNULLOrEmpty() ? clipInfo.name + " retargeted" : name, problem ) )
    {
        message = problem;
        return TResult::STATUS_FAILED;
    }
    message = animation->GetAuthoring().Describe();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GenerateClip( const CORE::CString& generator, const CORE::CDataNode& parameters, const CORE::CString& name, Float32 seconds,
                                    Int32 loop, CORE::CDataNode& used, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = GetAnimation( message );
    if ( GUCEF_NULL == animation )
        return TResult::STATUS_NOT_POSSIBLE;
    // a draft of the caller's own is replaced; changes of another author that are not saved are kept
    if ( animation->GetAuthoring().IsModified() && animation->GetAuthoring().HasStepsOfOtherAuthors( m_author ) )
    {
        message = "The clip being authored has changes of another author that are not saved: they are saved (clip_save) or undone first";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    const ANIMATION::CProceduralClipGeneratorRegistry& registry = ANIMATION::CAnimationGlobal::Instance()->GetProceduralClipGeneratorRegistry();
    if ( !registry.IsRegistered( generator ) )
    {
        message = "There is no generator " + generator;
        return TResult::STATUS_NOT_FOUND;
    }
    CORE::CString problem;
    ANIMATION::CProceduralClipGeneratorRegistry::TProductPtr product = registry.CreateConfigured( generator, parameters, problem );
    if ( product.IsNULL() )
    {
        message = "The parameters are refused: " + problem;
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const ANIMATION::TSkeletonDefinitionPtr& skeleton = animator.GetSkeleton();
    const ANIMATION::CRigMapping* mapping = animator.GetMapping().GetPointerAlways();
    if ( !product->Bind( *skeleton, GUCEF_NULL, mapping, problem ) )
    {
        message = "The generator does not fit the model: " + problem;
        return TResult::STATUS_NOT_POSSIBLE;
    }
    const Float64 cycle = product->GetDuration();
    if ( !( cycle > 0.0 ) )
    {
        message = "The generator makes no repeating motion to bake";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    UInt32 cycles = 1;
    if ( seconds > 0.0f )
    {
        const Float64 wanted = floor( (Float64) seconds / cycle + 0.5 );
        cycles = wanted < 1.0 ? 1 : ( wanted > 600.0 ? 600 : (UInt32) wanted );
    }
    if ( cycle * (Float64) cycles > 600.0 )
    {
        message = "A cycle of the generator lasts " + CORE::DoubleToString( cycle ) + " s: the clip would be longer than 600 s";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    ANIMATION::CAnimationClip clip;
    if ( !product->Generate( skeleton.GetPointerAlways(), GUCEF_NULL, mapping, clip, CClipAuthoring::RoleSpaceSampleRate, cycles ) )
    {
        message = "The generator could not bake the clip (the log says why)";
        return TResult::STATUS_FAILED;
    }
    ANIMATION::CAnimationClipInfo& info = clip.GetInfo();
    info.name = generator;
    if ( 0 == loop )
        info.loop = false;
    info.skeletonId = skeleton->GetId();
    info.skeletonHash = skeleton->GetContentHash();
    info.source = "generated by " + generator;

    used = CORE::CDataNode( "used", GUCEF_DATATYPE_OBJECT );
    product->SaveBoundConfig( used );
    used.SetName( "parameters" );
    CStackAuthorScope author( m_shell, m_author );
    if ( !animation->EditCopyOfClip( clip, name.IsNULLOrEmpty() ? generator : name, problem ) )
    {
        message = problem;
        return TResult::STATUS_FAILED;
    }
    used.SetAttribute( "cycles", cycles );
    used.SetAttribute( "seconds", CORE::CVariant( (Float64) info.duration ) );
    message = animation->GetAuthoring().Describe();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAutomation::ApplyClipEdit( const SClipEdit& edit, CORE::CString& problem )
{GUCEF_TRACE;

    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    CClipAuthoring& authoring = animation->GetAuthoring();
    const ANIMATION::CAnimationClipEditor& editor = authoring.GetEditor();
    const ANIMATION::CSkeletonDefinition& skeleton = *authoring.GetSkeleton();
    ANIMATION::TAnimationTrackChannel channel = ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION;
    if ( !ParseChannel( edit.channel, channel ) )
    {
        problem = "the channel is rotation, position or scale";
        return false;
    }
    if ( !edit.bone.IsNULLOrEmpty() && skeleton.FindBone( edit.bone ) < 0 )
    {
        problem = "the skeleton has no bone " + edit.bone;
        return false;
    }
    const Float32 duration = editor.GetInfo().duration;
    const Float32 from = edit.from < 0.0f ? 0.0f : edit.from;
    const Float32 to = edit.to < 0.0f ? duration : edit.to;
    switch ( edit.kind )
    {
        case SClipEdit::KIND_SET_KEY:
        {
            if ( edit.bone.IsNULLOrEmpty() )
            {
                problem = "set_key needs a bone";
                return false;
            }
            if ( !( edit.time >= 0.0f && edit.time <= duration + KeyMargin ) )
            {
                problem = "the time lies outside the clip (" + CORE::FloatToString( duration ) + " s)";
                return false;
            }
            CClipAuthoring::TCommandVector commands;
            if ( ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION == channel )
            {
                MATH::TFloat32Quaternion rotation;
                if ( 4 == edit.valueCount )
                    rotation = MATH::TFloat32Quaternion::FromXYZW( edit.values[ 0 ], edit.values[ 1 ], edit.values[ 2 ], edit.values[ 3 ] );
                else
                if ( 3 == edit.valueCount )
                {
                    // degrees about the axes of the bone, x first, from its bind rotation
                    rotation = skeleton.GetBone( (UInt32) skeleton.FindBone( edit.bone ) ).bindLocal.rotation;
                    const MATH::TFloat32Vector3D axes[ 3 ] = { MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f ), MATH::TFloat32Vector3D( 0.0f, 1.0f, 0.0f ), MATH::TFloat32Vector3D( 0.0f, 0.0f, 1.0f ) };
                    for ( UInt32 a=0; a<3; ++a )
                        rotation = rotation * ANIMATION::CProceduralSetup::AxisAngle( axes[ a ], edit.values[ a ] * 3.14159265f / 180.0f );
                }
                else
                {
                    problem = "a rotation key takes 3 angles in degrees or a quaternion of 4 numbers";
                    return false;
                }
                const Float32 length = sqrtf( rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z + rotation.w * rotation.w );
                if ( !( length > 1.0e-6f ) )
                {
                    problem = "the quaternion has no length";
                    return false;
                }
                commands.push_back( GUCEF_NEW ANIMATION::CSetKeyCommand( edit.bone, rotation.Normalized(), edit.time ) );
            }
            else
            {
                if ( 3 != edit.valueCount )
                {
                    problem = "a position or scale key takes 3 numbers";
                    return false;
                }
                commands.push_back( GUCEF_NEW ANIMATION::CSetKeyCommand( edit.bone, channel, MATH::TFloat32Vector3D( edit.values[ 0 ], edit.values[ 1 ], edit.values[ 2 ] ), edit.time ) );
            }
            return authoring.RunCommands( commands, "Key " + edit.bone + " at " + CORE::FloatToString( edit.time ) + " s", problem );
        }
        case SClipEdit::KIND_MOVE_KEYS:
        case SClipEdit::KIND_REMOVE_KEYS:
        {
            const bool move = SClipEdit::KIND_MOVE_KEYS == edit.kind;
            if ( edit.bone.IsNULLOrEmpty() )
                return move ? authoring.MoveKeysInRange( from, to, edit.offset, problem ) : authoring.RemoveKeysInRange( from, to, problem );
            // the tracks of the bone: the channel named, or every channel it has keys on
            CClipAuthoring::TCommandVector commands;
            for ( UInt32 c=0; c<3; ++c )
            {
                const ANIMATION::TAnimationTrackChannel each = 0 == c ? ANIMATION::ANIMATIONTRACKCHANNEL_ROTATION : ( 1 == c ? ANIMATION::ANIMATIONTRACKCHANNEL_TRANSLATION : ANIMATION::ANIMATIONTRACKCHANNEL_SCALE );
                if ( ( !edit.channel.IsNULLOrEmpty() && each != channel ) || editor.FindTrack( edit.bone, each ) < 0 )
                    continue;
                if ( move )
                    commands.push_back( GUCEF_NEW ANIMATION::CMoveKeysCommand( edit.bone, each, from - KeyMargin, to + KeyMargin, edit.offset ) );
                else
                    commands.push_back( GUCEF_NEW ANIMATION::CRemoveKeyCommand( edit.bone, each, from - KeyMargin, to + KeyMargin ) );
            }
            if ( commands.empty() )
            {
                problem = edit.bone + " has no keys" + ( edit.channel.IsNULLOrEmpty() ? CORE::CString::Empty : " of " + edit.channel );
                return false;
            }
            return authoring.RunCommands( commands, ( move ? "Move the keys of " : "Delete the keys of " ) + edit.bone, problem );
        }
        case SClipEdit::KIND_SET_TANGENT:
        {
            const Int32 index = edit.bone.IsNULLOrEmpty() ? -1 : editor.FindTrack( edit.bone, channel );
            if ( index < 0 )
            {
                problem = "set_tangent needs a bone with keys of the channel";
                return false;
            }
            const ANIMATION::CAnimationClipEditor::STrack& track = editor.GetTrack( (UInt32) index );
            CClipAuthoring::TKeyIdVector keys;
            for ( size_t k=0; k<track.keys.size(); ++k )
                if ( edit.time < 0.0f || fabsf( track.keys[ k ].time - edit.time ) <= KeyMargin )
                    keys.push_back( CClipAuthoring::SKeyId( edit.bone, channel, track.keys[ k ].time ) );
            if ( keys.empty() )
            {
                problem = edit.bone + " has no key at " + CORE::FloatToString( edit.time ) + " s";
                return false;
            }
            return authoring.SetEase( keys, edit.text, problem );
        }
        case SClipEdit::KIND_MIRROR_POSE:
            return authoring.Mirror( from, to, m_shell.GetModelView().GetAnimator().GetMapping(), problem );
        case SClipEdit::KIND_PASTE_POSE:
        {
            ANIMATION::CPose pose;
            if ( !authoring.SamplePose( edit.sourceTime, pose, problem ) )
                return false;
            return authoring.KeyPose( pose, edit.bones, edit.time, problem );
        }
        case SClipEdit::KIND_SET_INFO:
        {
            const ANIMATION::CAnimationClipInfo& info = editor.GetInfo();
            return authoring.SetInfo( edit.text.IsNULLOrEmpty() ? info.name : edit.text, edit.seconds > 0.0f ? edit.seconds : info.duration,
                                      edit.loop < 0 ? info.loop : 0 != edit.loop, edit.hasTags ? edit.tags : info.tags, problem );
        }
        case SClipEdit::KIND_SET_EVENT:
            return authoring.AddEvent( edit.time, edit.text, problem );
        case SClipEdit::KIND_REMOVE_EVENT:
            return authoring.RemoveEvent( edit.index, problem );
        case SClipEdit::KIND_SET_SYNC_MARKER:
            return authoring.AddSyncMarker( edit.time, edit.text, problem );
        case SClipEdit::KIND_REMOVE_SYNC_MARKER:
            return authoring.RemoveSyncMarker( edit.index, problem );
        default:
        {
            problem = "unknown edit";
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::EditClip( const TClipEditVector& edits, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = GetAnimation( message );
    if ( GUCEF_NULL == animation )
        return TResult::STATUS_NOT_POSSIBLE;
    CClipAuthoring& authoring = animation->GetAuthoring();
    if ( !authoring.IsOpen() || authoring.GetSkeleton().IsNULL() )
    {
        message = "No clip is being authored: clip_generate, clip_retarget or a copy makes one";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    if ( edits.empty() )
    {
        message = "No edit is given";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    CStackAuthorScope author( m_shell, m_author );
    if ( !authoring.BeginGroup() )
    {
        message = "Another change of the clip is under way";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    for ( size_t i=0; i<edits.size(); ++i )
    {
        CORE::CString problem;
        if ( !ApplyClipEdit( edits[ i ], problem ) )
        {
            authoring.CancelGroup();
            message = "Edit " + CORE::UInt32ToString( (UInt32) i ) + ": " + problem + ". Nothing was changed";
            return TResult::STATUS_FAILED;
        }
    }
    authoring.EndGroup( CORE::UInt32ToString( (UInt32) edits.size() ) + ( 1 == edits.size() ? " edit" : " edits" ) + " of the clip" );
    message = authoring.Describe();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::CheckClip( const CORE::CString& id, const ANIMATION::CClipQualityAnalyzer::SSettings& settings,
                                 ANIMATION::CClipQualityAnalyzer::SResult& result, CORE::CString& message )
{GUCEF_TRACE;

    result.Clear();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    if ( GUCEF_NULL == GetAnimation( message ) )
        return TResult::STATUS_NOT_POSSIBLE;
    ANIMATION::TAnimationClipPtr clip;
    SClipInfo info;
    const TStatus status = GetClip( id, clip, info, message );
    if ( TResult::STATUS_OK != status )
        return status;
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const ANIMATION::CClipQualityAnalyzer analyzer( ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry() );
    if ( !analyzer.Analyze( clip, animator.GetSkeleton(), animator.GetMapping(), settings, result ) )
    {
        message = result.problem;
        return TResult::STATUS_NOT_POSSIBLE;
    }
    message.Clear();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::SaveClip( const CORE::CString& name, const CORE::CString::StringVector* tags, CORE::CString::StringVector& written, CORE::CString& message )
{GUCEF_TRACE;

    written.clear();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = GetAnimation( message );
    if ( GUCEF_NULL == animation )
        return TResult::STATUS_NOT_POSSIBLE;
    CClipAuthoring& authoring = animation->GetAuthoring();
    if ( !authoring.IsOpen() )
    {
        message = "No clip is being authored";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    CStackAuthorScope author( m_shell, m_author );
    const ANIMATION::CAnimationClipInfo& info = authoring.GetEditor().GetInfo();
    const bool rename = !name.IsNULLOrEmpty() && name != info.name;
    const bool retag = GUCEF_NULL != tags && *tags != info.tags;
    CORE::CString problem;
    if ( ( rename || retag ) && !animation->SetClipSettings( rename ? name : info.name, info.duration, info.loop, retag ? *tags : info.tags, problem ) )
    {
        message = problem;
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    if ( !animation->SaveClip( written, problem ) )
    {
        message = problem;
        return TResult::STATUS_FAILED;
    }
    message = authoring.Describe();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::UndoClip( UInt32 steps, UInt32& done, CORE::CString& message )
{GUCEF_TRACE;

    done = 0;
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    if ( GUCEF_NULL == animation )
    {
        message = "The window has no animation";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    CClipAuthoring& authoring = animation->GetAuthoring();
    const bool agent = IsAgent();
    while ( done < steps && authoring.CanUndo() )
    {
        if ( agent && authoring.GetUndoAuthor() != m_author )
        {
            if ( 0 == done )
            {
                message = "The step on top is a change of " + authoring.GetUndoAuthor() + ", not of " + m_author;
                return TResult::STATUS_NOT_OWN_CHANGE;
            }
            break;
        }
        if ( !animation->UndoClip() )
            break;
        ++done;
    }
    if ( 0 == done && 0 < steps )
    {
        message = "Nothing to undo";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    message = authoring.Describe();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::RedoClip( UInt32 steps, UInt32& done, CORE::CString& message )
{GUCEF_TRACE;

    done = 0;
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchAnimation* animation = m_shell.GetAnimation();
    if ( GUCEF_NULL == animation )
    {
        message = "The window has no animation";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    CClipAuthoring& authoring = animation->GetAuthoring();
    const bool agent = IsAgent();
    while ( done < steps && authoring.CanRedo() )
    {
        if ( agent && authoring.GetRedoAuthor() != m_author )
        {
            if ( 0 == done )
            {
                message = "The step to redo is a change of " + authoring.GetRedoAuthor() + ", not of " + m_author;
                return TResult::STATUS_NOT_OWN_CHANGE;
            }
            break;
        }
        if ( !animation->RedoClip() )
            break;
        ++done;
    }
    if ( 0 == done && 0 < steps )
    {
        message = "Nothing to redo";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    message = authoring.Describe();
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::SChangeEntry::SChangeEntry( void )
    : servicePath()
    , assetPath()
    , assetId()
    , packId()
    , baseRevision( -1 )
    , entryKey()
    , kind()
    , tier()
    , targetId()
    , change()
    , sizeBytes( 0 )
    , state()
    , problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::ListChanges( TChangeEntryVector& entries, CORE::CString& message )
{GUCEF_TRACE;

    entries.clear();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    if ( GUCEF_NULL == changes )
    {
        message = "This workbench keeps no working copies";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    changes->ReadCopies();
    const TAssetWorkingCopyVector& copies = changes->GetCopies();
    for ( size_t i=0; i<copies.size(); ++i )
    {
        const CAssetWorkingCopy& copy = copies[ i ];
        SChangeEntry base;
        base.servicePath = copy.servicePath;
        base.assetPath = copy.assetPath;
        base.assetId = copy.assetId;
        base.packId = copy.packId;
        base.baseRevision = copy.baseRevision;
        base.state = copy.state;
        base.problem = copy.problem;
        CAssetWorkingCopy::TChangeVector changed;
        copy.GetChanges( changed );
        for ( size_t c=0; c<changed.size(); ++c )
        {
            SChangeEntry entry = base;
            entry.entryKey = changed[ c ].entryKey;
            entry.kind = changed[ c ].kind;
            entry.tier = changed[ c ].tier;
            entry.targetId = changed[ c ].targetId;
            entry.change = changed[ c ].change;
            entry.sizeBytes = changed[ c ].sizeBytes;
            entries.push_back( entry );
        }
        if ( changed.empty() )
            entries.push_back( base );
    }
    message = CORE::UInt32ToString( changes->GetChangeCount() ) + " changes in " + CORE::UInt32ToString( (UInt32) copies.size() ) + " assets";
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAutomation::FindChangedCopy( const CORE::CString& asset, CAssetWorkingCopy& copy, CORE::CString& message ) const
{GUCEF_TRACE;

    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    TWorkbenchChangeSetPtr changeSet = m_shell.GetChangeSet();
    if ( GUCEF_NULL == changes || changeSet.IsNULL() )
    {
        message = "This workbench keeps no working copies";
        return false;
    }
    TAssetWorkingCopyVector copies;
    changeSet->List( copies, false );
    UInt32 matches = 0;
    for ( size_t i=0; i<copies.size(); ++i )
    {
        const CAssetWorkingCopy& candidate = copies[ i ];
        if ( candidate.assetId == asset || candidate.servicePath == asset || "/" + candidate.servicePath == asset || candidate.assetPath == asset ||
             ASSETCONVERTER::CVfsPaths::NameOf( candidate.assetPath ) == asset )
        {
            copy = candidate;
            ++matches;
        }
    }
    if ( 1 == matches )
        return true;
    message = 0 == matches ? "There is no working copy of " + asset + ": changes list names those there are"
                           : asset + " names " + CORE::UInt32ToString( matches ) + " working copies: give its asset id or its path";
    return false;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::DiffChange( const CORE::CString& asset, const CORE::CString& entryKey, CORE::CString& diff, CORE::CString& message )
{GUCEF_TRACE;

    diff.Clear();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CAssetWorkingCopy copy;
    if ( !FindChangedCopy( asset, copy, message ) )
        return TResult::STATUS_NOT_FOUND;
    CAssetWorkingCopy::TChangeVector changed;
    copy.GetChanges( changed );
    CORE::CString key = entryKey;
    if ( key.IsNULLOrEmpty() && !changed.empty() )
        key = changed[ 0 ].entryKey;
    bool known = false;
    for ( size_t c=0; c<changed.size() && !known; ++c )
        known = changed[ c ].entryKey == key;
    if ( !known )
    {
        message = key.IsNULLOrEmpty() ? "The working copy of " + copy.assetPath + " has no change" : "The entry " + key + " of " + copy.assetPath + " has no change";
        return TResult::STATUS_NOT_FOUND;
    }
    TWorkbenchChangeSetPtr changeSet = m_shell.GetChangeSet();
    CORE::CDynamicBuffer base;
    CORE::CDynamicBuffer working;
    const bool hasBase = changeSet->GetEntryContent( copy.serviceKey, copy.servicePath, key, true, base );
    const bool hasWorking = changeSet->GetEntryContent( copy.serviceKey, copy.servicePath, key, false, working );
    diff = CChangesPanelForm::MakeDiffText( key, copy.baseRevision, hasBase, base, hasWorking, working );
    message = key;
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::DiscardChanges( const CORE::CString& asset, const CORE::CString::StringVector& entryKeys, CORE::CString::StringVector& discarded, CORE::CString& message )
{GUCEF_TRACE;

    discarded.clear();
    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CAssetWorkingCopy copy;
    if ( !FindChangedCopy( asset, copy, message ) )
        return TResult::STATUS_NOT_FOUND;
    if ( !m_shell.GetChangesController()->Discard( copy.servicePath, entryKeys, discarded, message ) )
        return TResult::STATUS_NOT_POSSIBLE;
    message = "Discarded " + CORE::UInt32ToString( (UInt32) discarded.size() ) + " changes of " + copy.assetPath;
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::PublishChanges( const CORE::CString& notes, const CORE::CString::StringVector& assets, bool apply, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    if ( GUCEF_NULL == changes )
    {
        message = "This workbench keeps no working copies";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    CWorkbenchChangeSet::SPublishRequest request;
    CWorkbenchChangesController::SetOwnerAuthor( request );
    request.notes = notes;
    request.apply = apply;
    for ( size_t a=0; a<assets.size(); ++a )
    {
        CAssetWorkingCopy copy;
        if ( !FindChangedCopy( assets[ a ], copy, message ) )
            return TResult::STATUS_NOT_FOUND;
        request.servicePaths.push_back( copy.servicePath );
    }
    if ( !changes->Publish( request, message ) )
        return TResult::STATUS_NOT_POSSIBLE;
    message = apply ? "The publication runs" : "The preview runs";
    return TResult::STATUS_STARTED;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetPublishState( bool& busy, CWorkbenchChangeSet::SPublishResult& result, bool& wasApply, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    if ( GUCEF_NULL == changes )
    {
        message = "This workbench keeps no working copies";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    busy = changes->IsPublishing();
    result = changes->GetLastPublication();
    wasApply = changes->WasLastApply();
    message = busy ? changes->GetProgress() : result.message;
    return changes->HasPublication() || busy ? TResult::STATUS_OK : TResult::STATUS_NOT_FOUND;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::RequestAssetHistory( const CORE::CString& assetId, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    if ( GUCEF_NULL == changes || !changes->RequestHistory( assetId ) )
    {
        message = assetId.IsNULLOrEmpty() ? CORE::CString( "Give the id of a store asset" ) : CORE::CString( "No asset store service is connected" );
        return TResult::STATUS_NOT_POSSIBLE;
    }
    message = "Reading the revisions of " + assetId;
    return TResult::STATUS_STARTED;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetAssetHistory( const CORE::CString& assetId, CORE::CDataNode& history, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    if ( GUCEF_NULL == changes )
    {
        message = "This workbench keeps no working copies";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    const CORE::CDataNode* read = changes->GetHistory( assetId );
    if ( GUCEF_NULL != read )
    {
        history = *read;
        return TResult::STATUS_OK;
    }
    message = changes->GetHistoryProblem( assetId );
    if ( !message.IsNULLOrEmpty() )
        return TResult::STATUS_FAILED;
    message = "The revisions of " + assetId + " are being read";
    return TResult::STATUS_NOT_POSSIBLE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::MakeRevisionCurrent( const CORE::CString& assetId, Int64 revision, const CORE::CString& notes, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    if ( GUCEF_NULL == changes )
    {
        message = "This workbench keeps no working copies";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    if ( revision < 0 )
    {
        message = "A revision is 0 or more";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    if ( !changes->MakeCurrent( assetId, revision, notes, message ) )
        return TResult::STATUS_NOT_POSSIBLE;
    message = "Making revision " + CORE::Int64ToString( revision ) + " of " + assetId + " current again";
    return TResult::STATUS_STARTED;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetMakeCurrentState( bool& busy, CWorkbenchChangeSet::SPackPublication& outcome, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    if ( GUCEF_NULL == changes )
    {
        message = "This workbench keeps no working copies";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    busy = changes->IsMakingCurrent();
    outcome = changes->GetMakeCurrentOutcome();
    message = outcome.message;
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::CompareRevision( const CORE::CString& assetId, Int64 revision, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    TWorkbenchChangeSetPtr changeSet = m_shell.GetChangeSet();
    if ( GUCEF_NULL == changes || changeSet.IsNULL() || !changeSet->IsOpen() )
    {
        message = "This workbench keeps no working copies";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    if ( revision < 0 || assetId.IsNULLOrEmpty() )
    {
        message = "Give the id of a store asset and a revision of 0 or more";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    const CORE::CString folder = CAssetHistoryForm::MakeComparisonFolder( changeSet->GetStore().GetRootVfsPath() + "/.revisions", assetId );
    if ( !changes->CompareWithCurrent( assetId, revision, folder, message ) )
        return TResult::STATUS_NOT_POSSIBLE;
    message = "Comparing revision " + CORE::Int64ToString( revision ) + " of " + assetId + " with the current revision";
    return TResult::STATUS_STARTED;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetComparison( bool& busy, CORE::CString& text, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    if ( GUCEF_NULL == changes )
    {
        message = "This workbench keeps no working copies";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    busy = changes->IsComparing();
    const CWorkbenchChangesController::SRevisionComparison& comparison = changes->GetComparison();
    if ( busy || comparison.assetId.IsNULLOrEmpty() )
    {
        text.Clear();
        message = busy ? CORE::CString( "The revisions are being fetched" ) : CORE::CString( "No comparison was made" );
        return busy ? TResult::STATUS_OK : TResult::STATUS_NOT_FOUND;
    }
    text = CAssetHistoryForm::DescribeComparison( comparison );
    message = comparison.problem;
    return comparison.problem.IsNULLOrEmpty() ? TResult::STATUS_OK : TResult::STATUS_FAILED;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::EditFromRevision( const CORE::CString& assetId, Int64 revision, bool replacePending, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    TWorkbenchChangeSetPtr changeSet = m_shell.GetChangeSet();
    if ( GUCEF_NULL == changes || changeSet.IsNULL() || !changeSet->IsOpen() )
    {
        message = "This workbench keeps no working copies";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    if ( revision < 0 || assetId.IsNULLOrEmpty() )
    {
        message = "Give the id of a store asset and a revision of 0 or more";
        return TResult::STATUS_INVALID_ARGUMENT;
    }
    // the place of the working copy: of the copy the asset has, else of the asset of the History tab, else asked from the service
    CORE::CString servicePath, assetPath;
    CAssetHistoryForm* history = m_shell.GetHistoryForm();
    CAssetWorkingCopy copy;
    const bool hasCopy = changeSet->FindCopyOfAsset( assetId, copy );
    if ( hasCopy )
    {
        servicePath = copy.servicePath;
        assetPath = copy.assetPath;
    }
    else
    if ( GUCEF_NULL == history || history->GetAssetId() != assetId || !history->GetEditPlace( servicePath, assetPath ) )
    {
        servicePath.Clear();
        assetPath.Clear();
    }
    const UInt32 pending = hasCopy ? changeSet->CountChanges( copy.serviceKey, copy.servicePath ) : 0;
    if ( pending > 0 && !replacePending )
    {
        message = "The working copy of " + assetId + " has " + CORE::UInt32ToString( pending ) + ( 1 == pending ? " change that is" : " changes that are" ) +
                  " not published; editing from revision " + CORE::Int64ToString( revision ) + " replaces " + ( 1 == pending ? "it" : "them" ) +
                  ". Repeat with yes to go ahead";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    if ( !changes->EditFromRevision( servicePath, assetPath, assetId, revision, message, replacePending ) )
        return TResult::STATUS_NOT_POSSIBLE;
    message = "Putting the files of revision " + CORE::Int64ToString( revision ) + " of " + assetId + " into its working copy";
    return TResult::STATUS_STARTED;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomation::TStatus
CWorkbenchAutomation::GetEditFromRevisionState( bool& busy, bool& succeeded, Int64& baseRevision, CORE::CString& message )
{GUCEF_TRACE;

    if ( RefuseOffMainThread( message ) )
        return TResult::STATUS_WRONG_THREAD;
    CWorkbenchChangesController* changes = m_shell.GetChangesController();
    if ( GUCEF_NULL == changes )
    {
        message = "This workbench keeps no working copies";
        return TResult::STATUS_NOT_POSSIBLE;
    }
    const CWorkbenchChangesController::SEditOutcome& outcome = changes->GetEditOutcome();
    busy = changes->IsStartingEdit();
    succeeded = outcome.succeeded;
    baseRevision = outcome.baseRevision;
    message = outcome.problem;
    return TResult::STATUS_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
