/*
 *  AssetStoreConverterHook: the converter pipeline as the conversion step of the primary asset store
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#include "gucefASSETSTORE_CAssetPipelineOperations.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_CCLIPHARVESTER_H
#include "AssetConverterLib_CClipHarvester.h"
#define ASSETCONVERTERLIB_CCLIPHARVESTER_H
#endif /* ASSETCONVERTERLIB_CCLIPHARVESTER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONRUNNER_H
#include "AssetStoreConverterHook_CPipelineOperationRunner.h"
#define ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONRUNNER_H
#endif /* ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONRUNNER_H ? */

#include "AssetStoreConverterHook_CClipHarvestOperations.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
TextOf( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

/** The progress and the cancel of the job of the service for the harvester */
class CHarvestObserver : public ASSETCONVERTER::CIPackIndexObserver
{
    public:

    explicit CHarvestObserver( ASSETSTORE::CIAssetConversionObserver* observer )
        : ASSETCONVERTER::CIPackIndexObserver()
        , m_observer( observer )
    {
    }

    virtual void OnProgress( const CORE::CString& phase, UInt32 done, UInt32 total ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CPipelineOperationRunner::ReportProgress( m_observer, done, total, phase );
    }

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL != m_observer && m_observer->IsCancelRequested();
    }

    private:

    ASSETSTORE::CIAssetConversionObserver* m_observer;
};

ASSETSTORE::TAssetStoreStatus
Fail( ASSETSTORE::CAssetServiceDocument& result, ASSETSTORE::TAssetStoreStatus status, const CORE::CString& message )
{
    result.status = status;
    result.message = message;
    return status;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClipHarvestOperations::CClipHarvestOperations( void )
    : m_decideLock()
    , m_harvestLock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CClipHarvestOperations::~CClipHarvestOperations()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CClipHarvestOperations::IsHarvestOperation( const CORE::CString& operation )
{GUCEF_TRACE;

    return ASSETSTORE::CAssetPipelineOperations::HarvestClips == operation || ASSETSTORE::CAssetPipelineOperations::HarvestDecide == operation;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CClipHarvestOperations::Run( const ASSETSTORE::CAssetPipelineRequest& request    ,
                             ASSETSTORE::CIAssetConversionObserver* observer     ,
                             ASSETSTORE::CAssetServiceDocument& result           )
{GUCEF_TRACE;

    result.Clear();
    result.document.SetName( "result" );
    result.document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( ASSETSTORE::CAssetPipelineOperations::HarvestClips == request.operation )
        return Harvest( request, observer, result );
    if ( ASSETSTORE::CAssetPipelineOperations::HarvestDecide == request.operation )
        return Decide( request, result );
    return Fail( result, ASSETSTORE::ASSETSTORE_STATUS_UNSUPPORTED, "the converter has no operation \"" + request.operation + "\"" );
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CClipHarvestOperations::Harvest( const ASSETSTORE::CAssetPipelineRequest& request    ,
                                 ASSETSTORE::CIAssetConversionObserver* observer     ,
                                 ASSETSTORE::CAssetServiceDocument& result           )
{GUCEF_TRACE;

    const CORE::CDataNode& args = request.arguments;
    const CORE::CString templatesPath = TextOf( args, "templatesPath" );
    if ( templatesPath.IsNULLOrEmpty() )
        return Fail( result, ASSETSTORE::ASSETSTORE_STATUS_INVALID_ARGUMENT, "harvest-clips needs the path of the rig templates (set by the service)" );
    ASSETCONVERTER::CClipHarvester::TPackVector packs;
    const CORE::CDataNode* list = args.FindChild( "packs" );
    if ( GUCEF_NULL != list )
    {
        for ( CORE::CDataNode::const_iterator p = list->ConstBegin(); p != list->ConstEnd(); ++p )
        {
            ASSETCONVERTER::CClipHarvester::SPack pack;
            pack.packId = TextOf( *(*p), "packId" );
            pack.title = TextOf( *(*p), "title" );
            pack.indexPath = TextOf( *(*p), "indexPath" );
            pack.generation = TextOf( *(*p), "generation" );
            pack.licenceId = TextOf( *(*p), "licenceId" );
            pack.licenceName = TextOf( *(*p), "licenceName" );
            pack.licenceClass = TextOf( *(*p), "licenceClass" );
            (*p)->GetValuesOfChildByName( "restrictions", pack.restrictions );
            if ( !pack.packId.IsNULLOrEmpty() && !pack.indexPath.IsNULLOrEmpty() )
                packs.push_back( pack );
        }
    }

    // one harvest at a time writes the document: a second waits (a busy lock ends its run, the service runs it again)
    MT::CScopeMutex lock( m_harvestLock );
    CHarvestObserver progress( observer );
    ASSETCONVERTER::CClipHarvester harvester;
    ASSETCONVERTER::CClipHarvester::SHarvestResult outcome;
    const bool written = harvester.Harvest( packs, templatesPath, &progress, outcome );
    CORE::CDataNode* counts = result.document.AddChild( "counts", GUCEF_DATATYPE_OBJECT );
    outcome.Serialize( *counts );
    counts->SetAttribute( "failed", outcome.packsFailed );
    result.document.SetAttribute( "templatesPath", templatesPath );
    result.document.SetAttribute( "summary", outcome.ToSummaryText() );
    result.document.SetValuesOfChildByName( "problems", outcome.problems );
    if ( outcome.cancelled )
        return Fail( result, ASSETSTORE::ASSETSTORE_STATUS_CANCELLED, "The clip harvest was cancelled; the rig templates are as they were" );
    if ( !written )
        return Fail( result, ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR, outcome.problems.empty() ? CORE::CString( "The rig templates cannot be written" ) : outcome.problems.back() );
    result.status = ASSETSTORE::ASSETSTORE_STATUS_OK;
    result.message = outcome.ToSummaryText();
    return result.status;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CClipHarvestOperations::Decide( const ASSETSTORE::CAssetPipelineRequest& request    ,
                                ASSETSTORE::CAssetServiceDocument& result           )
{GUCEF_TRACE;

    const CORE::CDataNode& args = request.arguments;
    const CORE::CString templatesPath = TextOf( args, "templatesPath" );
    const CORE::CString decisionsPath = TextOf( args, "decisionsPath" );
    const CORE::CString clipsFolder = TextOf( args, "clipsFolder" );
    if ( templatesPath.IsNULLOrEmpty() || decisionsPath.IsNULLOrEmpty() || clipsFolder.IsNULLOrEmpty() )
        return Fail( result, ASSETSTORE::ASSETSTORE_STATUS_INVALID_ARGUMENT, "harvest_decide needs the paths of the harvest (set by the service)" );
    ASSETCONVERTER::CClipHarvester::SDecision decision;
    decision.action = TextOf( args, "action" );
    decision.candidateId = TextOf( args, "candidateId" );
    decision.templateId = TextOf( args, "templateId" );
    decision.name = TextOf( args, "name" );
    decision.principal = TextOf( args, "principal" );
    if ( decision.principal.IsNULLOrEmpty() )
        decision.principal = request.machineCaller ? CORE::CString( "machine" ) : CORE::CString( "owner" );
    decision.source = args.GetAttributeValueOrChildValueByName( "source" ).AsInt32( -1, true );
    decision.mappingThreshold = args.GetAttributeValueOrChildValueByName( "mappingThreshold" ).AsFloat32( 0.8f, true );
    args.GetValuesOfChildByName( "tags", decision.tags );
    if ( decision.tags.empty() )
    {
        const CORE::CString text = TextOf( args, "tags" );
        if ( !text.IsNULLOrEmpty() )
            decision.tags = text.ParseElements( ',', false );
    }
    if ( decision.candidateId.IsNULLOrEmpty() )
        return Fail( result, ASSETSTORE::ASSETSTORE_STATUS_INVALID_ARGUMENT, "harvest_decide needs the candidateId" );

    MT::CScopeMutex lock( m_decideLock );
    ASSETCONVERTER::CClipHarvester::SDecisionResult outcome;
    CORE::CString problem;
    if ( !ASSETCONVERTER::CClipHarvester::Decide( decision, templatesPath, decisionsPath, clipsFolder, request.apply, outcome, problem ) )
        return Fail( result, ASSETSTORE::ASSETSTORE_STATUS_REFUSED, problem );
    outcome.Serialize( result.document );
    result.document.SetAttribute( "candidateId", decision.candidateId );
    result.document.SetAttribute( "action", decision.action );
    result.status = ASSETSTORE::ASSETSTORE_STATUS_OK;
    result.message = outcome.message;
    return result.status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
