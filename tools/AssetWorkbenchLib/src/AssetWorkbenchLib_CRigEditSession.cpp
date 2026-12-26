/*
 *  AssetWorkbenchLib: a rig edit session: the document of a model, applied to its scene, with undo and redo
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

#include "gucefCORE_Logging.h"
#include "gucefVFS_CVFS.h"
#include "gucefVFS_CVfsGlobal.h"
#include "AssetConverterLib_CRigEditDocument.h"
#ifndef ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#define ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H ? */
#include "AssetWorkbenchLib_CRigEditOperations.h"
#include "AssetWorkbenchLib_CRigEditSession.h"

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

const CORE::CEvent CRigEditSession::LoadedEvent = "GUCEF::ASSETWORKBENCH::CRigEditSession::LoadedEvent";
const CORE::CEvent CRigEditSession::ChangedEvent = "GUCEF::ASSETWORKBENCH::CRigEditSession::ChangedEvent";
const CORE::CEvent CRigEditSession::CookedEvent = "GUCEF::ASSETWORKBENCH::CRigEditSession::CookedEvent";
const CORE::CEvent CRigEditSession::EndedEvent = "GUCEF::ASSETWORKBENCH::CRigEditSession::EndedEvent";
const CORE::CEvent CRigEditSession::WeightsEvent = "GUCEF::ASSETWORKBENCH::CRigEditSession::WeightsEvent";
const CORE::CEvent CRigEditSession::ExportedEvent = "GUCEF::ASSETWORKBENCH::CRigEditSession::ExportedEvent";

namespace {

/** The scene of a session that is not active */
const ASSETCONVERTER::CAssetScene EmptyScene;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CRigEditSession::RegisterEvents( void )
{GUCEF_TRACE;

    LoadedEvent.Initialize();
    ChangedEvent.Initialize();
    CookedEvent.Initialize();
    EndedEvent.Initialize();
    WeightsEvent.Initialize();
    ExportedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CRigEditSession::SPlace::SPlace( void )
    : sourceVfsPath()
    , assetPath()
    , documentVfsPath()
    , documentLocation()
    , quickLook( false )
    , cookRequest()
    , serviceKey()
    , servicePath()
    , baseDocumentVfsPath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigEditSession::CRigEditSession( GUI::CActivityService* activity )
    : CORE::CObservingNotifier()
    , m_loader( activity )
    , m_jobPtr()
    , m_job( GUCEF_NULL )
    , m_place()
    , m_mode( MODE_POSE )
    , m_loading( false )
    , m_cooking( false )
    , m_problem()
    , m_importerName()
    , m_hadDocument( false )
    , m_history( GUCEF_NULL )
    , m_scene( GUCEF_NULL )
    , m_revision( 0 )
    , m_structureRevision( 0 )
    , m_compactOnSave( true )
    , m_lastCompacted( 0 )
    , m_exporting( false )
    , m_exportedFiles()
    , m_weightTargets()
    , m_cookResult()
    , m_probe( GUCEF_NULL )
    , m_weighting( false )
    , m_weightSummary()
    , m_author( CRigEditHistory::UserAuthor )
    , m_weightAuthor( CRigEditHistory::UserAuthor )
    , m_changeSet( GUCEF_NULL )
{GUCEF_TRACE;

    RegisterEvents();
    TEventCallback callback( this, &CRigEditSession::OnLoadFinished );
    SubscribeTo( &m_loader, CAssetLoader::LoadFinishedEvent, callback );
}

/*-------------------------------------------------------------------------*/

CRigEditSession::~CRigEditSession()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_loader.Cancel();
    ReleaseData();
}

/*-------------------------------------------------------------------------*/

void
CRigEditSession::SetJobRegistry( CWorkbenchJobRegistry* registry )
{GUCEF_TRACE;

    m_loader.SetJobRegistry( registry, "rigedit" );
}

/*-------------------------------------------------------------------------*/

void
CRigEditSession::ReleaseData( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_history;
    m_history = GUCEF_NULL;
    GUCEF_DELETE m_scene;
    m_scene = GUCEF_NULL;
    GUCEF_DELETE m_probe;
    m_probe = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::Begin( const SPlace& place, EMode mode )
{GUCEF_TRACE;

    End();
    m_place = place;
    m_mode = mode;
    m_problem.Clear();
    if ( place.sourceVfsPath.IsNULLOrEmpty() || place.documentVfsPath.IsNULLOrEmpty() )
    {
        m_problem = "There is no model, or no place for its rig edit document";
        return false;
    }
    // the folder of the conversion holds the document of a model outside a pack: mounted for the session and the cook
    if ( !place.cookRequest.cacheFolder.IsNULLOrEmpty() && !CPackAssetConverter::Mount( place.cookRequest ) )
    {
        m_problem = "The rig edit folder " + place.cookRequest.cacheFolder + " cannot be made";
        return false;
    }
    // the working copy of a store asset is read over the version of the service
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString readPath = !place.baseDocumentVfsPath.IsNULLOrEmpty() && !vfs.FileExists( place.documentVfsPath ) ? place.baseDocumentVfsPath : place.documentVfsPath;
    CRigEditSessionJob* job = GUCEF_NEW CRigEditSessionJob( place.sourceVfsPath, place.assetPath, readPath );
    m_jobPtr = TAssetLoadJobPtr( job );
    m_job = job;
    m_loading = true;
    const Int32 slash = place.sourceVfsPath.HasChar( '/', false );
    const CORE::CString name = slash < 0 ? place.sourceVfsPath : place.sourceVfsPath.SubstrFromRange( (UInt32) slash + 1, place.sourceVfsPath.Length() );
    m_loader.DescribeNext( "rigedit", "load", place.sourceVfsPath );
    if ( m_loader.Begin( m_jobPtr, "Reading the rig of " + name ).HasNoFuture() )
    {
        m_loading = false;
        m_job = GUCEF_NULL;
        m_jobPtr = TAssetLoadJobPtr();
        m_problem = "The rig of " + name + " cannot be read: no thread for it";
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSession: Reading the rig of " << place.sourceVfsPath << "; the rig edit document is " << place.documentLocation );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditSession::Update( void )
{GUCEF_TRACE;

    m_loader.Update();
}

/*-------------------------------------------------------------------------*/

void
CRigEditSession::OnLoadFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_job )
        return;
    CRigEditSessionJob* job = m_job;
    TAssetLoadJobPtr keep = m_jobPtr;
    m_job = GUCEF_NULL;
    m_jobPtr = TAssetLoadJobPtr();
    const bool succeeded = CAssetLoader::OUTCOME_SUCCEEDED == m_loader.GetLastOutcome();
    if ( CRigEditSessionJob::KIND_LOAD == job->GetKind() )
    {
        m_loading = false;
        if ( succeeded )
        {
            job->TakeResult( m_history, m_scene );
            m_probe = job->TakeProbe();
            m_importerName = job->GetImporterName();
            m_hadDocument = job->HasLoadedDocument();
        }
        if ( GUCEF_NULL == m_history || GUCEF_NULL == m_scene )
        {
            ReleaseData();
            m_problem = m_loader.GetLastProblem().IsNULLOrEmpty() ? job->GetProblem() : m_loader.GetLastProblem();
            if ( m_problem.IsNULLOrEmpty() )
                m_problem = "The rig cannot be read";
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CRigEditSession: " << m_problem );
        }
        else
        {
            ++m_revision;
            ++m_structureRevision;
        }
        NotifyObservers( LoadedEvent );
        return;
    }
    if ( CRigEditSessionJob::KIND_WEIGHTS == job->GetKind() )
    {
        m_weighting = false;
        if ( !succeeded || !IsActive() )
        {
            m_problem = m_loader.GetLastProblem().IsNULLOrEmpty() ? job->GetProblem() : m_loader.GetLastProblem();
            if ( m_problem.IsNULLOrEmpty() )
                m_problem = "The automatic weights failed";
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CRigEditSession: Automatic weights for " << m_place.sourceVfsPath << ": " << m_problem );
            NotifyObservers( WeightsEvent );
            return;
        }
        CRigEditHistory::TWeightSetPtrVector sets;
        const CRigEditSessionJob::TWeightSetVector& solved = job->GetWeightSets();
        for ( size_t i=0; i<solved.size(); ++i )
            sets.push_back( &solved[ i ] );
        CORE::CString message;
        const UInt32 signature = GetSkinningSignature();
        if ( !m_history->CommitGroup( job->GetWeightOperations(), sets, *m_scene, message, m_weightAuthor ) )
        {
            m_problem = "The automatic weights were not applied: " + message;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CRigEditSession: " << m_problem );
            NotifyObservers( WeightsEvent );
            return;
        }
        m_weightSummary = job->GetWeightSummary();
        Changed( true, signature != GetSkinningSignature() );
        NotifyObservers( WeightsEvent );
        return;
    }
    if ( CRigEditSessionJob::KIND_EXPORT == job->GetKind() )
    {
        m_exporting = false;
        m_exportedFiles = job->GetExportedFiles();
        if ( !succeeded )
        {
            m_exportedFiles.clear();
            m_problem = m_loader.GetLastProblem().IsNULLOrEmpty() ? job->GetProblem() : m_loader.GetLastProblem();
            if ( m_problem.IsNULLOrEmpty() )
                m_problem = "The export failed";
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CRigEditSession: The export of " << m_place.sourceVfsPath << " failed: " << m_problem );
        }
        else
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSession: Exported " << m_place.sourceVfsPath << " as a rigged glTF to " << job->GetExportFolder() << ": " << (UInt32) m_exportedFiles.size() << " files" );
        NotifyObservers( ExportedEvent );
        return;
    }
    m_cooking = false;
    m_cookResult = job->GetCookResult();
    if ( !succeeded )
    {
        m_problem = m_loader.GetLastProblem().IsNULLOrEmpty() ? job->GetProblem() : m_loader.GetLastProblem();
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CRigEditSession: The cook of " << m_place.sourceVfsPath << " failed: " << m_problem );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSession: Cooked " << m_place.sourceVfsPath << " with its rig edit document: " << m_cookResult.summary );
    }
    NotifyObservers( CookedEvent );
}

/*-------------------------------------------------------------------------*/

void
CRigEditSession::End( void )
{GUCEF_TRACE;

    const bool was = m_loading || IsActive();
    // the job in flight is dropped: its end is no news
    m_job = GUCEF_NULL;
    if ( m_loading || m_cooking || m_weighting || m_exporting )
        m_loader.Cancel();
    m_jobPtr = TAssetLoadJobPtr();
    m_loading = false;
    m_cooking = false;
    m_weighting = false;
    m_exporting = false;
    ReleaseData();
    if ( was )
    {
        ++m_revision;
        ++m_structureRevision;
        NotifyObservers( EndedEvent );
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::IsLoading( void ) const
{GUCEF_TRACE;

    return m_loading;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::IsActive( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_history && GUCEF_NULL != m_scene;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::IsBusy( void ) const
{GUCEF_TRACE;

    return m_loading || m_cooking || m_weighting || m_exporting;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSession::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

const CRigEditSession::SPlace&
CRigEditSession::GetPlace( void ) const
{GUCEF_TRACE;

    return m_place;
}

/*-------------------------------------------------------------------------*/

void
CRigEditSession::SetMode( EMode mode )
{GUCEF_TRACE;

    if ( mode == m_mode )
        return;
    m_mode = mode;
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

CRigEditSession::EMode
CRigEditSession::GetMode( void ) const
{GUCEF_TRACE;

    return m_mode;
}

/*-------------------------------------------------------------------------*/

const char*
CRigEditSession::GetModeName( EMode mode )
{GUCEF_TRACE;

    return MODE_BIND == mode ? "Bind" : "Pose";
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetScene&
CRigEditSession::GetScene( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scene ? *m_scene : EmptyScene;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditSession::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

const CRigEditHistory*
CRigEditSession::GetHistory( void ) const
{GUCEF_TRACE;

    return m_history;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSession::GetImporterName( void ) const
{GUCEF_TRACE;

    return m_importerName;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::HadDocument( void ) const
{GUCEF_TRACE;

    return m_hadDocument;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::GetBindWorld( const CORE::CString& bone, MATH::TFloat32Matrix4D& bindWorld ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_scene )
        return false;
    const Int32 node = m_scene->FindNode( bone );
    if ( node < 0 )
        return false;
    // as the applier sees it: the inverse of the inverse bind matrix of a joint, else the world transform
    for ( size_t s=0; s<m_scene->m_skins.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSkin& skin = m_scene->m_skins[ s ];
        for ( size_t j=0; j<skin.joints.size() && j<skin.inverseBindMatrices.size(); ++j )
        {
            if ( skin.joints[ j ] == (UInt32) node )
            {
                bindWorld = skin.inverseBindMatrices[ j ].Inverse();
                return true;
            }
        }
    }
    bindWorld = m_scene->GetWorldMatrix( (UInt32) node );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditSession::GetParentName( const CORE::CString& bone ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_scene )
        return CORE::CString::Empty;
    const Int32 node = m_scene->FindNode( bone );
    if ( node < 0 || m_scene->m_nodes[ node ].parent < 0 )
        return CORE::CString::Empty;
    return m_scene->m_nodes[ m_scene->m_nodes[ node ].parent ].name;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditSession::GetStructureRevision( void ) const
{GUCEF_TRACE;

    return m_structureRevision;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditSession::GetSkinningSignature( void ) const
{GUCEF_TRACE;

    UInt32 signature = 0;
    if ( GUCEF_NULL == m_scene )
        return signature;
    UInt32 bit = 1;
    for ( size_t m=0; m<m_scene->m_meshes.size(); ++m )
        for ( size_t s=0; s<m_scene->m_meshes[ m ].subMeshes.size(); ++s, ++bit )
            if ( m_scene->m_meshes[ m ].subMeshes[ s ].IsSkinned() )
                signature += bit * 2654435761u;
    signature += (UInt32) m_scene->m_skins.size() * 31u + (UInt32) m_scene->m_nodes.size() * 131u;
    for ( size_t n=0; n<m_scene->m_nodes.size(); ++n )
        signature += (UInt32) ( m_scene->m_nodes[ n ].skin + 2 ) * (UInt32) ( n + 1 );
    return signature;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::AreWeightOperations( UInt32 from, UInt32 to ) const
{GUCEF_TRACE;

    for ( UInt32 i=from; i<to; ++i )
    {
        const CORE::CDataNode* operation = m_history->GetOperation( i );
        if ( GUCEF_NULL == operation || !CRigEditHistory::IsWeightOperation( *operation ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditSession::Changed( bool sceneChanged, bool structureChanged )
{GUCEF_TRACE;

    if ( sceneChanged )
    {
        ++m_revision;
        if ( structureChanged )
            ++m_structureRevision;
    }
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::Commit( const CORE::CDataNode& operation, CORE::CString& message )
{GUCEF_TRACE;

    if ( !IsActive() )
    {
        message = "There is no rig edit session";
        return false;
    }
    if ( m_weighting )
    {
        message = "Automatic weights are being computed: wait for them";
        return false;
    }
    const UInt32 signature = GetSkinningSignature();
    if ( !m_history->Commit( operation, *m_scene, message, m_author ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSession: The operation " << operation.GetAttributeValueOrChildValueByName( "op" ).AsString() << " was skipped: " << message );
        return false;
    }
    Changed( true, !CRigEditHistory::IsWeightOperation( operation ) || signature != GetSkinningSignature() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::SetBind( const CORE::CString& bone, const MATH::TFloat32Matrix4D& bindWorld, bool childrenFollow, CORE::CString& message )
{GUCEF_TRACE;

    MATH::TFloat32Transform3D transform;
    if ( !ASSETCONVERTER::CRigEditDocument::MatrixToTransform( bindWorld, transform ) )
    {
        message = "The bind transform of " + bone + " is not a rotation, scale and position";
        return false;
    }
    CORE::CDataNode operation( GUCEF_DATATYPE_OBJECT );
    operation.SetAttribute( "op", ASSETCONVERTER::CRigEditDocument::OpSetBind );
    operation.SetAttribute( "bone", bone );
    ASSETCONVERTER::CRigEditDocument::WriteTransform( transform, *operation.AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
    operation.SetAttribute( "children", childrenFollow ? "follow" : "keep" );
    return Commit( operation, message );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::JoinSteps( UInt64 firstSerial )
{GUCEF_TRACE;

    return IsActive() && !m_weighting && m_history->JoinSteps( firstSerial );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::CommitGroup( const CRigEditHistory::TOperationVector& operations, const CRigEditHistory::TWeightSetPtrVector& weightSets, CORE::CString& message )
{GUCEF_TRACE;

    if ( !IsActive() )
    {
        message = "There is no rig edit session";
        return false;
    }
    if ( m_weighting )
    {
        message = "Automatic weights are being computed: wait for them";
        return false;
    }
    const UInt32 signature = GetSkinningSignature();
    if ( !m_history->CommitGroup( operations, weightSets, *m_scene, message, m_author ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSession: A step of " << (UInt32) operations.size() << " operations was skipped: " << message );
        return false;
    }
    bool weightsOnly = true;
    for ( size_t i=0; i<operations.size(); ++i )
        weightsOnly = weightsOnly && CRigEditHistory::IsWeightOperation( operations[ i ] );
    Changed( true, !weightsOnly || signature != GetSkinningSignature() );
    return true;
}

/*-------------------------------------------------------------------------*/

CRigSurfaceProbe*
CRigEditSession::GetSurfaceProbe( void )
{GUCEF_TRACE;

    return IsActive() ? m_probe : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CRigEditSession::SetAuthor( const CORE::CString& author )
{GUCEF_TRACE;

    m_author = author.IsNULLOrEmpty() ? CRigEditHistory::UserAuthor : author;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSession::GetAuthor( void ) const
{GUCEF_TRACE;

    return m_author;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSession::GetUndoAuthor( void ) const
{GUCEF_TRACE;

    return IsActive() ? m_history->GetUndoAuthor() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSession::GetRedoAuthor( void ) const
{GUCEF_TRACE;

    return IsActive() ? m_history->GetRedoAuthor() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::StartAutoWeights( const CORE::CString::StringVector& targets, const CORE::CString& attach )
{GUCEF_TRACE;

    m_problem.Clear();
    if ( !IsActive() )
    {
        m_problem = "There is no rig edit session";
        return false;
    }
    if ( IsBusy() )
    {
        m_problem = "The session is busy";
        return false;
    }
    if ( targets.empty() )
    {
        m_problem = "There are no bones to weight";
        return false;
    }
    const Int32 skin = CRigEditOperations::FindSkinOf( *m_scene, m_scene->FindNode( targets[ 0 ] ) );
    if ( skin < 0 )
    {
        m_problem = targets[ 0 ] + " is not a joint of the skeleton";
        return false;
    }
    CRigEditSessionJob* job = GUCEF_NEW CRigEditSessionJob( *m_scene, skin, targets, attach, ASSETCONVERTER::SSkinWeightProblem::SParameters() );
    m_jobPtr = TAssetLoadJobPtr( job );
    m_job = job;
    m_weighting = true;
    m_weightSummary.Clear();
    m_weightTargets = targets;
    m_weightAuthor = m_author;
    m_loader.DescribeNext( "rigedit", "weights", m_place.sourceVfsPath );
    if ( m_loader.Begin( m_jobPtr, "Automatic weights for " + CORE::UInt32ToString( (UInt32) targets.size() ) + ( 1 == targets.size() ? " bone" : " bones" ) ).HasNoFuture() )
    {
        m_weighting = false;
        m_job = GUCEF_NULL;
        m_jobPtr = TAssetLoadJobPtr();
        m_problem = "The automatic weights cannot start: no thread for them";
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSession: Automatic weights for " << (UInt32) targets.size() << " bones from " << ( attach.IsNULLOrEmpty() ? CORE::CString( "the root" ) : attach ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::IsSolvingWeights( void ) const
{GUCEF_TRACE;

    return m_weighting;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::CancelAutoWeights( void )
{GUCEF_TRACE;

    if ( !m_weighting )
        return false;
    // the job in flight is dropped: its end is no news
    m_job = GUCEF_NULL;
    m_loader.Cancel();
    m_jobPtr = TAssetLoadJobPtr();
    m_weighting = false;
    m_problem = "The automatic weights were cancelled";
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSession: Automatic weights for " << m_place.sourceVfsPath << " cancelled" );
    NotifyObservers( WeightsEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CRigEditSession::GetWeightTargets( void ) const
{GUCEF_TRACE;

    return m_weightTargets;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSession::GetWeightSummary( void ) const
{GUCEF_TRACE;

    return m_weightSummary;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::Undo( void )
{GUCEF_TRACE;

    if ( !IsActive() || m_weighting )
        return false;
    const UInt32 before = m_history->GetCursor();
    const UInt32 signature = GetSkinningSignature();
    if ( !m_history->Undo( *m_scene ) )
        return false;
    Changed( true, !AreWeightOperations( m_history->GetCursor(), before ) || signature != GetSkinningSignature() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::Redo( void )
{GUCEF_TRACE;

    if ( !IsActive() || m_weighting )
        return false;
    const UInt32 before = m_history->GetCursor();
    const UInt32 signature = GetSkinningSignature();
    if ( !m_history->Redo( *m_scene ) )
        return false;
    Changed( true, !AreWeightOperations( before, m_history->GetCursor() ) || signature != GetSkinningSignature() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::CanUndo( void ) const
{GUCEF_TRACE;

    return IsActive() && m_history->CanUndo();
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::CanRedo( void ) const
{GUCEF_TRACE;

    return IsActive() && m_history->CanRedo();
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::IsModified( void ) const
{GUCEF_TRACE;

    return IsActive() && m_history->IsModified();
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditSession::GetOperationCount( void ) const
{GUCEF_TRACE;

    return IsActive() ? m_history->GetCursor() : 0;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::Save( void )
{GUCEF_TRACE;

    if ( !IsActive() )
    {
        m_problem = "There is no rig edit session";
        return false;
    }
    ASSETCONVERTER::CRigEditDocument document;
    m_history->GetDocument( document );
    m_lastCompacted = 0;
    if ( m_compactOnSave )
    {
        CORE::CString problem;
        if ( !CRigEditHistory::Compact( document, m_lastCompacted, problem ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSession: The weight operations are saved as they are, they cannot be merged: " << problem );
    }
    if ( !document.Save( m_place.documentVfsPath ) )
    {
        m_problem = "The rig edit document cannot be written to " + m_place.documentLocation;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CRigEditSession: " << m_problem );
        return false;
    }
    if ( !m_place.servicePath.IsNULLOrEmpty() )
    {
        CORE::CString problem;
        if ( GUCEF_NULL == m_changeSet )
            problem = "there are no working copies";
        else
            m_changeSet->RecordFile( m_place.serviceKey, m_place.servicePath, m_place.assetPath, "rig-edit", CORE::CString::Empty, CORE::CString::Empty, problem );
        if ( !problem.IsNULLOrEmpty() )
        {
            m_problem = "The rig edit document is not recorded in the working copy: " + problem;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CRigEditSession: " << m_problem );
            return false;
        }
    }
    m_history->MarkSaved();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CRigEditSession: Saved " << document.GetOperationCount() << " rig edit operations to " << m_place.documentLocation <<
               " (" << m_lastCompacted << " weight operations merged)" );
    Changed( false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditSession::SetChangeSet( CWorkbenchChangeSet* changeSet )
{GUCEF_TRACE;

    m_changeSet = changeSet;
}

/*-------------------------------------------------------------------------*/

void
CRigEditSession::SetCompactOnSave( bool compact )
{GUCEF_TRACE;

    m_compactOnSave = compact;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::GetCompactOnSave( void ) const
{GUCEF_TRACE;

    return m_compactOnSave;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditSession::GetLastCompacted( void ) const
{GUCEF_TRACE;

    return m_lastCompacted;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::StartExport( const CPackAssetConverter::SRequest& request, const CORE::CString& destinationVfsFolder )
{GUCEF_TRACE;

    m_problem.Clear();
    if ( !IsActive() )
    {
        m_problem = "There is no rig edit session";
        return false;
    }
    if ( IsBusy() )
    {
        m_problem = "The session is busy";
        return false;
    }
    if ( destinationVfsFolder.IsNULLOrEmpty() || request.cacheFolder.IsNULLOrEmpty() || !CPackAssetConverter::Mount( request ) )
    {
        m_problem = "The folders of the export cannot be made";
        return false;
    }
    CPackAssetConverter::SRequest exported = request;
    exported.force = true;
    exported.cook = false;
    if ( exported.converter.IsNULLOrEmpty() )
        exported.converter = m_importerName;
    ASSETCONVERTER::CRigEditDocument document;
    m_history->GetDocument( document );
    UInt32 merged = 0;
    CORE::CString problem;
    CRigEditHistory::Compact( document, merged, problem );
    CRigEditSessionJob* job = GUCEF_NEW CRigEditSessionJob( exported, document, destinationVfsFolder );
    m_jobPtr = TAssetLoadJobPtr( job );
    m_job = job;
    m_exporting = true;
    m_exportedFiles.clear();
    m_loader.DescribeNext( "rigedit", "export", m_place.sourceVfsPath );
    if ( m_loader.Begin( m_jobPtr, "Exporting a rigged glTF" ).HasNoFuture() )
    {
        m_exporting = false;
        m_job = GUCEF_NULL;
        m_jobPtr = TAssetLoadJobPtr();
        m_problem = "The export cannot start: no thread for it";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::IsExporting( void ) const
{GUCEF_TRACE;

    return m_exporting;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CRigEditSession::GetExportedFiles( void ) const
{GUCEF_TRACE;

    return m_exportedFiles;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::CanCook( void ) const
{GUCEF_TRACE;

    return IsActive() && !m_place.cookRequest.cacheFolder.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::StartCook( void )
{GUCEF_TRACE;

    if ( !CanCook() )
    {
        m_problem = "The workbench does not convert this model itself: use " + CCookedOutputResolver::GetConvertCommandText( m_place.cookRequest.cookTarget ) + " of its pack";
        return false;
    }
    if ( IsBusy() )
    {
        m_problem = "The session is busy";
        return false;
    }
    if ( !Save() )
        return false;
    CPackAssetConverter::SRequest request = m_place.cookRequest;
    request.force = true;
    request.cook = true;
    // a store asset: the files of its working copy are the authored inputs of the conversion in the cache, as the service places them
    if ( !m_place.servicePath.IsNULLOrEmpty() && GUCEF_NULL != m_changeSet )
    {
        const CORE::CString intermediate = "/" + CPackAssetConverter::GetCacheMountPoint( request ) + "/intermediate";
        CORE::CString problem;
        if ( !m_changeSet->PlaceIntermediateFiles( m_place.serviceKey, m_place.servicePath, m_place.assetPath, intermediate, problem ) )
        {
            m_problem = "The files of the working copy cannot be placed for the conversion: " + problem;
            return false;
        }
    }
    // the importer that read the model for the session converts it
    if ( request.converter.IsNULLOrEmpty() )
        request.converter = m_importerName;
    CRigEditSessionJob* job = GUCEF_NEW CRigEditSessionJob( request );
    m_jobPtr = TAssetLoadJobPtr( job );
    m_job = job;
    m_cooking = true;
    m_cookResult = CPackAssetConverter::SResult();
    m_loader.DescribeNext( "rigedit", "cook", m_place.sourceVfsPath );
    if ( m_loader.Begin( m_jobPtr, "Converting with the rig edits" ).HasNoFuture() )
    {
        m_cooking = false;
        m_job = GUCEF_NULL;
        m_jobPtr = TAssetLoadJobPtr();
        m_problem = "The conversion cannot start: no thread for it";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditSession::IsCooking( void ) const
{GUCEF_TRACE;

    return m_cooking;
}

/*-------------------------------------------------------------------------*/

const CPackAssetConverter::SResult&
CRigEditSession::GetCookResult( void ) const
{GUCEF_TRACE;

    return m_cookResult;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRigEditSession::DescribeState( void ) const
{GUCEF_TRACE;

    if ( m_loading )
        return "Reading the rig ...";
    if ( !IsActive() )
        return CORE::CString::Empty;
    // short enough for a window of 1280 pixels: the state first, the keys last
    CORE::CString text = MODE_BIND == m_mode ? "Editing bind pose" : "Posing to test: nothing is saved (Rig, Reset pose)";
    const UInt32 count = m_history->GetCursor();
    text += " | " + CORE::UInt32ToString( count ) + ( 1 == count ? " change" : " changes" );
    if ( m_history->IsModified() )
        text += ", not saved *";
    else
        text += ", saved";
    if ( m_cooking )
        text += " | converting ...";
    else
    if ( MODE_BIND == m_mode )
        text += " | Ctrl+Z undo, Ctrl+Y redo, Ctrl+S save";
    return text;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditSession::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::ASSETWORKBENCH::CRigEditSession";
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
