/*
 *  AssetConverterLib_TestApp: Tests of the documents, schemas and registries of the pack projects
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CJSONSCHEMAVALIDATOR_H
#include "gucefCORE_CJsonSchemaValidator.h"
#define GUCEF_CORE_CJSONSCHEMAVALIDATOR_H
#endif /* GUCEF_CORE_CJSONSCHEMAVALIDATOR_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#include "TestPackProjectContract.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** The folder of the example project in the source tree this application was built in, empty when it runs somewhere else */
CORE::CString
FindExampleFolder( void )
{GUCEF_TRACE;

    CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    for ( UInt32 level=0; level<8; ++level )
    {
        const CORE::CString path = CORE::CombinePath( dir, "tools/AssetConverterLib/data/packprojects/example" );
        if ( CORE::DirExists( path ) )
            return path;
        dir = CORE::RelativePath( CORE::CombinePath( dir, ".." ) );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
LoadDiskText( const CORE::CString& path, CORE::CString& text )
{GUCEF_TRACE;

    return CORE::LoadTextFileAsString( path, text, true, "\n" );
}

/*-------------------------------------------------------------------------*/

bool
HasProblem( const TPackProjectProblemVector& problems, const char* part )
{GUCEF_TRACE;

    for ( size_t i=0; i<problems.size(); ++i )
        if ( problems[ i ].GetPlace().HasSubstr( part, true ) >= 0 || problems[ i ].GetText().HasSubstr( part, true ) >= 0 )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackProjectContractTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackProjectContract" );

    GUCEF_TESTFW_TESTCASE( "Contract: the example project, its profiles and its script fit their schemas and are in canonical form" )
    const CORE::CString folder = FindExampleFolder();
    GUCEF_TESTFW_SKIP_IF( folder.IsNULLOrEmpty(), "The source tree with the example project is not there" );
    try
    {
        const char* const files[] = { "example.packproject.json", "profiles/example-desktop-2026.platformprofile.json", "profiles/example-desktop-low-2026.platformprofile.json", "example.packscript.json" };
        for ( UInt32 i=0; i<4; ++i )
        {
            CORE::CString text;
            CORE::CDataNode document;
            ASSERT_TRUE( LoadDiskText( CORE::CombinePath( folder, files[ i ] ), text ) );
            ASSERT_TRUE( CCanonicalJson::Parse( text, document ) );
            TPackProjectProblemVector problems;
            const CORE::CJsonSchema& schema = 0 == i ? CPackProjectSchema::GetProjectSchema() : ( 3 == i ? CPackProjectSchema::GetScriptSchema() : CPackProjectSchema::GetPlatformProfileSchema() );
            const bool valid = CPackProjectSchema::Validate( schema, document, problems );
            for ( size_t p=0; p<problems.size(); ++p )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, files[ i ] << ": " << problems[ p ].GetPlace() << ": " << problems[ p ].GetText() );
            ASSERT_TRUE( valid && problems.empty() );
            ASSERT_TRUE( CCanonicalJson::ToJson( document ) == text );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Contract: a document that breaks the project schema is refused with the place of each difference" )
    try
    {
        const char* const broken[] = {
            "{ \"format\": \"gucef-pack-project\", \"formatVersion\": 2, \"name\": \"a\", \"titleId\": \"00000000000000000000000000000001\" }",
            "{ \"format\": \"other\", \"formatVersion\": 1, \"name\": \"a\", \"titleId\": \"00000000000000000000000000000001\" }",
            "{ \"format\": \"gucef-pack-project\", \"formatVersion\": 1, \"name\": \"a\", \"titleId\": \"1\" }",
            "{ \"format\": \"gucef-pack-project\", \"formatVersion\": 1, \"name\": \"a\", \"titleId\": \"00000000000000000000000000000001\", \"items\": [ { \"id\": \"x\" } ] }",
            "{ \"format\": \"gucef-pack-project\", \"formatVersion\": 1, \"name\": \"a\", \"titleId\": \"00000000000000000000000000000001\", \"mounts\": [ { \"name\": \"m\", \"kind\": \"folder\" } ] }" };
        const char* const places[] = { "formatVersion", "format", "titleId", "/items/0", "/mounts/0" };
        for ( UInt32 i=0; i<5; ++i )
        {
            CORE::CDataNode document;
            ASSERT_TRUE( CCanonicalJson::Parse( broken[ i ], document ) );
            TPackProjectProblemVector problems;
            ASSERT_FALSE( CPackProjectSchema::Validate( CPackProjectSchema::GetProjectSchema(), document, problems ) );
            ASSERT_TRUE( HasProblem( problems, places[ i ] ) );
        }

        // the smallest project, with members the schema does not know
        CORE::CDataNode smallest;
        TPackProjectProblemVector problems;
        ASSERT_TRUE( CCanonicalJson::Parse( "{ \"format\": \"gucef-pack-project\", \"formatVersion\": 1, \"name\": \"a\", \"titleId\": \"00000000000000000000000000000001\", \"later\": { \"x\": 1 } }", smallest ) );
        ASSERT_TRUE( CPackProjectSchema::Validate( CPackProjectSchema::GetProjectSchema(), smallest, problems ) && problems.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Contract: a project with 10000 items is validated to the last item" )
    try
    {
        CORE::CString text = "{ \"format\": \"gucef-pack-project\", \"formatVersion\": 1, \"name\": \"a\", \"titleId\": \"00000000000000000000000000000001\", \"items\": [ ";
        CORE::CDynamicBuffer buffer;
        buffer.Append( text.C_String(), text.ByteSize() - 1 );
        for ( UInt32 i=0; i<10000; ++i )
        {
            text = CORE::CString( i > 0 ? ", " : "" ) + "{ \"id\": \"item" + CORE::UInt32ToString( i ) + "\", \"type\": \"image\", \"placements\": [ { \"pack\": \"base\", \"path\": \"p/" + CORE::UInt32ToString( i ) + ".png\" } ] }";
            buffer.Append( text.C_String(), text.ByteSize() - 1 );
        }
        text = ", { \"type\": \"image\" } ] }";
        buffer.Append( text.C_String(), text.ByteSize() - 1 );
        const CORE::CString json( (const char*) buffer.GetConstBufferPtr(), buffer.GetDataSize() );
        CORE::CDataNode document;
        ASSERT_TRUE( CCanonicalJson::Parse( json, document ) );
        TPackProjectProblemVector problems;
        ASSERT_FALSE( CPackProjectSchema::Validate( CPackProjectSchema::GetProjectSchema(), document, problems ) );
        ASSERT_TRUE( 1 == problems.size() && HasProblem( problems, "/items/10000" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Contract: every operation has a schema of its arguments and of its result that compiles, and refuses arguments it does not know" )
    try
    {
        CORE::CString::StringVector names;
        CPackProjectOperations::GetNames( names );
        ASSERT_TRUE( 23 == names.size() );
        for ( size_t i=0; i<names.size(); ++i )
        {
            CORE::CDataNode input;
            CORE::CDataNode output;
            CORE::CString error;
            CORE::CJsonSchema inputSchema;
            CORE::CJsonSchema outputSchema;
            ASSERT_TRUE( CPackProjectOperations::IsKnown( names[ i ] ) && !( CPackProjectOperations::IsWrite( names[ i ] ) && CPackProjectOperations::IsJob( names[ i ] ) ) );
            ASSERT_TRUE( CPackProjectOperationSchemas::BuildInputSchema( names[ i ], input ) && CPackProjectOperationSchemas::BuildOutputSchema( names[ i ], output ) );
            ASSERT_TRUE( inputSchema.Compile( input, error ) && outputSchema.Compile( output, error ) );
            CORE::CDataNode arguments;
            CORE::CJsonSchemaValidator::TErrorVector errors;
            ASSERT_TRUE( CCanonicalJson::Parse( "{ \"project\": \"a\", \"nonsense\": 1 }", arguments ) );
            ASSERT_FALSE( CORE::CJsonSchemaValidator::Validate( inputSchema, arguments, errors ) );
            ASSERT_TRUE( CPackProjectOperations::IsWrite( names[ i ] ) == ( GUCEF_NULL != input.Search( "properties/apply", '/', false ) ) );
        }
        CORE::CDataNode none;
        ASSERT_FALSE( CPackProjectOperations::IsKnown( "packproject_nonsense" ) || CPackProjectOperationSchemas::BuildInputSchema( "packproject_nonsense", none ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Contract: a data node document does not keep the order of the members of an object, so index files are edited as text" )
    try
    {
        CORE::CDataNode document;
        ASSERT_TRUE( CCanonicalJson::Parse( "{ \"b\": 1, \"a\": 2 }", document ) );
        const CORE::CString json = CCanonicalJson::ToJson( document );
        ASSERT_TRUE( json.HasSubstr( "\"a\"", true ) < json.HasSubstr( "\"b\"", true ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Contract: the global has the registries of the pack builds, with an executor for every built-in operation and a codec for every built-in index format" )
    try
    {
        CAssetConverterGlobal& global = *CAssetConverterGlobal::Instance();
        const char* const operations[] = { "fetch", "convert", "cook", "image", "texture", "audio", "video", "copy", "rewrite" };
        for ( UInt32 i=0; i<sizeof( operations ) / sizeof( operations[ 0 ] ); ++i )
        {
            if ( global.GetPackBuildStepRegistry().Find( operations[ i ] ).IsNULL() )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "There is no executor of the operation " << operations[ i ] );
            ASSERT_FALSE( global.GetPackBuildStepRegistry().Find( operations[ i ] ).IsNULL() );
        }
        const char* const codecs[] = { "json", "xml", "csv", "lines", "gupvgfx" };
        for ( UInt32 i=0; i<sizeof( codecs ) / sizeof( codecs[ 0 ] ); ++i )
            ASSERT_FALSE( global.GetPackBuildReferenceCodecRegistry().Find( codecs[ i ] ).IsNULL() );
        ASSERT_TRUE( &global.GetPlatformProfileRegistry() == &global.GetPlatformProfileRegistry() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
