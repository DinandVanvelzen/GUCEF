/*
 *  AssetStoreConverterHook_TestApp: Test application for the converter hook of the primary asset store (AssetStoreConverterHook)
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

#include <stdlib.h>
#include <string.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefASSETSTORE.h"
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#include "gucefASSETSTORE_CPackStorageLayout.h"
#include "AssetStoreConverterHook.h"
#include "AssetConverterLib_CCanonicalJson.h"

#ifndef TESTHOOKSUPPORT_H
#include "TestHookSupport.h"
#define TESTHOOKSUPPORT_H
#endif /* TESTHOOKSUPPORT_H ? */

#include "TestHookPackIndex.h"
#include "TestHookClipHarvest.h"

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETSTORE;
using namespace GUCEF::ASSETSTORECONVERTER;
using namespace HOOKTEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CString
Text( const CDataNode* node, const char* name )
{
    return GUCEF_NULL == node ? CString::Empty : node->GetAttributeValueOrChildValueByName( name ).AsString( CString::Empty, true );
}

UInt32
Count( const CDataNode* node, const char* name )
{
    return GUCEF_NULL == node ? 0 : node->GetAttributeValueOrChildValueByName( name ).AsUInt32( 0, true );
}

UInt32
ChildCount( const CDataNode* node, const char* name )
{
    const CDataNode* child = GUCEF_NULL == node ? GUCEF_NULL : node->FindChild( name );
    return GUCEF_NULL == child ? 0 : (UInt32) child->GetNrOfDirectChildNodes();
}

/** The element of the array 'name' of the node whose 'key' is 'value' */
const CDataNode*
FindIn( const CDataNode* node, const char* name, const char* key, const CString& value )
{
    const CDataNode* list = GUCEF_NULL == node ? GUCEF_NULL : node->FindChild( name );
    if ( GUCEF_NULL == list )
        return GUCEF_NULL;
    for ( CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
        if ( Text( *i, key ) == value )
            return *i;
    return GUCEF_NULL;
}

const CDataNode*
First( const CDataNode* node, const char* name )
{
    const CDataNode* list = GUCEF_NULL == node ? GUCEF_NULL : node->FindChild( name );
    return GUCEF_NULL == list || 0 == list->GetNrOfDirectChildNodes() ? GUCEF_NULL : *list->ConstBegin();
}

/** Starts the harvest and waits for the end of its job; the result of the job */
bool
RunHarvest( CLocalAssetStoreService& service, CAssetServiceDocument& result, UInt32 timeoutMs = 120000 )
{
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::HarvestClips;
    CAssetServiceResult started;
    if ( ASSETSTORE_STATUS_OK != service.StartPipelineJob( CString::Empty, request, started ) )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "TestHookClipHarvest: the harvest was not started: " << started.message );
        return false;
    }
    CAssetJobEntry job;
    bool ended = false;
    for ( UInt32 waited=0; waited<timeoutMs && !ended; waited+=10 )
    {
        ended = ASSETSTORE_STATUS_OK == service.GetJob( started.id, job ) && job.IsEnded();
        if ( !ended )
            PumpFor( 10 );
    }
    if ( !ended || ASSETSTORE_STATUS_OK != service.GetJobResult( started.id, CString::Empty, CString::Empty, 0, result ) )
        return false;
    if ( ASSETJOB_STATE_DONE != job.state )
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "TestHookClipHarvest: the harvest ended " << job.message );
    return ASSETJOB_STATE_DONE == job.state;
}

bool
Templates( CLocalAssetStoreService& service, CAssetServiceDocument& answer, bool forLearning = false, bool summary = false, const CString& templateId = CString::Empty )
{
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::HarvestTemplates;
    request.arguments.SetAttribute( "forLearning", forLearning );
    request.arguments.SetAttribute( "summary", summary );
    if ( !templateId.IsNULLOrEmpty() )
        request.arguments.SetAttribute( "templateId", templateId );
    return ASSETSTORE_STATUS_OK == service.RunPipelineQuery( request, answer );
}

CAssetPipelineRequest
Decision( const CString& action, const CString& candidateId, const CString& tags = CString::Empty )
{
    CAssetPipelineRequest request;
    request.operation = CAssetPipelineOperations::HarvestDecide;
    request.arguments.SetAttribute( "action", action );
    request.arguments.SetAttribute( "candidateId", candidateId );
    request.arguments.SetAttribute( "principal", "test" );
    if ( !tags.IsNULLOrEmpty() )
        request.arguments.SetAttribute( "tags", tags );
    return request;
}

/** The candidate of the first template with the name */
const CDataNode*
FindCandidate( const CAssetServiceDocument& answer, const CString& name )
{
    const CDataNode* templates = answer.document.FindChild( "templates" );
    if ( GUCEF_NULL == templates )
        return GUCEF_NULL;
    for ( CDataNode::const_iterator t = templates->ConstBegin(); t != templates->ConstEnd(); ++t )
    {
        const CDataNode* candidate = FindIn( *t, "candidates", "name", name );
        if ( GUCEF_NULL != candidate )
            return candidate;
    }
    return GUCEF_NULL;
}

/** Whether the bytes of the file hold the text */
bool
FileHoldsText( const CString& vfsPath, const CString& text )
{
    CDynamicBuffer content;
    if ( !ReadVfsFile( vfsPath, content ) )
        return false;
    const UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    const char* bytes = static_cast< const char* >( content.GetConstBufferPtr() );
    for ( UInt32 i=0; length > 0 && i+length<=content.GetDataSize(); ++i )
        if ( 0 == memcmp( bytes + i, text.C_String(), length ) )
            return true;
    return false;
}

CAssetStoreServiceConfig
MakeConfig( const CString& base, CPipelineConverterHook& hook )
{
    CAssetStoreServiceConfig config;
    config.implementationId = CAssetStoreServiceConfig::LocalImplementationId;
    config.primaryStore.locations.clear();
    CAssetStorageLocation main;
    main.locationId = "main";
    main.name = "Main";
    main.vfsRoot = base + "/main";
    config.primaryStore.locations.push_back( main );
    config.primaryStore.defaultLocationId = "main";
    config.primaryStore.database.backendName = "vfstables";
    config.primaryStore.database.database = base + "/catalogue/db";
    config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
    config.primaryStore.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
    config.loadDownloadQueue = false;
    config.startDownloads = false;
    config.licence.bypassStoreRestrictions = true;      // hand placed packs are the owner's
    config.converterHook = &hook;
    return config;
}

TAssetStoreStatus
Ingest( CLocalAssetStoreService& service, const CString& folder, CAssetIngestResult& result )
{
    CAssetIngestRequest request;
    request.sourceId = "disk";
    request.contentPath = folder;
    request.keep = "both";
    return service.GetPrimaryStore()->Ingest( request, result );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHookClipHarvestTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.ClipHarvest" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CString base = "hooktest/harvest";
    MountFreshDirectory( "harvest_root", base );
    const CString open = "{ \"name\": \"CC BY 4.0\" }";
    const CString learning = "{ \"name\": \"CC BY 4.0\", \"restrictions\": [ \"noMachineLearning\" ] }";
    // A and B ship the same run (an identical clip in two packs), C a walk of the same rig with other bone names, D a quadruped-free idle added later
    bool written = WriteSkinnedGltfPack( base + "/source/Hero_A", "Hero A", open, CString::Empty, "Run_Forward", 0.78539816f );
    written = WriteSkinnedGltfPack( base + "/source/Hero_B", "Hero B", learning, CString::Empty, "Run_Forward", 0.78539816f ) && written;
    // another pack: B has a file of its own, the model and its run are the same bytes as those of A
    written = WriteVfsFile( base + "/source/Hero_B/readme.txt", "Hero B, the same model in another pack" ) && written;
    written = WriteSkinnedGltfPack( base + "/source/Hero_C", "Hero C", open, "mixamorig:", "Walk", 0.35f ) && written;
    written = WriteSkinnedGltfPack( base + "/source/Hero_D", "Hero D", open, CString::Empty, "Idle", 0.05f ) && written;

    vfs.CreateDir( base + "/main" );
    vfs.CreateDir( base + "/catalogue" );
    CPipelineConverterHook hook;
    CLocalAssetStoreService service( MakeConfig( base, hook ) );
    const bool opened = written && ASSETSTORE_STATUS_OK == service.Open() && GUCEF_NULL != service.GetPrimaryStore();
    const CString templatesPath = CPackStorageLayout::GetRigTemplatesPath( base + "/main" );
    CString packA, packB, packC;
    CString runId, walkId;

    GUCEF_TESTFW_TESTCASE( "Clip harvest: the job harvest-clips over the pack indexes of converted skinned packs writes rig-templates.json beside them: one template, an identical clip of two packs is one candidate with both sources and licences" )
        try
        {
            ASSERT_TRUE( opened );
            CAssetIngestResult ingested;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == Ingest( service, base + "/source/Hero_A", ingested ) );
            packA = ingested.packId;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == Ingest( service, base + "/source/Hero_B", ingested ) );
            packB = ingested.packId;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == Ingest( service, base + "/source/Hero_C", ingested ) );
            packC = ingested.packId;

            // before a harvest the answer says there is none
            CAssetServiceDocument answer;
            ASSERT_TRUE( Templates( service, answer ) && !answer.document.GetAttributeValueOrChildValueByName( "harvested" ).AsBool( true, true ) );

            CAssetServiceDocument result;
            ASSERT_TRUE( RunHarvest( service, result ) );
            const CDataNode* counts = result.document.FindChild( "counts" );
            GUCEF_LOG( LOGLEVEL_NORMAL, "TestHookClipHarvest: " << Text( &result.document, "summary" ) );
            ASSERT_TRUE( 3 == Count( counts, "packs" ) && 3 == Count( counts, "packsRead" ) && 0 == Count( counts, "packsFailed" ) );
            ASSERT_TRUE( 3 == Count( counts, "clips" ) && 3 == Count( counts, "members" ) && 1 == Count( counts, "templates" ) && 2 == Count( counts, "candidates" ) );
            if ( 2 != Count( counts, "candidates" ) )
                throw 0;
            ASSERT_TRUE( vfs.FileExists( templatesPath ) && templatesPath == base + "/main/intermediate/rig-templates.json" );

            ASSERT_TRUE( Templates( service, answer ) && answer.document.GetAttributeValueOrChildValueByName( "harvested" ).AsBool( false, true ) );
            ASSERT_TRUE( 1 == ChildCount( &answer.document, "templates" ) );
            const CDataNode* entry = First( &answer.document, "templates" );
            ASSERT_TRUE( "humanoid" == Text( entry, "profile" ) && 3 == ChildCount( entry, "members" ) && 2 == ChildCount( entry, "candidates" ) );
            ASSERT_TRUE( GUCEF_NULL == answer.document.FindChild( "packs" ) );     // the cache of the harvest is not part of the answer
            const CDataNode* representative = entry->FindChild( "representative" );
            ASSERT_TRUE( GUCEF_NULL != representative && vfs.FileExists( Text( representative, "skeleton" ) ) && !Text( representative, "model" ).IsNULLOrEmpty() );

            const CDataNode* run = FindCandidate( answer, "Run_Forward" );
            const CDataNode* walk = FindCandidate( answer, "Walk" );
            ASSERT_TRUE( GUCEF_NULL != run && GUCEF_NULL != walk );
            if ( GUCEF_NULL == run || GUCEF_NULL == walk )
                throw 0;
            runId = Text( run, "id" );
            walkId = Text( walk, "id" );
            ASSERT_TRUE( 16 == runId.Length() && runId != walkId );
            ASSERT_TRUE( "pending" == Text( run, "state" ) && "humanoid/locomotion/run" == Text( run, "proposedTag" ) );
            ASSERT_TRUE( 2 == ChildCount( run, "sources" ) && 1 == ChildCount( walk, "sources" ) );
            const CDataNode* fromA = FindIn( run, "sources", "packId", packA );
            const CDataNode* fromB = FindIn( run, "sources", "packId", packB );
            ASSERT_TRUE( GUCEF_NULL != fromA && GUCEF_NULL != fromB );
            if ( GUCEF_NULL == fromA || GUCEF_NULL == fromB )
                throw 0;
            ASSERT_TRUE( "Hero A" == Text( fromA, "packTitle" ) && vfs.FileExists( Text( fromA, "clip" ) ) && Text( fromA, "clip" ).EndsWith( ".gucanim" ) );
            ASSERT_TRUE( !fromA->GetAttributeValueOrChildValueByName( "noMachineLearning" ).AsBool( true, true ) );
            ASSERT_TRUE( fromB->GetAttributeValueOrChildValueByName( "noMachineLearning" ).AsBool( false, true ) );
            ASSERT_TRUE( GUCEF_NULL != fromA->FindChild( "licence" ) && "CC BY 4.0" == Text( fromA->FindChild( "licence" ), "name" ) );
            ASSERT_TRUE( !run->GetAttributeValueOrChildValueByName( "noMachineLearning" ).AsBool( true, true ) );
            ASSERT_TRUE( run->GetAttributeValueOrChildValueByName( "duration" ).AsFloat32( 0.0f, true ) > 0.99f );

            // one template with its candidates; the summary without
            const CString templateId = Text( entry, "id" );
            ASSERT_TRUE( 17 == templateId.Length() && 't' == templateId[ 0 ] );
            ASSERT_TRUE( Templates( service, answer, false, true ) && 0 == ChildCount( First( &answer.document, "templates" ), "candidates" ) &&
                         2 == Count( First( &answer.document, "templates" ), "candidateCount" ) );
            ASSERT_TRUE( Templates( service, answer, false, false, templateId ) && 1 == ChildCount( &answer.document, "templates" ) );
            CAssetServiceDocument missing;
            ASSERT_FALSE( Templates( service, missing, false, false, "tnothere" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Clip harvest: a learning caller sees no source of a pack with noMachineLearning, a candidate only from such packs not at all" )
        try
        {
            ASSERT_TRUE( opened );
            CAssetServiceDocument answer;
            ASSERT_TRUE( Templates( service, answer, true ) );
            const CDataNode* run = FindCandidate( answer, "Run_Forward" );
            ASSERT_TRUE( GUCEF_NULL != run && 1 == ChildCount( run, "sources" ) && GUCEF_NULL != FindIn( run, "sources", "packId", packA ) );
            ASSERT_TRUE( GUCEF_NULL == FindIn( First( &answer.document, "templates" ), "members", "packId", packB ) );
            ASSERT_TRUE( 2 == ChildCount( First( &answer.document, "templates" ), "members" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Clip harvest: accept bakes the candidate into a role space clip of the library with its tags and licence, preview first; reject, tag and reset; nothing is accepted by itself" )
        try
        {
            ASSERT_TRUE( opened && !runId.IsNULLOrEmpty() );
            CAssetServiceDocument answer;
            // a preview writes nothing
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.RunPipelineQuery( Decision( "accept", runId ), answer ) );
            const CString clipPath = Text( &answer.document, "clip" );
            ASSERT_TRUE( "accepted" == Text( &answer.document, "state" ) && !answer.document.GetAttributeValueOrChildValueByName( "applied" ).AsBool( true, true ) );
            ASSERT_TRUE( clipPath == base + "/main/intermediate/clips/humanoid/locomotion/run/Run_Forward.gucanim" && !vfs.FileExists( clipPath ) );
            ASSERT_TRUE( Templates( service, answer ) && "pending" == Text( FindCandidate( answer, "Run_Forward" ), "state" ) );

            // the apply: a role space clip with the tag and the licence of its source
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.ApplyPipelineChange( CString::Empty, Decision( "accept", runId ), answer ) );
            ASSERT_TRUE( answer.document.GetAttributeValueOrChildValueByName( "applied" ).AsBool( false, true ) && clipPath == Text( &answer.document, "clip" ) );
            ASSERT_TRUE( vfs.FileExists( clipPath ) && FileHoldsText( clipPath, "humanoid/locomotion/run" ) && FileHoldsText( clipPath, "humanoid" ) );
            ASSERT_TRUE( "humanoid" == Text( &answer.document, "profile" ) );
            ASSERT_TRUE( vfs.FileExists( CPackStorageLayout::GetRigTemplateDecisionsPath( base + "/main" ) ) );
            ASSERT_TRUE( Templates( service, answer ) );
            const CDataNode* run = FindCandidate( answer, "Run_Forward" );
            ASSERT_TRUE( "accepted" == Text( run, "state" ) && clipPath == Text( run, "clip" ) && 1 == Count( First( &answer.document, "templates" ), "accepted" ) );
            // a second accept is refused; a reject or a tag of an accepted candidate too
            ASSERT_FALSE( ASSETSTORE_STATUS_OK == service.ApplyPipelineChange( CString::Empty, Decision( "accept", runId ), answer ) );
            ASSERT_FALSE( ASSETSTORE_STATUS_OK == service.ApplyPipelineChange( CString::Empty, Decision( "reject", runId ), answer ) );
            ASSERT_FALSE( ASSETSTORE_STATUS_OK == service.ApplyPipelineChange( CString::Empty, Decision( "bogus", runId ), answer ) );
            ASSERT_FALSE( ASSETSTORE_STATUS_OK == service.ApplyPipelineChange( CString::Empty, Decision( "accept", "0000000000000000" ), answer ) );

            // reject and tag the walk
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.ApplyPipelineChange( CString::Empty, Decision( "reject", walkId ), answer ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.ApplyPipelineChange( CString::Empty, Decision( "tag", walkId, "humanoid/locomotion/walk,humanoid/gait/slow" ), answer ) );
            ASSERT_TRUE( Templates( service, answer ) );
            const CDataNode* walk = FindCandidate( answer, "Walk" );
            CString::StringVector tags;
            if ( GUCEF_NULL == walk )
                throw 0;
            walk->GetValuesOfChildByName( "tags", tags );
            ASSERT_TRUE( "rejected" == Text( walk, "state" ) && 2 == tags.size() && "humanoid/gait/slow" == tags[ 1 ] );

            // reset of the accepted run takes its library clip away
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.ApplyPipelineChange( CString::Empty, Decision( "reset", runId ), answer ) );
            ASSERT_TRUE( !vfs.FileExists( clipPath ) );
            ASSERT_TRUE( Templates( service, answer ) && "pending" == Text( FindCandidate( answer, "Run_Forward" ), "state" ) );
            // and accept again from a chosen source with own tags
            CAssetPipelineRequest again = Decision( "accept", runId, "humanoid/locomotion/sprint" );
            again.arguments.SetAttribute( "source", (Int32) 1 );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.ApplyPipelineChange( CString::Empty, again, answer ) );
            ASSERT_TRUE( Text( &answer.document, "clip" ) == base + "/main/intermediate/clips/humanoid/locomotion/sprint/Run_Forward.gucanim" );
            ASSERT_TRUE( FileHoldsText( Text( &answer.document, "clip" ), "humanoid/locomotion/sprint" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Clip harvest: a second harvest reads only a new pack and keeps the decisions; a harvest without converter support is refused" )
        try
        {
            ASSERT_TRUE( opened );
            CAssetServiceDocument result;
            ASSERT_TRUE( RunHarvest( service, result ) );
            const CDataNode* counts = result.document.FindChild( "counts" );
            ASSERT_TRUE( 0 == Count( counts, "packsRead" ) && 3 == Count( counts, "packsReused" ) && 2 == Count( counts, "candidates" ) );

            CAssetIngestResult ingested;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == Ingest( service, base + "/source/Hero_D", ingested ) );
            ASSERT_TRUE( RunHarvest( service, result ) );
            counts = result.document.FindChild( "counts" );
            ASSERT_TRUE( 1 == Count( counts, "packsRead" ) && 3 == Count( counts, "packsReused" ) && 3 == Count( counts, "candidates" ) && 1 == Count( counts, "templates" ) );
            CAssetServiceDocument answer;
            ASSERT_TRUE( Templates( service, answer ) );
            ASSERT_TRUE( "rejected" == Text( FindCandidate( answer, "Walk" ), "state" ) && "accepted" == Text( FindCandidate( answer, "Run_Forward" ), "state" ) );
            ASSERT_TRUE( "pending" == Text( FindCandidate( answer, "Idle" ), "state" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Clip harvest: a clip the converter left in skeleton space (no rig mapping it trusts) is accepted only with a mapping: refused at the default threshold, baked to role space when the owner lowers it" )
        try
        {
            ASSERT_TRUE( opened );
            ASSERT_TRUE( WriteSkinnedGltfPack( base + "/source/Creature", "Creature", open, "*", "Wave", 0.6f ) );
            CAssetIngestResult ingested;
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == Ingest( service, base + "/source/Creature", ingested ) );
            CAssetServiceDocument result;
            ASSERT_TRUE( RunHarvest( service, result ) );
            CAssetServiceDocument answer;
            ASSERT_TRUE( Templates( service, answer ) );
            const CDataNode* wave = FindCandidate( answer, "Wave" );
            if ( GUCEF_NULL == wave )
                throw 0;
            const CString waveId = Text( wave, "id" );
            const CDataNode* source = First( wave, "sources" );
            GUCEF_LOG( LOGLEVEL_NORMAL, "TestHookClipHarvest: Wave: space " << Text( source, "space" ) << " templates " << ChildCount( &answer.document, "templates" ) );
            ASSERT_TRUE( "skeleton" == Text( source, "space" ) );
            CAssetServiceDocument decided;
            const TAssetStoreStatus strict = service.ApplyPipelineChange( CString::Empty, Decision( "accept", waveId, "custom/emote/wave" ), decided );
            GUCEF_LOG( LOGLEVEL_NORMAL, "TestHookClipHarvest: Wave accept at the default threshold: " << AssetStoreStatusToString( strict ) << " " << decided.message );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK != strict && decided.message.HasSubstr( "mapping" ) >= 0 );
            CAssetPipelineRequest lowered = Decision( "accept", waveId, "humanoid/emote/wave" );
            lowered.arguments.SetAttribute( "mappingThreshold", 0.0f );
            const TAssetStoreStatus loose = service.ApplyPipelineChange( CString::Empty, lowered, decided );
            GUCEF_LOG( LOGLEVEL_NORMAL, "TestHookClipHarvest: Wave accept at threshold 0: " << AssetStoreStatusToString( loose ) << " " << decided.message );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == loose && vfs.FileExists( Text( &decided.document, "clip" ) ) );
            ASSERT_TRUE( decided.message.HasSubstr( "baked to role space" ) >= 0 && FileHoldsText( Text( &decided.document, "clip" ), "humanoid/emote/wave" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    service.Close();
    UnmountDirectory( "harvest_root" );
}

/*-------------------------------------------------------------------------*/

void
PerformHookClipHarvestRealDataTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.ClipHarvestRealData" );

    const CString originals = CORE::GetEnv( "GUCEF_TEST_HARVEST_ORIGINALS" );
    if ( originals.IsNULLOrEmpty() )
    {
        GUCEF_TESTFW_TESTCASE( "Real data: the clip harvest of the animated originals in GUCEF_TEST_HARVEST_ORIGINALS" )
            GUCEF_TESTFW_SKIP( "GUCEF_TEST_HARVEST_ORIGINALS is not set" );
        GUCEF_TESTFW_TESTCASE_END;
        return;
    }

    GUCEF_TESTFW_TESTCASE( "Real data: the animated originals in GUCEF_TEST_HARVEST_ORIGINALS are ingested into a scratch store, converted and harvested; the templates go to harvest_realdata_report.txt" )
        try
        {
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            const CString base = "hooktest/harvest_realdata";
            MountFreshDirectory( "harvest_realdata_root", base );
            // the originals are mounted read only: they are copied by the ingest, never changed
            ASSERT_TRUE( vfs.AddRoot( originals, "harvest_realdata_originals", false, false, "harvestoriginals" ) );
            CString::StringVector folders;
            vfs.GetDirList( folders, "harvestoriginals", false, false, CString::Empty );
            ASSERT_TRUE( !folders.empty() );

            vfs.CreateDir( base + "/main" );
            vfs.CreateDir( base + "/catalogue" );
            CPipelineConverterHook hook;
            CLocalAssetStoreService service( MakeConfig( base, hook ) );
            ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.Open() );
            CString report = "Clip harvest of " + originals + "\n";
            for ( size_t f=0; f<folders.size(); ++f )
            {
                CAssetIngestResult ingested;
                const TAssetStoreStatus status = Ingest( service, "harvestoriginals/" + folders[ f ], ingested );
                report += "pack " + folders[ f ] + ": " + AssetStoreStatusToString( status ) + " " + ingested.packId + "\n";
            }
            CAssetServiceDocument result;
            ASSERT_TRUE( RunHarvest( service, result, 4 * 3600 * 1000 ) );
            report += Text( &result.document, "summary" ) + "\n";
            CString::StringVector problems;
            result.document.GetValuesOfChildByName( "problems", problems );
            for ( size_t p=0; p<problems.size(); ++p )
                report += "problem: " + problems[ p ] + "\n";
            CAssetServiceDocument answer;
            ASSERT_TRUE( Templates( service, answer ) );
            const CDataNode* templates = answer.document.FindChild( "templates" );
            if ( GUCEF_NULL == templates )
                throw 0;
            for ( CDataNode::const_iterator t = templates->ConstBegin(); t != templates->ConstEnd(); ++t )
            {
                const CDataNode* representative = (*t)->FindChild( "representative" );
                report += "\ntemplate " + Text( *t, "id" ) + " profile " + Text( *t, "profile" ) + " fit " + Text( *t, "profileFit" ) + " bones " + Text( *t, "bones" ) +
                          " members " + CORE::ToString( ChildCount( *t, "members" ) ) + " candidates " + Text( *t, "candidateCount" ) +
                          " representative " + Text( representative, "packTitle" ) + " " + Text( representative, "resource" ) + "\n";
                const CDataNode* candidates = (*t)->FindChild( "candidates" );
                if ( GUCEF_NULL == candidates )
                    continue;
                for ( CDataNode::const_iterator c = candidates->ConstBegin(); c != candidates->ConstEnd(); ++c )
                    report += "  " + Text( *c, "name" ) + "  " + Text( *c, "duration" ) + " s  loop " + Text( *c, "loop" ) + "  root " + Text( *c, "rootMotion" ) +
                              "  tag " + Text( *c, "proposedTag" ) + "  sources " + CORE::ToString( ChildCount( *c, "sources" ) ) + "\n";
            }
            CString reportPath = CORE::RelativePath( "$CURWORKDIR$" );
            CORE::AppendToPath( reportPath, "harvest_realdata_report.txt" );
            CORE::CDynamicBuffer bytes;
            bytes.CopyFrom( report.ByteSize() - 1, report.C_String() );
            ASSERT_TRUE( bytes.WriteContentToFile( reportPath, 0, true ) );
            GUCEF_LOG( LOGLEVEL_IMPORTANT, "TestHookClipHarvest: the report of the real data harvest is " << reportPath );
            service.Close();
            vfs.UnmountArchiveByName( "harvest_realdata_originals" );
            UnmountDirectory( "harvest_realdata_root" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
