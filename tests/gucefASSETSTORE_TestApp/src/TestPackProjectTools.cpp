/*
 *  gucefASSETSTORE_TestApp: Tests of the tools, resources and prompt of the pack projects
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#include "gucefASSETSTORE_CAssetPackProjectOperations.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTPROMPT_H
#include "gucefASSETSTORE_CAssetPackProjectPrompt.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTPROMPT_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTPROMPT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCATALOGUE_H
#include "gucefASSETSTORE_CAssetToolCatalogue.h"
#define GUCEF_ASSETSTORE_CASSETTOOLCATALOGUE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLCATALOGUE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSET_H
#include "gucefASSETSTORE_CAssetToolSet.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSET_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSET_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLURIS_H
#include "gucefASSETSTORE_CAssetToolUris.h"
#define GUCEF_ASSETSTORE_CASSETTOOLURIS_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLURIS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */

#ifndef TESTASSETPROMPTRECIPE_H
#include "TestAssetPromptRecipe.h"
#define TESTASSETPROMPTRECIPE_H
#endif /* TESTASSETPROMPTRECIPE_H ? */

#ifndef TESTTOOLSFAKESERVICE_H
#include "TestToolsFakeService.h"
#define TESTTOOLSFAKESERVICE_H
#endif /* TESTTOOLSFAKESERVICE_H ? */

#ifndef TESTTOOLSFIXTURE_H
#include "TestToolsFixture.h"
#define TESTTOOLSFIXTURE_H
#endif /* TESTTOOLSFIXTURE_H ? */

#include "TestPackProjectTools.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETSTORE;
using namespace ASSETSTORETEST;

namespace {

typedef CAssetPackProjectOperations Op;

/** A PNG of one pixel */
const char* const SmallPng = "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNk+M9QDwADhgGAWjR9awAAAABJRU5ErkJggg==";

/*-------------------------------------------------------------------------*/

CDataNode
Json( const CString& text )
{GUCEF_TRACE;

    CDataNode node;
    COM::CJsonRpcEndpoint::ParseJsonText( text, node );
    return node;
}

/*-------------------------------------------------------------------------*/

TAssetStoreServicePtr
MakeFake( CToolsFakeService*& fake )
{GUCEF_TRACE;

    fake = GUCEF_NEW CToolsFakeService();
    return TAssetStoreServicePtr( CTSharedPtr< CIAssetStoreService, MT::CMutex >( fake ) );
}

/*-------------------------------------------------------------------------*/

CAssetToolSetSettings
MakeSettings( const CString& name )
{GUCEF_TRACE;

    CAssetToolSetSettings settings;
    settings.name = name;
    settings.confirmWrites = CAssetToolSetSettings::ConfirmNever;
    settings.jobPollIntervalMs = 10;
    settings.defaultWaitMs = 0;
    return settings;
}

/*-------------------------------------------------------------------------*/

/** The message of the error of a tool */
CString
ErrorText( const CDataNode& response )
{GUCEF_TRACE;

    CString text;
    COM::CJsonRpcEndpoint::ToJsonText( response, text );
    return text;
}

/*-------------------------------------------------------------------------*/

const CDataNode*
FindTool( const CDataNode& list, const CString& name )
{GUCEF_TRACE;

    for ( CDataNode::const_iterator t = list.ConstBegin(); t != list.ConstEnd(); ++t )
        if ( CToolsFixture::Attr( *t, "name" ) == name )
            return *t;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
TakesArgument( const CDataNode* tool, const char* argument )
{GUCEF_TRACE;

    const CDataNode* schema = GUCEF_NULL != tool ? tool->FindChild( "inputSchema" ) : GUCEF_NULL;
    const CDataNode* properties = GUCEF_NULL != schema ? schema->FindChild( "properties" ) : GUCEF_NULL;
    return GUCEF_NULL != properties && GUCEF_NULL != properties->FindChild( argument );
}

/*-------------------------------------------------------------------------*/

} /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackProjectToolTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefASSETSTORE.PackProjectTools" );

    GUCEF_TESTFW_TESTCASE( "Every operation is a tool, after all others and in their order; reads take no file to write, changes and jobs take a request key; a closed group hides and refuses its tools" )
        try
        {
            CToolsFakeService* fake = GUCEF_NULL;
            CToolsFixture fixture( MakeFake( fake ), MakeSettings( "pptlist" ) );
            ASSERT_TRUE( fixture.ok );
            CString::StringVector operations;
            Op::GetNames( operations );
            CString::StringVector catalogued;
            CAssetToolSet::GetToolNames( catalogued );
            ASSERT_TRUE( 24 == operations.size() && catalogued.size() > operations.size() );
            for ( size_t o=0; o<operations.size(); ++o )
                ASSERT_TRUE( catalogued[ catalogued.size() - operations.size() + o ] == operations[ o ] );

            // the default exposure: the reads only
            CString::StringVector names;
            CDataNode list;
            CDataNode response;
            ASSERT_TRUE( fixture.ListTools( names, &list ) );
            for ( size_t o=0; o<operations.size(); ++o )
                ASSERT_TRUE( ( GUCEF_NULL != FindTool( list, operations[ o ] ) ) == ( !Op::IsWrite( operations[ o ] ) && !Op::IsJob( operations[ o ] ) ) );
            ASSERT_TRUE( fixture.Call( Op::ItemsEdit, "{\"project\":\"work:a.json\",\"operations\":[]}", response ) );
            ASSERT_TRUE( CToolsFixture::IsToolError( response ) || 0 != CToolsFixture::ProtocolError( response ) );
            ASSERT_TRUE( fixture.Call( Op::Build, "{\"project\":\"work:a.json\"}", response ) );
            ASSERT_TRUE( CToolsFixture::IsToolError( response ) || 0 != CToolsFixture::ProtocolError( response ) );
            ASSERT_TRUE( 0 == fake->CountPipelineCalls( Op::ItemsEdit ) && 0 == fake->CountChangeCalls( Op::ItemsEdit ) && 0 == fake->GetStartedJobCount() );

            fixture.EnableAll();
            ASSERT_TRUE( fixture.ListTools( names, &list ) );
            for ( size_t o=0; o<operations.size(); ++o )
            {
                const CDataNode* tool = FindTool( list, operations[ o ] );
                ASSERT_TRUE( GUCEF_NULL != tool );
                const bool isRead = !Op::IsWrite( operations[ o ] ) && !Op::IsJob( operations[ o ] );
                const CDataNode* annotations = tool->FindChild( "annotations" );
                ASSERT_TRUE( GUCEF_NULL != annotations && isRead == ( "true" == CToolsFixture::Attr( annotations, "readOnlyHint" ) ) );
                ASSERT_TRUE( isRead != TakesArgument( tool, "requestKey" ) );
                ASSERT_TRUE( Op::IsJob( operations[ o ] ) == TakesArgument( tool, "waitMs" ) );
            }
            ASSERT_FALSE( TakesArgument( FindTool( list, Op::CsvExport ), "file" ) );
            ASSERT_FALSE( TakesArgument( FindTool( list, Op::Flow ), "picture" ) );
            ASSERT_TRUE( TakesArgument( FindTool( list, Op::Flow ), "withPicture" ) );
            ASSERT_TRUE( TakesArgument( FindTool( list, Op::CsvImport ), "file" ) );
            // an argument the tool does not have is refused before the service sees it
            ASSERT_TRUE( fixture.Call( Op::CsvExport, "{\"project\":\"work:a.json\",\"file\":\"work:b.csv\"}", response ) );
            ASSERT_TRUE( CToolsFixture::IsToolError( response ) || 0 != CToolsFixture::ProtocolError( response ) );
            ASSERT_TRUE( 0 == fake->CountPipelineCalls( Op::CsvExport ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A change is a preview without apply, needs the revision of it with apply, and goes to the service as a change once; the list of saved assets is no change" )
        try
        {
            CToolsFakeService* fake = GUCEF_NULL;
            TAssetStoreServicePtr service = MakeFake( fake );
            fake->SetPipelineAnswer( Op::ItemsEdit, ASSETSTORE_STATUS_OK, Json( "{\"project\":\"work:a.json\",\"revision\":\"r1\",\"applied\":false,\"changes\":[{\"itemId\":\"crate\"}]}" ) );
            fake->SetChangeAnswer( Op::ItemsEdit, ASSETSTORE_STATUS_OK, Json( "{\"project\":\"work:a.json\",\"revision\":\"r2\",\"applied\":true}" ) );
            fake->SetPipelineAnswer( Op::Saved, ASSETSTORE_STATUS_OK, Json( "{\"project\":\"work:a.json\",\"revision\":\"r1\"}" ) );
            fake->SetPipelineAnswer( Op::Items, ASSETSTORE_STATUS_OK, Json( "{\"items\":[{\"id\":\"crate\"}]}" ) );
            CToolsFixture fixture( service, MakeSettings( "pptwrite" ) );
            ASSERT_TRUE( fixture.ok );
            fixture.EnableAll();
            CDataNode response;
            ASSERT_TRUE( fixture.Call( Op::Items, "{\"project\":\"work:a.json\"}", response ) && 0 == CToolsFixture::ProtocolError( response ) );       // the last page has no cursor
            ASSERT_TRUE( 1 == CToolsFixture::CountItems( response ) );
            const CString edit = "\"project\":\"work:a.json\",\"operations\":[{\"action\":\"remove\",\"id\":\"crate\"}]";
            ASSERT_TRUE( fixture.Call( Op::ItemsEdit, "{" + edit + "}", response ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( "false" == CToolsFixture::StructuredAttr( response, "written" ) && "r1" == CToolsFixture::StructuredAttr( response, "revision" ) );
            ASSERT_TRUE( 0 <= CToolsFixture::StructuredAttr( response, "hint" ).HasSubstr( "revision" ) );
            ASSERT_TRUE( 1 == fake->CountPipelineCalls( Op::ItemsEdit ) && 0 == fake->CountChangeCalls( Op::ItemsEdit ) );

            ASSERT_TRUE( fixture.Call( Op::ItemsEdit, "{" + edit + ",\"apply\":true}", response ) );
            ASSERT_TRUE( CToolsFixture::IsToolError( response ) && "invalid-arguments" == CToolsFixture::ErrorCode( response ) && 0 == fake->CountChangeCalls( Op::ItemsEdit ) );

            const CString apply = "{" + edit + ",\"apply\":true,\"revision\":\"r1\",\"requestKey\":\"once\"}";
            ASSERT_TRUE( fixture.Call( Op::ItemsEdit, apply, response ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( "r2" == CToolsFixture::StructuredAttr( response, "revision" ) && 1 == fake->CountChangeCalls( Op::ItemsEdit ) );
            CAssetPipelineRequest request;
            ASSERT_TRUE( fake->GetLastPipelineRequest( "apply:" + Op::ItemsEdit, request ) && request.apply );
            ASSERT_TRUE( "r1" == request.arguments.GetAttributeValue( "revision" ).AsString() );
            // the same key again gives the outcome and changes nothing
            ASSERT_TRUE( fixture.Call( Op::ItemsEdit, apply, response ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( "r2" == CToolsFixture::StructuredAttr( response, "revision" ) && 1 == fake->CountChangeCalls( Op::ItemsEdit ) );

            ASSERT_TRUE( fixture.Call( Op::Saved, "{\"project\":\"work:a.json\",\"apply\":true}", response ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( 0 == fake->CountChangeCalls( Op::Saved ) && "<none>" == CToolsFixture::StructuredAttr( response, "written" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "An error of an operation names its first problems, once each" )
        try
        {
            CToolsFakeService* fake = GUCEF_NULL;
            TAssetStoreServicePtr service = MakeFake( fake );
            fake->SetPipelineAnswer( Op::Plan, ASSETSTORE_STATUS_FAILED,
                                     Json( "{\"errorCode\":\"invalid-arguments\",\"problems\":[{\"severity\":\"error\",\"code\":\"missing-original\",\"itemId\":\"crate\",\"text\":\"The original is gone\"},"
                                           "{\"severity\":\"warning\",\"code\":\"budget\",\"text\":\"Nearly full\"},{\"severity\":\"error\",\"code\":\"x\",\"text\":\"Not planned\"}]}" ), "Not planned" );
            CToolsFixture fixture( service, MakeSettings( "ppterror" ) );
            ASSERT_TRUE( fixture.ok );
            CDataNode response;
            ASSERT_TRUE( fixture.Call( Op::Plan, "{\"project\":\"work:a.json\"}", response ) && CToolsFixture::IsToolError( response ) );
            const CString text = ErrorText( response );
            ASSERT_TRUE( "invalid-arguments" == CToolsFixture::ErrorCode( response ) );
            ASSERT_TRUE( 0 <= text.HasSubstr( "missing-original (crate): The original is gone" ) && 0 > text.HasSubstr( "Nearly full" ) && 0 > text.HasSubstr( "x: Not planned" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The picture of a workflow is an image of the answer and not a text; one that is no picture is refused" )
        try
        {
            CToolsFakeService* fake = GUCEF_NULL;
            TAssetStoreServicePtr service = MakeFake( fake );
            fake->SetPipelineAnswer( Op::Flow, ASSETSTORE_STATUS_OK, Json( CString( "{\"project\":\"work:a.json\",\"pictureData\":\"" ) + SmallPng + "\"}" ) );
            CToolsFixture fixture( service, MakeSettings( "pptflow" ) );
            ASSERT_TRUE( fixture.ok );
            CDataNode response;
            const CString arguments = "{\"project\":\"work:a.json\",\"item\":\"crate\",\"withPicture\":true}";
            ASSERT_TRUE( fixture.Call( Op::Flow, arguments, response ) && !CToolsFixture::IsToolError( response ) );
            ASSERT_TRUE( 1 == CToolsFixture::CountContent( response, "image" ) && "<none>" == CToolsFixture::StructuredAttr( response, "pictureData" ) );
            ASSERT_TRUE( 0 <= ErrorText( response ).HasSubstr( SmallPng ) );
            fake->SetPipelineAnswer( Op::Flow, ASSETSTORE_STATUS_OK, Json( "{\"project\":\"work:a.json\",\"pictureData\":\"%%%\"}" ) );
            ASSERT_TRUE( fixture.Call( Op::Flow, arguments, response ) && CToolsFixture::IsToolError( response ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Resources: a project and a build record are read by their addresses, with the names in them decoded; another address of that kind is not" )
        try
        {
            CToolsFakeService* fake = GUCEF_NULL;
            TAssetStoreServicePtr service = MakeFake( fake );
            fake->SetPipelineAnswer( Op::Get, ASSETSTORE_STATUS_OK, Json( "{\"project\":\"work:sub/a b.json\",\"revision\":\"r1\"}" ) );
            fake->SetPipelineAnswer( Op::Records, ASSETSTORE_STATUS_OK, Json( "{\"project\":\"work:sub/a b.json\",\"record\":{\"buildId\":\"b7\"}}" ) );
            CToolsFixture fixture( service, MakeSettings( "pptres" ) );
            ASSERT_TRUE( fixture.ok );
            CDataNode response;
            ASSERT_TRUE( fixture.Request( "resources/templates/list", CString::Empty, response ) );
            ASSERT_TRUE( 0 <= ErrorText( response ).HasSubstr( "assettools://packprojects/{+project}/records/{+record}" ) );
            ASSERT_TRUE( fixture.Request( "resources/read", "\"uri\":\"" + CAssetToolUris::ForPackProject( "work:sub/a b.json" ) + "\"", response ) );
            CAssetPipelineRequest request;
            ASSERT_TRUE( 0 == CToolsFixture::ProtocolError( response ) && 0 <= ErrorText( response ).HasSubstr( "r1" ) );
            ASSERT_TRUE( fake->GetLastPipelineRequest( Op::Get, request ) && "work:sub/a b.json" == request.arguments.GetAttributeValue( "project" ).AsString() );
            ASSERT_TRUE( fixture.Request( "resources/read", "\"uri\":\"" + CAssetToolUris::ForPackProject( "work:sub/a b.json", "work:sub/build/base.guppack.build.json" ) + "\"", response ) );
            ASSERT_TRUE( 0 == CToolsFixture::ProtocolError( response ) && 0 <= ErrorText( response ).HasSubstr( "b7" ) && 0 > ErrorText( response ).HasSubstr( "sub/a b.json\\\"" ) );
            ASSERT_TRUE( fake->GetLastPipelineRequest( Op::Records, request ) && "work:sub/build/base.guppack.build.json" == request.arguments.GetAttributeValue( "record" ).AsString() );
            ASSERT_TRUE( fixture.Request( "resources/read", "\"uri\":\"assettools://packprojects/other/b\"", response ) && 0 != CToolsFixture::ProtocolError( response ) );
            ASSERT_TRUE( 1 == fake->CountPipelineCalls( Op::Get ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Prompt: the calls of the recipe are tools the profile has with arguments they take; steps without a tool are left out; a name that could leave its place in a call is refused" )
        try
        {
            CToolsFakeService* fake = GUCEF_NULL;
            CToolsFixture fixture( MakeFake( fake ), MakeSettings( "pptprompt" ) );
            ASSERT_TRUE( fixture.ok );
            const CString name = "\"name\":\"" + CAssetPackProjectPrompt::PromptName + "\",\"arguments\":";
            const CString get = name + "{\"project\":\"work:a.json\",\"target\":\"desktop/modern\"}";
            CDataNode response;
            CString recipe, data;
            ASSETPROMPTTEST::TCallVector calls;

            // nothing can be linked while the group of the edits is closed
            ASSERT_TRUE( fixture.Request( "prompts/get", get, response ) && 0 != CToolsFixture::ProtocolError( response ) );

            CString::StringSet members;
            const char* const memberNames[] = { "problemCount", "nextCursor", "contentExposure", "storeAssetId", "jobId" };
            for ( UInt32 m=0; m<sizeof( memberNames ) / sizeof( memberNames[ 0 ] ); ++m )
                members.insert( memberNames[ m ] );
            const char* const profiles[] = { "product", "workflow", "full" };
            for ( UInt32 p=0; p<3; ++p )
            {
                fixture.EnableAll();
                CAssetToolsExposure exposure = fixture.toolSet->GetContext().GetExposure();
                exposure.m_profile = profiles[ p ];
                fixture.SetExposure( exposure );
                ASSERT_TRUE( fixture.Request( "tools/list", CString::Empty, response ) );
                ASSETPROMPTTEST::TSchemaMap tools;
                ASSERT_TRUE( ASSETPROMPTTEST::ReadToolList( response, tools ) );
                ASSERT_TRUE( fixture.Request( "prompts/get", get, response ) && ASSETPROMPTTEST::ReadPrompt( response, recipe, data ) );
                ASSETPROMPTTEST::ParseCalls( recipe, calls );
                ASSERT_TRUE( "packproject_items packproject_suggest_sources store_search store_asset render_sheet packproject_items_edit packproject_items_edit "
                             "packproject_plan packproject_build job_status" == ASSETPROMPTTEST::ToolOrder( calls ) );
                CString problem;
                if ( !ASSETPROMPTTEST::CheckRecipe( recipe, tools, members, CString::StringMap(), problem ) )
                {
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "PackProjectTools: profile " << profiles[ p ] << ": " << problem );
                    ASSERT_TRUE( false );
                }
                // the placeholders of the edits filled in fit the schema too
                CString::StringMap samples;
                samples[ "<id of the item>" ] = "crate";
                samples[ "<link.original.mount>" ] = "store";
                samples[ "<link.picked.path>" ] = "original/a/b.fbx";
                samples[ "<revision of the preview>" ] = "r1";
                for ( size_t c=0; c<calls.size(); ++c )
                    if ( Op::ItemsEdit == calls[ c ].tool )
                        ASSERT_TRUE( ASSETPROMPTTEST::MatchesSchema( tools, calls[ c ].tool, ASSETPROMPTTEST::Fill( calls[ c ].arguments, samples ), problem ) );
            }
            CAssetToolsExposure exposure = fixture.toolSet->GetContext().GetExposure();
            exposure.m_convertEnabled = false;
            exposure.m_deniedTools.push_back( "render_sheet" );
            fixture.SetExposure( exposure );
            ASSERT_TRUE( fixture.Request( "prompts/get", get, response ) && ASSETPROMPTTEST::ReadPrompt( response, recipe, data ) );
            ASSERT_TRUE( 0 > recipe.HasSubstr( Op::Build ) && 0 > recipe.HasSubstr( "render_sheet" ) );

            const char* const refused[] = { "{}", "{\"project\":\"\"}", "{\"project\":\"a\\\"}\"}", "{\"project\":\"a\",\"target\":\"x\\\"]\"}", "{\"project\":\"a`b\"}" };
            for ( UInt32 r=0; r<sizeof( refused ) / sizeof( refused[ 0 ] ); ++r )
                ASSERT_TRUE( fixture.Request( "prompts/get", name + refused[ r ], response ) && -32602 == CToolsFixture::ProtocolError( response ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A build is a job of the job tools; its summary counts a long list of steps and job_result gives the list" )
        try
        {
            CToolsFakeService* fake = GUCEF_NULL;
            TAssetStoreServicePtr service = MakeFake( fake );
            CString document = "{\"project\":\"work:a.json\",\"built\":true,\"steps\":[";
            for ( UInt32 s=0; s<60; ++s )
                document += CString( s > 0 ? "," : "" ) + "{\"id\":\"step-" + ToString( s ) + "\"}";
            fake->SetJobScript( 2, ASSETJOB_STATE_DONE, Json( document + "]}" ), false );
            CToolsFixture fixture( service, MakeSettings( "pptbuild" ) );
            ASSERT_TRUE( fixture.ok );
            fixture.EnableAll();
            CDataNode response;
            ASSERT_TRUE( fixture.Call( Op::Build, "{\"project\":\"work:a.json\",\"requestKey\":\"b\"}", response ) && !CToolsFixture::IsToolError( response ) );
            const CString jobId = CToolsFixture::StructuredAttr( response, "jobId" );
            ASSERT_TRUE( !jobId.IsNULLOrEmpty() && fixture.WaitForJobState( jobId, "completed" ) );
            ASSERT_TRUE( 1 == fake->GetStartedJobCount() );
            ASSERT_TRUE( fixture.Call( "job_result", "{\"jobId\":\"" + jobId + "\"}", response ) && !CToolsFixture::IsToolError( response ) );
            const CString text = ErrorText( response );
            ASSERT_TRUE( 0 <= text.HasSubstr( "stepCount" ) && 0 > text.HasSubstr( "step-59" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
