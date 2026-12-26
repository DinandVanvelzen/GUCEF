/*
 *  AssetConverterLib_TestApp: Tests of the operations on pack projects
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

#ifndef GUCEF_CORE_CJSONSCHEMAVALIDATOR_H
#include "gucefCORE_CJsonSchemaValidator.h"
#define GUCEF_CORE_CJSONSCHEMAVALIDATOR_H
#endif /* GUCEF_CORE_CJSONSCHEMAVALIDATOR_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H
#include "TestPackProjectOperations.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTPACKPROJECTOPERATIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/** A step that the test cannot go on without */
#define REQUIRE( expr ) \
    do { \
        if ( !( expr ) ) \
        { \
            ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #expr, __FILE__, __LINE__ ); \
            throw 1; \
        } \
    } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------*/

static const char* const ProjectFileName = "example.packproject.json";

/*-------------------------------------------------------------------------*/

CPackOperationBench::CPackOperationBench( void )
    : rig()
    , host()
    , keySource( GUCEF_NEW CPackBuildFileKeySource() )
    , result()
    , allResults()
    , mayWrite( true )
{GUCEF_TRACE;

    host.SetKeySource( TIPackBuildKeySourcePtr( keySource ) );
}

/*-------------------------------------------------------------------------*/

CPackOperationBench::~CPackOperationBench()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackOperationBench::SetUp( const CORE::CString& name )
{GUCEF_TRACE;

    if ( !rig.SetUp( name ) )
        return false;
    CORE::CString::StringVector ids;
    rig.profiles.GetIds( ids, true );
    CORE::CDataNode overrides;
    if ( !CCanonicalJson::Parse( "{\"engine\":\"stubcook\"}", overrides ) )
        return false;
    for ( size_t v=0; v<rig.project.GetTargets()[ 0 ].GetVariants().size(); ++v )
        rig.project.GetTargets()[ 0 ].GetVariants()[ v ].SetOverrides( overrides );
    static const char* const profiles[] = { "example-desktop-low-2026", "example-desktop-2026" };
    for ( size_t p=0; p<sizeof( profiles )/sizeof( profiles[ 0 ] ); ++p )
    {
        const CORE::CString file = CORE::CString( "/profiles/" ) + profiles[ p ] + ".platformprofile.json";
        if ( !WriteWorkFile( name + file, ReadVfsText( "packexample" + file ) ) )
            return false;
    }
    host.AddProjectFolder( rig.folder );
    CORE::CString revision;
    TPackProjectProblemVector problems;
    return CPackProjectStorage::Save( GetProjectPath(), rig.project, CORE::CString::Empty, revision, problems );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackOperationBench::GetProjectPath( void ) const
{GUCEF_TRACE;

    return rig.folder + "/" + ProjectFileName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackOperationBench::GetProjectText( void ) const
{GUCEF_TRACE;

    return ReadVfsText( GetProjectPath() );
}

/*-------------------------------------------------------------------------*/

bool
CPackOperationBench::Call( const CORE::CString& operation, const CORE::CString& argumentsAsJson )
{GUCEF_TRACE;

    CPackProjectOperationRequest request;
    request.SetOperation( operation );
    request.SetAuthor( "test" );
    request.SetMayWrite( mayWrite );
    CORE::CDataNode schema;
    if ( !CCanonicalJson::Parse( argumentsAsJson, request.GetArguments() ) || !CPackProjectOperationSchemas::BuildInputSchema( operation, schema ) )
        return false;
    const CORE::CDataNode* properties = schema.FindChild( "properties" );
    if ( GUCEF_NULL != properties && GUCEF_NULL != properties->FindChild( "project" ) && !request.GetArguments().IsAttribute( "project" ) &&
         CPackProjectOperations::ProfileList != operation && CPackProjectOperations::ProfileGet != operation )
        request.GetArguments().SetAttribute( "project", ProjectFileName );

    CPackProjectOperations operations( host );
    result = CPackProjectOperationResult();
    const bool isDone = operations.Run( request, result );
    CORE::CDataNode answer( "answer", GUCEF_DATATYPE_OBJECT );
    result.Serialize( answer );
    allResults += CCanonicalJson::ToJson( answer );
    if ( isDone != result.IsSuccess() || ( !isDone && ( result.GetCode().IsNULLOrEmpty() || result.GetMessage().IsNULLOrEmpty() ) ) )
        return false;
    if ( !isDone )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Operation " << operation << " failed: " << result.GetCode() << ": " << result.GetMessage() );
    if ( !isDone && !result.GetDocument().HasChildren() )
        return false;

    CORE::CDataNode outputDocument;
    CORE::CJsonSchema outputSchema;
    CORE::CString reason;
    CORE::CJsonSchemaValidator::TErrorVector errors;
    if ( !CPackProjectOperationSchemas::BuildOutputSchema( operation, outputDocument ) || !outputSchema.Compile( outputDocument, reason ) ||
         !CORE::CJsonSchemaValidator::Validate( outputSchema, result.GetDocument(), errors ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "The result of " << operation << " does not fit its schema: " << CCanonicalJson::ToJson( result.GetDocument() ) );
        for ( size_t e=0; e<errors.size(); ++e )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, errors[ e ].instancePath << ": " << errors[ e ].message );
        ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( "the result fits its schema", __FILE__, __LINE__ );
        return false;
    }
    return isDone;
}

/*-------------------------------------------------------------------------*/

bool
CPackOperationBench::Refuses( const CORE::CString& operation, const CORE::CString& argumentsAsJson, const CORE::CString& code )
{GUCEF_TRACE;

    return !Call( operation, argumentsAsJson ) && result.GetCode() == code && !result.GetMessage().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackOperationBench::Text( const char* name ) const
{GUCEF_TRACE;

    return CPackProject::ReadText( result.GetDocument(), name );
}

/*-------------------------------------------------------------------------*/

Int64
CPackOperationBench::Number( const char* name ) const
{GUCEF_TRACE;

    return result.GetDocument().GetAttributeValue( name, (Int64) -1 ).AsInt64();
}

/*-------------------------------------------------------------------------*/

UInt32
CPackOperationBench::Count( const char* name ) const
{GUCEF_TRACE;

    const CORE::CDataNode* list = result.GetDocument().FindChild( name );
    return GUCEF_NULL != list ? (UInt32) list->GetNrOfDirectChildNodes() : 0;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CPackOperationBench::Find( const char* array, const char* member, const CORE::CString& text ) const
{GUCEF_TRACE;

    const CORE::CDataNode* list = result.GetDocument().FindChild( array );
    if ( GUCEF_NULL != list )
        for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
            if ( CPackProject::ReadText( *(*i), member ) == text )
                return *i;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackProjectOperationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackProjectOperations" );

    typedef CPackProjectOperations O;

    GUCEF_TESTFW_TESTCASE( "Operations: the plugins of the steps load" )
        try
        {
            REQUIRE( CPackBuildRig::LoadPlugins() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Operations: the reads answer what the project has, page by page" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "opreads" ) );
            b.mayWrite = false;
            const CORE::CString before = b.GetProjectText();

            REQUIRE( b.Call( O::List, "{}" ) && 1 == b.Count( "projects" ) );
            const CORE::CString listed = CPackProject::ReadText( *(*b.result.GetDocument().FindChild( "projects" )->ConstBegin()), "project" );
            REQUIRE( b.Call( O::Get, "{\"project\":\"" + listed + "\"}" ) );
            ASSERT_TRUE( "example" == b.Text( "name" ) && !b.Text( "revision" ).IsNULLOrEmpty() );
            ASSERT_TRUE( 8 == b.Number( "itemCount" ) && 1 == b.Count( "packs" ) && 1 == b.Count( "targets" ) && 1 == b.Number( "savedCount" ) );

            REQUIRE( b.Call( O::Items, "{}" ) && 8 == b.Count( "items" ) );
            ASSERT_TRUE( GUCEF_NULL != b.Find( "items", "id", "box" ) );
            REQUIRE( b.Call( O::Items, "{\"limit\":3}" ) && 3 == b.Count( "items" ) && 8 == b.Number( "total" ) );
            CORE::CString::StringSet ids;
            UInt32 pages = 0;
            CORE::CString cursor;
            do
            {
                REQUIRE( b.Call( O::Items, "{\"limit\":3,\"planned\":false" + ( cursor.IsNULLOrEmpty() ? CORE::CString() : ",\"cursor\":\"" + cursor + "\"" ) + "}" ) );
                const CORE::CDataNode* items = b.result.GetDocument().FindChild( "items" );
                for ( CORE::CDataNode::const_iterator i = items->ConstBegin(); i != items->ConstEnd(); ++i )
                    ids.insert( CPackProject::ReadText( *(*i), "id" ) );
                cursor = b.Text( "nextCursor" );
                ++pages;
            }
            while ( !cursor.IsNULLOrEmpty() && pages < 9 );
            ASSERT_TRUE( 3 == pages && 8 == ids.size() );
            REQUIRE( b.Call( O::Items, "{\"status\":\"open\"}" ) );
            ASSERT_TRUE( 1 == b.Count( "items" ) && GUCEF_NULL != b.Find( "items", "id", "intro" ) );
            REQUIRE( b.Call( O::Items, "{\"type\":\"audio\"}" ) && 2 == b.Count( "items" ) );
            REQUIRE( b.Call( O::Items, "{\"text\":\"tone\"}" ) && 1 == b.Count( "items" ) );
            REQUIRE( b.Call( O::Items, "{\"items\":[\"box\"],\"variant\":\"desktop/legacy\",\"pack\":\"base\"}" ) && 1 == b.Count( "items" ) );

            REQUIRE( b.Call( O::CsvExport, "{}" ) && 0 <= b.Text( "text" ).HasSubstr( "models/box.mesh", true ) );
            REQUIRE( b.Call( O::References, "{}" ) && 3 == b.Count( "references" ) );
            REQUIRE( b.Call( O::References, "{\"variant\":\"desktop/legacy\",\"index\":\"resources\"}" ) && 3 == b.Count( "references" ) );
            ASSERT_TRUE( GUCEF_NULL != b.Find( "references", "newValue", "articles:sounds/click.ogg" ) );
            REQUIRE( b.Call( O::References, "{\"problemsOnly\":true,\"variant\":\"desktop/legacy\"}" ) && 0 == b.Count( "references" ) );
            REQUIRE( b.Call( O::SuggestSources, "{\"items\":[\"click\"],\"limit\":3}" ) && 1 == b.Count( "items" ) );
            REQUIRE( b.Call( O::SuggestSources, "{}" ) && GUCEF_NULL != b.Find( "items", "id", "intro" ) && 1 == b.Count( "items" ) );
            REQUIRE( b.Call( O::Saved, "{}" ) && 1 == b.Count( "saved" ) );

            REQUIRE( b.Call( O::ProfileList, "{}" ) && 10 < b.Count( "profiles" ) );
            const UInt32 shipped = b.Count( "profiles" );
            REQUIRE( b.Call( O::ProfileList, "{\"project\":\"example.packproject.json\"}" ) && shipped + 2 == b.Count( "profiles" ) );
            REQUIRE( b.Call( O::ProfileGet, "{\"project\":\"example.packproject.json\",\"id\":\"example-desktop-2026\"}" ) && !b.Text( "digest" ).IsNULLOrEmpty() );
            REQUIRE( b.Call( O::ProfileGet, "{\"project\":\"example.packproject.json\",\"variant\":\"desktop/modern\"}" ) );
            ASSERT_TRUE( GUCEF_NULL != b.Find( "values", "path", "defaults.engine" ) && 0 <= b.allResults.HasSubstr( "stubcook", true ) );        // with the overrides of the variant
            REQUIRE( b.Call( O::Compare, "{\"project\":\"example.packproject.json\",\"kind\":\"profile\",\"first\":\"desktop/legacy\",\"second\":\"desktop/modern\"}" ) && 0 < b.Count( "differences" ) );

            REQUIRE( b.Call( O::Plan, "{}" ) && 0 == b.Number( "problemCount" ) && 2 == b.Count( "outputs" ) && 0 < b.Count( "steps" ) );
            REQUIRE( b.Call( O::Plan, "{\"steps\":false,\"variants\":[\"*/legacy\"]}" ) && 1 == b.Count( "outputs" ) && 0 == b.Count( "steps" ) );
            REQUIRE( b.Call( O::Flow, "{\"item\":\"box\"}" ) && 4 <= b.Count( "nodes" ) && 3 <= b.Count( "connections" ) );
            const CORE::CDataNode* model = b.Find( "nodes", "title", "Original" );
            ASSERT_TRUE( GUCEF_NULL != model );
            REQUIRE( b.Call( O::Tree, "{\"pack\":\"base\",\"variant\":\"desktop/legacy\"}" ) );
            ASSERT_TRUE( GUCEF_NULL != b.Find( "entries", "path", "pictures/checker.dds" ) );
            REQUIRE( b.Call( O::Records, "{}" ) && 0 == b.Count( "records" ) );

            ASSERT_TRUE( before == b.GetProjectText() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Operations: a change is a preview until it is applied, and one on an old revision is refused" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "opwrites" ) );
            const CORE::CString before = b.GetProjectText();
            REQUIRE( b.Call( O::Get, "{}" ) );
            const CORE::CString revision = b.Text( "revision" );
            const CORE::CString add = "\"operations\":[{\"action\":\"add\",\"item\":{\"id\":\"second\",\"type\":\"image\",\"placements\":[{\"pack\":\"base\",\"path\":\"pictures/second.dds\",\"format\":\"auto\"}]}},"
                                      "{\"action\":\"link\",\"id\":\"second\",\"mount\":\"articles\",\"path\":\"pictures/frame.png\"}]";
            REQUIRE( b.Call( O::ItemsEdit, "{" + add + "}" ) );
            ASSERT_TRUE( "false" == b.Text( "applied" ) && 0 < b.Count( "changes" ) && b.Text( "revision" ) == revision && before == b.GetProjectText() );
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"revision\":\"" + revision + "\"," + add + "}" ) );
            ASSERT_TRUE( "true" == b.Text( "applied" ) && b.Text( "revision" ) != revision && before != b.GetProjectText() );
            const CORE::CString changed = b.Text( "revision" );
            ASSERT_TRUE( b.Refuses( O::ItemsEdit, "{\"apply\":true,\"revision\":\"" + revision + "\",\"operations\":[{\"action\":\"remove\",\"id\":\"second\"}]}", CPackProjectProblem::CodeRevision ) );

            // one that cannot be made leaves the ones before it out as well
            const CORE::CString text = b.GetProjectText();
            ASSERT_FALSE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"remove\",\"id\":\"second\"},{\"action\":\"remove\",\"id\":\"nobody\"}]}" ) );
            ASSERT_TRUE( text == b.GetProjectText() );

            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"change\",\"id\":\"second\",\"item\":{\"notes\":\"a note\"}}]}" ) );
            REQUIRE( b.Call( O::Items, "{\"text\":\"a note\"}" ) && 1 == b.Count( "items" ) );
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"unlink\",\"id\":\"second\"},{\"action\":\"remove\",\"id\":\"second\"}]}" ) );
            REQUIRE( b.Call( O::Get, "{}" ) && 8 == b.Number( "itemCount" ) );
            ASSERT_TRUE( changed != b.Text( "revision" ) );

            // the parts of the project itself
            REQUIRE( b.Call( O::Edit, "{\"apply\":true,\"operations\":[{\"set\":\"variant\",\"parent\":\"desktop\",\"id\":\"third\",\"value\":{\"profile\":\"example-desktop-2026\",\"overrides\":{\"engine\":\"stubcook\"}}}]}" ) );
            REQUIRE( b.Call( O::Plan, "{\"steps\":false}" ) && 3 == b.Count( "outputs" ) && 0 == b.Number( "problemCount" ) );
            REQUIRE( b.Call( O::Edit, "{\"apply\":true,\"operations\":[{\"remove\":\"variant\",\"parent\":\"desktop\",\"id\":\"third\"},{\"set\":\"settings\",\"value\":{\"name\":\"other\"}}]}" ) );
            REQUIRE( b.Call( O::Get, "{}" ) );
            ASSERT_TRUE( "other" == b.Text( "name" ) );

            // a file changed since the item was linked
            REQUIRE( WriteTestPng( b.rig.folder + "/articles/pictures/frame.png", 8, 8, 1, 2, 3, 255 ) );
            REQUIRE( b.Call( O::Items, "{\"status\":\"changed\"}" ) && 1 == b.Count( "items" ) );
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"accept\",\"id\":\"frame\"}]}" ) );
            REQUIRE( b.Call( O::Items, "{\"status\":\"changed\"}" ) && 0 == b.Count( "items" ) );

            REQUIRE( b.Call( O::WorkflowUpdate, "{}" ) && "false" == b.Text( "applied" ) );
            REQUIRE( b.Call( O::WorkflowUpdate, "{\"apply\":true}" ) && b.Call( O::Plan, "{\"locked\":true}" ) && 0 == b.Number( "problemCount" ) );
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"pin\",\"id\":\"checker\",\"stepId\":\"a1\",\"settings\":{\"maxSize\":4}}]}" ) );
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"unpin\",\"id\":\"checker\",\"stepId\":\"a1\"}]}" ) );

            REQUIRE( b.Call( O::Saved, "{\"apply\":true,\"action\":\"add\",\"id\":\"later\",\"mount\":\"articles\",\"path\":\"pictures/frame.png\",\"note\":\"for later\"}" ) && 2 == b.Count( "saved" ) );
            REQUIRE( b.Call( O::Saved, "{\"apply\":true,\"action\":\"remove\",\"id\":\"later\"}" ) && 1 == b.Count( "saved" ) );

            REQUIRE( b.Call( O::IndexImport, "{\"index\":\"resources\",\"pack\":\"base\"}" ) );
            ASSERT_TRUE( "false" == b.Text( "applied" ) );

            REQUIRE( b.Call( O::Create, "{\"project\":\"new\",\"name\":\"New one\"}" ) && "false" == b.Text( "applied" ) );
            REQUIRE( b.Call( O::List, "{}" ) && 1 == b.Count( "projects" ) );
            REQUIRE( b.Call( O::Create, "{\"project\":\"new\",\"name\":\"New one\",\"apply\":true}" ) && b.Call( O::List, "{}" ) && 2 == b.Count( "projects" ) );
            ASSERT_FALSE( b.Call( O::Create, "{\"project\":\"new\",\"name\":\"New one\",\"apply\":true}" ) );
            REQUIRE( b.Call( O::Get, "{\"project\":\"new\"}" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Operations: what a call may not do is refused and changes nothing" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "oprefuse" ) );
            const CORE::CString before = b.GetProjectText();
            ASSERT_TRUE( b.Refuses( O::Get, "{\"project\":\"../other/x.packproject.json\"}", CPackProjectOperationResult::CodeRefused ) );
            ASSERT_TRUE( b.Refuses( O::Get, "{\"project\":\"nobody\"}", CPackProjectProblem::CodeUnreadable ) );
            ASSERT_TRUE( b.Refuses( O::Get, "{\"other\":1}", CPackProjectOperationResult::CodeArguments ) );
            ASSERT_TRUE( b.Refuses( O::Plan, "{\"variants\":[\"desktop/nobody\"]}", CPackProjectProblem::CodeUnknownId ) );
            ASSERT_TRUE( b.Refuses( O::Plan, "{\"items\":[\"nobody\"]}", CPackProjectProblem::CodeUnknownId ) );
            ASSERT_TRUE( b.Refuses( O::Plan, "{\"cursor\":\"-1\"}", CPackProjectOperationResult::CodeArguments ) );
            ASSERT_TRUE( b.Refuses( O::CsvExport, "{\"file\":\"../../out.csv\"}", CPackProjectOperationResult::CodeRefused ) );
            ASSERT_TRUE( b.Refuses( O::CsvExport, "{\"file\":\"example.packproject.json\"}", CPackProjectOperationResult::CodeArguments ) );
            ASSERT_TRUE( b.Refuses( O::Flow, "{\"item\":\"box\",\"picture\":\"box.txt\"}", CPackProjectOperationResult::CodeArguments ) );
            ASSERT_TRUE( b.Refuses( O::CsvImport, "{}", CPackProjectOperationResult::CodeArguments ) );
            ASSERT_TRUE( b.Refuses( O::Build, "{\"output\":\"../elsewhere\"}", CPackProjectOperationResult::CodeRefused ) );
            ASSERT_TRUE( b.Refuses( O::Verify, "{\"record\":\"../example\"}", CPackProjectOperationResult::CodeRefused ) );
            CORE::CDataNode unknown;
            CPackProjectOperationRequest request;
            request.SetOperation( "packproject_nobody" );
            CPackProjectOperations operations( b.host );
            CPackProjectOperationResult result;
            ASSERT_FALSE( operations.Run( request, result ) );
            ASSERT_TRUE( CPackProjectOperationResult::CodeUnknownOperation == result.GetCode() );

            b.mayWrite = false;
            ASSERT_TRUE( b.Refuses( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"remove\",\"id\":\"box\"}]}", CPackProjectOperationResult::CodeRefused ) );
            ASSERT_TRUE( b.Refuses( O::Build, "{}", CPackProjectOperationResult::CodeRefused ) );
            ASSERT_TRUE( b.Refuses( O::CsvExport, "{\"file\":\"out.csv\"}", CPackProjectOperationResult::CodeRefused ) );
            ASSERT_TRUE( b.Refuses( O::Flow, "{\"item\":\"box\",\"picture\":\"box.png\"}", CPackProjectOperationResult::CodeRefused ) );
            ASSERT_TRUE( before == b.GetProjectText() );
            ASSERT_FALSE( VFS::CVfsGlobal::Instance()->GetVfs().DirExists( b.rig.folder + "/build" ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Operations: a table goes out and comes back, and a picture of a flow is a PNG" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "optable" ) );
            REQUIRE( b.Call( O::CsvExport, "{\"file\":\"items.csv\"}" ) && 0 < b.Number( "lines" ) );
            const CORE::CString table = ReadVfsText( b.rig.folder + "/items.csv" );
            ASSERT_TRUE( 0 <= table.HasSubstr( "pictures/checker.dds", true ) );
            const CORE::CString before = b.GetProjectText();
            REQUIRE( b.Call( O::CsvImport, "{\"file\":\"items.csv\"}" ) );
            ASSERT_TRUE( 0 == b.Count( "changes" ) && before == b.GetProjectText() );
            REQUIRE( b.Call( O::CsvImport, "{\"apply\":true,\"text\":\"AssetType,PackPath,SourcePath\\nimage,pictures/more.png,articles/pictures/frame.png\\n\"}" ) );
            ASSERT_TRUE( 1 == b.Count( "changes" ) && before != b.GetProjectText() );
            REQUIRE( b.Call( O::Items, "{\"text\":\"more.png\"}" ) && 1 == b.Count( "items" ) );
            ASSERT_TRUE( b.Refuses( O::CsvImport, "{\"file\":\"items.csv\",\"text\":\"x\"}", CPackProjectOperationResult::CodeArguments ) );

            REQUIRE( b.Call( O::Flow, "{\"item\":\"checker\",\"picture\":\"flow.png\"}" ) && 1 < b.Count( "nodes" ) );
            CORE::CDynamicBuffer picture( true );
            REQUIRE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( picture, b.rig.folder + "/flow.png" ) );
            ASSERT_TRUE( 1000 < picture.GetDataSize() && 0x89 == picture.AsConstType< UInt8 >( 0 ) );
            REQUIRE( b.Call( O::Flow, "{\"item\":\"checker\",\"withPicture\":true}" ) );
            ASSERT_TRUE( CORE::Base64Encode( picture.GetConstBufferPtr(), picture.GetDataSize() ) == b.Text( "pictureData" ) );
            REQUIRE( b.Call( O::Flow, "{\"item\":\"checker\"}" ) && b.Text( "pictureData" ).IsNULLOrEmpty() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Operations: a build makes packs with records, which verify, tree, records and compare read" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "opbuild" ) );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

            REQUIRE( b.Call( O::Build, "{\"dryRun\":true}" ) && !vfs.DirExists( b.rig.folder + "/build" ) );
            ASSERT_TRUE( 0 < b.Count( "steps" ) );
            REQUIRE( b.Call( O::Build, "{\"items\":[\"checker\"]}" ) );
            ASSERT_TRUE( 0 == b.Count( "outputs" ) && 0 < b.Count( "steps" ) );
            REQUIRE( b.Call( O::Flow, "{\"item\":\"checker\"}" ) );
            ASSERT_TRUE( GUCEF_NULL == b.Find( "nodes", "state", "missing" ) );

            REQUIRE( b.Call( O::Build, "{}" ) );
            ASSERT_TRUE( 2 == b.Count( "outputs" ) && 0 == b.Number( "problemCount" ) );
            const CORE::CDataNode* output = b.Find( "outputs", "variant", "desktop/legacy" );
            REQUIRE( GUCEF_NULL != output );
            const CORE::CString record = CPackProject::ReadText( *output, "record" );
            REQUIRE( vfs.FileExists( record ) );
            GUCEF::set< CORE::CString > said;
            const CORE::CDataNode* problems = b.result.GetDocument().FindChild( "problems" );
            for ( CORE::CDataNode::const_iterator p = problems->ConstBegin(); p != problems->ConstEnd(); ++p )
                ASSERT_TRUE( said.insert( CCanonicalJson::ToJson( *(*p) ) ).second );      // each one once

            REQUIRE( b.Call( O::Build, "{\"variants\":[\"desktop/legacy\"]}" ) );
            ASSERT_TRUE( 1 == b.Count( "outputs" ) && 0 == b.Count( "steps" ) );
            REQUIRE( b.Call( O::Verify, "{\"record\":\"" + record + "\"}" ) && 0 < b.Number( "entryCount" ) );
            REQUIRE( b.Call( O::Records, "{}" ) && 2 == b.Count( "records" ) );
            REQUIRE( b.Call( O::Compare, "{\"first\":\"" + record + "\",\"second\":\"" + record + "\"}" ) && 0 == b.Count( "differences" ) );
            REQUIRE( b.Call( O::Compare, "{\"first\":\"" + record + "\",\"second\":\"example-base-desktop-modern.guppack\"}" ) && 0 < b.Count( "differences" ) );
            REQUIRE( b.Call( O::Records, "{\"record\":\"" + record + "\"}" ) && GUCEF_NULL != b.result.GetDocument().FindChild( "record" ) );
            REQUIRE( b.Call( O::ItemsEdit, "{\"apply\":true,\"operations\":[{\"action\":\"remove\",\"id\":\"readme\"}]}" ) );
            REQUIRE( b.Call( O::Tree, "{\"pack\":\"base\",\"variant\":\"desktop/legacy\",\"record\":\"" + record + "\"}" ) );
            const CORE::CDataNode* entry = b.Find( "entries", "path", "texts/readme.txt" );
            ASSERT_TRUE( GUCEF_NULL != entry );

            // a pack that is not as its record says
            const CORE::CString pack = record.SubstrToIndex( record.Length() - 11, true );
            CORE::CDynamicBuffer bytes( true );
            REQUIRE( vfs.LoadFile( bytes, pack ) );
            bytes.AsType< UInt8 >( 100 ) ^= 0x40;
            REQUIRE( vfs.StoreAsFile( pack, bytes, 0, true ) );
            ASSERT_TRUE( b.Refuses( O::Verify, "{\"record\":\"" + record + "\"}", CPackProjectProblem::CodeOutput ) );

            // the intermediate results of one step
            REQUIRE( b.Call( O::Plan, "{\"items\":[\"box\"],\"variants\":[\"desktop/modern\"]}" ) );
            const CORE::CDataNode* step = b.Find( "steps", "op", "convert" );
            REQUIRE( GUCEF_NULL != step );
            const CORE::CString stepId = CPackProject::ReadText( *step, "id" );
            REQUIRE( b.Call( O::Build, "{\"steps\":[\"" + stepId + "\"]}" ) && 0 == b.Count( "outputs" ) );
            ASSERT_TRUE( b.Refuses( O::Build, "{\"steps\":[\"nobody\"]}", CPackProjectProblem::CodeUnknownId ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Operations: keys are made and used by name, and no answer has one" )
        try
        {
            CPackOperationBench b;
            REQUIRE( b.SetUp( "opkeys" ) );
            ASSERT_TRUE( b.Refuses( O::KeyCreate, "{\"pack\":\"base\",\"apply\":true}", CPackProjectProblem::CodeKey ) );
            b.keySource->SetKeyFolder( WorkDiskPath( "opkeys/keys" ) );
            REQUIRE( b.Call( O::KeyCreate, "{\"pack\":\"base\"}" ) && "false" == b.Text( "applied" ) );
            ASSERT_FALSE( CORE::DirExists( WorkDiskPath( "opkeys/keys" ) ) );
            ASSERT_TRUE( b.Refuses( O::KeyCreate, "{\"pack\":\"base\",\"development\":false,\"apply\":true}", CPackProjectOperationResult::CodeRefused ) );
            REQUIRE( b.Call( O::KeyCreate, "{\"pack\":\"base\",\"signingKey\":\"dev-sign\",\"contentKey\":\"dev-content\",\"apply\":true}" ) );
            ASSERT_TRUE( 2 == b.Count( "keys" ) );
            ASSERT_TRUE( b.Refuses( O::KeyCreate, "{\"pack\":\"base\",\"signingKey\":\"dev-sign\",\"contentKey\":\"dev-content\",\"apply\":true}", CPackProjectProblem::CodeKey ) );
            REQUIRE( b.Call( O::KeyCreate, "{\"pack\":\"base\",\"signingKey\":\"dev-sign\",\"contentKey\":\"dev-content\",\"reuse\":true,\"apply\":true}" ) );
            REQUIRE( b.Call( O::Build, "{\"variants\":[\"desktop/legacy\"]}" ) );
            const CORE::CString record = CPackProject::ReadText( *b.Find( "outputs", "variant", "desktop/legacy" ), "record" );
            REQUIRE( b.Call( O::Verify, "{\"record\":\"" + record + "\"}" ) && b.Call( O::Records, "{\"record\":\"" + record + "\"}" ) && b.Call( O::Get, "{}" ) );
            ASSERT_TRUE( b.Refuses( O::Build, "{\"variants\":[\"desktop/legacy\"],\"release\":true}", CPackProjectProblem::CodeKey ) );

            // the project calls a release key a development key
            REQUIRE( CORE::MoveFile( WorkDiskPath( "opkeys/keys/dev-sign.devkey" ), WorkDiskPath( "opkeys/keys/dev-sign.key" ), true ) );
            ASSERT_TRUE( b.Refuses( O::Build, "{\"variants\":[\"desktop/legacy\"]}", CPackProjectProblem::CodeKey ) );
            b.host.SetReleaseKeysAllowed( true );
            REQUIRE( b.Call( O::Build, "{\"variants\":[\"desktop/legacy\"]}" ) );

            const CORE::CString project = b.GetProjectText();
            CORE::CDataNode files;
            CPackBuildRig::ReadFolder( b.rig.folder + "/build", files );
            const char* const keyFiles[] = { "opkeys/keys/dev-sign.key", "opkeys/keys/dev-content.devkey" };
            for ( size_t k=0; k<2; ++k )
            {
                CORE::CDynamicBuffer raw( true );
                REQUIRE( raw.LoadContentFromFile( WorkDiskPath( keyFiles[ k ] ) ) && 32 <= raw.GetDataSize() );
                CORE::CString hex;
                if ( 32 == raw.GetDataSize() )
                {
                    static const char digits[] = "0123456789abcdef";
                    for ( UInt32 i=0; i<32; ++i )
                    {
                        const char pair[ 3 ] = { digits[ raw.AsConstType< UInt8 >( i ) >> 4 ], digits[ raw.AsConstType< UInt8 >( i ) & 15 ], '\0' };
                        hex += pair;
                    }
                }
                else
                    hex = CORE::ToString( raw ).SubstrToIndex( 64, true ).Lowercase();
                REQUIRE( 64 == hex.Length() );
                ASSERT_TRUE( 0 > b.allResults.Lowercase().HasSubstr( hex, true ) && 0 > project.Lowercase().HasSubstr( hex, true ) );
                ASSERT_TRUE( 0 > ReadVfsText( record ).Lowercase().HasSubstr( hex, true ) );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CPackBuildRig::UnloadPlugins();
}

/*-------------------------------------------------------------------------*/
