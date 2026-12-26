/*
 *  AssetWorkbenchLib: the MCP tools of the session of the workbench: open asset, mode, selection, pictures of the view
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

#include <string.h>
#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFILESET_H
#include "gucefASSETSTORE_CAssetFileSet.h"
#define GUCEF_ASSETSTORE_CASSETFILESET_H
#endif /* GUCEF_ASSETSTORE_CASSETFILESET_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEINFO_H
#include "gucefASSETSTORE_CAssetServiceInfo.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEINFO_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEINFO_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#include "AssetWorkbenchLib_CWorkbenchReduction.h"
#define ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHREDUCTION_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#include "AssetWorkbenchLib_CWorkbenchAnimation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#include "AssetWorkbenchLib_CWorkbenchAutomation.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H
#include "AssetWorkbenchLib_CIWorkbenchSessionHost.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#include "AssetWorkbenchLib_CWorkbenchToolCatalogue.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCATALOGUE_H ? */

#ifndef GUCEF_GUI_CTIMELINEFORM_H
#include "gucefGUI_CTimelineForm.h"
#define GUCEF_GUI_CTIMELINEFORM_H
#endif /* GUCEF_GUI_CTIMELINEFORM_H ? */

#ifndef ASSETCONVERTERLIB_CRIGQUALITYANALYZER_H
#include "AssetConverterLib_CRigQualityAnalyzer.h"
#define ASSETCONVERTERLIB_CRIGQUALITYANALYZER_H
#endif /* ASSETCONVERTERLIB_CRIGQUALITYANALYZER_H ? */

#ifndef ASSETWORKBENCHLIB_CJOINTEDITTOOL_H
#include "AssetWorkbenchLib_CJointEditTool.h"
#define ASSETWORKBENCHLIB_CJOINTEDITTOOL_H
#endif /* ASSETWORKBENCHLIB_CJOINTEDITTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#include "AssetWorkbenchLib_CRigEditSession.h"
#define ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSION_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H
#include "AssetWorkbenchLib_CRigEditOperations.h"
#define ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITOPERATIONS_H ? */

#ifndef ASSETWORKBENCHLIB_CSKELETONOVERLAY_H
#include "AssetWorkbenchLib_CSkeletonOverlay.h"
#define ASSETWORKBENCHLIB_CSKELETONOVERLAY_H
#endif /* ASSETWORKBENCHLIB_CSKELETONOVERLAY_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#include "AssetWorkbenchLib_CWorkbenchSessionTool.h"

#ifndef ASSETWORKBENCHLIB_CTEXTUREVIEW_H
#include "AssetWorkbenchLib_CTextureView.h"
#define ASSETWORKBENCHLIB_CTEXTUREVIEW_H
#endif /* ASSETWORKBENCHLIB_CTEXTUREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#define ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H ? */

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

/** The bounds of the points added */
class CBoundsCollector
{
    public:

    CBoundsCollector( void ) : m_empty( true )
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            m_minimum[ i ] = 0.0f;
            m_maximum[ i ] = 0.0f;
        }
    }

    void Add( Float32 x, Float32 y, Float32 z )
    {
        const Float32 point[ 3 ] = { x, y, z };
        for ( UInt32 i=0; i<3; ++i )
        {
            if ( m_empty || point[ i ] < m_minimum[ i ] ) m_minimum[ i ] = point[ i ];
            if ( m_empty || point[ i ] > m_maximum[ i ] ) m_maximum[ i ] = point[ i ];
        }
        m_empty = false;
    }

    bool IsEmpty( void ) const { return m_empty; }

    /** The bounds, every side at least 'least' long */
    void Widen( Float32 least, COrbitController::SVector3& minimum, COrbitController::SVector3& maximum ) const
    {
        Float32 low[ 3 ], high[ 3 ];
        for ( UInt32 i=0; i<3; ++i )
        {
            const Float32 missing = least - ( m_maximum[ i ] - m_minimum[ i ] );
            low[ i ] = missing > 0.0f ? m_minimum[ i ] - missing * 0.5f : m_minimum[ i ];
            high[ i ] = missing > 0.0f ? m_maximum[ i ] + missing * 0.5f : m_maximum[ i ];
        }
        minimum = COrbitController::SVector3( low[ 0 ], low[ 1 ], low[ 2 ] );
        maximum = COrbitController::SVector3( high[ 0 ], high[ 1 ], high[ 2 ] );
    }

    private:

    Float32 m_minimum[ 3 ];
    Float32 m_maximum[ 3 ];
    bool m_empty;
};

void
AddPoint( CORE::CDataNode& object, const char* name, const COrbitController::SVector3& point )
{
    CORE::CDataNode* list = object.AddChild( name, GUCEF_DATATYPE_ARRAY );
    const Float32 values[ 3 ] = { point.x, point.y, point.z };
    for ( UInt32 i=0; i<3; ++i )
        list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT64 )->SetValue( CORE::CVariant( floor( (Float64) values[ i ] * 10000.0 + 0.5 ) / 10000.0 ) );
}

/**
 *  The two counts of a skeleton, which differ: skeletonNodeCount counts every node of the skeleton the view shows (an
 *  armature node above the joints included), boneCount the joints of the skin as rig_inspect counts them, known once
 *  a rig edit runs
 */
void
AddSkeletonCounts( const CWorkbenchAutomation::SSessionInfo& info, CORE::CDataNode& node )
{
    node.SetAttribute( "skeletonNodeCount", info.jointCount );
    if ( info.boneCount < 0 )
        CWorkbenchTool::SetNull( node, "boneCount" );
    else
        node.SetAttribute( "boneCount", info.boneCount );
}

/** The pages of the assets of a pack that are searched for a path at most */
const UInt32 MaxAssetPages = 400;

/** The asset of a pack with a path in the pack; false with the error. Asks the service: not on the thread of the views */
bool
FindAssetOfPath( ASSETSTORE::CIAssetStoreService& service, const CORE::CString& packId, const CORE::CString& assetPath,
                 CORE::CString& assetId, CORE::CString& code, CORE::CString& problem )
{
    const CORE::CString wanted = assetPath.ReplaceChar( '\\', '/' );
    // the record of an asset may name the area of the originals before the path in the pack
    const CORE::CString inArea = ASSETSTORE::CPackStorageLayout::OriginalArea + "/" + wanted;
    CORE::CString token;
    for ( UInt32 page=0; page<MaxAssetPages; ++page )
    {
        ASSETSTORE::CAssetRecordPage assets;
        const ASSETSTORE::TAssetStoreStatus status = service.GetAssets( packId, token, ASSETSTORE::CIAssetStoreService::MaxPageEntries, assets );
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
        {
            code = ASSETSTORE::CAssetToolContext::GetErrorCodeOfStatus( status );
            problem = "The assets of the pack " + packId + " cannot be listed: " + CORE::CString( ASSETSTORE::AssetStoreStatusToString( status ) );
            return false;
        }
        for ( size_t a=0; a<assets.entries.size(); ++a )
        {
            const CORE::CString path = assets.entries[ a ].m_originalPath.ReplaceChar( '\\', '/' );
            if ( path != wanted && path != inArea )
                continue;
            assetId = assets.entries[ a ].m_assetId;
            return true;
        }
        token = assets.nextPageToken;
        if ( token.IsNULLOrEmpty() )
            break;
    }
    code = "not-found";
    problem = "The pack " + packId + " has no asset " + assetPath;
    return false;
}

CORE::CString
TrimPath( const CORE::CString& path )
{
    return ( !path.IsNULLOrEmpty() && '/' == path.C_String()[ 0 ] ) ? CORE::CString( path.C_String() + 1 ) : path;
}

void
AddStrings( CORE::CDataNode& object, const char* name, const CORE::CString::StringVector& values, UInt32 maxItems )
{
    CORE::CDataNode* list = object.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size() && i<maxItems; ++i )
        list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( values[ i ] ) );
}

/** The display of the model view as it was, put back when the scope ends */
class CDisplayScope
{
    public:

    explicit CDisplayScope( CModelView& view )
        : m_view( view )
        , m_mode( view.GetDisplayMode() )
        , m_skeleton( view.IsSkeletonVisible() )
        , m_heatBones( view.GetHeatBones() )
        , m_names( view.GetSkeletonOverlay().GetNamesMode() )
    {
    }

    ~CDisplayScope()
    {
        m_view.SetHeatBones( m_heatBones );
        m_view.SetDisplayMode( m_mode );
        m_view.GetSkeletonOverlay().SetNamesMode( m_names );
        m_view.SetSkeletonVisible( m_skeleton );
    }

    private:

    CDisplayScope( const CDisplayScope& src );
    CDisplayScope& operator=( const CDisplayScope& src );

    CModelView& m_view;
    CModelView::EDisplayMode m_mode;
    bool m_skeleton;
    CORE::CString::StringVector m_heatBones;
    CSkeletonOverlay::ENamesMode m_names;
};

/** The highlights of the skin weight display, cleared and hidden when the scope ends */
class CHighlightScope
{
    public:

    explicit CHighlightScope( CIStageSkinWeightDisplay& display )
        : m_display( display )
    {
    }

    ~CHighlightScope()
    {
        m_display.ClearHighlights();
        m_display.SetHighlightsShown( false );
        m_display.Flush();
    }

    private:

    CHighlightScope( const CHighlightScope& src );
    CHighlightScope& operator=( const CHighlightScope& src );

    CIStageSkinWeightDisplay& m_display;
};

/** The clip and time the model shows, and whether the time line plays, put back when the scope ends; inactive it keeps nothing */
class CShownClipScope
{
    public:

    CShownClipScope( CWorkbenchAutomation& automation, bool active )
        : m_automation( automation )
        , m_id()
        , m_seconds( 0.0f )
        , m_kept( false )
        , m_playing( false )
    {
        CORE::CString message;
        m_kept = active && TResult::STATUS_OK == automation.GetShownClip( m_id, m_seconds, message );
        const GUI::CTimelineForm* timeline = automation.GetShell().GetTimeline();
        m_playing = m_kept && GUCEF_NULL != timeline && timeline->IsPlaying();
    }

    ~CShownClipScope()
    {
        if ( !m_kept )
            return;
        CORE::CString message;
        m_automation.ShowClip( m_id, m_seconds, message );
        GUI::CTimelineForm* timeline = m_automation.GetShell().GetTimeline();
        if ( m_playing && GUCEF_NULL != timeline )
            timeline->Play();
    }

    private:

    CShownClipScope( const CShownClipScope& src );
    CShownClipScope& operator=( const CShownClipScope& src );

    CWorkbenchAutomation& m_automation;
    CORE::CString m_id;
    Float32 m_seconds;
    bool m_kept;
    bool m_playing;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchSessionTool::CWorkbenchSessionTool( const CWorkbenchToolRuntimePtr& runtime, const CORE::CString& name )
    : CWorkbenchTool( runtime, name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionTool::~CWorkbenchSessionTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionTool::MakesPictures( void ) const
{GUCEF_TRACE;

    return "view_capture" == m_name;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionTool::RunsAsJob( const CORE::CDataNode& arguments ) const
{GUCEF_TRACE;

    return "asset_open" == m_name || "mesh_reduce" == m_name;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionTool::Validate( const CORE::CDataNode& arguments, CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( "asset_open" == m_name )
    {
        const bool byId = HasArgument( arguments, "storeAssetId" );
        const bool byPack = HasArgument( arguments, "storePackId" );
        const bool byPath = HasArgument( arguments, "assetPath" );
        if ( byId == ( byPack || byPath ) || byPack != byPath )
        {
            problem = "Give storeAssetId, or storePackId with assetPath";
            return false;
        }
    }
    if ( "mesh_reduce" == m_name && HasArgument( arguments, "triangles" ) && HasArgument( arguments, "ratio" ) )
    {
        problem = "Give triangles or ratio, not both";
        return false;
    }
    if ( "mesh_reduce" == m_name && HasArgument( arguments, "foliage" ) && !HasArgument( arguments, "triangles" ) && !HasArgument( arguments, "ratio" ) && !HasArgument( arguments, "maxDeviation" ) )
    {
        problem = "foliage needs triangles, ratio or maxDeviation";
        return false;
    }
    if ( "view_capture" == m_name && HasArgument( arguments, "views" ) && HasArgument( arguments, "orbit" ) )
    {
        problem = "Give views or orbit, not both";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionTool::Prepare( const CORE::CDataNode& arguments, SCall& call, CORE::CString& code, CORE::CString& problem )
{GUCEF_TRACE;

    if ( "asset_open" != m_name )
        return true;
    ASSETSTORE::TAssetStoreServicePtr service = m_context.GetServicePtr();
    if ( service.IsNULL() )
    {
        code = "backend-unavailable";
        problem = "No asset store service is connected";
        return false;
    }
    if ( !service->IsInProcess() )
    {
        // the service gives a device with the machine role alone no file at all: said before anything is fetched
        ASSETSTORE::CAssetServiceInfo info;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == service->GetServiceInfo( info ) && info.roles.count( "mcp" ) > 0 && info.roles.count( "owner" ) == 0 )
        {
            code = "not-enabled";
            problem = "This workbench is paired with the machine role only, and the store gives such a device no files: the owner pairs it with the roles owner,mcp";
            return false;
        }
    }
    CWorkbenchStoreAssetOpen::SRequest request;
    request.assetId = GetStringArgument( arguments, "storeAssetId" );
    if ( request.assetId.IsNULLOrEmpty() &&
         !FindAssetOfPath( *service, GetStringArgument( arguments, "storePackId" ), GetStringArgument( arguments, "assetPath" ), request.assetId, code, problem ) )
        return false;
    request.sourceStage = "source" == GetStringArgument( arguments, "stage" );
    request.cookedStage = "cooked" == GetStringArgument( arguments, "stage" );
    request.convertIfNeeded = GetBoolArgument( arguments, "convertIfNeeded", true );
    request.caller = "mcp:" + call.clientName;
    const ASSETSTORE::TAssetStoreStatus status = service->GetAssetFileSet( request.assetId, request.files );
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
    {
        code = ASSETSTORE::CAssetToolContext::GetErrorCodeOfStatus( status );
        problem = "The asset " + request.assetId + " cannot be opened: " + ( request.files.mainMessage.IsNULLOrEmpty() ? CORE::CString( ASSETSTORE::AssetStoreStatusToString( status ) ) : request.files.mainMessage );
        return false;
    }
    if ( service->IsInProcess() )
    {
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == request.files.mainStatus && !vfs.FileExists( request.files.mainVfsPath ) )
            request.files.mainStatus = ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == request.files.convertedStatus && !vfs.FileExists( request.files.convertedVfsPath ) )
            request.files.convertedStatus = ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND;
    }
    GUCEF::vector< CWorkbenchStoreAssetOpen::SCandidate > cookedFiles;
    if ( request.cookedStage && !request.NeedsConversion() && !request.GetCandidates( cookedFiles ) )
    {
        code = "not-found";
        problem = "The asset " + request.assetId + " has no cooked file" +
                  ( request.files.convertedMessage.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + request.files.convertedMessage );
        return false;
    }
    if ( !request.CanOpen() )
    {
        code = "not-found";
        problem = "The files of the asset " + request.assetId + " are not there: " + request.files.mainMessage;
        return false;
    }

    // the revision the files are read at: asked before they are, so a publication meanwhile is a conflict, never overwritten
    ASSETSTORE::CAssetServiceDocument revisions;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK == service->GetAssetRevisions( request.assetId, 0, 1, revisions ) )
        request.revision = revisions.document.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( -1, true );
    // a working copy without changes follows the current revision, not what it was published as; one of another asset record
    // at the same path, from a pack that was taken in again, holds nothing and goes
    TWorkbenchChangeSetPtr changeSet = m_runtime->GetChangeSet();
    if ( !changeSet.IsNULL() && changeSet->IsOpen() && !request.files.mainVfsPath.IsNULLOrEmpty() )
    {
        const CORE::CString serviceKey = changeSet->GetServiceKey();
        const CORE::CString servicePath = CAssetMounter::NormalizePath( request.files.mainVfsPath );
        CAssetWorkingCopy copy;
        CORE::CString why;
        if ( changeSet->GetCopy( serviceKey, servicePath, copy ) && CAssetWorkingCopy::StateEditing == copy.state && !copy.HasChanges() )
        {
            if ( !copy.assetId.IsNULLOrEmpty() && copy.assetId != request.assetId )
            {
                CORE::CString::StringVector discarded;
                if ( !changeSet->Discard( serviceKey, servicePath, CORE::CString::StringVector(), discarded, why ) )
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchSessionTool: The working copy of the former asset " << copy.assetId << " at " << servicePath << " cannot be taken away: " << why );
            }
            else
            if ( request.revision >= 0 && copy.baseRevision >= 0 && copy.baseRevision != request.revision && !changeSet->Rebase( *service, serviceKey, servicePath, why ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchSessionTool: The working copy of " << servicePath << " cannot take revision " << request.revision << " yet: " << why );
            }
        }
    }
    CORE::CDataNode* open = call.state.AddChild( "open", GUCEF_DATATYPE_OBJECT );
    request.Save( *open );
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchSessionTool::Run( CWorkbenchAutomation& automation                          ,
                            const CORE::CDataNode& arguments                          ,
                            SCall& call                                               ,
                            bool lastTurn                                             ,
                            COM::CMcpToolResult& result                               ,
                            ASSETSTORE::CAssetToolContext::TContentTagVector& tags    )
{GUCEF_TRACE;

    if ( "session_info" == m_name )
        return RunSessionInfo( automation, arguments, call, result );
    if ( "asset_open" == m_name )
        return RunAssetOpen( automation, arguments, call, lastTurn, result );
    if ( "mesh_reduce" == m_name )
        return RunMeshReduce( automation, arguments, call, lastTurn, result );
    if ( "selection_get" == m_name )
        return RunSelection( automation, arguments, false, result );
    if ( "selection_set" == m_name )
        return RunSelection( automation, arguments, true, result );
    if ( "view_capture" == m_name )
        return RunViewCapture( automation, arguments, call, result, tags );
    if ( "mode_set" == m_name )
    {
        CORE::CString message;
        const TResult::EStatus status = automation.SetMode( GetStringArgument( arguments, "mode" ), message );
        if ( TResult::STATUS_OK != status )
        {
            SetAutomationError( result, status, message );
            return STEP_DONE;
        }
        CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        AddSnapshot( automation, document );
        SetStructured( result, document );
        return STEP_DONE;
    }
    SetToolError( result, "failed", "The tool " + m_name + " is not a session tool", false );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchSessionTool::RunSessionInfo( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CWorkbenchAutomation::SSessionInfo info;
    CORE::CString message;
    automation.GetSessionInfo( info, message );
    const bool brief = "brief" == GetDetail( arguments );
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    AddSnapshot( automation, document );
    const CWorkbenchToolRuntime::SSettings& settings = m_runtime->GetSettings();
    document.SetAttribute( "host", settings.host );
    document.SetAttribute( "profile", m_context.GetExposure().m_profile );
    CORE::CString::StringVector groups;
    groups.push_back( "read" );
    if ( m_runtime->IsGroupInForce( CWorkbenchToolCatalogue::GroupSession ) )
        groups.push_back( CWorkbenchToolCatalogue::GroupSession );
    if ( m_runtime->IsGroupInForce( CWorkbenchToolCatalogue::GroupRig ) )
        groups.push_back( CWorkbenchToolCatalogue::GroupRig );
    if ( m_runtime->IsGroupInForce( CWorkbenchToolCatalogue::GroupAnim ) )
        groups.push_back( CWorkbenchToolCatalogue::GroupAnim );
    if ( m_runtime->IsGroupInForce( CWorkbenchToolCatalogue::GroupPublish ) )
        groups.push_back( CWorkbenchToolCatalogue::GroupPublish );
    // the groups of the asset tools beside the session's
    const CORE::CString* const storeGroups[ 4 ] = { &ASSETSTORE::CAssetToolsExposure::GroupStore, &ASSETSTORE::CAssetToolsExposure::GroupCatalog,
                                                    &ASSETSTORE::CAssetToolsExposure::GroupConvert, &ASSETSTORE::CAssetToolsExposure::GroupAuthor };
    for ( UInt32 i=0; i<4; ++i )
        if ( m_runtime->IsGroupInForce( *storeGroups[ i ] ) )
            groups.push_back( *storeGroups[ i ] );
    AddStrings( document, "groups", groups, 12 );
    CORE::CDataNode* store = document.AddChild( "store", GUCEF_DATATYPE_OBJECT );
    const ASSETSTORE::TAssetStoreServicePtr& service = m_context.GetServicePtr();
    store->SetAttribute( "connected", !service.IsNULL() );
    store->SetAttribute( "inProcess", !service.IsNULL() && service->IsInProcess() );
    CORE::CDataNode* seat = document.AddChild( "seat", GUCEF_DATATYPE_OBJECT );
    UInt64 seatChannel = 0;
    CORE::CString holder;
    const bool seated = m_runtime->HasSeat( seatChannel, holder );
    SetTextOrNull( *seat, "holder", seated ? holder : CORE::CString::Empty );
    seat->SetAttribute( "mine", seated && seatChannel == call.seatId );
    CORE::CDataNode* asset = document.AddChild( "asset", GUCEF_DATATYPE_OBJECT );
    asset->SetAttribute( "open", !info.openAsset.IsNULLOrEmpty() );
    asset->SetAttribute( "busy", info.busy );
    asset->SetAttribute( "hasSkeleton", info.hasSkeleton );
    AddSkeletonCounts( info, *asset );
    CORE::CDataNode* rig = document.AddChild( "rigEdit", GUCEF_DATATYPE_OBJECT );
    rig->SetAttribute( "active", info.rig.active );
    rig->SetAttribute( "loading", info.rig.loading );
    rig->SetAttribute( "mode", CRigEditSession::GetModeName( info.rig.mode ) );
    rig->SetAttribute( "steps", info.rig.appliedCount );
    rig->SetAttribute( "canUndo", info.rig.canUndo );
    rig->SetAttribute( "canRedo", info.rig.canRedo );
    SetTextOrNull( *rig, "undoAuthor", info.rig.undoAuthor );
    document.SetAttribute( "selectedJoints", (UInt32) info.selectedJoints.size() );
    CIWorkbenchSessionHost* host = m_runtime->GetSessionHost();
    if ( GUCEF_NULL != host )
        host->DescribeSession( document );
    if ( !brief )
        AddStrings( document, "modes", info.modes, 16 );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchSessionTool::BeginAssetOpen( CWorkbenchAutomation& automation, SCall& call, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CWorkbenchShell& shell = automation.GetShell();
    CWorkbenchStoreAssetOpen::SRequest request;
    const CORE::CDataNode* state = call.state.FindChild( "open" );
    if ( GUCEF_NULL == state || !request.Load( *state ) )
    {
        SetToolError( result, "failed", "The call lost what it asked for", false );
        return STEP_DONE;
    }
    TWorkbenchStoreAssetOpenPtr opener( GUCEF_NEW CWorkbenchStoreAssetOpen( request, m_context.GetServicePtr() ) );
    // another asset would drop the edits that are not saved: the workbench asks a person about them, which is no answer for a caller
    const CORE::CString expected = opener->GetExpectedPath( shell );
    const bool same = !expected.IsNULLOrEmpty() && TrimPath( shell.GetShownPath() ) == TrimPath( expected );
    if ( !same && shell.GetRigEditSession().IsModified() )
    {
        SetToolError( result, "not-possible", "The open asset has rig edits that are not saved: rig_save keeps them, rig_undo takes them back", true );
        return STEP_DONE;
    }
    if ( !same && GUCEF_NULL != shell.GetAnimation() && shell.GetAnimation()->IsClipModified() )
    {
        SetToolError( result, "not-possible", "The draft clip of the open asset is not saved: clip_save keeps it, clip_edit undo takes its edits back", true );
        return STEP_DONE;
    }
    // nothing counts as the open asset while the views change; what was open is put back when they are not touched
    const CWorkbenchToolRuntime::SOpenAsset previous = m_runtime->GetOpenAsset();
    call.state.SetAttribute( "previousPath", previous.vfsPath );
    call.state.SetAttribute( "previousAssetId", previous.storeAssetId );
    call.state.SetAttribute( "previousPackId", previous.storePackId );
    call.state.SetAttribute( "previousStage", previous.stage );
    m_runtime->SetOpenAsset( CWorkbenchToolRuntime::SOpenAsset() );
    const CORE::CString openId = ASSETSTORE::CAssetToolContext::MakeHandle();
    call.state.SetAttribute( "openId", openId );
    m_runtime->SetStoreAssetOpen( openId, opener );
    return STEP_WAIT;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionTool::RestoreOpenAsset( CWorkbenchAutomation& automation, const SCall& call )
{GUCEF_TRACE;

    CWorkbenchToolRuntime::SOpenAsset previous;
    previous.vfsPath = call.state.GetAttributeValue( "previousPath" ).AsString( CORE::CString::Empty, true );
    if ( previous.vfsPath.IsNULLOrEmpty() || TrimPath( automation.GetShell().GetShownPath() ) != TrimPath( previous.vfsPath ) )
        return;
    previous.storeAssetId = call.state.GetAttributeValue( "previousAssetId" ).AsString( CORE::CString::Empty, true );
    previous.storePackId = call.state.GetAttributeValue( "previousPackId" ).AsString( CORE::CString::Empty, true );
    previous.stage = call.state.GetAttributeValue( "previousStage" ).AsString( CORE::CString::Empty, true );
    m_runtime->SetOpenAsset( previous );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionTool::CancelRun( CWorkbenchAutomation& automation, SCall& call )
{GUCEF_TRACE;

    if ( "mesh_reduce" == m_name && GUCEF_NULL != automation.GetShell().GetReduction() )
        automation.GetShell().GetReduction()->CancelWork();
    if ( "asset_open" != m_name )
        return;
    TWorkbenchStoreAssetOpenPtr opener = m_runtime->GetStoreAssetOpen( call.state.GetAttributeValue( "openId" ).AsString( CORE::CString::Empty, true ) );
    if ( opener.IsNULL() )
        return;
    opener->Cancel( automation.GetShell() );
    if ( !opener->HasTouchedViews() )
        RestoreOpenAsset( automation, call );
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchSessionTool::RunAssetOpen( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, bool lastTurn, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CWorkbenchShell& shell = automation.GetShell();
    if ( call.state.GetAttributeValue( "openId" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty() )
    {
        if ( STEP_DONE == BeginAssetOpen( automation, call, result ) )
            return STEP_DONE;
    }
    TWorkbenchStoreAssetOpenPtr opener = m_runtime->GetStoreAssetOpen( call.state.GetAttributeValue( "openId" ).AsString( CORE::CString::Empty, true ) );
    if ( opener.IsNULL() )
    {
        SetToolError( result, "change-conflict", "Another asset_open took the place of this one", true );
        return STEP_DONE;
    }

    const CWorkbenchStoreAssetOpen::EState state = opener->Update( shell, automation );
    if ( CWorkbenchStoreAssetOpen::STATE_RUNNING == state )
    {
        SetProgress( call, 0, 1, opener->GetProgressNote() );
        if ( !lastTurn )
            return STEP_WAIT;
        const CORE::CString note = opener->GetProgressNote();
        CancelRun( automation, call );
        SetToolError( result, "busy", "The asset was not open in time (" + note + "): call again with a longer waitMs", true );
        return STEP_DONE;
    }
    if ( CWorkbenchStoreAssetOpen::STATE_FAILED == state )
    {
        if ( !opener->HasTouchedViews() )
            RestoreOpenAsset( automation, call );
        CORE::CString problem = opener->GetProblem();
        if ( opener->HasConverted() && "failed" == opener->GetConversionState() )
            problem += " (the conversion failed: " + opener->GetConversionMessage() + ")";
        SetToolError( result, opener->GetErrorCode(), problem, "backend-unavailable" == opener->GetErrorCode() || "change-conflict" == opener->GetErrorCode() );
        return STEP_DONE;
    }

    CORE::CString message;
    if ( !call.state.GetAttributeValue( "opened" ).AsBool( false ) )
    {
        call.state.SetAttribute( "opened", true );
        CWorkbenchToolRuntime::SOpenAsset open;
        open.vfsPath = opener->GetOpenedPath();
        open.storeAssetId = opener->GetRequest().assetId;
        open.storePackId = opener->GetRequest().files.packId;
        open.stage = opener->GetStage();
        m_runtime->SetOpenAsset( open );
        shell.NoteOpenedRevision( opener->GetRequest().revision );
        shell.RevealShownAsset();
    }
    else
    if ( TrimPath( shell.GetShownPath() ) != TrimPath( opener->GetOpenedPath() ) )
    {
        SetToolError( result, "change-conflict", "Another asset was opened while the asset was loading; call again", true );
        return STEP_DONE;
    }
    const bool loading = shell.IsBusy();
    SetProgress( call, loading ? 0 : 1, 1, loading ? CORE::CString( "loading" ) : CORE::CString::Empty );
    if ( loading && !lastTurn )
        return STEP_WAIT;
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    const CORE::CString mode = GetStringArgument( arguments, "mode" );
    if ( !loading && !mode.IsNULLOrEmpty() && TResult::STATUS_OK != automation.SetMode( mode, message ) )
        document.SetAttribute( "modeProblem", message );
    const CORE::CString showInTarget = GetStringArgument( arguments, "showInTarget" );
    if ( !loading && !showInTarget.IsNULLOrEmpty() && !call.state.GetAttributeValue( "targetShown" ).AsBool( false ) )
    {
        // once: the call comes back while the asset loads, and the window is made at the turn that finds it loaded
        call.state.SetAttribute( "targetShown", true );
        const bool shown = TResult::STATUS_OK == automation.ShowInTarget( showInTarget, shell.GetShownPath(), message );
        document.SetAttribute( "targetWindow", shown );
        if ( !shown )
            document.SetAttribute( "targetProblem", message );
    }
    CWorkbenchAutomation::SSessionInfo info;
    automation.GetSessionInfo( info, message );
    document.SetAttribute( "loading", loading );
    document.SetAttribute( "hasSkeleton", info.hasSkeleton );
    AddSkeletonCounts( info, document );
    if ( opener->HasConverted() )
    {
        CORE::CDataNode* conversion = document.AddChild( "conversion", GUCEF_DATATYPE_OBJECT );
        SetTextOrNull( *conversion, "serviceJobId", opener->GetConversionJobId() );
        conversion->SetAttribute( "state", opener->GetConversionState() );
        SetTextOrNull( *conversion, "message", opener->GetConversionMessage() );
    }
    AddSnapshot( automation, document );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchSessionTool::RunMeshReduce( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, bool lastTurn, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CWorkbenchShell& shell = automation.GetShell();
    CWorkbenchReduction* reduction = shell.GetReduction();
    if ( GUCEF_NULL == reduction )
    {
        SetToolError( result, "failed", "The workbench has no 3D view yet", true );
        return STEP_DONE;
    }
    // the steps: "" nothing began, "reducing", "saving"
    CORE::CString step = call.state.GetAttributeValue( "step" ).AsString( CORE::CString::Empty, true );
    CORE::CString problem;
    if ( step.IsNULLOrEmpty() )
    {
        const bool reduces = HasArgument( arguments, "triangles" ) || HasArgument( arguments, "ratio" ) || HasArgument( arguments, "maxDeviation" );
        if ( reduces )
        {
            CORE::CDataNode settings;
            const CORE::CString target = HasArgument( arguments, "triangles" ) ? CORE::UInt32ToString( (UInt32) GetFloat64Argument( arguments, "triangles", 0.0 ) ) :
                                         ( HasArgument( arguments, "ratio" ) ? CORE::DoubleToString( GetFloat64Argument( arguments, "ratio", 0.0 ) ) : CORE::CString::Empty );
            const CORE::CString deviation = HasArgument( arguments, "maxDeviation" ) ? CORE::DoubleToString( GetFloat64Argument( arguments, "maxDeviation", 0.0 ) ) : CORE::CString::Empty;
            if ( !CWorkbenchReduction::MakeSettings( target, deviation, GetStringArgument( arguments, "foliage" ), settings, problem ) || !reduction->Reduce( settings, problem ) )
            {
                SetToolError( result, reduction->IsBusy() ? "busy" : "invalid-arguments", problem, reduction->IsBusy() );
                return STEP_DONE;
            }
        }
        else
        if ( !reduction->HasResult() )
        {
            SetToolError( result, "not-found", "There is no reduced model of what is shown: give triangles, ratio or maxDeviation", false );
            return STEP_DONE;
        }
        step = "reducing";
        call.state.SetAttribute( "step", step );
        call.state.SetAttribute( "path", shell.GetShownPath() );
    }
    if ( call.state.GetAttributeValue( "path" ).AsString( CORE::CString::Empty, true ) != shell.GetShownPath() )
    {
        SetToolError( result, "change-conflict", "Another asset was opened meanwhile; call again", true );
        return STEP_DONE;
    }
    for ( UInt32 turn=0; turn<2; ++turn )
    {
        if ( reduction->IsBusy() )
        {
            SetProgress( call, 0, 1, step );
            if ( !lastTurn )
                return STEP_WAIT;
            reduction->CancelWork();
            SetToolError( result, "busy", "The model was not reduced in time: call again with a longer waitMs", true );
            return STEP_DONE;
        }
        if ( !reduction->GetProblem().IsNULLOrEmpty() || !reduction->HasResult() )
        {
            SetToolError( result, "failed", reduction->GetProblem().IsNULLOrEmpty() ? CORE::CString( "The reduced model is gone" ) : reduction->GetProblem(), false );
            return STEP_DONE;
        }
        if ( "saving" == step || !GetBoolArgument( arguments, "save", false ) )
            break;
        if ( !reduction->SaveCopy( reduction->GetDefaultSaveFolder(), problem ) )
        {
            SetToolError( result, "failed", problem, false );
            return STEP_DONE;
        }
        step = "saving";
        call.state.SetAttribute( "step", step );
    }
    if ( HasArgument( arguments, "view" ) && !reduction->ShowReduced( "original" != GetStringArgument( arguments, "view" ), problem ) )
    {
        SetToolError( result, "failed", problem, false );
        return STEP_DONE;
    }
    SetProgress( call, 1, 1, CORE::CString::Empty );
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "trianglesBefore", reduction->GetOriginalTriangles() );
    document.SetAttribute( "trianglesAfter", reduction->GetReducedTriangles() );
    document.SetAttribute( "shown", reduction->IsReducedShown() ? "reduced" : "original" );
    AddStrings( document, "meshes", reduction->GetReductions(), 16 );
    SetTextOrNull( document, "savedFile", "saving" == step ? reduction->GetSavedFile() : CORE::CString::Empty );
    AddSnapshot( automation, document );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchSessionTool::RunSelection( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, bool set, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CORE::CString message;
    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    if ( set )
    {
        if ( HasArgument( arguments, "regionId" ) )
        {
            const CORE::CString regionId = GetStringArgument( arguments, "regionId" );
            if ( !regionId.IsNULLOrEmpty() && GUCEF_NULL == m_runtime->FindRegion( regionId ) )
            {
                SetToolError( result, "not-found", "There is no region " + regionId + ": run rig_check for the current regions", false );
                return STEP_DONE;
            }
            m_runtime->SetSelectedRegion( regionId );
        }
        if ( HasArgument( arguments, "joints" ) )
        {
            CORE::CString::StringVector joints;
            GetStringListArgument( arguments, "joints", joints );
            const TResult::EStatus status = automation.SetSelection( joints, message );
            if ( TResult::STATUS_OK != status )
            {
                SetAutomationError( result, status, message );
                return STEP_DONE;
            }
        }
        if ( HasArgument( arguments, "clip" ) || HasArgument( arguments, "time" ) )
        {
            CORE::CString clip;
            Float32 seconds = 0.0f;
            automation.GetShownClip( clip, seconds, message );
            if ( HasArgument( arguments, "clip" ) )
            {
                clip = GetStringArgument( arguments, "clip" );
                seconds = 0.0f;
            }
            seconds = (Float32) GetFloat64Argument( arguments, "time", seconds );
            const TResult::EStatus status = automation.ShowClip( clip, seconds, message );
            if ( TResult::STATUS_OK != status )
            {
                SetAutomationError( result, status, message );
                return STEP_DONE;
            }
        }
        AddSnapshot( automation, document );
    }
    CORE::CString::StringVector joints;
    automation.GetSelection( joints, message );
    AddStrings( document, "joints", joints, 64 );
    SetTextOrNull( document, "regionId", m_runtime->GetSelectedRegion() );
    CORE::CString clip;
    Float32 seconds = 0.0f;
    if ( TResult::STATUS_OK != automation.GetShownClip( clip, seconds, message ) || "none" == clip )
    {
        SetNull( document, "clip" );
        seconds = 0.0f;
    }
    else
    {
        document.SetAttribute( "clip", clip );
    }
    document.SetAttribute( "time", CORE::CVariant( (Float64) seconds ) );
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionTool::GetViewAngles( const CORE::CString& view, Float32& yaw, Float32& pitch )
{GUCEF_TRACE;

    if ( "front" == view ) { yaw = 0.0f; pitch = -10.0f; return true; }
    if ( "back" == view ) { yaw = 180.0f; pitch = -10.0f; return true; }
    if ( "side" == view ) { yaw = 90.0f; pitch = -10.0f; return true; }
    if ( "otherSide" == view ) { yaw = -90.0f; pitch = -10.0f; return true; }
    if ( "top" == view ) { yaw = 0.0f; pitch = -89.0f; return true; }
    if ( "threeQuarter" == view ) { yaw = 45.0f; pitch = -30.0f; return true; }
    return false;
}

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
CWorkbenchSessionTool::MakeSheet( UInt32 count, UInt32 columns, UInt32 size )
{GUCEF_TRACE;

    const UInt32 margin = 4;
    const UInt32 across = columns > 0 ? columns : 1;
    const UInt32 rows = ( count + across - 1 ) / across;
    const UInt32 width = margin + across * ( size + margin );
    const UInt32 height = margin + ( rows > 0 ? rows : 1 ) * ( size + margin );
    IMAGE::TPixelMapPtr sheet( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* target = static_cast< UInt8* >( sheet->GetDataPtr() );
    for ( size_t i=0; i<(size_t) width * height; ++i )
    {
        target[ i * 4 ] = 40;
        target[ i * 4 + 1 ] = 40;
        target[ i * 4 + 2 ] = 44;
        target[ i * 4 + 3 ] = 255;
    }
    return sheet;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionTool::CaptureTile( CWorkbenchAutomation& automation, Float32 yaw, Float32 pitch, UInt32 size, bool overlays,
                                    IMAGE::CPixelMap& tile, CORE::CString& problem, const COrbitController* framing )
{GUCEF_TRACE;

    CPhotoboothSettings settings = automation.MakeCaptureSettings( size, size );
    settings.cameraFrame = CPhotoboothSettings::CAMERAFRAME_AUTO;
    settings.cameraYaw = yaw;
    settings.cameraPitch = pitch;
    if ( GUCEF_NULL != framing )
    {
        // the camera of these angles that frames the bounds of 'framing' (the angles as CPhotoboothSceneSetup::ApplyCamera() sets them)
        const Float32 toRadians = 3.14159265f / 180.0f;
        COrbitController::SVector3 target;
        Float32 distance = 0.0f;
        framing->GetFramedView( yaw * toRadians, -pitch * toRadians, target, distance );
        settings.cameraFrame = CPhotoboothSettings::CAMERAFRAME_KEEP;
        settings.cameraTarget[ 0 ] = target.x;
        settings.cameraTarget[ 1 ] = target.y;
        settings.cameraTarget[ 2 ] = target.z;
        settings.cameraDistance = distance;
    }
    settings.includeOverlays = overlays;
    settings.png = false;
    settings.sidecar = false;
    // over an opaque neutral colour, whatever the photobooth is set to: a reader that drops alpha would see the colours
    // that are spread under the transparent pixels of a photo as part of the model
    settings.backgroundMode = CPhotoboothSettings::BACKGROUNDMODE_COLOUR;
    settings.transparent = false;
    settings.backgroundColour[ 0 ] = settings.backgroundColour[ 1 ] = settings.backgroundColour[ 2 ] = 0.78f;
    settings.backgroundColour[ 3 ] = 1.0f;
    CPhotoboothResult picture;
    CORE::CString message;
    if ( TResult::STATUS_OK != automation.CaptureCamera( settings, picture, message ) || picture.picture.IsNULL() )
    {
        problem = message;
        return false;
    }
    tile = *picture.picture;
    const bool rgba8 = IMAGE::PSF_RGBA == tile.GetPixelStorageFormat() && GUCEF::DATATYPE_UINT8 == tile.GetPixelComponentDataType();
    if ( !rgba8 && !tile.ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
    {
        problem = "the picture cannot be converted to RGBA";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchSessionTool::PlaceTile( IMAGE::CPixelMap& sheet, UInt32 index, UInt32 columns, UInt32 size, const IMAGE::CPixelMap& tile )
{GUCEF_TRACE;

    const UInt32 margin = 4;
    const UInt32 across = columns > 0 ? columns : 1;
    const UInt32 width = sheet.GetWidthInPixels();
    const UInt32 x = margin + ( index % across ) * ( size + margin );
    const UInt32 y = margin + ( index / across ) * ( size + margin );
    if ( x + size > width || y + size > sheet.GetHeightInPixels() )
        return;
    const UInt32 tileWidth = tile.GetWidthInPixels() < size ? tile.GetWidthInPixels() : size;
    const UInt32 tileHeight = tile.GetHeightInPixels() < size ? tile.GetHeightInPixels() : size;
    UInt8* target = static_cast< UInt8* >( sheet.GetDataPtr() );
    for ( UInt32 row=0; row<tileHeight; ++row )
        memcpy( target + ( (size_t) ( y + row ) * width + x ) * 4, static_cast< const UInt8* >( tile.GetDataPtr() ) + (size_t) row * tile.GetWidthInPixels() * 4, (size_t) tileWidth * 4 );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionTool::CaptureSheet( CWorkbenchAutomation& automation, const CORE::CString::StringVector& names, const GUCEF::vector< Float32 >& angles,
                                     UInt32 size, bool overlays, IMAGE::TPixelMapPtr& sheet, CORE::CDataNode& views, CORE::CString& problem,
                                     const COrbitController* framing )
{GUCEF_TRACE;

    const UInt32 count = (UInt32) names.size();
    if ( 0 == count || angles.size() < (size_t) count * 2 )
    {
        problem = "No view is asked for";
        return false;
    }
    UInt32 columns = 1;
    while ( columns * columns < count )
        ++columns;
    sheet = MakeSheet( count, columns, size );
    views.SetNodeType( GUCEF_DATATYPE_ARRAY );
    for ( UInt32 v=0; v<count; ++v )
    {
        IMAGE::CPixelMap tile( GUCEF_NULL, 1, 1, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
        CORE::CString message;
        if ( !CaptureTile( automation, angles[ v * 2 ], angles[ v * 2 + 1 ], size, overlays, tile, message, framing ) )
        {
            problem = "The view " + names[ v ] + " could not be pictured: " + message;
            return false;
        }
        PlaceTile( *sheet, v, columns, size, tile );
        CORE::CDataNode* view = views.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        view->SetAttribute( "name", names[ v ] );
        view->SetAttribute( "tile", v );
        view->SetAttribute( "yaw", angles[ v * 2 ] );
        view->SetAttribute( "pitch", angles[ v * 2 + 1 ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionTool::AddPicture( const IMAGE::TPixelMapPtr& sheet, const SCall& call, COM::CMcpToolResult& result,
                                   ASSETSTORE::CAssetToolContext::TContentTagVector& tags, CORE::CString& problem ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer png;
    if ( !IMAGE::CPngImageCodec::EncodePixelMap( *sheet, png, problem ) )
        return false;
    if ( png.GetDataSize() > MaxImageBytes )
    {
        problem = "The picture is larger than " + CORE::UInt32ToString( MaxImageBytes ) + " bytes: ask for fewer views or a smaller size";
        return false;
    }
    ASSETSTORE::CAssetToolContext::SContentTag tag = call.gateTag;
    tag.contentIndex = (UInt32) result.content.size();
    tags.push_back( tag );
    result.AddContent( COM::CMcpContent::Image( png, "image/png" ).SetAudience( true, true ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchSessionTool::GetFramedBounds( CWorkbenchAutomation& automation       ,
                                        const CORE::CDataNode& frame           ,
                                        COrbitController::SVector3& minimum    ,
                                        COrbitController::SVector3& maximum    ,
                                        CORE::CString& code                    ,
                                        CORE::CString& problem                 )
{GUCEF_TRACE;

    code = "invalid-arguments";
    const CORE::CString joint = GetStringArgument( frame, "joint" );
    const CORE::CString regionId = GetStringArgument( frame, "regionId" );
    const CORE::CDataNode* bounds = frame.FindChild( "bounds" );
    if ( ( joint.IsNULLOrEmpty() ? 0 : 1 ) + ( regionId.IsNULLOrEmpty() ? 0 : 1 ) + ( GUCEF_NULL == bounds ? 0 : 1 ) != 1 )
    {
        problem = "frame takes one of joint, regionId or bounds";
        return false;
    }
    if ( GUCEF_NULL != bounds )
    {
        Float64 low[ 3 ], high[ 3 ];
        if ( !GetVector3( *bounds, "min", low ) || !GetVector3( *bounds, "max", high ) )
        {
            problem = "frame.bounds needs min and max, three numbers each";
            return false;
        }
        minimum = COrbitController::SVector3( (Float32) low[ 0 ], (Float32) low[ 1 ], (Float32) low[ 2 ] );
        maximum = COrbitController::SVector3( (Float32) high[ 0 ], (Float32) high[ 1 ], (Float32) high[ 2 ] );
        return true;
    }

    CBoundsCollector collector;
    CRigEditSession& session = automation.GetShell().GetRigEditSession();
    if ( !regionId.IsNULLOrEmpty() )
    {
        const CWorkbenchToolRuntime::SRegion* region = m_runtime->FindRegion( regionId );
        if ( GUCEF_NULL == region || !session.IsActive() || region->revision != session.GetRevision() )
        {
            code = "not-found";
            problem = "The region " + regionId + " is not one of the last rig_check of this revision: run rig_check again";
            return false;
        }
        const ASSETCONVERTER::CAssetScene& scene = session.GetScene();
        if ( region->mesh < (UInt32) scene.m_meshes.size() && region->subMesh < (UInt32) scene.m_meshes[ region->mesh ].subMeshes.size() )
        {
            const ASSETCONVERTER::CAssetSubMesh& subMesh = scene.m_meshes[ region->mesh ].subMeshes[ region->subMesh ];
            for ( size_t v=0; v<region->vertices.size(); ++v )
            {
                const size_t at = (size_t) region->vertices[ v ] * 3;
                if ( at + 2 < subMesh.m_positions.size() )
                    collector.Add( subMesh.m_positions[ at ], subMesh.m_positions[ at + 1 ], subMesh.m_positions[ at + 2 ] );
            }
        }
    }
    else
    {
        CWorkbenchAutomation::TPoint posed, rest;
        CORE::CString message;
        if ( TResult::STATUS_OK != automation.GetJointPosition( joint, posed, rest, message ) )
        {
            code = "not-found";
            problem = message;
            return false;
        }
        // the joint, with chain every joint below it
        CORE::CString::StringVector joints( 1, joint );
        const bool chain = GetBoolArgument( frame, "chain", false );
        const CSkeletonOverlay& overlay = automation.GetShell().GetModelView().GetSkeletonOverlay();
        for ( size_t j=0; j<joints.size() && joints.size() < 1024; ++j )
        {
            CORE::CString::StringVector children;
            if ( session.IsActive() )
                CRigEditOperations::GetChildJoints( session.GetScene(), joints[ j ], children );
            else
            {
                const Int32 index = overlay.IsAttached() ? overlay.FindJoint( joints[ j ] ) : -1;
                for ( UInt32 c=0; index >= 0 && c<overlay.GetJointCount(); ++c )
                    if ( overlay.GetJoint( c ).parent == index )
                        children.push_back( overlay.GetJoint( c ).name );
            }
            if ( chain )
                joints.insert( joints.end(), children.begin(), children.end() );
            else
            {
                // without the chain the bone still reaches to its child joints
                for ( size_t c=0; c<children.size(); ++c )
                {
                    CWorkbenchAutomation::TPoint childPosed, childRest;
                    if ( TResult::STATUS_OK == automation.GetJointPosition( children[ c ], childPosed, childRest, message ) )
                        collector.Add( childPosed.x, childPosed.y, childPosed.z );
                }
            }
        }
        CORE::CString::StringSet moved;
        for ( size_t j=0; j<joints.size(); ++j )
        {
            moved.insert( joints[ j ] );
            CWorkbenchAutomation::TPoint jointPosed, jointRest;
            if ( TResult::STATUS_OK == automation.GetJointPosition( joints[ j ], jointPosed, jointRest, message ) )
                collector.Add( jointPosed.x, jointPosed.y, jointPosed.z );
        }
        // the part of the surface these joints move most, where the pose puts the joint asked for
        if ( session.IsActive() )
        {
            const ASSETCONVERTER::CAssetScene& scene = session.GetScene();
            ASSETCONVERTER::CRigQualityAnalyzer analyzer;
            ASSETCONVERTER::CRigQualityAnalyzer::SSettings settings;
            settings.checks = 0;
            ASSETCONVERTER::CRigQualityAnalyzer::SResult analysis;
            analyzer.Analyze( scene, settings, analysis );
            for ( size_t n=0; n<scene.m_nodes.size(); ++n )
            {
                const ASSETCONVERTER::CAssetNode& node = scene.m_nodes[ n ];
                if ( node.mesh < 0 || node.skin < 0 || (size_t) node.mesh >= scene.m_meshes.size() || (size_t) node.skin >= scene.m_skins.size() )
                    continue;
                const ASSETCONVERTER::CAssetSkin& skin = scene.m_skins[ node.skin ];
                for ( size_t s=0; s<scene.m_meshes[ node.mesh ].subMeshes.size(); ++s )
                {
                    const ASSETCONVERTER::CAssetSubMesh& subMesh = scene.m_meshes[ node.mesh ].subMeshes[ s ];
                    const UInt32 perVertex = subMesh.m_influencesPerVertex;
                    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
                    {
                        Float32 best = 0.0f;
                        Int32 strongest = -1;
                        for ( UInt32 i=0; i<perVertex; ++i )
                        {
                            const size_t at = (size_t) v * perVertex + i;
                            if ( at < subMesh.m_weights.size() && at < subMesh.m_joints.size() && subMesh.m_weights[ at ] > best )
                            {
                                best = subMesh.m_weights[ at ];
                                strongest = (Int32) subMesh.m_joints[ at ];
                            }
                        }
                        if ( strongest < 0 || (size_t) strongest >= skin.joints.size() || skin.joints[ strongest ] >= scene.m_nodes.size() ||
                             moved.end() == moved.find( scene.m_nodes[ skin.joints[ strongest ] ].name ) )
                            continue;
                        collector.Add( subMesh.m_positions[ v * 3 ] + ( posed.x - rest.x ), subMesh.m_positions[ v * 3 + 1 ] + ( posed.y - rest.y ),
                                       subMesh.m_positions[ v * 3 + 2 ] + ( posed.z - rest.z ) );
                    }
                }
            }
        }
    }
    if ( collector.IsEmpty() )
    {
        code = "not-possible";
        problem = "There is nothing to frame there";
        return false;
    }
    // a single joint or a flat part still gets some of its surroundings
    const Float32 least = automation.GetShell().GetController().GetBoundsRadius() * 0.15f;
    collector.Widen( least, minimum, maximum );
    return true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchTool::EStep
CWorkbenchSessionTool::RunViewCapture( CWorkbenchAutomation& automation, const CORE::CDataNode& arguments, SCall& call, COM::CMcpToolResult& result,
                                       ASSETSTORE::CAssetToolContext::TContentTagVector& tags )
{GUCEF_TRACE;

    CORE::CDataNode document( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    CWorkbenchShell& shell = automation.GetShell();
    if ( shell.GetShownPath().IsNULLOrEmpty() )
    {
        SetToolError( result, "not-possible", "Nothing is open: asset_open first", false );
        return STEP_DONE;
    }
    if ( !call.gateAllowed )
    {
        document.SetAttribute( "withheld", true );
        document.SetAttribute( "reason", call.gateReason );
        SetStructured( result, document );
        return STEP_DONE;
    }
    if ( TrimPath( shell.GetShownPath() ) != TrimPath( call.gatePath ) )
    {
        SetToolError( result, "change-conflict", "The open asset changed while the call waited; call again", true );
        return STEP_DONE;
    }

    // a picture is not on the 3D stage: it is given itself, fitted into the size asked for
    const EAssetKind kind = shell.GetShownKind();
    if ( ASSETKIND_IMAGE == kind || ASSETKIND_TEXTURE == kind )
    {
        const IMAGE::TPixelMapPtr source = shell.GetTextureView().GetFirstPixelMap();
        IMAGE::TPixelMapPtr rgba;
        CORE::CString problem;
        if ( source.IsNULL() || !CWorkbenchImageReader::ConvertToRgba8( *source, rgba, problem ) || rgba.IsNULL() )
        {
            SetToolError( result, "not-possible", "The picture cannot be read" + ( problem.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + problem ), false );
            return STEP_DONE;
        }
        const UInt32 side = GetUInt32Argument( arguments, "size", 256 );
        const UInt32 width = rgba->GetWidthInPixels();
        const UInt32 height = rgba->GetHeightInPixels();
        const UInt32 longest = width > height ? width : height;
        const UInt32 fittedWidth = longest <= side ? width : ( width * side / longest > 0 ? width * side / longest : 1 );
        const UInt32 fittedHeight = longest <= side ? height : ( height * side / longest > 0 ? height * side / longest : 1 );
        IMAGE::TPixelMapPtr sheet = MakeSheet( 1, 1, side );
        IMAGE::CPixelMap tile( GUCEF_NULL, fittedWidth, fittedHeight, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
        const UInt8* from = static_cast< const UInt8* >( rgba->GetDataPtr() );
        UInt8* to = static_cast< UInt8* >( tile.GetDataPtr() );
        for ( UInt32 y=0; y<fittedHeight; ++y )
        {
            for ( UInt32 x=0; x<fittedWidth; ++x )
            {
                const UInt8* texel = from + ( (size_t) ( (UInt64) y * height / fittedHeight ) * width + (size_t) ( (UInt64) x * width / fittedWidth ) ) * 4;
                UInt8* pixel = to + ( (size_t) y * fittedWidth + x ) * 4;
                for ( UInt32 c=0; c<3; ++c )
                    pixel[ c ] = (UInt8) ( ( (UInt32) texel[ c ] * texel[ 3 ] + 199u * ( 255u - texel[ 3 ] ) + 127u ) / 255u );
                pixel[ 3 ] = 255;
            }
        }
        PlaceTile( *sheet, 0, 1, side, tile );
        if ( !AddPicture( sheet, call, result, tags, problem ) )
        {
            SetToolError( result, "too-large", problem, false );
            return STEP_DONE;
        }
        document.SetAttribute( "withheld", false );
        document.SetAttribute( "size", side );
        document.SetAttribute( "frame", "picture" );
        document.SetAttribute( "width", width );
        document.SetAttribute( "height", height );
        SetStructured( result, document );
        return STEP_DONE;
    }
    if ( ASSETKIND_AUDIO == kind || ASSETKIND_FONT == kind || ASSETKIND_DOCUMENT == kind || ASSETKIND_DATA == kind ||
         ASSETKIND_SHADER == kind || ASSETKIND_METADATA == kind || ASSETKIND_PACKAGE == kind ||
         ASSETKIND_EFFECT == kind || ASSETKIND_SOCKETS == kind || ASSETKIND_AUDIO_EFFECT == kind || ASSETKIND_SPECIAL_EFFECT == kind )
    {
        SetToolError( result, "not-possible", "The open asset is neither a 3D asset nor a picture: there is nothing to picture", false );
        return STEP_DONE;
    }

    // the cameras: named views, or an orbit
    CORE::CString::StringVector viewNames;
    GUCEF::vector< Float32 > angles;
    const CORE::CDataNode* orbit = arguments.FindChild( "orbit" );
    if ( GUCEF_NULL != orbit )
    {
        const UInt32 count = GetUInt32Argument( *orbit, "count", 4 );
        const Float32 pitch = -(Float32) GetFloat64Argument( *orbit, "pitchDegrees", 20.0 );
        for ( UInt32 i=0; i<count; ++i )
        {
            viewNames.push_back( "orbit" + CORE::UInt32ToString( i + 1 ) );
            angles.push_back( 360.0f * (Float32) i / (Float32) count );
            angles.push_back( pitch );
        }
    }
    else
    {
        GetStringListArgument( arguments, "views", viewNames );
        if ( viewNames.empty() )
        {
            viewNames.push_back( "front" );
            viewNames.push_back( "side" );
            viewNames.push_back( "top" );
            viewNames.push_back( "threeQuarter" );
        }
        for ( size_t i=0; i<viewNames.size(); ++i )
        {
            Float32 yaw = 0.0f, pitch = 0.0f;
            GetViewAngles( viewNames[ i ], yaw, pitch );
            angles.push_back( yaw );
            angles.push_back( pitch );
        }
    }
    const UInt32 size = GetUInt32Argument( arguments, "size", 256 );
    CORE::CString::StringSet overlays;
    GetStringSetArgument( arguments, "overlays", overlays );
    CORE::CString message;
    const CORE::CDataNode* pose = arguments.FindChild( "pose" );
    const CORE::CString clip = GUCEF_NULL == pose ? CORE::CString::Empty : GetStringArgument( *pose, "clip" );
    const bool bind = GUCEF_NULL != pose && GetBoolArgument( *pose, "bind", false );
    if ( bind && !clip.IsNULLOrEmpty() )
    {
        SetToolError( result, "invalid-arguments", "Give pose.bind or pose.clip, not both", false );
        return STEP_DONE;
    }

    IMAGE::TPixelMapPtr sheet;
    CORE::CDataNode views( "views", GUCEF_DATATYPE_ARRAY );
    CORE::CString problem;
    CORE::CString legend;
    bool captured = false;
    COrbitController framing;
    COrbitController::SVector3 framedMinimum;
    COrbitController::SVector3 framedMaximum;
    {
        // the pose asked for, and afterwards what the model showed before
        CShownClipScope shown( automation, bind || !clip.IsNULLOrEmpty() );
        if ( !clip.IsNULLOrEmpty() )
        {
            const TResult::EStatus status = automation.ShowClip( clip, (Float32) GetFloat64Argument( *pose, "time", 0.0 ), message );
            if ( TResult::STATUS_OK != status )
            {
                SetAutomationError( result, status, message );
                return STEP_DONE;
            }
        }
        else
        if ( bind )
        {
            automation.ShowClip( "none", 0.0f, message );
            automation.ResetPose( message );
        }
        CModelView& view = shell.GetModelView();
        CDisplayScope display( view );
        const bool names = overlays.end() != overlays.find( "boneNames" );
        if ( overlays.end() != overlays.find( "skeleton" ) || names )
            view.SetSkeletonVisible( true );
        if ( names )
            view.GetSkeletonOverlay().SetNamesMode( CSkeletonOverlay::NAMES_ALL );
        if ( overlays.end() != overlays.find( "wireframe" ) )
            view.SetDisplayMode( CModelView::DISPLAYMODE_WIREFRAME );
        const bool weights = overlays.end() != overlays.find( "weights" );
        const bool unweighted = overlays.end() != overlays.find( "unweighted" );
        const bool farFromBone = overlays.end() != overlays.find( "farFromBone" );
        CORE::CString::StringVector regionIds;
        GetStringListArgument( arguments, "regionIds", regionIds );
        const bool highlights = farFromBone || !regionIds.empty();
        if ( ( weights ? 1 : 0 ) + ( unweighted ? 1 : 0 ) + ( highlights ? 1 : 0 ) > 1 )
        {
            SetToolError( result, "invalid-arguments", "weights, unweighted and farFromBone or regionIds all colour the model: ask for one of them", false );
            return STEP_DONE;
        }
        // a heat map a rig edit left on the view is not part of a picture that asks for no colouring
        if ( !weights && !unweighted && !highlights && CModelView::IsWeightDisplayMode( view.GetDisplayMode() ) )
            view.SetDisplayMode( CModelView::DISPLAYMODE_SHADED );
        CIStageSkinWeightDisplay& weightDisplay = view.GetWeightDisplay();
        CHighlightScope highlightScope( weightDisplay );
        if ( highlights )
        {
            // the display bound to the rig edit scene, so vertices of the scene name vertices of the display
            CJointEditTool& joints = shell.GetJointEditTool();
            CRigEditSession& session = shell.GetRigEditSession();
            UInt32 mesh = 0, skin = 0;
            if ( !session.IsActive() || !joints.SyncDisplay( problem ) || !joints.BindWeightDisplay( problem ) || !joints.GetDisplayedSkin( mesh, skin ) )
            {
                SetToolError( result, "not-possible", "The vertices cannot be shown: " + ( problem.IsNULLOrEmpty() ? CORE::CString( "there is no rig edit of the open asset (rig_inspect starts one)" ) : problem ), false );
                return STEP_DONE;
            }
            const ASSETCONVERTER::CAssetScene& scene = session.GetScene();
            GUCEF::vector< UInt32 > starts;
            UInt32 sceneVertices = 0;
            for ( size_t m=0; mesh < (UInt32) scene.m_meshes.size() && m<scene.m_meshes[ mesh ].subMeshes.size(); ++m )
            {
                starts.push_back( sceneVertices );
                sceneVertices += scene.m_meshes[ mesh ].subMeshes[ m ].GetVertexCount();
            }
            GUCEF::vector< UInt8 > marks( sceneVertices, 0 );
            weightDisplay.ClearHighlights();
            for ( size_t r=0; r<regionIds.size(); ++r )
            {
                const CWorkbenchToolRuntime::SRegion* region = m_runtime->FindRegion( regionIds[ r ] );
                if ( GUCEF_NULL == region || region->revision != session.GetRevision() )
                {
                    SetToolError( result, "not-found", "The region " + regionIds[ r ] + " is not one of the last rig_check of this revision: run rig_check again", false );
                    return STEP_DONE;
                }
                if ( region->mesh != mesh || region->subMesh >= (UInt32) starts.size() )
                    continue;
                for ( size_t v=0; v<region->vertices.size(); ++v )
                {
                    const UInt32 at = starts[ region->subMesh ] + region->vertices[ v ];
                    if ( at < sceneVertices )
                        marks[ at ] = 1;
                }
            }
            UInt32 farVertices = 0;
            if ( farFromBone )
            {
                ASSETCONVERTER::CRigQualityAnalyzer analyzer;
                ASSETCONVERTER::CRigQualityAnalyzer::SSettings settings;
                settings.checks = ASSETCONVERTER::CRigQualityAnalyzer::CHECK_FAR_FROM_BONE;
                settings.maxRegions = 0xFFFFFFFF;
                settings.farFromBoneRelative = GetFloat64Argument( arguments, "farFromBoneRelative", settings.farFromBoneRelative );
                settings.farFromBoneThickness = GetFloat64Argument( arguments, "farFromBoneThickness", settings.farFromBoneThickness );
                document.SetAttribute( "farFromBoneRelative", CORE::CVariant( settings.farFromBoneRelative ) );
                document.SetAttribute( "farFromBoneThickness", CORE::CVariant( settings.farFromBoneThickness ) );
                ASSETCONVERTER::CRigQualityAnalyzer::SResult analysis;
                if ( !analyzer.Analyze( scene, settings, analysis ) )
                {
                    SetToolError( result, "not-possible", "The open asset has no skinned mesh: " + analysis.problem, false );
                    return STEP_DONE;
                }
                const ASSETCONVERTER::CRigQualityAnalyzer::SFinding* finding = analysis.FindFinding( ASSETCONVERTER::CRigQualityAnalyzer::CHECK_FAR_FROM_BONE );
                for ( size_t r=0; GUCEF_NULL != finding && r<finding->regions.size(); ++r )
                {
                    const ASSETCONVERTER::CRigQualityAnalyzer::SRegion& region = finding->regions[ r ];
                    if ( region.mesh != mesh || region.subMesh >= (UInt32) starts.size() )
                        continue;
                    for ( size_t v=0; v<region.vertices.size(); ++v, ++farVertices )
                    {
                        const UInt32 at = starts[ region.subMesh ] + region.vertices[ v ];
                        if ( at < sceneVertices )
                            marks[ at ] = 1;
                    }
                }
                document.SetAttribute( "farFromBoneVertices", farVertices );
            }
            UInt32 marked = 0;
            for ( UInt32 v=0; v<sceneVertices; ++v )
            {
                if ( 0 == marks[ v ] )
                    continue;
                weightDisplay.SetSceneVertexHighlighted( v, true );
                ++marked;
            }
            weightDisplay.SetHighlightsShown( true );
            weightDisplay.Flush();
            view.SetDisplayMode( CModelView::DISPLAYMODE_BONE_WEIGHTS );
            document.SetAttribute( "highlightedVertices", marked );
            legend = farFromBone ? CORE::CString( "vertices outside the reach of every bone (rig_check far-from-bone) in red" ) : CORE::CString( "the vertices of the regions in red" );
            legend += ", the others in blue";
        }
        if ( weights || unweighted )
        {
            if ( !view.EnsureWeightDisplay( problem ) )
            {
                SetToolError( result, "not-possible", "The weights cannot be shown: " + problem, false );
                return STEP_DONE;
            }
            if ( unweighted )
            {
                // the weight of all bones together: a weighted vertex is at 1, one without weights at 0
                CORE::CString::StringVector all;
                const CSkeletonOverlay& overlay = view.GetSkeletonOverlay();
                for ( UInt32 j=0; overlay.IsAttached() && j<overlay.GetJointCount(); ++j )
                    all.push_back( overlay.GetJoint( j ).name );
                view.SetHeatBones( all );
                view.SetDisplayMode( CModelView::DISPLAYMODE_BONE_WEIGHTS );
                legend = "heat map of the weight of all bones together: blue vertices have no weights, red ones are fully weighted";
            }
            else
            {
                const CORE::CString weightBone = GetStringArgument( arguments, "weightBone" );
                if ( !weightBone.IsNULLOrEmpty() )
                    view.SetHeatBones( CORE::CString::StringVector( 1, weightBone ) );
                const bool dominant = weightBone.IsNULLOrEmpty() && view.GetHeatBones().empty();
                view.SetDisplayMode( dominant ? CModelView::DISPLAYMODE_DOMINANT_BONE : CModelView::DISPLAYMODE_BONE_WEIGHTS );
                legend = dominant ? CORE::CString( "every vertex in the colour of its strongest bone" ) : "heat map of the weight of " + view.GetHeatBones()[ 0 ] + ( view.GetHeatBones().size() > 1 ? CORE::CString( " and the other selected joints" ) : CORE::CString::Empty ) + " (blue 0, red 1)";
            }
        }
        // what the cameras frame, taken with the pose that is pictured
        const CORE::CDataNode* frame = arguments.FindChild( "frame" );
        if ( GUCEF_NULL != frame )
        {
            CORE::CString code;
            if ( !GetFramedBounds( automation, *frame, framedMinimum, framedMaximum, code, problem ) )
            {
                SetToolError( result, code, problem, false );
                return STEP_DONE;
            }
            framing.SetFieldOfView( automation.MakeCaptureSettings( size, size ).cameraFieldOfView );
            framing.SetAspectRatio( 1.0f );
            framing.SetBoundsBox( framedMinimum, framedMaximum );
        }
        else
        {
            const COrbitController& camera = shell.GetController();
            const COrbitController::SVector3& centre = camera.GetBoundsCenter();
            const Float32 radius = camera.GetBoundsRadius();
            framedMinimum = camera.HasBoundsBox() ? camera.GetBoundsMinimum() : COrbitController::SVector3( centre.x - radius, centre.y - radius, centre.z - radius );
            framedMaximum = camera.HasBoundsBox() ? camera.GetBoundsMaximum() : COrbitController::SVector3( centre.x + radius, centre.y + radius, centre.z + radius );
        }
        captured = CaptureSheet( automation, viewNames, angles, size, overlays.end() != overlays.find( "skeleton" ) || names, sheet, views, problem,
                                 GUCEF_NULL != frame ? &framing : GUCEF_NULL );
    }
    if ( !captured )
    {
        SetToolError( result, "capture-failed", problem, true );
        return STEP_DONE;
    }
    if ( !AddPicture( sheet, call, result, tags, problem ) )
    {
        SetToolError( result, "too-large", problem, false );
        return STEP_DONE;
    }
    document.SetAttribute( "withheld", false );
    document.SetAttribute( "size", size );
    document.SetAttribute( "frame", GUCEF_NULL != arguments.FindChild( "frame" ) ? "part" : "asset" );
    CORE::CDataNode* framed = document.AddChild( "framedBounds", GUCEF_DATATYPE_OBJECT );
    AddPoint( *framed, "min", framedMinimum );
    AddPoint( *framed, "max", framedMaximum );
    document.AddChild( views );
    CORE::CString::StringVector applied( overlays.begin(), overlays.end() );
    AddStrings( document, "overlays", applied, 6 );
    SetTextOrNull( document, "legend", legend );
    if ( !clip.IsNULLOrEmpty() )
    {
        CORE::CDataNode* shownPose = document.AddChild( "pose", GUCEF_DATATYPE_OBJECT );
        shownPose->SetAttribute( "clip", clip );
        shownPose->SetAttribute( "time", CORE::CVariant( GetFloat64Argument( *pose, "time", 0.0 ) ) );
    }
    SetStructured( result, document );
    return STEP_DONE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
