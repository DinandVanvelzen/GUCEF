/*
 *  AssetConverterLib: the operations on pack projects, for scripts, tools and the workbench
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

#include <algorithm>

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#include "AssetConverterLib_CPackProjectOperationResult.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKPROJECTHOST_H
#include "AssetConverterLib_CIPackProjectHost.h"
#define ASSETCONVERTERLIB_CIPACKPROJECTHOST_H
#endif /* ASSETCONVERTERLIB_CIPACKPROJECTHOST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#include "AssetConverterLib_CPackProjectOperationRequest.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CJSONSCHEMA_H
#include "gucefCORE_CJsonSchema.h"
#define GUCEF_CORE_CJSONSCHEMA_H
#endif /* GUCEF_CORE_CJSONSCHEMA_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_CSECUREBUFFER_H
#include "gucefCORE_CSecureBuffer.h"
#define GUCEF_CORE_CSECUREBUFFER_H
#endif /* GUCEF_CORE_CSECUREBUFFER_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#include "AssetConverterLib_CIPackBuildKeySource.h"
#define ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#include "AssetConverterLib_CPackBuildCache.h"
#define ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCACHE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#include "AssetConverterLib_CPackBuildConfiguration.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATION_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#include "AssetConverterLib_CPackBuildConfigurationResolver.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFLOWPICTURE_H
#include "AssetConverterLib_CPackBuildFlowPicture.h"
#define ASSETCONVERTERLIB_CPACKBUILDFLOWPICTURE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFLOWPICTURE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDGUPPACKOUTPUT_H
#include "AssetConverterLib_CPackBuildGupPackOutput.h"
#define ASSETCONVERTERLIB_CPACKBUILDGUPPACKOUTPUT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDGUPPACKOUTPUT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#include "AssetConverterLib_CPackBuildKeyRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDKEYREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#include "AssetConverterLib_CPackBuildPathMap.h"
#define ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H
#include "AssetConverterLib_CPackBuildPlanRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H
#include "AssetConverterLib_CPackBuildPlanView.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANVIEW_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANNER_H
#include "AssetConverterLib_CPackBuildPlanner.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANNER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANNER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#include "AssetConverterLib_CPackBuildRecord.h"
#define ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRECORD_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#include "AssetConverterLib_CPackBuildReferenceIndex.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H
#include "AssetConverterLib_CPackBuildReferenceRewriter.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUN_H
#include "AssetConverterLib_CPackBuildRun.h"
#define ASSETCONVERTERLIB_CPACKBUILDRUN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRUN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H
#include "AssetConverterLib_CPackBuildRunRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#include "AssetConverterLib_CPackBuildSource.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#include "AssetConverterLib_CPackBuildSourceCandidate.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTEDITOR_H
#include "AssetConverterLib_CPackProjectEditor.h"
#define ASSETCONVERTERLIB_CPACKPROJECTEDITOR_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTEDITOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H
#include "AssetConverterLib_CPackProjectFolderHost.h"
#define ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTFOLDERHOST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONSCHEMAS_H
#include "AssetConverterLib_CPackProjectOperationSchemas.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONSCHEMAS_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONSCHEMAS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#include "AssetConverterLib_CPackProjectSchema.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#include "AssetConverterLib_CPackProjectStorage.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTTABLE_H
#include "AssetConverterLib_CPackProjectTable.h"
#define ASSETCONVERTERLIB_CPACKPROJECTTABLE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTTABLE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H
#include "AssetConverterLib_CPackProjectTableImport.h"
#define ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#include "AssetConverterLib_CPlatformProfile.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#include "AssetConverterLib_CPlatformProfileRegistry.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H
#include "AssetConverterLib_CPlatformProfileValue.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHCONTENT_H
#include "AssetConverterLib_CPackPublishContent.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHCONTENT_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHCONTENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#include "AssetConverterLib_CPackPublishLayout.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHLAYOUT_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKPUBLISHRECEIVER_H
#include "AssetConverterLib_CIPackPublishReceiver.h"
#define ASSETCONVERTERLIB_CIPACKPUBLISHRECEIVER_H
#endif /* ASSETCONVERTERLIB_CIPACKPUBLISHRECEIVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#include "AssetConverterLib_CPackPublishTransfer.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHTRANSFER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHER_H
#include "AssetConverterLib_CPackPublisher.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHER_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackProjectOperations.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackProjectOperations::List = "packproject_list";
const CORE::CString CPackProjectOperations::Get = "packproject_get";
const CORE::CString CPackProjectOperations::Create = "packproject_create";
const CORE::CString CPackProjectOperations::Edit = "packproject_edit";
const CORE::CString CPackProjectOperations::Items = "packproject_items";
const CORE::CString CPackProjectOperations::ItemsEdit = "packproject_items_edit";
const CORE::CString CPackProjectOperations::CsvImport = "packproject_csv_import";
const CORE::CString CPackProjectOperations::CsvExport = "packproject_csv_export";
const CORE::CString CPackProjectOperations::IndexImport = "packproject_index_import";
const CORE::CString CPackProjectOperations::References = "packproject_references";
const CORE::CString CPackProjectOperations::SuggestSources = "packproject_suggest_sources";
const CORE::CString CPackProjectOperations::Saved = "packproject_saved";
const CORE::CString CPackProjectOperations::WorkflowUpdate = "packproject_workflow_update";
const CORE::CString CPackProjectOperations::KeyCreate = "packproject_key_create";
const CORE::CString CPackProjectOperations::ProfileList = "platformprofile_list";
const CORE::CString CPackProjectOperations::ProfileGet = "platformprofile_get";
const CORE::CString CPackProjectOperations::Plan = "packproject_plan";
const CORE::CString CPackProjectOperations::Flow = "packproject_flow";
const CORE::CString CPackProjectOperations::Tree = "packproject_tree";
const CORE::CString CPackProjectOperations::Build = "packproject_build";
const CORE::CString CPackProjectOperations::Verify = "packproject_verify";
const CORE::CString CPackProjectOperations::Publish = "packproject_publish";
const CORE::CString CPackProjectOperations::Records = "packproject_records";
const CORE::CString CPackProjectOperations::Compare = "packproject_compare";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const size_t MaxProblems = 200;
const UInt64 DefaultPageSize = 100;
const UInt64 DefaultCandidates = 5;
const size_t MaxSuggestedItems = 50;
const char* const RecordEnding = ".build.json";
const char* const ProfileFolder = "profiles";
const UInt32 KeySize = 32;

/*-------------------------------------------------------------------------*/

const char*
GetJobWord( bool isRelease )
{GUCEF_TRACE;

    return isRelease ? "release" : "development";
}

/*-------------------------------------------------------------------------*/

bool
Contains( const CORE::CString::StringVector& values, const CORE::CString& value )
{GUCEF_TRACE;

    return values.end() != std::find( values.begin(), values.end(), value );
}

/*-------------------------------------------------------------------------*/

bool
MatchesVariant( const CORE::CString& selector, const CORE::CString& variantName )
{GUCEF_TRACE;

    CORE::CString target;
    CORE::CString variant;
    return CPackProjectVariantSelector::SplitVariantName( variantName, target, variant ) && CPackProjectVariantSelector( selector ).Matches( target, variant );
}

/*-------------------------------------------------------------------------*/

template < class T >
void
WriteEntries( CORE::CDataNode& document, const char* name, const GUCEF::vector< T >& entries )
{GUCEF_TRACE;

    CORE::CDataNode* array = document.AddChild( name, GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNodeSerializableSettings settings;
    for ( size_t i=0; i<entries.size(); ++i )
        entries[ i ].Serialize( *array->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ), settings );
}

/*-------------------------------------------------------------------------*/

void
WriteProblems( CORE::CDataNode& document, const TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    // what stops a build comes first, so that a cut list does not hide it
    CORE::CDataNode* array = document.AddChild( "problems", GUCEF_DATATYPE_ARRAY );
    size_t count = 0;
    for ( Int32 severity=PACKPROBLEMSEVERITY_ERROR; severity>=PACKPROBLEMSEVERITY_NOTE; --severity )
        for ( size_t p=0; p<problems.size(); ++p )
            if ( severity == (Int32) problems[ p ].GetSeverity() && count++ < MaxProblems )
                problems[ p ].Serialize( *array->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
}

/*-------------------------------------------------------------------------*/

void
WriteProblemCounts( CORE::CDataNode& document, const TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    UInt32 warnings = 0;
    for ( size_t p=0; p<problems.size(); ++p )
        if ( PACKPROBLEMSEVERITY_WARNING == problems[ p ].GetSeverity() )
            ++warnings;
    document.SetAttribute( "problemCount", CPackProjectProblem::CountErrors( problems ) );
    document.SetAttribute( "warningCount", warnings );
}

/*-------------------------------------------------------------------------*/

void
AddOnce( TPackProjectProblemVector& problems, const TPackProjectProblemVector& found )
{GUCEF_TRACE;

    CORE::CString::StringSet known;
    for ( size_t p=0; p<problems.size(); ++p )
        known.insert( problems[ p ].GetCode() + "\n" + problems[ p ].GetItemId() + "\n" + problems[ p ].GetVariant() + "\n" + problems[ p ].GetPlace() + "\n" + problems[ p ].GetText() );
    for ( size_t p=0; p<found.size(); ++p )
        if ( known.insert( found[ p ].GetCode() + "\n" + found[ p ].GetItemId() + "\n" + found[ p ].GetVariant() + "\n" + found[ p ].GetPlace() + "\n" + found[ p ].GetText() ).second )
            problems.push_back( found[ p ] );
}

/*-------------------------------------------------------------------------*/

/** Keeps what became of each step of a build, and passes everything on */
class CStepListener : public CIPackBuildObserver
{
    public:

    explicit CStepListener( CIPackBuildObserver* observer )
        : CIPackBuildObserver()
        , m_observer( observer )
        , m_lock()
        , m_states()
        , m_texts()
        , m_wasCancelled( false )
    {GUCEF_TRACE;

    }

    virtual ~CStepListener() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    virtual bool IsCancelRequested( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const bool isRequested = GUCEF_NULL != m_observer && m_observer->IsCancelRequested();
        if ( isRequested )
        {
            MT::CScopeMutex lock( m_lock );
            m_wasCancelled = true;
        }
        return isRequested;
    }

    virtual void OnStepStateChanged( const CORE::CString& stepId, EPackBuildStepState state, const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        {
            MT::CScopeMutex lock( m_lock );
            m_states[ stepId ] = state;
            m_texts[ stepId ] = text;
        }
        if ( GUCEF_NULL != m_observer )
            m_observer->OnStepStateChanged( stepId, state, text );
    }

    virtual void OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CORE::CString& activity ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_observer )
            m_observer->OnProgress( stepsDone, stepsTotal, activity );
    }

    bool WasCancelled( void )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        return m_wasCancelled;
    }

    void Write( const CPackBuildPlan& plan, CORE::CDataNode& document )
    {GUCEF_TRACE;

        MT::CScopeMutex lock( m_lock );
        CORE::CDataNode* array = document.AddChild( "steps", GUCEF_DATATYPE_ARRAY );
        for ( size_t s=0; s<plan.GetSteps().size(); ++s )
        {
            const GUCEF::map< CORE::CString, EPackBuildStepState >::const_iterator state = m_states.find( plan.GetSteps()[ s ].GetId() );
            if ( m_states.end() == state )
                continue;
            CORE::CDataNode* node = array->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "id", plan.GetSteps()[ s ].GetId() );
            node->SetAttribute( "op", plan.GetSteps()[ s ].GetOperation() );
            node->SetAttribute( "item", plan.GetSteps()[ s ].GetItemId() );
            node->SetAttribute( "state", CORE::CString( PackBuildStepStateToString( (*state).second ) ) );
            CPackProject::WriteText( *node, "text", m_texts[ plan.GetSteps()[ s ].GetId() ] );
        }
    }

    private:

    CStepListener( const CStepListener& src );              /**< not implemented */
    CStepListener& operator=( const CStepListener& src );   /**< not implemented */

    CIPackBuildObserver* m_observer;
    MT::CMutex m_lock;
    GUCEF::map< CORE::CString, EPackBuildStepState > m_states;
    GUCEF::map< CORE::CString, CORE::CString > m_texts;
    bool m_wasCancelled;
};

/*-------------------------------------------------------------------------*/

/** One call of an operation: the project it is about and what is made for it */
class COperationCall
{
    public:

    COperationCall( CIPackProjectHost& host, const CPackProjectOperationRequest& request, CPackProjectOperationResult& result );

    bool Run( void );

    private:

    typedef GUCEF::vector< CPackBuildReferenceUse > TUses;

    COperationCall( const COperationCall& src );              /**< not implemented */
    COperationCall& operator=( const COperationCall& src );   /**< not implemented */

    bool ListProjects( void );
    bool GetProject( void );
    bool CreateProject( void );
    bool EditProject( void );
    bool ListItems( void );
    bool EditItems( void );
    bool ImportTable( void );
    bool ExportTable( void );
    bool ImportIndex( void );
    bool ListReferences( void );
    bool SuggestSources( void );
    bool UseSaved( void );
    bool UpdateWorkflow( void );
    bool CreateKeys( void );
    bool ListProfiles( void );
    bool GetProfile( void );
    bool MakePlan( void );
    bool GetFlow( void );
    bool GetTree( void );
    bool Build( void );
    bool Verify( void );
    bool Publish( void );

    /** A publication through the service of a store; what the store does not have is sent */
    bool Send( CIPackPublishReceiver& receiver, const TPackPublishFileVector& content, const CORE::CString::StringSet& kept, const CORE::CDataNode& licences, CORE::CDataNode& answer, CORE::CString& code, CORE::CString& reason );

    bool Restore( const CORE::CString& location, CIPackPublishReceiver* receiver );

    /** The rest of the result of a publication from 'answer' (CPackPublishTransfer::WriteOutcome()) */
    bool FinishPublication( const CORE::CDataNode& answer, bool isDone, const CORE::CString& code, const CORE::CString& reason, TPackProjectProblemVector& problems );
    bool ListRecords( void );
    bool Compare( void );

    bool Fail( const CORE::CString& code, const CORE::CString& message );
    bool FailWith( const TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& message );
    bool Succeed( void );

    CORE::CString Text( const char* name ) const;
    bool Flag( const char* name, bool fallback = false ) const;

    bool Open( void );
    CIPackBuildSourceResolver* GetResolver( void );
    CORE::CString GetProjectFolder( void ) const;

    /** Lets the profiles of a project replace those of the library */
    void LoadProfiles( const CORE::CString& projectVfsFolder );

    bool ResolveFile( const CORE::CString& name, const char* writtenExtension, CORE::CString& vfsPath );
    bool GetOutputFolder( CORE::CString& vfsFolder );
    bool LoadRecord( const CORE::CString& name, CPackBuildRecord& record, CORE::CString& vfsPath );

    /** The folder for outputs, or the one below it that the argument "output" names */
    bool GetOutputFolderOfArguments( CORE::CString& vfsFolder );

    /** A finished output against its record, with the keys that the project has for it. The profiles are loaded */
    bool VerifyOutput( const CPackBuildRecord& record, const CORE::CString& recordVfsPath, TPackProjectProblemVector& problems );
    bool GetPage( size_t total, size_t& first, size_t& end );
    bool CheckSelection( const CORE::CString::StringVector& packs, const CORE::CString::StringVector& variants, const CORE::CString::StringVector& items );
    bool PlanFor( const CPackProject& project, const CORE::CString::StringVector& packs, const CORE::CString::StringVector& variants, const CORE::CString::StringVector& items, bool locked, bool release, CPackBuildPlan& plan );
    bool PlanOfArguments( CPackBuildPlan& plan );
    void RefreshWorkflows( CPackProject& project, const CORE::CString::StringVector& items, bool withDigests );

    /** Shows what changed or keeps it. 'refreshedItems' are those whose workflow the operation asked for */
    bool FinishChange( const CPackProject& before, const CORE::CString& description, TPackProjectProblemVector& problems, bool refreshWorkflows );

    bool FindIndexFile( const CPackProjectIndex& index, CORE::CString& vfsPath );
    bool MayUseKeys( const CPackBuildSecurityConfiguration& security, const CORE::CString& packId, const CORE::CString& variant, TPackProjectProblemVector& problems );
    bool TakeKey( const char* argument, const char* ending, EPackKeyPurpose purpose, CPackBuildSecurityConfiguration& security, CORE::CDataNode& keys );

    CIPackProjectHost& m_host;
    const CPackProjectOperationRequest& m_request;
    CPackProjectOperationResult& m_result;
    const CORE::CDataNode& m_arguments;
    CORE::CDataNode& m_document;
    CPackProject m_project;
    CORE::CString m_path;
    CORE::CString m_revision;
    CPlatformProfileRegistry m_profiles;
    TPackProjectProblemVector m_profileProblems;
    CPackBuildCache m_cache;
    CIPackBuildSourceResolver* m_resolver;
};

/*-------------------------------------------------------------------------*/

COperationCall::COperationCall( CIPackProjectHost& host, const CPackProjectOperationRequest& request, CPackProjectOperationResult& result )
    : m_host( host )
    , m_request( request )
    , m_result( result )
    , m_arguments( request.GetArguments() )
    , m_document( result.GetDocument() )
    , m_project()
    , m_path()
    , m_revision()
    , m_profiles()
    , m_profileProblems()
    , m_cache()
    , m_resolver( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Fail( const CORE::CString& code, const CORE::CString& message )
{GUCEF_TRACE;

    m_result.SetError( code, message );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::FailWith( const TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& message )
{GUCEF_TRACE;

    m_result.SetProblems( problems, code, message );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Succeed( void )
{GUCEF_TRACE;

    m_result.SetIsSuccess( true );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COperationCall::Text( const char* name ) const
{GUCEF_TRACE;

    return CPackProject::ReadText( m_arguments, name );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Flag( const char* name, bool fallback ) const
{GUCEF_TRACE;

    return CPackProject::ReadFlag( m_arguments, name, fallback );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COperationCall::GetProjectFolder( void ) const
{GUCEF_TRACE;

    return CVfsPaths::FolderOf( m_path );
}

/*-------------------------------------------------------------------------*/

void
COperationCall::LoadProfiles( const CORE::CString& projectVfsFolder )
{GUCEF_TRACE;

    m_profiles.Clear();
    m_profileProblems.clear();
    m_profiles.LoadShipped( m_profileProblems );
    const CPlatformProfileRegistry& registered = CAssetConverterGlobal::Instance()->GetPlatformProfileRegistry();
    CORE::CString::StringVector ids;
    registered.GetIds( ids, true );
    for ( size_t i=0; i<ids.size(); ++i )
        m_profiles.Register( *registered.Find( ids[ i ] ) );
    const CORE::CString folder = CVfsPaths::Join( projectVfsFolder, ProfileFolder );
    if ( !m_path.IsNULLOrEmpty() && VFS::CVfsGlobal::Instance()->GetVfs().DirExists( folder ) )
        m_profiles.LoadFolder( folder, m_profileProblems );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Open( void )
{GUCEF_TRACE;

    CORE::CString reason;
    if ( !m_host.ResolveProjectPath( Text( "project" ), m_path, reason ) )
        return Fail( CPackProjectOperationResult::CodeRefused, reason );
    TPackProjectProblemVector problems;
    if ( !m_host.LoadProject( m_path, m_project, m_revision, problems ) )
        return FailWith( problems, CPackProjectProblem::CodeUnreadable, "The project cannot be read" );
    const CORE::CString expected = Text( "revision" );
    if ( !expected.IsNULLOrEmpty() && expected != m_revision )
        return Fail( CPackProjectProblem::CodeRevision, "The project has the revision " + m_revision + " and not " + expected + ": read it again and make the change on what it is by then" );
    return true;
}

/*-------------------------------------------------------------------------*/

CIPackBuildSourceResolver*
COperationCall::GetResolver( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_resolver )
        m_resolver = m_host.GetSourceResolver( m_project, m_path );
    return m_resolver;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::ResolveFile( const CORE::CString& name, const char* writtenExtension, CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CString::StringVector folders;
    m_host.GetProjectFolders( folders );
    if ( !CPackProjectFolderHost::IsBelow( folders, name, vfsPath ) && !CPackProjectFolderHost::IsBelow( folders, CVfsPaths::Join( GetProjectFolder(), name ), vfsPath ) )
        return Fail( CPackProjectOperationResult::CodeRefused, "The path \"" + name + "\" is not below a folder for pack projects" );
    if ( GUCEF_NULL != writtenExtension && CVfsPaths::ExtensionOf( vfsPath ) != writtenExtension )
        return Fail( CPackProjectOperationResult::CodeArguments, "The path \"" + name + "\" does not end in ." + writtenExtension );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::GetOutputFolder( CORE::CString& vfsFolder )
{GUCEF_TRACE;

    CORE::CString reason;
    if ( !m_host.GetOutputFolder( m_path, vfsFolder, reason ) )
        return Fail( CPackProjectOperationResult::CodeRefused, reason );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::GetOutputFolderOfArguments( CORE::CString& vfsFolder )
{GUCEF_TRACE;

    if ( !GetOutputFolder( vfsFolder ) )
        return false;
    const CORE::CString subFolder = Text( "output" );
    if ( subFolder.IsNULLOrEmpty() )
        return true;
    const CORE::CString::StringVector folders( 1, vfsFolder );
    CORE::CString path;
    if ( !CPackProjectFolderHost::IsBelow( folders, CVfsPaths::Join( vfsFolder, subFolder ), path ) )
        return Fail( CPackProjectOperationResult::CodeRefused, "The folder \"" + subFolder + "\" is not below the folder for outputs" );
    vfsFolder = path;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::LoadRecord( const CORE::CString& name, CPackBuildRecord& record, CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CString folder;
    if ( !GetOutputFolder( folder ) )
        return false;
    CORE::CString::StringVector folders;
    folders.push_back( folder );
    if ( !CPackProjectFolderHost::IsBelow( folders, name, vfsPath ) && !CPackProjectFolderHost::IsBelow( folders, CVfsPaths::Join( folder, name ), vfsPath ) )
        return Fail( CPackProjectOperationResult::CodeRefused, "The record \"" + name + "\" is not below the folder for outputs" );
    if ( !vfsPath.EndsWith( RecordEnding ) )
        vfsPath += RecordEnding;
    if ( !record.Load( vfsPath ) )
        return Fail( CPackProjectProblem::CodeUnreadable, "There is no build record \"" + name + "\" that can be read" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::GetPage( size_t total, size_t& first, size_t& end )
{GUCEF_TRACE;

    const CORE::CString cursor = Text( "cursor" );
    for ( UInt32 c=0; c<cursor.Length(); ++c )
        if ( cursor.CodepointAtIndex( c ) < '0' || cursor.CodepointAtIndex( c ) > '9' || cursor.Length() > 18 )
            return Fail( CPackProjectOperationResult::CodeArguments, "The cursor is not one that an answer gave" );
    first = cursor.IsNULLOrEmpty() ? 0 : (size_t) CORE::StringToUInt64( cursor );
    first = first < total ? first : total;
    end = first + (size_t) CPackProject::ReadNumber( m_arguments, "limit", DefaultPageSize );
    end = end < total ? end : total;
    if ( end < total )
        m_document.SetAttribute( "nextCursor", CORE::UInt64ToString( (UInt64) end ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::CheckSelection( const CORE::CString::StringVector& packs, const CORE::CString::StringVector& variants, const CORE::CString::StringVector& items )
{GUCEF_TRACE;

    for ( size_t p=0; p<packs.size(); ++p )
        if ( GUCEF_NULL == m_project.FindPack( packs[ p ] ) )
            return Fail( CPackProjectProblem::CodeUnknownId, "The project has no pack \"" + packs[ p ] + "\"" );
    CORE::CString::StringVector names;
    m_project.GetVariantNames( names );
    for ( size_t v=0; v<variants.size(); ++v )
    {
        bool isFound = false;
        for ( size_t n=0; n<names.size() && !isFound; ++n )
            isFound = MatchesVariant( variants[ v ], names[ n ] );
        if ( !isFound )
            return Fail( CPackProjectProblem::CodeUnknownId, "The project has no variant \"" + variants[ v ] + "\"" );
    }
    for ( size_t i=0; i<items.size(); ++i )
        if ( GUCEF_NULL == m_project.FindItem( items[ i ] ) )
            return Fail( CPackProjectProblem::CodeUnknownId, "The project has no item \"" + items[ i ] + "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::PlanFor( const CPackProject& project, const CORE::CString::StringVector& packs, const CORE::CString::StringVector& variants, const CORE::CString::StringVector& items, bool locked, bool release, CPackBuildPlan& plan )
{GUCEF_TRACE;

    if ( m_cache.GetFolder().IsNULLOrEmpty() )
    {
        LoadProfiles( GetProjectFolder() );
        CORE::CString folder;
        if ( !m_host.GetCacheFolder( m_path, folder ) || !m_cache.Open( folder, m_project.GetCacheLimitInBytes() ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "PackProjectOperations: The build cache \"" << folder << "\" cannot be opened" );
    }
    CPackBuildPlanRequest request;
    request.SetProject( &project );
    request.SetProfiles( &m_profiles );
    request.SetResolver( GetResolver() );
    request.SetCache( m_cache.GetFolder().IsNULLOrEmpty() ? GUCEF_NULL : &m_cache );
    request.SetObserver( m_request.GetObserver() );
    request.SetProjectRevision( m_revision );
    request.SetProjectVfsFolder( GetProjectFolder() );
    request.SetPacks( packs );
    request.SetVariants( variants );
    request.SetItems( items );
    request.SetIsLocked( locked );
    request.SetIsRelease( release );
    CPackBuildPlanner planner;
    const bool isWhole = planner.Plan( request, plan );
    plan.GetProblems().insert( plan.GetProblems().end(), m_profileProblems.begin(), m_profileProblems.end() );
    return isWhole;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::PlanOfArguments( CPackBuildPlan& plan )
{GUCEF_TRACE;

    CORE::CString::StringVector packs;
    CORE::CString::StringVector variants;
    CORE::CString::StringVector items;
    CPackProject::ReadTextList( m_arguments, "packs", packs );
    CPackProject::ReadTextList( m_arguments, "variants", variants );
    CPackProject::ReadTextList( m_arguments, "items", items );
    if ( !CheckSelection( packs, variants, items ) )
        return false;
    PlanFor( m_project, packs, variants, items, Flag( "locked" ), Flag( "release" ), plan );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COperationCall::RefreshWorkflows( CPackProject& project, const CORE::CString::StringVector& items, bool withDigests )
{GUCEF_TRACE;

    if ( GUCEF_NULL == GetResolver() )
        return;
    CPackBuildPlan plan;
    const CORE::CString::StringVector all;
    PlanFor( project, all, all, items, false, false, plan );
    const TPackProjectTargetVector targets( project.GetTargets() );
    TPackProjectProblemVector found;
    CPackBuildPlanner::UpdateProject( plan, project, found );
    if ( withDigests )
        return;
    // the digest says what the whole project was planned with
    for ( size_t t=0; t<targets.size(); ++t )
        for ( size_t v=0; v<targets[ t ].GetVariants().size(); ++v )
            project.GetTargets()[ t ].GetVariants()[ v ].SetProfileDigest( targets[ t ].GetVariants()[ v ].GetProfileDigest() );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::FinishChange( const CPackProject& before, const CORE::CString& description, TPackProjectProblemVector& problems, bool refreshWorkflows )
{GUCEF_TRACE;

    if ( !CPackProjectEditor::CompleteIds( m_project ) )
        return Fail( CPackProjectOperationResult::CodeNotAvailable, "The system gives no random numbers for the ids of the project" );
    TPackProjectProblemVector faults;
    if ( CPackProjectEditor::HasNewFaults( before, m_project, faults ) )
        return FailWith( faults, CPackProjectProblem::CodeUnknownId, "The change makes the project unusable" );

    CORE::CDataNode changes;
    CORE::CString::StringVector items;
    bool isStructure = false;
    CPackProjectEditor::DescribeChanges( before, m_project, changes, items, isStructure );
    const bool isApplied = Flag( "apply" );
    if ( isApplied && refreshWorkflows && ( isStructure || !items.empty() ) )
    {
        const CORE::CString::StringVector all;
        RefreshWorkflows( m_project, isStructure ? all : items, isStructure );
    }

    // also a preview says that the document would not be accepted
    TPackProjectProblemVector found;
    CPackProject checked;
    if ( !CPackProjectStorage::Parse( CPackProjectStorage::ToText( m_project ), checked, found ) )
        return FailWith( found, CPackProjectProblem::CodeSchema, "The project would not fit its schema" );

    if ( isApplied && changes.GetNrOfDirectChildNodes() > 0 )
    {
        CORE::CString revision;
        if ( !m_host.StoreProject( m_path, m_project, m_revision, m_request.GetAuthor(), description, revision, found ) )
            return FailWith( found, CPackProjectProblem::CodeOutput, "The project cannot be stored" );
        m_revision = revision;
    }
    m_project.Validate( found );
    AddOnce( problems, found );
    m_document.SetAttribute( "applied", isApplied );
    m_document.SetAttribute( "revision", m_revision );
    CORE::CDataNode* list = m_document.AddChild( "changes", GUCEF_DATATYPE_ARRAY );
    for ( CORE::CDataNode::const_iterator c = changes.ConstBegin(); c != changes.ConstEnd(); ++c )
        list->AddChild( *(*c) );
    WriteProblems( m_document, problems );
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::ListProjects( void )
{GUCEF_TRACE;

    CORE::CString::StringVector folders;
    m_host.GetProjectFolders( folders );
    CORE::CString::StringVector projects;
    for ( size_t f=0; f<folders.size(); ++f )
    {
        VFS::CVFS::TStringVector files;
        VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, folders[ f ], true, true, "*." + CPackProject::FileExtension );
        CORE::CString::StringSet sorted;
        for ( size_t i=0; i<files.size(); ++i )
            sorted.insert( CVfsPaths::Normalize( files[ i ] ) );
        for ( CORE::CString::StringSet::const_iterator i = sorted.begin(); i != sorted.end(); ++i )
        {
            // the name that leads back to this file
            CORE::CString name;
            CORE::CString path;
            CORE::CString reason;
            if ( !CVfsPaths::MakeRelative( CVfsPaths::Normalize( folders[ f ] ), *i, name ) || !m_host.ResolveProjectPath( name, path, reason ) || path != *i )
                name = *i;
            if ( !Contains( projects, name ) )
                projects.push_back( name );
        }
    }
    size_t first = 0;
    size_t end = 0;
    if ( !GetPage( projects.size(), first, end ) )
        return false;
    CORE::CDataNode* list = m_document.AddChild( "projects", GUCEF_DATATYPE_ARRAY );
    for ( size_t p=first; p<end; ++p )
    {
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "project", projects[ p ] );
        CPackProject project;
        CORE::CString path;
        CORE::CString reason;
        CORE::CString revision;
        TPackProjectProblemVector problems;
        if ( !m_host.ResolveProjectPath( projects[ p ], path, reason ) || !m_host.LoadProject( path, project, revision, problems ) )
        {
            entry->SetAttribute( "name", CORE::CString::Empty );
            entry->SetAttribute( "unreadable", problems.empty() ? reason : problems.front().GetText() );
            continue;
        }
        UInt32 open = 0;
        for ( size_t i=0; i<project.GetItems().size(); ++i )
            if ( !project.GetItems()[ i ].GetLink().IsLinked() )
                ++open;
        entry->SetAttribute( "name", project.GetName() );
        entry->SetAttribute( "items", (UInt64) project.GetItems().size() );
        entry->SetAttribute( "open", open );
    }
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::GetProject( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    LoadProfiles( GetProjectFolder() );
    const CORE::CDataNodeSerializableSettings settings;
    m_document.SetAttribute( "project", Text( "project" ) );
    m_document.SetAttribute( "revision", m_revision );
    m_document.SetAttribute( "name", m_project.GetName() );
    CPackProject::WriteText( m_document, "titleId", m_project.GetTitleId() );
    m_document.SetAttribute( "cacheLimitInBytes", m_project.GetCacheLimitInBytes() );
    CPackProject::WriteObject( m_document, "view", m_project.GetView() );
    m_project.GetLicence().WriteTo( m_document );
    WriteEntries( m_document, "targets", m_project.GetTargets() );
    WriteEntries( m_document, "mounts", m_project.GetMounts() );
    WriteEntries( m_document, "indexes", m_project.GetIndexes() );

    TPackProjectProblemVector problems( m_profileProblems );
    CORE::CDataNode* packs = m_document.AddChild( "packs", GUCEF_DATATYPE_ARRAY );
    CORE::CString::StringVector variants;
    m_project.GetVariantNames( variants );
    const CPlatformProfileResolver profileResolver( m_profiles );
    for ( size_t p=0; p<m_project.GetPacks().size(); ++p )
    {
        const CPackProjectPack& pack = m_project.GetPacks()[ p ];
        CORE::CDataNode* node = packs->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        pack.Serialize( *node, settings );
        CORE::CDataNode* effective = node->AddChild( "effective", GUCEF_DATATYPE_ARRAY );
        for ( size_t v=0; v<variants.size(); ++v )
        {
            CORE::CString target;
            CORE::CString variant;
            CPackProjectVariantSelector::SplitVariantName( variants[ v ], target, variant );
            if ( !pack.IsBuiltFor( target, variant ) )
                continue;
            CPlatformProfile profile;
            CORE::CString digest;
            CPackBuildConfiguration configuration;
            TPackProjectProblemVector found;
            if ( profileResolver.ResolveVariant( *m_project.FindVariant( target, variant ), profile, digest, found ) &&
                 CPackBuildConfigurationResolver::Resolve( m_project, pack, target, variant, profile, configuration, found ) )
            {
                CORE::CDataNode* entry = effective->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                entry->SetAttribute( "variant", variants[ v ] );
                entry->SetAttribute( "profile", profile.GetId() );
                entry->SetAttribute( "outputName", pack.MakeOutputName( m_project.GetName(), target, variant ) );
                CORE::CDataNode document( "configuration", GUCEF_DATATYPE_OBJECT );
                configuration.Serialize( document );
                CPackProject::WriteObject( *entry, "configuration", document );
            }
            AddOnce( problems, found );
        }
    }

    UInt32 open = 0;
    for ( size_t i=0; i<m_project.GetItems().size(); ++i )
        if ( !m_project.GetItems()[ i ].GetLink().IsLinked() )
            ++open;
    m_document.SetAttribute( "itemCount", (UInt64) m_project.GetItems().size() );
    m_document.SetAttribute( "savedCount", (UInt64) m_project.GetSaved().size() );
    CORE::CDataNode* counts = m_document.AddChild( "statusCounts", GUCEF_DATATYPE_OBJECT );
    counts->SetAttribute( PackItemStatusToString( PACKITEMSTATUS_OPEN ), open );
    counts->SetAttribute( PackItemStatusToString( PACKITEMSTATUS_LINKED ), (UInt64) m_project.GetItems().size() - open );
    TPackProjectProblemVector found;
    m_project.Validate( found );
    AddOnce( problems, found );
    WriteProblems( m_document, problems );
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::CreateProject( void )
{GUCEF_TRACE;

    CORE::CString reason;
    if ( !m_host.ResolveProjectPath( Text( "project" ), m_path, reason ) )
        return Fail( CPackProjectOperationResult::CodeRefused, reason );
    if ( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( m_path ) )
        return Fail( CPackProjectProblem::CodeRevision, "There is a project already: " + m_path );
    m_project.SetName( Text( "name" ) );
    if ( !CPackProjectEditor::CompleteIds( m_project ) )
        return Fail( CPackProjectOperationResult::CodeNotAvailable, "The system gives no random numbers for the ids of the project" );
    TPackProjectProblemVector problems;
    const bool isApplied = Flag( "apply" );
    if ( isApplied && !m_host.StoreProject( m_path, m_project, CORE::CString::Empty, m_request.GetAuthor(), "Create the project " + m_project.GetName(), m_revision, problems ) )
        return FailWith( problems, CPackProjectProblem::CodeOutput, "The project cannot be stored" );
    m_document.SetAttribute( "applied", isApplied );
    m_document.SetAttribute( "revision", m_revision );
    CORE::CDataNode* change = m_document.AddChild( "changes", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    change->SetAttribute( "kind", CORE::CString( "project" ) );
    change->SetAttribute( "id", m_project.GetName() );
    change->SetAttribute( "change", CORE::CString( "added" ) );
    m_project.Validate( problems );
    WriteProblems( m_document, problems );
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::EditProject( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    const CPackProject before( m_project );
    CPackProjectEditor editor( m_project, GetResolver() );
    const CORE::CDataNode* operations = m_arguments.FindChild( "operations" );
    UInt32 number = 0;
    for ( CORE::CDataNode::const_iterator o = operations->ConstBegin(); o != operations->ConstEnd(); ++o, ++number )
    {
        TPackProjectProblemVector problems;
        if ( editor.Edit( *(*o), problems ) )
            continue;
        if ( !problems.empty() && problems.front().GetPlace().IsNULLOrEmpty() )
            problems.front().SetPlace( "/operations/" + CORE::UInt32ToString( number ) );
        return FailWith( problems, CPackProjectOperationResult::CodeArguments, "The change " + CORE::UInt32ToString( number ) + " cannot be made" );
    }
    TPackProjectProblemVector problems;
    return FinishChange( before, "Edit the project", problems, true );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::ListItems( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    CORE::CString::StringVector wanted;
    CPackProject::ReadTextList( m_arguments, "items", wanted );
    CORE::CString::StringVector packs;
    CORE::CString::StringVector variants;
    const CORE::CString pack = Text( "pack" );
    const CORE::CString variantSelector = Text( "variant" );
    if ( !pack.IsNULLOrEmpty() )
        packs.push_back( pack );
    if ( !variantSelector.IsNULLOrEmpty() )
        variants.push_back( variantSelector );
    if ( !CheckSelection( packs, variants, wanted ) )
        return false;

    CPackBuildPlan plan;
    const bool isPlanned = Flag( "planned", true );
    if ( isPlanned )
        PlanFor( m_project, packs, variants, wanted, false, false, plan );

    // the size of an item with its companions per output, and what is wrong with it
    typedef GUCEF::map< CORE::CString, CORE::CDataNode > TNodeByItem;
    TNodeByItem sizes;
    for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
    {
        for ( size_t e=0; e<plan.GetOutputs()[ o ].GetEntries().size(); ++e )
        {
            const CPackBuildPlanEntry& entry = plan.GetOutputs()[ o ].GetEntries()[ e ];
            if ( 0 == entry.GetSize() )
                continue;
            CORE::CDataNode& node = sizes[ entry.GetItemId() ];
            node.SetAttribute( plan.GetOutputs()[ o ].GetVariant(), CPackProject::ReadNumber( node, plan.GetOutputs()[ o ].GetVariant(), 0 ) + entry.GetSize() );
        }
    }
    GUCEF::map< CORE::CString, TPackProjectProblemVector > problems;
    for ( size_t p=0; p<plan.GetProblems().size(); ++p )
        if ( !plan.GetProblems()[ p ].GetItemId().IsNULLOrEmpty() )
            problems[ plan.GetProblems()[ p ].GetItemId() ].push_back( plan.GetProblems()[ p ] );

    const CORE::CString status = Text( "status" );
    const CORE::CString type = Text( "type" );
    const CORE::CString::StringVector words = Text( "text" ).Lowercase().ParseElements( ' ', false );
    CORE::CString::StringVector names;
    m_project.GetVariantNames( names );
    GUCEF::vector< size_t > found;
    CORE::CString::StringVector states;
    for ( size_t i=0; i<m_project.GetItems().size(); ++i )
    {
        const CPackProjectItem& item = m_project.GetItems()[ i ];
        CORE::CString state = CPackProject::ReadText( plan.GetItemStates(), item.GetId() );
        if ( state.IsNULLOrEmpty() )
            state = PackItemStatusToString( item.GetLink().IsLinked() ? PACKITEMSTATUS_LINKED : PACKITEMSTATUS_OPEN );
        bool matches = ( wanted.empty() || Contains( wanted, item.GetId() ) ) && ( status.IsNULLOrEmpty() || status == state ) && ( type.IsNULLOrEmpty() || type == item.GetType() );
        if ( matches && ( !packs.empty() || !variants.empty() ) )
        {
            bool isPlaced = false;
            for ( size_t p=0; p<m_project.GetPacks().size() && !isPlaced; ++p )
            {
                for ( size_t v=0; v<names.size() && !isPlaced; ++v )
                {
                    CORE::CString target;
                    CORE::CString variant;
                    CPackProjectVariantSelector::SplitVariantName( names[ v ], target, variant );
                    isPlaced = ( pack.IsNULLOrEmpty() || pack == m_project.GetPacks()[ p ].GetId() ) && ( variants.empty() || MatchesVariant( variantSelector, names[ v ] ) ) &&
                               m_project.GetPacks()[ p ].IsBuiltFor( target, variant ) && GUCEF_NULL != item.FindPlacement( m_project.GetPacks()[ p ].GetId(), target, variant );
                }
            }
            matches = isPlaced;
        }
        if ( matches && !words.empty() )
        {
            CORE::CString searched = item.GetId() + " " + item.GetNotes() + " " + item.GetLink().GetAssetPath() + " " + item.GetLink().GetPickedPath() + " " + item.GetLink().GetUnresolvedPath();
            for ( size_t p=0; p<item.GetPlacements().size(); ++p )
                searched += " " + item.GetPlacements()[ p ].GetPath();
            searched = searched.Lowercase();
            for ( size_t w=0; w<words.size() && matches; ++w )
                matches = searched.HasSubstr( words[ w ], true ) >= 0;
        }
        if ( matches )
        {
            found.push_back( i );
            states.push_back( state );
        }
    }

    size_t first = 0;
    size_t end = 0;
    if ( !GetPage( found.size(), first, end ) )
        return false;
    m_document.SetAttribute( "revision", m_revision );
    m_document.SetAttribute( "total", (UInt64) found.size() );
    CORE::CDataNode* list = m_document.AddChild( "items", GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNodeSerializableSettings settings;
    for ( size_t f=first; f<end; ++f )
    {
        const CPackProjectItem& item = m_project.GetItems()[ found[ f ] ];
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        item.Serialize( *node, settings );
        node->DelChild( "workflow" );
        node->SetAttribute( "status", states[ f ] );
        const TNodeByItem::const_iterator size = sizes.find( item.GetId() );
        if ( sizes.end() != size )
            CPackProject::WriteObject( *node, "sizes", (*size).second );
        const GUCEF::map< CORE::CString, TPackProjectProblemVector >::const_iterator wrong = problems.find( item.GetId() );
        if ( problems.end() != wrong )
            WriteProblems( *node, (*wrong).second );
    }
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::EditItems( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    const CPackProject before( m_project );
    CPackProjectEditor editor( m_project, GetResolver() );
    const CORE::CDataNode* operations = m_arguments.FindChild( "operations" );
    UInt32 number = 0;
    for ( CORE::CDataNode::const_iterator o = operations->ConstBegin(); o != operations->ConstEnd(); ++o, ++number )
    {
        // a step can only be pinned in a workflow that is there
        const CPackProjectItem* item = "pin" == CPackProject::ReadText( *(*o), "action" ) ? m_project.FindItem( CPackProject::ReadText( *(*o), "id" ) ) : GUCEF_NULL;
        if ( GUCEF_NULL != item && item->GetWorkflow().GetTrunk().empty() && item->GetWorkflow().GetBranches().empty() )
        {
            const CORE::CString::StringVector items( 1, item->GetId() );
            RefreshWorkflows( m_project, items, false );
        }
        TPackProjectProblemVector problems;
        if ( editor.EditItem( *(*o), problems ) )
            continue;
        if ( !problems.empty() && problems.front().GetPlace().IsNULLOrEmpty() )
            problems.front().SetPlace( "/operations/" + CORE::UInt32ToString( number ) );
        return FailWith( problems, CPackProjectOperationResult::CodeArguments, "The change " + CORE::UInt32ToString( number ) + " cannot be made" );
    }
    TPackProjectProblemVector problems;
    return FinishChange( before, "Edit the items", problems, true );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::ImportTable( void )
{GUCEF_TRACE;

    const CORE::CString file = Text( "file" );
    CORE::CString table = Text( "text" );
    if ( file.IsNULLOrEmpty() == table.IsNULLOrEmpty() )
        return Fail( CPackProjectOperationResult::CodeArguments, "Give the table either as \"file\" or as \"text\"" );
    if ( !Open() )
        return false;
    if ( !file.IsNULLOrEmpty() )
    {
        CORE::CString path;
        if ( !ResolveFile( file, GUCEF_NULL, path ) )
            return false;
        CORE::CDynamicBuffer bytes( true );
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, path ) )
            return Fail( CPackProjectProblem::CodeUnreadable, "The table " + path + " cannot be read" );
        table = CORE::ToString( bytes );
    }
    const CPackProject before( m_project );
    CPackProjectTableImport import;
    EPackTableImportMode mode = PACKTABLEIMPORTMODE_MERGE;
    PackTableImportModeFromString( Text( "mode" ), mode );
    if ( !CPackProjectTable::Import( table, mode, GetResolver(), m_project, import ) )
        return FailWith( import.GetProblems(), CPackProjectProblem::CodeUnreadable, "The table cannot be read" );
    CPackProject::WriteTextList( m_document, "missingItems", import.GetMissingItems() );
    CPackProject::WriteTextList( m_document, "unknownColumns", import.GetUnknownColumns() );
    return FinishChange( before, "Import a table", import.GetProblems(), true );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::ExportTable( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    CPackBuildPlan plan;
    const CORE::CString::StringVector all;
    PlanFor( m_project, all, all, all, false, false, plan );
    CORE::CString table;
    if ( !CPackProjectTable::Export( m_project, &plan, table ) )
        return Fail( CPackProjectProblem::CodeOutput, "The table cannot be made" );
    m_document.SetAttribute( "lines", table.GetCharacterCount( '\n' ) );
    const CORE::CString file = Text( "file" );
    if ( file.IsNULLOrEmpty() )
    {
        m_document.SetAttribute( "text", table );
        return Succeed();
    }
    CORE::CString path;
    if ( !ResolveFile( file, "csv", path ) )
        return false;
    CORE::CDynamicBuffer bytes;
    if ( table.ByteSize() > 1 )
        bytes.LinkTo( table.C_String(), table.ByteSize() - 1 );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CVfsPaths::FolderOf( path ) );
    if ( !vfs.StoreAsFileAtomically( path, bytes, true ) )
        return Fail( CPackProjectProblem::CodeOutput, "The table cannot be written to " + path );
    m_document.SetAttribute( "file", path );
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::FindIndexFile( const CPackProjectIndex& index, CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CPackProjectItem* item = m_project.FindItem( index.GetItemId() );
    if ( GUCEF_NULL == item || !item->GetLink().IsLinked() )
        return Fail( CPackProjectProblem::CodeItemOpen, "The file of the index \"" + index.GetId() + "\" has no source yet" );
    CPackBuildSource source;
    if ( GUCEF_NULL == GetResolver() || !m_resolver->Resolve( item->GetLink(), source ) )
        return Fail( CPackProjectProblem::CodeItemUnavailable, "The file of the index \"" + index.GetId() + "\" cannot be had: " + source.GetReason() );
    if ( source.GetOriginalVfsPath().IsNULLOrEmpty() && !m_resolver->Fetch( item->GetLink(), m_request.GetObserver(), source ) )
        return Fail( CPackProjectProblem::CodeItemUnavailable, "The file of the index \"" + index.GetId() + "\" cannot be fetched: " + source.GetReason() );
    vfsPath = source.GetOriginalVfsPath();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::ImportIndex( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    const CORE::CString indexId = Text( "index" );
    size_t x = 0;
    while ( x < m_project.GetIndexes().size() && m_project.GetIndexes()[ x ].GetId() != indexId )
        ++x;
    if ( x == m_project.GetIndexes().size() )
        return Fail( CPackProjectProblem::CodeUnknownId, "The project has no index \"" + indexId + "\"" );
    const CPackProjectIndex index( m_project.GetIndexes()[ x ] );
    CORE::CString file;
    if ( !FindIndexFile( index, file ) )
        return false;
    CORE::CString pack = Text( "pack" );
    const CPackProjectItem* indexItem = m_project.FindItem( index.GetItemId() );
    if ( pack.IsNULLOrEmpty() && !indexItem->GetPlacements().empty() )
        pack = indexItem->GetPlacements().front().GetPackId();
    if ( GUCEF_NULL == m_project.FindPack( pack ) )
        return Fail( CPackProjectProblem::CodeUnknownId, pack.IsNULLOrEmpty() ? CORE::CString( "Name the pack of the new items" ) : "The project has no pack \"" + pack + "\"" );

    const CPackProject before( m_project );
    const CPackBuildReferenceIndex reader;
    TUses uses;
    TPackProjectProblemVector problems;
    reader.Read( m_project, index, file, uses, problems );
    if ( uses.empty() && CPackProjectProblem::CountErrors( problems ) > 0 )
        return FailWith( problems, CPackProjectProblem::CodeReference, "The index cannot be read" );
    TPackProjectItemVector items;
    reader.ProposeItems( m_project, uses, pack, items );
    problems.clear();
    CPackProjectEditor editor( m_project, GetResolver() );
    for ( size_t i=0; i<items.size(); ++i )
    {
        const CORE::CString path = items[ i ].GetLink().GetSourcePack().IsNULLOrEmpty() ? items[ i ].GetLink().GetAssetPath() : CVfsPaths::Join( items[ i ].GetLink().GetSourcePack(), items[ i ].GetLink().GetAssetPath() );
        CPackProjectLink link;
        CORE::CString reason;
        if ( editor.Trace( items[ i ].GetLink().GetMount(), path, false, CORE::CString::Empty, link, reason ) )
            items[ i ].SetLink( link );
        else
        {
            link = CPackProjectLink();
            link.SetUnresolvedPath( items[ i ].GetLink().GetMount() + ":/" + path );
            items[ i ].SetLink( link );
            CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeItemUnavailable, "The file of a reference cannot be traced: " + reason, items[ i ].GetId() );
            problem.SetPath( path );
            problems.push_back( problem );
        }
        m_project.GetItems().push_back( items[ i ] );
    }
    return FinishChange( before, "Add the files of the index " + indexId, problems, true );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::ListReferences( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    const CORE::CString indexId = Text( "index" );
    const CORE::CString variantName = Text( "variant" );
    CORE::CString::StringVector variants;
    CPackBuildPathMap pathMap;
    TPackProjectProblemVector problems;
    if ( !variantName.IsNULLOrEmpty() )
    {
        const CORE::CString::StringVector all;
        variants.push_back( variantName );
        CORE::CString::StringVector names;
        m_project.GetVariantNames( names );
        if ( !Contains( names, variantName ) )
            return Fail( CPackProjectProblem::CodeUnknownId, "The project has no variant \"" + variantName + "\"" );
        CPackBuildPlan plan;
        PlanFor( m_project, all, variants, all, false, false, plan );
        pathMap.Build( m_project, plan, variantName, problems );
    }

    TUses uses;
    bool isFound = indexId.IsNULLOrEmpty();
    for ( size_t x=0; x<m_project.GetIndexes().size(); ++x )
    {
        const CPackProjectIndex& index = m_project.GetIndexes()[ x ];
        if ( !indexId.IsNULLOrEmpty() && index.GetId() != indexId )
            continue;
        isFound = true;
        CORE::CString file;
        if ( !FindIndexFile( index, file ) )
        {
            problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, m_result.GetCode(), m_result.GetMessage(), index.GetItemId() ) );
            m_result.SetError( CORE::CString::Empty, CORE::CString::Empty );
            continue;
        }
        TUses found;
        if ( variantName.IsNULLOrEmpty() )
            CPackBuildReferenceIndex().Read( m_project, index, file, found, problems );
        else
        {
            CORE::CDynamicBuffer bytes( true );
            if ( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, file ) )
                CPackBuildReferenceRewriter().Describe( m_project, index, bytes, pathMap, found, problems );
            else
                problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnreadable, "The index file cannot be read", index.GetItemId() ) );
        }
        uses.insert( uses.end(), found.begin(), found.end() );
    }
    if ( !isFound )
        return Fail( CPackProjectProblem::CodeUnknownId, "The project has no index \"" + indexId + "\"" );

    if ( Flag( "problemsOnly" ) )
    {
        CORE::CString::StringSet places;
        for ( size_t p=0; p<problems.size(); ++p )
            places.insert( problems[ p ].GetItemId() + "\n" + problems[ p ].GetPlace() );
        TUses wrong;
        for ( size_t u=0; u<uses.size(); ++u )
        {
            CORE::CString itemId;
            for ( size_t x=0; x<m_project.GetIndexes().size(); ++x )
                if ( m_project.GetIndexes()[ x ].GetId() == uses[ u ].GetIndexId() )
                    itemId = m_project.GetIndexes()[ x ].GetItemId();
            if ( places.end() != places.find( itemId + "\n" + uses[ u ].GetPlace() ) )
                wrong.push_back( uses[ u ] );
        }
        uses = wrong;
    }
    size_t first = 0;
    size_t end = 0;
    if ( !GetPage( uses.size(), first, end ) )
        return false;
    m_document.SetAttribute( "total", (UInt64) uses.size() );
    CORE::CDataNode* list = m_document.AddChild( "references", GUCEF_DATATYPE_ARRAY );
    for ( size_t u=first; u<end; ++u )
        uses[ u ].Serialize( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    WriteProblems( m_document, problems );
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::SuggestSources( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    const CORE::CString::StringVector none;
    CORE::CString::StringVector items;
    CPackProject::ReadTextList( m_arguments, "items", items );
    if ( !CheckSelection( none, none, items ) )
        return false;
    if ( items.empty() )
        for ( size_t i=0; i<m_project.GetItems().size() && items.size()<MaxSuggestedItems; ++i )
            if ( !m_project.GetItems()[ i ].GetLink().IsLinked() )
                items.push_back( m_project.GetItems()[ i ].GetId() );
    if ( GUCEF_NULL == GetResolver() )
        return Fail( CPackProjectOperationResult::CodeNotAvailable, "There is no source that could be searched" );
    CORE::CDataNode* list = m_document.AddChild( "items", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<items.size() && i<MaxSuggestedItems; ++i )
    {
        if ( GUCEF_NULL != m_request.GetObserver() && m_request.GetObserver()->IsCancelRequested() )
            return Fail( CPackProjectOperationResult::CodeCancelled, "The search was cancelled" );
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "id", items[ i ] );
        TPackBuildSourceCandidateVector candidates;
        m_resolver->Suggest( *m_project.FindItem( items[ i ] ), (UInt32) CPackProject::ReadNumber( m_arguments, "limit", DefaultCandidates ), candidates );
        CORE::CDataNode* array = entry->AddChild( "candidates", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<candidates.size(); ++c )
            candidates[ c ].Serialize( *array->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::UseSaved( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    const CORE::CString action = Text( "action" );
    if ( !action.IsNULLOrEmpty() && "list" != action )
    {
        const CPackProject before( m_project );
        TPackProjectProblemVector problems;
        if ( !CPackProjectEditor( m_project, GetResolver() ).EditSaved( m_arguments, problems ) )
            return FailWith( problems, CPackProjectOperationResult::CodeArguments, "The change cannot be made" );
        if ( !FinishChange( before, "remove" == action ? "Remove a saved source" : "Save a source for later", problems, false ) )
            return false;
    }
    else
    {
        m_document.SetAttribute( "applied", false );
        m_document.SetAttribute( "revision", m_revision );
    }
    WriteEntries( m_document, "saved", m_project.GetSaved() );
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::UpdateWorkflow( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    const CORE::CString::StringVector none;
    CORE::CString::StringVector items;
    CPackProject::ReadTextList( m_arguments, "items", items );
    if ( !CheckSelection( none, none, items ) )
        return false;
    if ( GUCEF_NULL == GetResolver() )
        return Fail( CPackProjectOperationResult::CodeNotAvailable, "There is no source that could be planned with" );
    const CPackProject before( m_project );
    CPackBuildPlan plan;
    PlanFor( m_project, none, none, items, false, false, plan );
    TPackProjectProblemVector problems( plan.GetProblems() );
    const TPackProjectTargetVector targets( m_project.GetTargets() );
    CPackBuildPlanner::UpdateProject( plan, m_project, problems );
    if ( !items.empty() )
        m_project.SetTargets( targets );
    return FinishChange( before, "Update the workflows", problems, false );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::TakeKey( const char* argument, const char* ending, EPackKeyPurpose purpose, CPackBuildSecurityConfiguration& security, CORE::CDataNode& keys )
{GUCEF_TRACE;

    const bool isDevelopment = Flag( "development", true );
    const bool isSigning = PACKKEYPURPOSE_SIGNING == purpose;
    CORE::CString& name = isSigning ? security.GetSigningKey() : security.GetContentKey();
    const CORE::CString given = Text( argument );
    if ( !given.IsNULLOrEmpty() )
        name = given;
    else
    if ( name.IsNULLOrEmpty() )
        name = CPackProjectPathRules::MakeItemId( m_project.GetName() ) + ending + ( isDevelopment ? "-dev" : "" );
    CIPackBuildKeySource* source = m_host.GetKeySource();
    if ( GUCEF_NULL == source )
        return Fail( CPackProjectOperationResult::CodeNotAvailable, "There is no place for keys: a setting of the host names it" );
    if ( !isDevelopment && !m_host.MayUseKey( name, false ) )
        return Fail( CPackProjectOperationResult::CodeRefused, "The host does not allow the release key \"" + name + "\" here" );

    CPackBuildKeyRequest request;
    request.SetName( name );
    request.SetPurpose( purpose );
    CORE::CSecureBuffer secret;
    CORE::CString reason;
    const EPackKeyAnswer answer = source->GetSecret( request, secret, reason );
    const bool isThere = PACKKEYANSWER_UNKNOWN != answer;
    if ( isThere && !Flag( "reuse" ) )
        return Fail( CPackProjectProblem::CodeKey, "There is a key \"" + name + "\" already: set \"reuse\" to take it, or give another name" );
    if ( isThere && PACKKEYANSWER_FOUND != answer )
        return Fail( CPackProjectProblem::CodeKey, "The key \"" + name + "\" cannot be used: " + reason );
    if ( isThere && isDevelopment != source->IsDevelopmentKey( request ) )
        return Fail( CPackProjectProblem::CodeKey, "The key \"" + name + "\" is no " + GetJobWord( !isDevelopment ) + " key" );

    CORE::CDataNode* node = keys.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    node->SetAttribute( "purpose", CORE::CString( PackKeyPurposeToString( purpose ) ) );
    node->SetAttribute( "name", name );
    node->SetAttribute( "development", isDevelopment );
    node->SetAttribute( "isNew", !isThere );
    if ( !isThere && Flag( "apply" ) )
    {
        UInt8 bytes[ KeySize ];
        const bool isRandom = CORE::CRandom::GetRandomBytes( bytes, KeySize ) && secret.SetCapacity( KeySize ) && secret.Assign( bytes, KeySize );
        CORE::SecureWipe( bytes, KeySize );
        if ( !isRandom )
            return Fail( CPackProjectOperationResult::CodeNotAvailable, "The system gives no random numbers for a key" );
        if ( PACKKEYANSWER_FOUND != source->StoreSecret( request, secret, isDevelopment, reason ) )
            return Fail( CPackProjectProblem::CodeKey, "The key \"" + name + "\" cannot be kept: " + reason );
    }
    if ( isSigning )
    {
        security.GetSigningPublicKey().Clear();
        if ( secret.GetSize() == KeySize && !CPackBuildGupPackOutput::MakePublicKey( secret, security.GetSigningPublicKey() ) )
            return Fail( CPackProjectOperationResult::CodeNotAvailable, "The public part of the key cannot be made: it needs the plugin codecspluginMONOCYPHER" );
        CPackProject::WriteText( *node, "publicKey", security.GetSigningPublicKey() );
        return true;
    }
    if ( ( !isThere || security.GetContentKeyId().IsNULLOrEmpty() ) && !CPackProjectEditor::MakeId( security.GetContentKeyId() ) )
        return Fail( CPackProjectOperationResult::CodeNotAvailable, "The system gives no random numbers for the id of a key" );
    if ( security.GetContentDomain().IsNULLOrEmpty() && !CPackProjectEditor::MakeId( security.GetContentDomain() ) )
        return Fail( CPackProjectOperationResult::CodeNotAvailable, "The system gives no random numbers for the id of a key" );
    node->SetAttribute( "keyId", security.GetContentKeyId() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::CreateKeys( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    const CORE::CString packId = Text( "pack" );
    size_t p = 0;
    while ( p < m_project.GetPacks().size() && m_project.GetPacks()[ p ].GetId() != packId )
        ++p;
    if ( p == m_project.GetPacks().size() )
        return Fail( CPackProjectProblem::CodeUnknownId, "The project has no pack \"" + packId + "\"" );
    const CPackProject before( m_project );
    CORE::CDataNode& configuration = m_project.GetPacks()[ p ].GetConfiguration();
    configuration.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode document( "security", GUCEF_DATATYPE_OBJECT );
    CPackProject::ReadObject( configuration, "security", document );
    CPackBuildSecurityConfiguration security;
    CPackBuildConfiguration resolved;
    TPackProjectProblemVector unused;
    CPackBuildConfigurationResolver::Resolve( m_project, m_project.GetPacks()[ p ], CORE::CString::Empty, CORE::CString::Empty, CPlatformProfile(), resolved, unused );
    security.SetProtection( resolved.GetSecurity().GetProtection() );     // that of the preset; there is no output here, which is the problem left unused
    if ( !security.Deserialize( document ) )
        return Fail( CPackProjectProblem::CodeSchema, "The security settings of the pack cannot be read" );

    CORE::CDataNode keys( "keys", GUCEF_DATATYPE_ARRAY );
    const CORE::CString purpose = Text( "purpose" );
    const bool withContent = "signing" != purpose;
    if ( "content" != purpose && !TakeKey( "signingKey", "-signing", PACKKEYPURPOSE_SIGNING, security, keys ) )
        return false;
    if ( withContent && !TakeKey( "contentKey", "-content", PACKKEYPURPOSE_CONTENT, security, keys ) )
        return false;
    const EPackProtection least = withContent ? PACKPROTECTION_PROTECTED : PACKPROTECTION_SIGNED;
    if ( security.GetProtection() < least )
        security.SetProtection( least );
    security.SetIsDevelopment( Flag( "development", true ) );

    CORE::CDataNode written( "security", GUCEF_DATATYPE_OBJECT );
    security.Serialize( written );
    if ( !security.IsDevelopment() )
        written.SetAttribute( "development", false );
    CPlatformProfileResolver::Merge( document, written );
    configuration.DelChild( "security" );
    CPackProject::WriteObject( configuration, "security", document );
    m_document.AddChild( keys );
    TPackProjectProblemVector problems;
    return FinishChange( before, "Set the keys of the pack " + packId, problems, false );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::ListProfiles( void )
{GUCEF_TRACE;

    if ( !Text( "project" ).IsNULLOrEmpty() && !Open() )
        return false;
    LoadProfiles( GetProjectFolder() );
    const bool includeBases = Flag( "includeBases" );
    const CORE::CString deviceClass = Text( "class" );
    CORE::CString::StringVector ids;
    m_profiles.GetIds( ids, includeBases );
    const CPlatformProfileResolver resolver( m_profiles );
    const CORE::CString ownFolder = CVfsPaths::Join( GetProjectFolder(), ProfileFolder ) + "/";
    CORE::CDataNode* list = m_document.AddChild( "profiles", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const CPlatformProfile& stored = *m_profiles.Find( ids[ i ] );
        CPlatformProfile profile;
        CORE::CString digest;
        TPackProjectProblemVector problems;
        if ( !resolver.Resolve( ids[ i ], profile, digest, problems ) )
            profile = stored;
        if ( !deviceClass.IsNULLOrEmpty() && deviceClass != profile.GetDeviceClass() )
            continue;
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "id", profile.GetId() );
        CPackProject::WriteText( *node, "displayName", profile.GetDisplayName() );
        CPackProject::WriteText( *node, "class", profile.GetDeviceClass() );
        CPackProject::WriteText( *node, "tier", profile.GetTier() );
        if ( 0 != profile.GetYear() )
            node->SetAttribute( "year", profile.GetYear() );
        node->SetAttribute( "authoringOnly", profile.IsAuthoringOnly() );
        node->SetAttribute( "isBase", stored.IsBase() );
        node->SetAttribute( "ofProject", !m_path.IsNULLOrEmpty() && CVfsPaths::Normalize( stored.GetFile() ).StartsWith( ownFolder ) );
        CPackProject::WriteText( *node, "engine", CPackProject::ReadText( profile.GetDefaults(), "engine" ) );
        CPackProject::WriteText( *node, "extends", stored.GetExtends() );
        CPackProject::WriteText( *node, "digest", digest );
        CPackProject::WriteTextList( *node, "platforms", profile.GetPlatforms() );
    }
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::GetProfile( void )
{GUCEF_TRACE;

    CPackProjectVariant variant;
    const CORE::CString variantName = Text( "variant" );
    variant.SetProfileId( Text( "id" ) );
    if ( variantName.IsNULLOrEmpty() == variant.GetProfileId().IsNULLOrEmpty() || ( !variantName.IsNULLOrEmpty() && Text( "project" ).IsNULLOrEmpty() ) )
        return Fail( CPackProjectOperationResult::CodeArguments, "Give either the \"id\" of a profile, or a \"project\" and its \"variant\"" );
    if ( !Text( "project" ).IsNULLOrEmpty() && !Open() )
        return false;
    LoadProfiles( GetProjectFolder() );
    if ( !variantName.IsNULLOrEmpty() )
    {
        CORE::CString target;
        CORE::CString variantId;
        const CPackProjectVariant* found = CPackProjectVariantSelector::SplitVariantName( variantName, target, variantId ) ? m_project.FindVariant( target, variantId ) : GUCEF_NULL;
        if ( GUCEF_NULL == found )
            return Fail( CPackProjectProblem::CodeUnknownId, "The project has no variant \"" + variantName + "\"" );
        variant = *found;
    }
    const CPlatformProfileResolver resolver( m_profiles );
    CPlatformProfile profile;
    CORE::CString digest;
    TPackProjectProblemVector problems;
    const bool isResolved = variantName.IsNULLOrEmpty() ? resolver.Resolve( variant.GetProfileId(), profile, digest, problems ) : resolver.ResolveVariant( variant, profile, digest, problems );
    if ( !isResolved )
        return FailWith( problems, CPackProjectProblem::CodeProfile, "There is no profile \"" + variant.GetProfileId() + "\"" );
    m_document.SetAttribute( "id", profile.GetId() );
    m_document.SetAttribute( "digest", digest );
    CORE::CDataNode document( "profile", GUCEF_DATATYPE_OBJECT );
    profile.Serialize( document, CORE::CDataNodeSerializableSettings() );
    CPackProject::WriteObject( m_document, "profile", document );
    TPlatformProfileValueVector values;
    if ( !profile.IsBase() )
        resolver.GetEffectiveValues( variant, GUCEF_NULL, GUCEF_NULL, values, problems );
    CORE::CDataNode* list = m_document.AddChild( "values", GUCEF_DATATYPE_ARRAY );
    for ( size_t v=0; v<values.size(); ++v )
        values[ v ].Serialize( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    WriteProblems( m_document, problems );
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::MakePlan( void )
{GUCEF_TRACE;

    CPackBuildPlan plan;
    if ( !Open() || !PlanOfArguments( plan ) )
        return false;
    m_document.SetAttribute( "revision", m_revision );
    size_t first = 0;
    size_t end = 0;
    const bool withSteps = Flag( "steps", true );
    if ( !GetPage( withSteps ? plan.GetSteps().size() : 0, first, end ) )
        return false;
    CORE::CDataNode* steps = m_document.AddChild( "steps", GUCEF_DATATYPE_ARRAY );
    for ( size_t s=first; s<end; ++s )
    {
        CORE::CDataNode* node = steps->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        plan.GetSteps()[ s ].Serialize( *node );
        node->DelChild( "keyParts" );
    }
    GUCEF::vector< UInt32 > counts( PACKBUILDSTEPSTATE_COUNT, 0 );
    for ( size_t s=0; s<plan.GetSteps().size(); ++s )
        ++counts[ plan.GetSteps()[ s ].GetState() ];
    CORE::CDataNode* stepCounts = m_document.AddChild( "stepCounts", GUCEF_DATATYPE_OBJECT );
    for ( size_t c=0; c<counts.size(); ++c )
        if ( counts[ c ] > 0 )
            stepCounts->SetAttribute( PackBuildStepStateToString( (EPackBuildStepState) c ), counts[ c ] );

    UInt64 size = 0;
    CORE::CDataNode* outputs = m_document.AddChild( "outputs", GUCEF_DATATYPE_ARRAY );
    for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
    {
        CORE::CDataNode* node = outputs->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        plan.GetOutputs()[ o ].Serialize( *node );
        node->DelChild( "entries" );
        node->SetAttribute( "entryCount", (UInt64) plan.GetOutputs()[ o ].GetEntries().size() );
        size += plan.GetOutputs()[ o ].GetKnownSize();
    }
    m_document.SetAttribute( "estimatedSize", size );
    WriteProblemCounts( m_document, plan.GetProblems() );
    WriteProblems( m_document, plan.GetProblems() );
    m_result.SetProblems( plan.GetProblems() );
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::GetFlow( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    const CORE::CString itemId = Text( "item" );
    const CORE::CString::StringVector none;
    const CORE::CString::StringVector items( 1, itemId );
    CORE::CString::StringVector variants;
    CPackProject::ReadTextList( m_arguments, "variants", variants );
    if ( !CheckSelection( none, variants, items ) )
        return false;
    const CORE::CString picture = Text( "picture" );
    CORE::CString path;
    if ( !picture.IsNULLOrEmpty() && !ResolveFile( picture, "png", path ) )
        return false;
    CPackBuildPlan plan;
    PlanFor( m_project, none, variants, items, false, false, plan );
    CPackBuildPlanView::DescribeFlow( m_project, plan, itemId, m_document );
    WriteProblems( m_document, plan.GetProblems() );
    if ( !picture.IsNULLOrEmpty() )
    {
        UInt32 width = 0;
        UInt32 height = 0;
        CORE::CString reason;
        if ( !CPackBuildFlowPicture::Store( m_document, path, width, height, reason ) )
            return Fail( CPackProjectOperationResult::CodeNotAvailable, reason );
        m_document.SetAttribute( "picture", path );
        CORE::CDataNode* size = m_document.AddChild( "pictureSize", GUCEF_DATATYPE_ARRAY );
        size->AddValueAsChild( width );
        size->AddValueAsChild( height );
    }
    if ( Flag( "withPicture" ) )
    {
        UInt32 width = 0;
        UInt32 height = 0;
        CORE::CString reason;
        CORE::CDynamicBuffer png;
        if ( !CPackBuildFlowPicture::Encode( m_document, png, width, height, reason ) )
            return Fail( CPackProjectOperationResult::CodeNotAvailable, reason );
        m_document.SetAttribute( "pictureData", CORE::Base64Encode( png.GetConstBufferPtr(), png.GetDataSize() ) );
    }
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::GetTree( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    const CORE::CString::StringVector packs( 1, Text( "pack" ) );
    const CORE::CString::StringVector variants( 1, Text( "variant" ) );
    const CORE::CString::StringVector all;
    if ( !CheckSelection( packs, variants, all ) )
        return false;
    CPackBuildRecord record;
    CORE::CString recordPath;
    const bool hasRecord = !Text( "record" ).IsNULLOrEmpty();
    if ( hasRecord && !LoadRecord( Text( "record" ), record, recordPath ) )
        return false;
    CPackBuildPlan plan;
    PlanFor( m_project, packs, variants, all, false, false, plan );
    size_t o = 0;
    while ( o < plan.GetOutputs().size() && !( plan.GetOutputs()[ o ].GetPackId() == packs[ 0 ] && plan.GetOutputs()[ o ].GetVariant() == variants[ 0 ] ) )
        ++o;
    if ( o == plan.GetOutputs().size() )
        return FailWith( plan.GetProblems(), CPackProjectProblem::CodeUnknownId, "The pack \"" + packs[ 0 ] + "\" is not built for \"" + variants[ 0 ] + "\"" );
    CORE::CDataNode entries;
    CORE::CDataNode marks;
    CPackBuildPlanView::DescribeTree( m_project, plan, plan.GetOutputs()[ o ], hasRecord ? &record : GUCEF_NULL, entries, marks );
    size_t first = 0;
    size_t end = 0;
    if ( !GetPage( entries.GetNrOfDirectChildNodes(), first, end ) )
        return false;
    CORE::CDataNode* list = m_document.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
    size_t index = 0;
    for ( CORE::CDataNode::const_iterator e = entries.ConstBegin(); e != entries.ConstEnd(); ++e, ++index )
        if ( index >= first && index < end )
            list->AddChild( *(*e) );
    m_document.SetAttribute( "total", (UInt64) entries.GetNrOfDirectChildNodes() );
    m_document.SetAttribute( "size", plan.GetOutputs()[ o ].GetKnownSize() );
    m_document.SetAttribute( "dependenciesKnown", plan.GetOutputs()[ o ].AreDependenciesKnown() );
    if ( hasRecord )
        CPackProject::WriteObject( m_document, "marks", marks );
    WriteProblems( m_document, plan.GetProblems() );
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::MayUseKeys( const CPackBuildSecurityConfiguration& security, const CORE::CString& packId, const CORE::CString& variant, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const bool withContent = security.GetProtection() >= PACKPROTECTION_PROTECTED;
    const CORE::CString names[] = { security.GetProtection() >= PACKPROTECTION_SIGNED ? security.GetSigningKey() : CORE::CString::Empty, withContent ? security.GetContentKey() : CORE::CString::Empty };
    bool mayUse = true;
    for ( size_t n=0; n<2; ++n )
    {
        if ( names[ n ].IsNULLOrEmpty() || m_host.MayUseKey( names[ n ], security.IsDevelopment() ) )
            continue;
        CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeKey,
            "The host does not allow the key \"" + names[ n ] + "\" of the pack \"" + packId + "\" here: it is no development key of the host, and no setting of the host allows it by its name" );
        problem.SetVariant( variant );
        problems.push_back( problem );
        mayUse = false;
    }
    return mayUse;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Build( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    CORE::CString folder;
    if ( !GetOutputFolderOfArguments( folder ) )
        return false;
    CPackBuildPlan plan;
    if ( !PlanOfArguments( plan ) )
        return false;
    CORE::CString::StringVector steps;
    CORE::CString::StringVector items;
    CPackProject::ReadTextList( m_arguments, "steps", steps );
    CPackProject::ReadTextList( m_arguments, "items", items );
    for ( size_t s=0; s<steps.size(); ++s )
        if ( GUCEF_NULL == plan.FindStep( steps[ s ] ) )
            return Fail( CPackProjectProblem::CodeUnknownId, "The plan has no step \"" + steps[ s ] + "\"" );
    for ( size_t s=0; steps.empty() && !items.empty() && s<plan.GetSteps().size(); ++s )
        if ( CPackBuildStep::OperationSource != plan.GetSteps()[ s ].GetOperation() && Contains( items, plan.GetSteps()[ s ].GetItemId() ) )
            steps.push_back( plan.GetSteps()[ s ].GetId() );
    const bool isWhole = steps.empty() && items.empty();

    TPackProjectProblemVector problems( plan.GetProblems() );
    bool mayRun = plan.CanRun() && 0 == CPackProjectProblem::CountErrors( problems );
    for ( size_t o=0; isWhole && o<plan.GetOutputs().size(); ++o )
        mayRun = MayUseKeys( plan.GetOutputs()[ o ].GetConfiguration().GetSecurity(), plan.GetOutputs()[ o ].GetPackId(), plan.GetOutputs()[ o ].GetVariant(), problems ) && mayRun;
    if ( isWhole && plan.GetOutputs().empty() )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeOutput, "There is no pack for the variants that were asked for" ) );
        mayRun = false;
    }

    const bool isDryRun = Flag( "dryRun" );
    CStepListener listener( m_request.GetObserver() );
    TPackBuildRecordVector records;
    bool isMade = false;
    if ( mayRun && !isDryRun )
    {
        CPackBuildRunRequest request;
        request.SetProject( &m_project );
        request.SetPlan( &plan );
        request.SetProfiles( &m_profiles );
        request.SetResolver( GetResolver() );
        request.SetCache( &m_cache );
        request.SetKeySource( m_host.GetKeySource() );
        request.SetObserver( &listener );
        request.GetOptions().SetOutputVfsFolder( folder );
        request.GetOptions().SetWritesRecord( true );
        request.GetOptions().SetMaxThreads( (UInt32) CPackProject::ReadNumber( m_arguments, "threads", 0 ) );
        request.GetOptions().SetSteps( steps );
        CPackBuildRun run;
        TPackProjectProblemVector found;
        isMade = !isWhole && steps.empty();
        isMade = isMade || run.Run( request, records, found );
        AddOnce( problems, found );
        isMade = isMade && 0 == CPackProjectProblem::CountErrors( problems );
    }

    CORE::CDataNode* outputs = m_document.AddChild( "outputs", GUCEF_DATATYPE_ARRAY );
    for ( size_t o=0; isWhole && o<plan.GetOutputs().size(); ++o )
    {
        CORE::CDataNode* node = outputs->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "pack", plan.GetOutputs()[ o ].GetPackId() );
        node->SetAttribute( "variant", plan.GetOutputs()[ o ].GetVariant() );
        const CPackBuildRecord* record = GUCEF_NULL;
        for ( size_t r=0; r<records.size(); ++r )
            if ( records[ r ].GetPackId() == plan.GetOutputs()[ o ].GetPackId() && records[ r ].GetVariant() == plan.GetOutputs()[ o ].GetVariant() )
                record = &records[ r ];
        node->SetAttribute( "success", GUCEF_NULL != record && record->GetOutput().IsSuccess() );
        if ( GUCEF_NULL == record || !record->GetOutput().IsSuccess() )
            continue;
        CPackProject::WriteTextList( *node, "files", record->GetOutput().GetFiles() );
        node->SetAttribute( "record", CPackBuildRun::MakeRecordPath( CVfsPaths::Join( folder, plan.GetOutputs()[ o ].GetFileName() ) ) );
        node->SetAttribute( "packedSize", record->GetOutput().GetPackedSize() );
        node->SetAttribute( "development", record->IsDevelopment() );
    }
    if ( isDryRun )
    {
        CORE::CDataNode* list = m_document.AddChild( "steps", GUCEF_DATATYPE_ARRAY );
        for ( size_t s=0; s<plan.GetSteps().size(); ++s )
        {
            if ( PACKBUILDSTEPSTATE_EXISTS == plan.GetSteps()[ s ].GetState() || ( !steps.empty() && !Contains( steps, plan.GetSteps()[ s ].GetId() ) ) )
                continue;
            CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "id", plan.GetSteps()[ s ].GetId() );
            node->SetAttribute( "op", plan.GetSteps()[ s ].GetOperation() );
            node->SetAttribute( "item", plan.GetSteps()[ s ].GetItemId() );
            node->SetAttribute( "state", CORE::CString( PackBuildStepStateToString( plan.GetSteps()[ s ].GetState() ) ) );
            CPackProject::WriteText( *node, "text", plan.GetSteps()[ s ].GetReason() );
        }
    }
    else
        listener.Write( plan, m_document );
    m_document.SetAttribute( "cancelled", listener.WasCancelled() );
    WriteProblemCounts( m_document, problems );
    WriteProblems( m_document, problems );
    m_result.SetProblems( problems );
    if ( isDryRun || isMade )
        return Succeed();
    if ( listener.WasCancelled() )
        return Fail( CPackProjectOperationResult::CodeCancelled, "The build was cancelled" );
    FailWith( problems, CPackProjectProblem::CodeStepFailed, "The build failed" );
    if ( CPackProjectProblem::CodeUnreadable == m_result.GetCode() )
        m_result.SetCode( CPackProjectProblem::CodeStepFailed );    // a file of a step, the project itself was read
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::VerifyOutput( const CPackBuildRecord& record, const CORE::CString& recordVfsPath, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    // the keys of the pack as the project has it
    CORE::CString target;
    CORE::CString variantId;
    CPackProjectVariantSelector::SplitVariantName( record.GetVariant(), target, variantId );
    const CPackProjectPack* pack = m_project.FindPack( record.GetPackId() );
    const CPackProjectVariant* variant = m_project.FindVariant( target, variantId );
    CPlatformProfile profile;
    CORE::CString digest;
    CPackBuildConfiguration configuration;
    TPackProjectProblemVector unused;
    if ( GUCEF_NULL != pack && GUCEF_NULL != variant && CPlatformProfileResolver( m_profiles ).ResolveVariant( *variant, profile, digest, unused ) &&
         CPackBuildConfigurationResolver::Resolve( m_project, *pack, target, variantId, profile, configuration, unused ) &&
         !MayUseKeys( configuration.GetSecurity(), record.GetPackId(), record.GetVariant(), problems ) )
        return false;

    CPackBuildRunRequest request;
    request.SetProject( &m_project );
    request.SetProfiles( &m_profiles );
    request.SetKeySource( m_host.GetKeySource() );
    request.SetObserver( m_request.GetObserver() );
    CPackBuildRun run;
    return run.Verify( request, recordVfsPath, problems );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Verify( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    CPackBuildRecord record;
    CORE::CString path;
    if ( !LoadRecord( Text( "record" ), record, path ) )
        return false;
    LoadProfiles( GetProjectFolder() );
    TPackProjectProblemVector problems;
    const bool isWhole = VerifyOutput( record, path, problems );
    m_document.SetAttribute( "success", isWhole );
    m_document.SetAttribute( "entryCount", record.GetOutput().GetEntryCount() );
    CPackProject::WriteTextList( m_document, "files", record.GetOutput().GetFiles() );
    WriteProblems( m_document, problems );
    m_result.SetProblems( problems );
    return isWhole ? Succeed() : FailWith( problems, CPackProjectProblem::CodeOutput, "The output is not as its record says" );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Publish( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    CORE::CString folder;
    if ( !GetOutputFolderOfArguments( folder ) )
        return false;
    CORE::CString::StringVector packs;
    CORE::CString::StringVector variants;
    const CORE::CString::StringVector all;
    CPackProject::ReadTextList( m_arguments, "packs", packs );
    CPackProject::ReadTextList( m_arguments, "variants", variants );
    if ( !CheckSelection( packs, variants, all ) )
        return false;
    CORE::CString location;
    CORE::CString reason;
    CIPackPublishReceiver* receiver = GUCEF_NULL;
    if ( !m_host.GetPublishFolder( m_path, location, reason ) )
    {
        receiver = m_host.GetPublishReceiver();
        if ( GUCEF_NULL == receiver )
            return Fail( CPackProjectOperationResult::CodeNotAvailable, reason );
    }
    if ( !CPackPublishLayout::IsFolderName( m_project.GetName(), reason ) )
        return Fail( CPackProjectProblem::CodePath, "The name of the project cannot be that of its folder in an asset store: " + reason );

    if ( Flag( "restore" ) )
        return Restore( location, receiver );

    // the finished packs of the project as it is
    const bool isDryRun = Flag( "dryRun" );
    const CORE::CString digest = CContentHash::HashText( CPackProjectStorage::ToText( m_project ) );
    TPackProjectProblemVector problems;
    CPackPublishContent content( m_project );
    CPackBuildPlan plan;
    PlanFor( m_project, all, all, all, false, false, plan );
    CORE::CString::StringSet folderOutputs;
    for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
        if ( "guppack" != plan.GetOutputs()[ o ].GetConfiguration().GetOutputKind() )
            folderOutputs.insert( plan.GetOutputs()[ o ].GetPackId() + "\n" + plan.GetOutputs()[ o ].GetVariant() );
    CORE::CString::StringSet kept;
    CORE::CString::StringVector names;
    m_project.GetVariantNames( names );
    CORE::CString::StringMap outputPaths;
    for ( size_t p=0; p<m_project.GetPacks().size(); ++p )
        for ( size_t n=0; n<names.size(); ++n )
        {
            CORE::CString target;
            CORE::CString variant;
            CORE::CString path;
            if ( CPackProjectVariantSelector::SplitVariantName( names[ n ], target, variant ) && m_project.GetPacks()[ p ].IsBuiltFor( target, variant ) &&
                 CPackPublishLayout::GetPackagePath( m_project, m_project.GetPacks()[ p ].GetId(), target, variant, path, reason ) )
                outputPaths[ CVfsPaths::NameOf( m_project.GetPacks()[ p ].MakeOutputName( m_project.GetName(), target, variant ) ) ] = path;
        }
    reason.Clear();
    content.SetOutputPaths( outputPaths );
    CORE::CDataNode* outputs = m_document.AddChild( "outputs", GUCEF_DATATYPE_ARRAY );
    const CORE::CString inLocation = CPackPublishLayout::GetProjectFolder( CORE::CString::Empty, m_project.GetName() );
    UInt32 selected = 0;
    for ( size_t p=0; p<m_project.GetPacks().size(); ++p )
        for ( size_t n=0; n<names.size(); ++n )
        {
            const CPackProjectPack& pack = m_project.GetPacks()[ p ];
            CORE::CString target;
            CORE::CString variant;
            if ( !CPackProjectVariantSelector::SplitVariantName( names[ n ], target, variant ) || !pack.IsBuiltFor( target, variant ) )
                continue;
            bool isSelected = variants.empty();
            for ( size_t v=0; v<variants.size() && !isSelected; ++v )
                isSelected = MatchesVariant( variants[ v ], names[ n ] );
            if ( !isSelected || ( !packs.empty() && !Contains( packs, pack.GetId() ) ) )
            {
                kept.insert( pack.GetId() + "\n" + names[ n ] );
                continue;
            }
            ++selected;
            if ( GUCEF_NULL != m_request.GetObserver() && m_request.GetObserver()->IsCancelRequested() )
                return Fail( CPackProjectOperationResult::CodeCancelled, "The publication was cancelled" );
            CORE::CDataNode* node = outputs->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "pack", pack.GetId() );
            node->SetAttribute( "variant", names[ n ] );
            const CORE::CString recordPath = CPackBuildRun::MakeRecordPath( CVfsPaths::Join( folder, pack.MakeOutputName( m_project.GetName(), target, variant ) ) );
            const CORE::CString named = "The pack \"" + pack.GetId() + "\" for \"" + names[ n ] + "\"";
            CPackBuildRecord record;
            CORE::CString problem;
            if ( folderOutputs.end() != folderOutputs.find( pack.GetId() + "\n" + names[ n ] ) )
                problem = named + " is built as a folder: a folder is for development, and what is published is a guppack";
            else
            if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( recordPath ) || !record.Load( recordPath ) || !record.GetOutput().IsSuccess() )
                problem = named + " has not been built: build it before it is published";
            else
            if ( record.GetProjectName() != m_project.GetName() || record.GetPackId() != pack.GetId() || record.GetVariant() != names[ n ] || record.GetProjectDigest() != digest )
                problem = named + " was built from another state of the project: build it again before it is published";
            CORE::CString outputPath;
            bool isUsable = problem.IsNULLOrEmpty();
            if ( !isUsable )
            {
                problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeOutput, problem ) );
                problems.back().SetVariant( names[ n ] );
            }
            else
            {
                if ( GUCEF_NULL != m_request.GetObserver() )
                    m_request.GetObserver()->OnProgress( selected - 1, (UInt32) ( m_project.GetPacks().size() * names.size() ), "Checking " + pack.GetId() + " " + names[ n ] );
                isUsable = ( isDryRun || VerifyOutput( record, recordPath, problems ) ) && content.AddOutput( recordPath, record, outputPath, problems );
            }
            node->SetAttribute( "success", isUsable );
            if ( !isUsable )
                continue;
            node->SetAttribute( "file", CVfsPaths::Join( inLocation, outputPath ) );
            node->SetAttribute( "packedSize", record.GetOutput().GetPackedSize() );
            node->SetAttribute( "development", record.IsDevelopment() );
            if ( record.IsDevelopment() )
            {
                problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeKey, named + " has the keys of a development build" ) );
                problems.back().SetVariant( names[ n ] );
            }
        }
    if ( 0 == selected )
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeOutput, "There is no pack for the variants that were asked for" ) );
    content.AddProject( GetProjectFolder(), problems );
    CIPackBuildSourceResolver* resolver = GetResolver();
    if ( GUCEF_NULL != resolver )
        content.AddSources( *resolver, plan, problems );
    content.Check( problems );

    CORE::CDataNode answer( "answer", GUCEF_DATATYPE_OBJECT );
    bool isDone = false;
    CORE::CString code;
    if ( 0 == CPackProjectProblem::CountErrors( problems ) )
    {
        CORE::CDataNode licences( "licence", GUCEF_DATATYPE_OBJECT );
        content.DescribeLicences( licences );
        if ( GUCEF_NULL != receiver )
            isDone = Send( *receiver, content.GetFiles(), kept, licences, answer, code, reason );
        else
        {
            CPackPublisher publisher( location, m_project.GetName() );
            publisher.SetLicences( licences, m_request.GetAuthor() );
            bool isBusy = false;
            isDone = ( isDryRun || publisher.Begin( isBusy, reason ) ) && publisher.Compare( content, kept, m_request.GetObserver(), reason );
            if ( isBusy )
                code = CPackProjectOperationResult::CodeBusy;
            if ( isDone )
                CPackPublishTransfer::WriteOutcome( publisher, answer );
            if ( isDone && !isDryRun && publisher.NeedsReplace() && !Flag( "replace" ) )
            {
                isDone = false;
                code = CPackProjectOperationResult::CodeExists;
                reason = CPackPublishTransfer::MakeExistsReason( publisher.GetCount( CPackPublishFile::StateDiffers ), m_project.GetName() );
            }
            else
            if ( isDone && !isDryRun )
            {
                bool isWritten = false;
                isDone = publisher.Publish( Flag( "replace" ), m_request.GetObserver(), isWritten, reason );
                answer.SetAttribute( "published", isWritten );
            }
        }
    }
    return FinishPublication( answer, isDone, code, reason, problems );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Send( CIPackPublishReceiver& receiver, const TPackPublishFileVector& content, const CORE::CString::StringSet& kept, const CORE::CDataNode& licences, CORE::CDataNode& answer, CORE::CString& code, CORE::CString& reason )
{GUCEF_TRACE;

    TPackPublishFileVector files( content );
    if ( !CPackPublisher::Measure( files, m_request.GetObserver(), reason ) )
        return false;
    CORE::CDataNode request( "arguments", GUCEF_DATATYPE_OBJECT );
    CPackPublishTransfer::WriteRequest( m_project.GetName(), files, kept, licences, Flag( "replace" ), true, request );
    request.SetAttribute( CPackPublishTransfer::Owner, m_request.GetAuthor() );
    if ( !receiver.Send( request, TPackPublishFileVector(), m_request.GetObserver(), answer, code, reason ) )
        return false;
    if ( !CPackPublishTransfer::ReadStates( answer, files ) )
    {
        reason = "The asset store gave an answer that is not one to a publication";
        return false;
    }
    if ( Flag( "dryRun" ) )
        return true;
    const UInt32 differing = CPackPublishTransfer::ReadCount( answer, CPackPublishFile::StateDiffers );
    if ( 0 != differing && !Flag( "replace" ) )
    {
        code = CPackProjectOperationResult::CodeExists;
        reason = CPackPublishTransfer::MakeExistsReason( differing, m_project.GetName() );
        return false;
    }

    // what the store does not have goes with the request; the store compares again before it writes
    TPackPublishFileVector missing;
    for ( size_t f=0; f<files.size(); ++f )
        if ( CPackPublishFile::StateSame != files[ f ].GetState() )
            missing.push_back( files[ f ] );
    request.SetAttribute( "dryRun", false );
    CORE::CDataNode outcome( "answer", GUCEF_DATATYPE_OBJECT );
    const bool isDone = receiver.Send( request, missing, m_request.GetObserver(), outcome, code, reason );
    if ( GUCEF_NULL != outcome.FindChild( "counts" ) )
        answer = outcome;
    return isDone;
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Restore( const CORE::CString& location, CIPackPublishReceiver* receiver )
{GUCEF_TRACE;

    const char* const others[] = { "packs", "variants", "output", "replace" };
    for ( size_t o=0; o<sizeof( others ) / sizeof( others[ 0 ] ); ++o )
        if ( m_arguments.IsAttribute( others[ o ] ) || GUCEF_NULL != m_arguments.FindChild( others[ o ] ) )
            return Fail( CPackProjectOperationResult::CodeArguments, CORE::CString( "\"restore\" puts the whole previous generation back: it does not go with \"" ) + others[ o ] + "\"" );
    CORE::CDataNode request;
    CORE::CDataNode answer( "answer", GUCEF_DATATYPE_OBJECT );
    CORE::CString code;
    CORE::CString reason;
    TPackProjectProblemVector problems;
    CPackPublishTransfer::WriteRestoreRequest( m_project.GetName(), Flag( "dryRun" ), request );
    request.SetAttribute( CPackPublishTransfer::Owner, m_request.GetAuthor() );
    const bool isDone = GUCEF_NULL != receiver ? receiver->Send( request, TPackPublishFileVector(), m_request.GetObserver(), answer, code, reason ) :
                                                 CPackPublishTransfer::Receive( request, location, m_request.GetObserver(), answer, code, reason );
    m_document.AddChild( "outputs", GUCEF_DATATYPE_ARRAY );
    return FinishPublication( answer, isDone, code, reason, problems );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::FinishPublication( const CORE::CDataNode& answer, bool isDone, const CORE::CString& code, const CORE::CString& reason, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const bool isDryRun = Flag( "dryRun" );
    const bool isRestore = Flag( "restore" );
    const UInt32 replaced = CPackPublishTransfer::ReadCount( answer, CPackPublishFile::StateDiffers );
    const UInt32 surplus = CPackPublishTransfer::ReadCount( answer, CPackPublishFile::StateSurplus );
    m_document.SetAttribute( "publication", CPackPublishLayout::GetProjectFolder( CORE::CString::Empty, m_project.GetName() ) );
    m_document.SetAttribute( "published", CPackProject::ReadFlag( answer, "published", false ) );
    const char* const lists[] = { "counts", "files" };
    for ( size_t l=0; l<2; ++l )
    {
        const CORE::CDataNode* list = answer.FindChild( lists[ l ] );
        if ( GUCEF_NULL != list )
            *m_document.AddChild( lists[ l ], list->GetNodeType() ) = *list;
    }
    if ( 0 != surplus && !Flag( "replace" ) && !isRestore )
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeOutput, CORE::UInt32ToString( surplus ) +
                                                       " files of earlier publications are no longer part of the project: a publication with \"replace\" takes them away" ) );
    if ( isDone && !isDryRun && ( Flag( "replace" ) || isRestore ) && 0 != replaced + surplus )
        m_document.SetAttribute( "previous", CVfsPaths::Join( CPackPublishLayout::GetGenerationsFolder( CORE::CString::Empty, m_project.GetName() ), CPackPublisher::PreviousFolderName ) );
    if ( isDone )
    {
        const CORE::CString wouldBe = isDryRun ? " would be " : " ";
        CORE::CString summary = isRestore ? "The previous generation: " : "";
        summary += CORE::UInt32ToString( CPackPublishTransfer::ReadCount( answer, CPackPublishFile::StateNew ) ) + " files" + wouldBe + "added, " + CORE::UInt32ToString( replaced ) + wouldBe + "replaced, ";
        if ( isRestore )
            summary += CORE::UInt32ToString( surplus ) + wouldBe + "taken away, ";
        summary += CORE::UInt32ToString( CPackPublishTransfer::ReadCount( answer, CPackPublishFile::StateSame ) ) + " are there already";
        m_document.SetAttribute( "summary", summary );
    }
    CORE::CString failure = code;
    if ( !isDone && ( failure.IsNULLOrEmpty() || CPackProjectProblem::CodeOutput == failure ) && GUCEF_NULL != m_request.GetObserver() && m_request.GetObserver()->IsCancelRequested() )
        failure = CPackProjectOperationResult::CodeCancelled;
    m_document.SetAttribute( "cancelled", !isDone && CPackProjectOperationResult::CodeCancelled == failure );
    WriteProblemCounts( m_document, problems );
    WriteProblems( m_document, problems );
    m_result.SetProblems( problems );
    if ( isDone )
        return Succeed();
    if ( 0 != CPackProjectProblem::CountErrors( problems ) )
        return FailWith( problems, CPackProjectProblem::CodeOutput, "The project cannot be published" );
    return Fail( failure.IsNULLOrEmpty() ? CPackProjectProblem::CodeOutput : failure, reason );
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::ListRecords( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    CORE::CString folder;
    if ( !GetOutputFolder( folder ) )
        return false;
    const CORE::CString name = Text( "record" );
    CORE::CString::StringVector found;
    GUCEF::vector< CPackBuildRecord > records;
    if ( !name.IsNULLOrEmpty() )
    {
        CPackBuildRecord record;
        CORE::CString path;
        if ( !LoadRecord( name, record, path ) )
            return false;
        found.push_back( path );
        records.push_back( record );
        CORE::CDataNode document( "record", GUCEF_DATATYPE_OBJECT );
        record.Serialize( document );
        CPackProject::WriteObject( m_document, "record", document );
    }
    else
    {
        VFS::CVFS::TStringVector files;
        VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, folder, true, true, CORE::CString( "*" ) + RecordEnding );
        CORE::CString::StringSet sorted;
        for ( size_t f=0; f<files.size(); ++f )
            sorted.insert( CVfsPaths::Normalize( files[ f ] ) );
        for ( CORE::CString::StringSet::const_iterator f = sorted.begin(); f != sorted.end(); ++f )
        {
            CPackBuildRecord record;
            if ( !record.Load( *f ) || record.GetProjectName() != m_project.GetName() )
                continue;
            found.push_back( *f );
            records.push_back( record );
        }
    }
    size_t first = 0;
    size_t end = 0;
    if ( !GetPage( found.size(), first, end ) )
        return false;
    CORE::CDataNode* list = m_document.AddChild( "records", GUCEF_DATATYPE_ARRAY );
    for ( size_t r=first; r<end; ++r )
    {
        CORE::CString relative = found[ r ];
        CVfsPaths::MakeRelative( CVfsPaths::Normalize( folder ), found[ r ], relative );
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "record", relative );
        node->SetAttribute( "pack", records[ r ].GetPackId() );
        node->SetAttribute( "variant", records[ r ].GetVariant() );
        node->SetAttribute( "success", records[ r ].GetOutput().IsSuccess() );
        node->SetAttribute( "development", records[ r ].IsDevelopment() );
        node->SetAttribute( "packedSize", records[ r ].GetOutput().GetPackedSize() );
        node->SetAttribute( "entryCount", records[ r ].GetOutput().GetEntryCount() );
        node->SetAttribute( "ofThisRevision", records[ r ].GetProjectDigest() == m_revision );
        CPackProject::WriteTextList( *node, "files", records[ r ].GetOutput().GetFiles() );
    }
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Compare( void )
{GUCEF_TRACE;

    if ( !Open() )
        return false;
    if ( "profile" != Text( "kind" ) )
    {
        CPackBuildRecord first;
        CPackBuildRecord second;
        CORE::CString path;
        CORE::CDataNode comparison;
        if ( !LoadRecord( Text( "first" ), first, path ) || !LoadRecord( Text( "second" ), second, path ) )
            return false;
        if ( !CPackBuildRecord::Compare( first, second, comparison ) )
            return Fail( CPackProjectProblem::CodeUnreadable, "The records cannot be compared" );
        for ( CORE::CDataNode::const_iterator c = comparison.ConstBegin(); c != comparison.ConstEnd(); ++c )
            m_document.AddChild( *(*c) );
        return Succeed();
    }
    LoadProfiles( GetProjectFolder() );
    const CPlatformProfileResolver resolver( m_profiles );
    typedef GUCEF::map< CORE::CString, CORE::CString > TTexts;
    TTexts values[ 2 ];
    const char* const names[] = { "first", "second" };
    for ( size_t s=0; s<2; ++s )
    {
        // a variant of the project counts with its overrides
        CPackProjectVariant variant;
        CORE::CString target;
        CORE::CString variantId;
        const CPackProjectVariant* ofProject = CPackProjectVariantSelector::SplitVariantName( Text( names[ s ] ), target, variantId ) ? m_project.FindVariant( target, variantId ) : GUCEF_NULL;
        if ( GUCEF_NULL != ofProject )
            variant = *ofProject;
        else
            variant.SetProfileId( Text( names[ s ] ) );
        TPlatformProfileValueVector found;
        TPackProjectProblemVector problems;
        if ( !resolver.GetEffectiveValues( variant, GUCEF_NULL, GUCEF_NULL, found, problems ) )
            return FailWith( problems, CPackProjectProblem::CodeProfile, "There is no profile or variant \"" + Text( names[ s ] ) + "\"" );
        for ( size_t v=0; v<found.size(); ++v )
            values[ s ][ found[ v ].GetPath() ] = found[ v ].GetValue().AsString();
    }
    CORE::CString::StringSet paths;
    for ( size_t s=0; s<2; ++s )
        for ( TTexts::const_iterator v = values[ s ].begin(); v != values[ s ].end(); ++v )
            paths.insert( (*v).first );
    CORE::CDataNode* list = m_document.AddChild( "differences", GUCEF_DATATYPE_ARRAY );
    for ( CORE::CString::StringSet::const_iterator p = paths.begin(); p != paths.end(); ++p )
    {
        const TTexts::const_iterator first = values[ 0 ].find( *p );
        const TTexts::const_iterator second = values[ 1 ].find( *p );
        if ( values[ 0 ].end() != first && values[ 1 ].end() != second && (*first).second == (*second).second )
            continue;
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "kind", CORE::CString( "value" ) );
        node->SetAttribute( "path", *p );
        if ( values[ 0 ].end() != first )
            node->SetAttribute( "first", (*first).second );
        if ( values[ 1 ].end() != second )
            node->SetAttribute( "second", (*second).second );
    }
    return Succeed();
}

/*-------------------------------------------------------------------------*/

bool
COperationCall::Run( void )
{GUCEF_TRACE;

    typedef bool ( COperationCall::*TOperation )( void );
    /* a table set up with aggregate initialisation */
    struct SOperation
    {
        const CORE::CString* name;
        TOperation operation;
    };
    static const SOperation operations[] = {
        { &CPackProjectOperations::List, &COperationCall::ListProjects },
        { &CPackProjectOperations::Get, &COperationCall::GetProject },
        { &CPackProjectOperations::Create, &COperationCall::CreateProject },
        { &CPackProjectOperations::Edit, &COperationCall::EditProject },
        { &CPackProjectOperations::Items, &COperationCall::ListItems },
        { &CPackProjectOperations::ItemsEdit, &COperationCall::EditItems },
        { &CPackProjectOperations::CsvImport, &COperationCall::ImportTable },
        { &CPackProjectOperations::CsvExport, &COperationCall::ExportTable },
        { &CPackProjectOperations::IndexImport, &COperationCall::ImportIndex },
        { &CPackProjectOperations::References, &COperationCall::ListReferences },
        { &CPackProjectOperations::SuggestSources, &COperationCall::SuggestSources },
        { &CPackProjectOperations::Saved, &COperationCall::UseSaved },
        { &CPackProjectOperations::WorkflowUpdate, &COperationCall::UpdateWorkflow },
        { &CPackProjectOperations::KeyCreate, &COperationCall::CreateKeys },
        { &CPackProjectOperations::ProfileList, &COperationCall::ListProfiles },
        { &CPackProjectOperations::ProfileGet, &COperationCall::GetProfile },
        { &CPackProjectOperations::Plan, &COperationCall::MakePlan },
        { &CPackProjectOperations::Flow, &COperationCall::GetFlow },
        { &CPackProjectOperations::Tree, &COperationCall::GetTree },
        { &CPackProjectOperations::Build, &COperationCall::Build },
        { &CPackProjectOperations::Verify, &COperationCall::Verify },
        { &CPackProjectOperations::Publish, &COperationCall::Publish },
        { &CPackProjectOperations::Records, &COperationCall::ListRecords },
        { &CPackProjectOperations::Compare, &COperationCall::Compare } };
    for ( size_t o=0; o<sizeof( operations ) / sizeof( operations[ 0 ] ); ++o )
        if ( *operations[ o ].name == m_request.GetOperation() )
            return ( this->*operations[ o ].operation )();
    return Fail( CPackProjectOperationResult::CodeUnknownOperation, "There is no operation \"" + m_request.GetOperation() + "\"" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectOperations::CPackProjectOperations( CIPackProjectHost& host )
    : m_host( &host )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectOperations::~CPackProjectOperations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectOperations::Run( const CPackProjectOperationRequest& request, CPackProjectOperationResult& result )
{GUCEF_TRACE;

    result = CPackProjectOperationResult();
    result.SetDocument( CORE::CDataNode( "result", GUCEF_DATATYPE_OBJECT ) );
    if ( !IsKnown( request.GetOperation() ) )
    {
        result.SetError( CPackProjectOperationResult::CodeUnknownOperation, "There is no operation \"" + request.GetOperation() + "\"" );
        return false;
    }
    if ( !request.MayWrite() && ( IsJob( request.GetOperation() ) || WritesFiles( request.GetOperation(), request.GetArguments() ) ) )
    {
        result.SetError( CPackProjectOperationResult::CodeRefused, "The caller may not change projects or make packs" );
        return false;
    }
    CORE::CDataNode schemaDocument;
    CORE::CJsonSchema schema;
    CORE::CString reason;
    TPackProjectProblemVector problems;
    if ( !CPackProjectOperationSchemas::BuildInputSchema( request.GetOperation(), schemaDocument ) || !schema.Compile( schemaDocument, reason ) )
    {
        result.SetError( CPackProjectOperationResult::CodeNotAvailable, "The operation \"" + request.GetOperation() + "\" has no schema: " + reason );
        return false;
    }
    if ( !CPackProjectSchema::Validate( schema, request.GetArguments(), problems ) )
    {
        result.SetProblems( problems, CPackProjectOperationResult::CodeArguments, "The arguments do not fit the operation" );
        result.SetCode( CPackProjectOperationResult::CodeArguments );
        if ( !problems.empty() && !problems.front().GetPlace().IsNULLOrEmpty() )
            result.SetMessage( problems.front().GetPlace() + ": " + result.GetMessage() );
        return false;
    }
    COperationCall call( *m_host, request, result );
    return call.Run();
}

/*-------------------------------------------------------------------------*/

void
CPackProjectOperations::GetNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.push_back( List );
    names.push_back( Get );
    names.push_back( Create );
    names.push_back( Edit );
    names.push_back( Items );
    names.push_back( ItemsEdit );
    names.push_back( CsvImport );
    names.push_back( CsvExport );
    names.push_back( IndexImport );
    names.push_back( References );
    names.push_back( SuggestSources );
    names.push_back( Saved );
    names.push_back( WorkflowUpdate );
    names.push_back( KeyCreate );
    names.push_back( ProfileList );
    names.push_back( ProfileGet );
    names.push_back( Plan );
    names.push_back( Flow );
    names.push_back( Tree );
    names.push_back( Build );
    names.push_back( Verify );
    names.push_back( Publish );
    names.push_back( Records );
    names.push_back( Compare );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectOperations::IsKnown( const CORE::CString& operation )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    GetNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == operation )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectOperations::IsWrite( const CORE::CString& operation )
{GUCEF_TRACE;

    return operation == Create || operation == Edit || operation == ItemsEdit || operation == CsvImport || operation == IndexImport || operation == Saved || operation == WorkflowUpdate || operation == KeyCreate;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectOperations::IsJob( const CORE::CString& operation )
{GUCEF_TRACE;

    return operation == Build || operation == Verify || operation == Publish;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectOperations::WritesFiles( const CORE::CString& operation, const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    if ( IsWrite( operation ) )
        return arguments.GetAttributeValueOrChildValueByName( "apply" ).AsBool( false, true );
    if ( operation == CsvExport )
        return !arguments.GetAttributeValueOrChildValueByName( "file" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty();
    if ( operation == Flow )
        return !arguments.GetAttributeValueOrChildValueByName( "picture" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty();
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
