/*
 *  AssetWorkbenchLib: the rig templates and clip candidates of the clip harvest of the asset store service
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#include "AssetWorkbenchLib_CRigTemplateHarvest.h"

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

const CORE::CEvent CRigTemplateHarvest::ChangedEvent = "GUCEF::ASSETWORKBENCH::CRigTemplateHarvest::ChangedEvent";
const CORE::CEvent CRigTemplateHarvest::DecidedEvent = "GUCEF::ASSETWORKBENCH::CRigTemplateHarvest::DecidedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Text( const CORE::CDataNode* node, const char* name )
{
    return GUCEF_NULL == node ? CORE::CString::Empty : node->GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

UInt32
Number( const CORE::CDataNode* node, const char* name )
{
    return GUCEF_NULL == node ? 0 : node->GetAttributeValueOrChildValueByName( name ).AsUInt32( 0, true );
}

CORE::CString
Seconds( Float32 seconds )
{
    const Int32 ms = (Int32) ( seconds * 1000.0f + 0.5f );
    const Int32 hundredths = ( ms % 1000 ) / 10;
    return CORE::Int32ToString( ms / 1000 ) + "." + ( hundredths < 10 ? "0" : "" ) + CORE::Int32ToString( hundredths ) + " s";
}

CORE::CString
Join( const CORE::CString::StringVector& items )
{
    CORE::CString text;
    for ( size_t i=0; i<items.size(); ++i )
        text += ( 0 == i ? CORE::CString::Empty : CORE::CString( ", " ) ) + items[ i ];
    return text;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigTemplateHarvest::STemplate::STemplate( void )
    : id()
    , profile()
    , profileFit( 0.0f )
    , customProfileSeed( false )
    , bones( 0 )
    , members( 0 )
    , candidates( 0 )
    , accepted( 0 )
    , rejected( 0 )
    , representativePack()
    , representativeResource()
    , representativeModel()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigTemplateHarvest::SSource::SSource( void )
    : packTitle()
    , resource()
    , clip()
    , space()
    , licence()
    , noMachineLearning( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRigTemplateHarvest::SCandidate::SCandidate( void )
    : id()
    , name()
    , duration( 0.0f )
    , loop( false )
    , rootMotion()
    , proposedTag()
    , state()
    , tags()
    , clip()
    , sources()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CRigTemplateHarvest::SSource*
CRigTemplateHarvest::SCandidate::GetPreviewSource( void ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<sources.size(); ++s )
        if ( "role" == sources[ s ].space )
            return &sources[ s ];
    return sources.empty() ? GUCEF_NULL : &sources[ 0 ];
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateHarvest::RegisterEvents( void )
{GUCEF_TRACE;

    ChangedEvent.Initialize();
    DecidedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CRigTemplateHarvest::CRigTemplateHarvest( void )
    : CORE::CObservingNotifier()
    , m_service( GUCEF_NULL )
    , m_templates()
    , m_candidates()
    , m_selectedTemplate( -1 )
    , m_selectedCandidate( -1 )
    , m_wantedTemplate()
    , m_wantedCandidate()
    , m_harvested( false )
    , m_producedUtc()
    , m_clipsFolder()
    , m_lastClip()
    , m_status( "No harvest read yet: Refresh" )
    , m_question( QUESTION_NONE )
    , m_future( CORE::TASKSTATUS_UNDEFINED )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CRigTemplateHarvest::~CRigTemplateHarvest()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigTemplateHarvest::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CRigTemplateHarvest";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateHarvest::SetService( ASSETSTORE::CIAssetStoreService* service )
{GUCEF_TRACE;

    if ( service == m_service )
        return;
    m_service = service;
    m_question = QUESTION_NONE;
    m_future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateHarvest::IsBusy( void ) const
{GUCEF_TRACE;

    return QUESTION_NONE != m_question;
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateHarvest::SetStatus( const CORE::CString& status )
{GUCEF_TRACE;

    m_status = status;
}

/*-------------------------------------------------------------------------*/

const CORE::CString& CRigTemplateHarvest::GetStatus( void ) const { return m_status; }
const CRigTemplateHarvest::TTemplateVector& CRigTemplateHarvest::GetTemplates( void ) const { return m_templates; }
const CRigTemplateHarvest::TCandidateVector& CRigTemplateHarvest::GetCandidates( void ) const { return m_candidates; }
bool CRigTemplateHarvest::IsHarvested( void ) const { return m_harvested; }
const CORE::CString& CRigTemplateHarvest::GetProducedUtc( void ) const { return m_producedUtc; }
const CORE::CString& CRigTemplateHarvest::GetClipsFolder( void ) const { return m_clipsFolder; }
Int32 CRigTemplateHarvest::GetSelectedTemplate( void ) const { return m_selectedTemplate; }
Int32 CRigTemplateHarvest::GetSelectedCandidate( void ) const { return m_selectedCandidate; }
const CORE::CString& CRigTemplateHarvest::GetLastClip( void ) const { return m_lastClip; }

/*-------------------------------------------------------------------------*/

const CRigTemplateHarvest::SCandidate*
CRigTemplateHarvest::GetSelectedCandidateData( void ) const
{GUCEF_TRACE;

    return m_selectedCandidate >= 0 && m_selectedCandidate < (Int32) m_candidates.size() ? &m_candidates[ m_selectedCandidate ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CRigTemplateHarvest::STemplate*
CRigTemplateHarvest::GetSelectedTemplateData( void ) const
{GUCEF_TRACE;

    return m_selectedTemplate >= 0 && m_selectedTemplate < (Int32) m_templates.size() ? &m_templates[ m_selectedTemplate ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateHarvest::Refresh( CORE::CString& problem )
{GUCEF_TRACE;

    return AskSummary( problem );
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateHarvest::AskSummary( CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_service )
    {
        problem = "The asset store service is not there";
        return false;
    }
    if ( IsBusy() )
    {
        problem = "A question to the service waits for its answer";
        return false;
    }
    ASSETSTORE::CAssetPipelineRequest request;
    request.operation = ASSETSTORE::CAssetPipelineOperations::HarvestTemplates;
    request.arguments.SetAttribute( "summary", true );
    if ( !m_service->IsInProcess() )
    {
        m_future = m_service->RunPipelineQueryAsync( request );
        if ( !m_future.HasAFuture() )
        {
            problem = "The service cannot be asked now";
            return false;
        }
        m_question = QUESTION_SUMMARY;
        SetStatus( "Asking the service for the rig templates..." );
        NotifyObservers( ChangedEvent );
        return true;
    }
    ASSETSTORE::CAssetServiceDocument answer;
    m_service->RunPipelineQuery( request, answer );
    TakeSummary( answer );
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != answer.status )
    {
        problem = answer.message;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateHarvest::AskTemplate( CORE::CString& problem )
{GUCEF_TRACE;

    const STemplate* entry = GetSelectedTemplateData();
    if ( GUCEF_NULL == entry || GUCEF_NULL == m_service )
    {
        m_candidates.clear();
        m_selectedCandidate = -1;
        NotifyObservers( ChangedEvent );
        return GUCEF_NULL != m_service;
    }
    ASSETSTORE::CAssetPipelineRequest request;
    request.operation = ASSETSTORE::CAssetPipelineOperations::HarvestTemplates;
    request.arguments.SetAttribute( "templateId", entry->id );
    if ( !m_service->IsInProcess() )
    {
        m_future = m_service->RunPipelineQueryAsync( request );
        if ( !m_future.HasAFuture() )
        {
            problem = "The service cannot be asked now";
            return false;
        }
        m_question = QUESTION_TEMPLATE;
        SetStatus( "Asking the service for the candidates of " + entry->id + "..." );
        NotifyObservers( ChangedEvent );
        return true;
    }
    ASSETSTORE::CAssetServiceDocument answer;
    m_service->RunPipelineQuery( request, answer );
    TakeTemplate( answer );
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != answer.status )
    {
        problem = answer.message;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateHarvest::TakeSummary( const ASSETSTORE::CAssetServiceDocument& answer )
{GUCEF_TRACE;

    const CORE::CString selected = GUCEF_NULL != GetSelectedTemplateData() ? GetSelectedTemplateData()->id : m_wantedTemplate;
    m_templates.clear();
    m_selectedTemplate = -1;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != answer.status )
    {
        m_candidates.clear();
        m_selectedCandidate = -1;
        SetStatus( "The rig templates cannot be read: " + answer.message );
        NotifyObservers( ChangedEvent );
        return;
    }
    const CORE::CDataNode& document = answer.document;
    m_harvested = document.GetAttributeValueOrChildValueByName( "harvested" ).AsBool( false, true );
    m_producedUtc = Text( &document, "producedUtc" );
    m_clipsFolder = Text( &document, "clipsFolder" );
    const CORE::CDataNode* templates = document.FindChild( "templates" );
    if ( GUCEF_NULL != templates )
    {
        for ( CORE::CDataNode::const_iterator t = templates->ConstBegin(); t != templates->ConstEnd(); ++t )
        {
            STemplate entry;
            entry.id = Text( *t, "id" );
            entry.profile = Text( *t, "profile" );
            entry.profileFit = (*t)->GetAttributeValueOrChildValueByName( "profileFit" ).AsFloat32( 0.0f, true );
            entry.customProfileSeed = (*t)->GetAttributeValueOrChildValueByName( "customProfileSeed" ).AsBool( false, true );
            entry.bones = Number( *t, "bones" );
            const CORE::CDataNode* members = (*t)->FindChild( "members" );
            entry.members = GUCEF_NULL != members ? members->GetNrOfDirectChildNodes() : 0;
            entry.candidates = Number( *t, "candidateCount" );
            entry.accepted = Number( *t, "accepted" );
            entry.rejected = Number( *t, "rejected" );
            const CORE::CDataNode* representative = (*t)->FindChild( "representative" );
            entry.representativePack = Text( representative, "packTitle" );
            entry.representativeResource = Text( representative, "resource" );
            entry.representativeModel = Text( representative, "model" );
            if ( entry.id == selected )
                m_selectedTemplate = (Int32) m_templates.size();
            m_templates.push_back( entry );
        }
    }
    if ( m_selectedTemplate < 0 && !m_templates.empty() )
        m_selectedTemplate = 0;
    m_wantedTemplate.Clear();
    if ( !m_harvested )
        SetStatus( "No clip harvest yet: start one in Import and Conversion (harvest start)" );
    else
        SetStatus( CORE::UInt32ToString( (UInt32) m_templates.size() ) + " rig templates, harvested " + m_producedUtc );
    NotifyObservers( ChangedEvent );
    CORE::CString problem;
    if ( m_selectedTemplate >= 0 && !AskTemplate( problem ) )
        SetStatus( problem );
    else
    if ( m_selectedTemplate < 0 )
    {
        m_candidates.clear();
        m_selectedCandidate = -1;
        NotifyObservers( ChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateHarvest::TakeTemplate( const ASSETSTORE::CAssetServiceDocument& answer )
{GUCEF_TRACE;

    const CORE::CString selected = GUCEF_NULL != GetSelectedCandidateData() ? GetSelectedCandidateData()->id : m_wantedCandidate;
    m_candidates.clear();
    m_selectedCandidate = -1;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != answer.status )
    {
        SetStatus( "The candidates cannot be read: " + answer.message );
        NotifyObservers( ChangedEvent );
        return;
    }
    const CORE::CDataNode* templates = answer.document.FindChild( "templates" );
    const CORE::CDataNode* entry = GUCEF_NULL != templates && templates->GetNrOfDirectChildNodes() > 0 ? *templates->ConstBegin() : GUCEF_NULL;
    const CORE::CDataNode* candidates = GUCEF_NULL != entry ? entry->FindChild( "candidates" ) : GUCEF_NULL;
    if ( GUCEF_NULL != candidates )
    {
        for ( CORE::CDataNode::const_iterator c = candidates->ConstBegin(); c != candidates->ConstEnd(); ++c )
        {
            SCandidate candidate;
            candidate.id = Text( *c, "id" );
            candidate.name = Text( *c, "name" );
            candidate.duration = (*c)->GetAttributeValueOrChildValueByName( "duration" ).AsFloat32( 0.0f, true );
            candidate.loop = (*c)->GetAttributeValueOrChildValueByName( "loop" ).AsBool( false, true );
            candidate.rootMotion = Text( *c, "rootMotion" );
            candidate.proposedTag = Text( *c, "proposedTag" );
            candidate.state = Text( *c, "state" );
            candidate.clip = Text( *c, "clip" );
            (*c)->GetValuesOfChildByName( "tags", candidate.tags );
            const CORE::CDataNode* sources = (*c)->FindChild( "sources" );
            if ( GUCEF_NULL != sources )
            {
                for ( CORE::CDataNode::const_iterator s = sources->ConstBegin(); s != sources->ConstEnd(); ++s )
                {
                    SSource source;
                    source.packTitle = Text( *s, "packTitle" );
                    source.resource = Text( *s, "resource" );
                    source.clip = Text( *s, "clip" );
                    source.space = Text( *s, "space" );
                    source.licence = Text( (*s)->FindChild( "licence" ), "name" );
                    source.noMachineLearning = (*s)->GetAttributeValueOrChildValueByName( "noMachineLearning" ).AsBool( false, true );
                    candidate.sources.push_back( source );
                }
            }
            if ( candidate.id == selected )
                m_selectedCandidate = (Int32) m_candidates.size();
            m_candidates.push_back( candidate );
        }
    }
    if ( m_selectedCandidate < 0 && !m_candidates.empty() )
        m_selectedCandidate = 0;
    m_wantedCandidate.Clear();
    // the counts of the template follow the decisions
    STemplate* selectedTemplate = m_selectedTemplate >= 0 && m_selectedTemplate < (Int32) m_templates.size() ? &m_templates[ m_selectedTemplate ] : GUCEF_NULL;
    if ( GUCEF_NULL != selectedTemplate )
    {
        selectedTemplate->candidates = Number( entry, "candidateCount" );
        selectedTemplate->accepted = Number( entry, "accepted" );
        selectedTemplate->rejected = Number( entry, "rejected" );
        SetStatus( selectedTemplate->id + ": " + CORE::UInt32ToString( (UInt32) m_candidates.size() ) + " candidates, " + CORE::UInt32ToString( selectedTemplate->accepted ) +
                   " accepted, " + CORE::UInt32ToString( selectedTemplate->rejected ) + " rejected" );
    }
    NotifyObservers( ChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateHarvest::SelectTemplate( UInt32 index )
{GUCEF_TRACE;

    if ( index >= m_templates.size() )
        return false;
    if ( (Int32) index == m_selectedTemplate && !m_candidates.empty() )
        return true;
    m_selectedTemplate = (Int32) index;
    m_candidates.clear();
    m_selectedCandidate = -1;
    if ( IsBusy() )
        return true;            // asked for when the answer that waits is in
    CORE::CString problem;
    if ( !AskTemplate( problem ) )
    {
        SetStatus( problem );
        NotifyObservers( ChangedEvent );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateHarvest::SelectTemplateById( const CORE::CString& idOrIndex )
{GUCEF_TRACE;

    for ( size_t t=0; t<m_templates.size(); ++t )
        if ( m_templates[ t ].id == idOrIndex )
            return SelectTemplate( (UInt32) t );
    const UInt32 index = CORE::StringToUInt32( idOrIndex, (UInt32) -1 );
    return index < m_templates.size() && SelectTemplate( index );
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateHarvest::SelectCandidate( UInt32 index )
{GUCEF_TRACE;

    if ( index >= m_candidates.size() )
        return false;
    m_selectedCandidate = (Int32) index;
    NotifyObservers( ChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateHarvest::SelectCandidateByName( const CORE::CString& idOrName )
{GUCEF_TRACE;

    const CORE::CString wanted = idOrName.Lowercase();
    for ( size_t c=0; c<m_candidates.size(); ++c )
        if ( m_candidates[ c ].id == idOrName || m_candidates[ c ].name.Lowercase() == wanted )
            return SelectCandidate( (UInt32) c );
    for ( size_t c=0; c<m_candidates.size(); ++c )
        if ( m_candidates[ c ].name.Lowercase().HasSubstr( wanted ) >= 0 )
            return SelectCandidate( (UInt32) c );
    const UInt32 index = CORE::StringToUInt32( idOrName, (UInt32) -1 );
    return index < m_candidates.size() && SelectCandidate( index );
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateHarvest::StartHarvest( CORE::CString& message )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_service )
    {
        message = "The asset store service is not there";
        return false;
    }
    ASSETSTORE::CAssetPipelineRequest request;
    request.operation = ASSETSTORE::CAssetPipelineOperations::HarvestClips;
    if ( !m_service->IsInProcess() )
    {
        if ( !m_service->StartPipelineJobAsync( CORE::CString::Empty, request ).HasAFuture() )
        {
            message = "The service cannot be asked now";
            return false;
        }
        message = "The service is asked to harvest the clips of its packs, see the jobs";
    }
    else
    {
        ASSETSTORE::CAssetServiceResult result;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK != m_service->StartPipelineJob( CORE::CString::Empty, request, result ) )
        {
            message = "The clip harvest was not started: " + result.message;
            SetStatus( message );
            NotifyObservers( ChangedEvent );
            return false;
        }
        message = "The clip harvest is job " + result.id + ": Refresh the templates when it is done";
    }
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CRigTemplateHarvest: " << message );
    SetStatus( message );
    NotifyObservers( ChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigTemplateHarvest::Decide( const CORE::CString& action, const CORE::CString::StringVector& tags, Int32 source, Float32 mappingThreshold, CORE::CString& message )
{GUCEF_TRACE;

    const SCandidate* candidate = GetSelectedCandidateData();
    const STemplate* entry = GetSelectedTemplateData();
    if ( GUCEF_NULL == candidate || GUCEF_NULL == entry )
    {
        message = "No candidate is selected";
        return false;
    }
    if ( GUCEF_NULL == m_service )
    {
        message = "The asset store service is not there";
        return false;
    }
    if ( IsBusy() )
    {
        message = "A question to the service waits for its answer";
        return false;
    }
    ASSETSTORE::CAssetPipelineRequest request;
    request.operation = ASSETSTORE::CAssetPipelineOperations::HarvestDecide;
    request.apply = true;
    request.arguments.SetAttribute( "action", action );
    request.arguments.SetAttribute( "candidateId", candidate->id );
    request.arguments.SetAttribute( "templateId", entry->id );
    request.arguments.SetAttribute( "principal", "owner" );
    if ( !tags.empty() )
        request.arguments.SetValuesOfChildByName( "tags", tags );
    if ( source >= 0 )
        request.arguments.SetAttribute( "source", source );
    if ( mappingThreshold >= 0.0f )
        request.arguments.SetAttribute( "mappingThreshold", mappingThreshold );
    m_wantedCandidate = candidate->id;
    if ( !m_service->IsInProcess() )
    {
        m_future = m_service->ApplyPipelineChangeAsync( CORE::CString::Empty, request );
        if ( !m_future.HasAFuture() )
        {
            message = "The service cannot be asked now";
            return false;
        }
        m_question = QUESTION_DECIDE;
        message = action + " " + candidate->name + ": asked";
        SetStatus( message );
        NotifyObservers( ChangedEvent );
        return true;
    }
    ASSETSTORE::CAssetServiceDocument answer;
    const ASSETSTORE::TAssetStoreStatus status = m_service->ApplyPipelineChange( CORE::CString::Empty, request, answer );
    TakeDecision( status, answer );
    message = m_status;
    return ASSETSTORE::ASSETSTORE_STATUS_OK == status;
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateHarvest::TakeDecision( ASSETSTORE::TAssetStoreStatus status, const ASSETSTORE::CAssetServiceDocument& answer )
{GUCEF_TRACE;

    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != status )
    {
        SetStatus( "Not done: " + answer.message );
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CRigTemplateHarvest: " << m_status );
        NotifyObservers( ChangedEvent );
        return;
    }
    const CORE::CString state = Text( &answer.document, "state" );
    if ( "accept" == Text( &answer.document, "action" ) )
        m_lastClip = Text( &answer.document, "clip" );
    SetStatus( answer.message.IsNULLOrEmpty() ? state : answer.message );
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "CRigTemplateHarvest: " << m_status );
    CORE::TCloneableString eventData( state );
    NotifyObservers( DecidedEvent, &eventData );
    // the lists with the decision
    const CORE::CString keep = m_status;
    CORE::CString problem;
    AskTemplate( problem );
    if ( !IsBusy() )
    {
        SetStatus( keep );
        NotifyObservers( ChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateHarvest::Update( void )
{GUCEF_TRACE;

    if ( QUESTION_NONE == m_question || !m_future.IsReady() )
        return;
    const EQuestion question = m_question;
    m_question = QUESTION_NONE;
    ASSETSTORE::CAssetServiceDocument answer;
    ASSETSTORE::TAssetStoreStatus status = ASSETSTORE::ASSETSTORE_STATUS_OK;
    if ( !ASSETSTORE::CIAssetStoreService::TryGetFutureResult( m_future, answer ) )
    {
        status = ASSETSTORE::CIAssetStoreService::GetStatusOfFuture( m_future );
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == status )
            status = ASSETSTORE::ASSETSTORE_STATUS_FAILED;
        answer.status = status;
        answer.message = ASSETSTORE::CIAssetStoreService::GetMessageOfFuture( m_future );
    }
    else
        status = answer.status;
    m_future = CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED );
    if ( QUESTION_SUMMARY == question )
        TakeSummary( answer );
    else
    if ( QUESTION_TEMPLATE == question )
        TakeTemplate( answer );
    else
    if ( QUESTION_DECIDE == question )
        TakeDecision( status, answer );
}

/*-------------------------------------------------------------------------*/

void
CRigTemplateHarvest::Describe( CORE::CString::StringVector& lines ) const
{GUCEF_TRACE;

    lines.push_back( "Clip harvest: " + m_status );
    for ( size_t t=0; t<m_templates.size(); ++t )
    {
        const STemplate& entry = m_templates[ t ];
        lines.push_back( CORE::CString( (Int32) t == m_selectedTemplate ? "* " : "  " ) + CORE::UInt32ToString( (UInt32) t ) + " " + entry.id + "  " +
                         ( entry.profile.IsNULLOrEmpty() ? CORE::CString( "no profile" ) : entry.profile ) + " " + CORE::UInt32ToString( (UInt32) ( entry.profileFit * 100.0f + 0.5f ) ) + "%" +
                         ( entry.customProfileSeed ? " (custom profile seed)" : "" ) + ", " + CORE::UInt32ToString( entry.bones ) + " bones, " + CORE::UInt32ToString( entry.members ) + " models, " +
                         CORE::UInt32ToString( entry.candidates ) + " candidates (" + CORE::UInt32ToString( entry.accepted ) + " accepted, " + CORE::UInt32ToString( entry.rejected ) +
                         " rejected), shown on " + entry.representativePack + " " + entry.representativeResource );
    }
    for ( size_t c=0; c<m_candidates.size(); ++c )
    {
        const SCandidate& candidate = m_candidates[ c ];
        lines.push_back( CORE::CString( (Int32) c == m_selectedCandidate ? "  > " : "    " ) + CORE::UInt32ToString( (UInt32) c ) + " " + candidate.name + "  " + Seconds( candidate.duration ) +
                         ( candidate.loop ? " loop" : "" ) + ", root " + candidate.rootMotion + ", " + candidate.state + ", tags " + Join( candidate.tags ) + ", " +
                         CORE::UInt32ToString( (UInt32) candidate.sources.size() ) + " sources" + ( candidate.clip.IsNULLOrEmpty() ? CORE::CString::Empty : ", clip " + candidate.clip ) );
        if ( (Int32) c != m_selectedCandidate )
            continue;
        for ( size_t s=0; s<candidate.sources.size(); ++s )
            lines.push_back( "        " + candidate.sources[ s ].packTitle + " " + candidate.sources[ s ].resource + " (" + candidate.sources[ s ].space + ", licence " +
                             candidate.sources[ s ].licence + ( candidate.sources[ s ].noMachineLearning ? ", no machine learning" : "" ) + ")" );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
