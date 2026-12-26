/*
 *  AssetConverterLib: the JSON schemas of the documents of pack projects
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CJSONSCHEMAVALIDATOR_H
#include "gucefCORE_CJsonSchemaValidator.h"
#define GUCEF_CORE_CJSONSCHEMAVALIDATOR_H
#endif /* GUCEF_CORE_CJSONSCHEMAVALIDATOR_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "AssetConverterLib_CPackProjectSchema.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ProjectSchemaLines[] =
{
    "{\"$schema\":\"https://json-schema.org/draft/2020-12/schema\",\"title\":\"GUCEF pack project\",\"type\":\"object\",",
    "\"properties\":{\"format\":{\"const\":\"gucef-pack-project\"},\"formatVersion\":{\"const\":1},\"name\":{\"type\":\"string\",",
    "\"minLength\":1},\"titleId\":{\"type\":\"string\",\"minLength\":32,\"maxLength\":32},\"cacheLimitInBytes\":{\"type\":\"integer\",",
    "\"minimum\":0},\"licence\":{\"$ref\":\"#/$defs/licence\"},\"mounts\":{\"type\":\"array\",\"items\":{\"$ref\":\"#/$defs/mount\"}},\"targets\":{\"type\":\"array\",\"items\":{",
    "\"$ref\":\"#/$defs/target\"}},\"packs\":{\"type\":\"array\",\"items\":{\"$ref\":\"#/$defs/pack\"}},\"items\":{\"type\":\"array\",",
    "\"items\":{\"$ref\":\"#/$defs/item\"}},\"indexes\":{\"type\":\"array\",\"items\":{\"$ref\":\"#/$defs/index\"}},\"diagrams\":{\"type\":",
    "\"object\"},\"view\":{\"type\":\"object\",\"properties\":{\"pixelSizeAtNearest\":{\"type\":\"number\",\"minimum\":0}}},\"saved\":{\"type\":\"array\",\"items\":{\"$ref\":\"#/$defs/savedLink\"}}},\"required\":[\"format\",\"formatVersion\",",
    "\"name\",\"titleId\"],\"$defs\":{\"licence\":{\"type\":\"object\",\"properties\":{\"name\":{\"type\":\"string\"},",
    "\"restrictions\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"enum\":[\"noMachineLearning\",\"attributionRequired\",",
    "\"noCommercialUse\",\"noRedistribution\",\"editorialOnly\"]}}},\"required\":[\"restrictions\"]},\"mount\":{\"type\":\"object\",",
    "\"properties\":{\"licence\":{\"$ref\":\"#/$defs/licence\"},\"name\":{\"type\":\"string\",\"minLength\":1},\"kind\":",
    "{\"type\":\"string\",\"enum\":[\"assetStore\",\"folder\"]},\"storeId\":{\"type\":\"string\",\"minLength\":1},\"path\":{\"type\":",
    "\"string\"}},\"required\":[\"name\",\"kind\"],\"allOf\":[{\"if\":{\"properties\":{\"kind\":{\"const\":\"assetStore\"}}},\"then\":{",
    "\"required\":[\"storeId\"]},\"else\":{\"required\":[\"path\"]}}]},\"target\":{\"type\":\"object\",\"properties\":{\"id\":{\"type\":",
    "\"string\",\"minLength\":1},\"variants\":{\"type\":\"array\",\"items\":{\"$ref\":\"#/$defs/variant\"}}},\"required\":[\"id\",",
    "\"variants\"]},\"variant\":{\"type\":\"object\",\"properties\":{\"id\":{\"type\":\"string\",\"minLength\":1},\"profile\":{\"type\":",
    "\"string\",\"minLength\":1},\"profileDigest\":{\"type\":\"string\",\"minLength\":64,\"maxLength\":64},\"overrides\":{\"type\":",
    "\"object\"}},\"required\":[\"id\",\"profile\"]},\"output\":{\"type\":\"object\",\"properties\":{\"packId\":{\"type\":\"string\",",
    "\"minLength\":32,\"maxLength\":32},\"generation\":{\"type\":\"integer\",\"minimum\":1}},\"required\":[\"packId\",\"generation\"]},",
    "\"pack\":{\"type\":\"object\",\"properties\":{\"id\":{\"type\":\"string\",\"minLength\":1},\"variants\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"string\",\"minLength\":1}},\"outputName\":{\"type\":\"string\",\"minLength\":1},\"configuration\":{\"$ref\":",
    "\"#/$defs/configuration\"},\"outputs\":{\"type\":\"object\",\"additionalProperties\":{\"$ref\":\"#/$defs/output\"}}},",
    "\"required\":[\"id\"]},\"configuration\":{\"type\":\"object\",\"properties\":{\"extends\":{\"type\":\"string\",\"enum\":[\"open\",",
    "\"signed\",\"protected-default\",\"protected-hidden\"]},\"creator\":{\"type\":\"string\"},\"outputKind\":{\"type\":\"string\",",
    "\"enum\":[\"guppack\",\"folder\"]},\"maxVolumeSize\":{\"type\":\"integer\",\"minimum\":0},\"blockSizeLog2\":{\"type\":\"integer\",",
    "\"minimum\":14,\"maximum\":20},\"alignment\":{\"type\":\"integer\",\"minimum\":0},\"solidSmallEntries\":{\"type\":\"boolean\"},",
    "\"contentDefinedChunks\":{\"type\":\"boolean\"},\"compression\":{\"type\":\"object\",\"properties\":{\"codec\":{\"$ref\":",
    "\"#/$defs/codec\"},\"level\":{\"type\":\"integer\"},\"rules\":{\"type\":\"array\",\"items\":{\"$ref\":\"#/$defs/compressionRule\"}}}",
    "},\"security\":{\"$ref\":\"#/$defs/security\"},\"overlay\":{\"type\":\"object\",\"properties\":{\"base\":{\"type\":\"string\",",
    "\"minLength\":1},\"rootDigest\":{\"type\":\"string\"}},\"required\":[\"base\"]}}},\"codec\":{\"type\":\"string\",\"enum\":[\"store\",",
    "\"zstd\",\"lz4\",\"zlib\",\"passthrough\"]},\"compressionRule\":{\"type\":\"object\",\"properties\":{\"types\":{\"type\":\"array\",",
    "\"items\":{\"type\":\"string\",\"minLength\":1}},\"paths\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}},",
    "\"codec\":{\"$ref\":\"#/$defs/codec\"},\"level\":{\"type\":\"integer\"},\"solid\":{\"type\":\"boolean\"}},\"required\":[\"codec\"]},",
    "\"security\":{\"type\":\"object\",\"properties\":{\"profile\":{\"type\":\"string\",\"enum\":[\"open\",\"signed\",\"protected\",",
    "\"protectedHidden\"]},\"signing\":{\"type\":\"object\",\"properties\":{\"key\":{\"type\":\"string\",\"minLength\":1},\"publicKey\":{",
    "\"type\":\"string\",\"minLength\":64,\"maxLength\":64},\"channel\":{\"type\":\"integer\",\"minimum\":0}},\"required\":[\"key\"]},",
    "\"content\":{\"type\":\"object\",\"properties\":{\"key\":{\"type\":\"string\",\"minLength\":1},\"keyId\":{\"type\":\"string\",",
    "\"minLength\":32,\"maxLength\":32},\"domain\":{\"type\":\"string\",\"minLength\":32,\"maxLength\":32},\"keyGeneration\":{\"type\":",
    "\"integer\",\"minimum\":1}},\"required\":[\"key\"]},\"development\":{\"type\":\"boolean\"}}},\"placement\":{\"type\":\"object\",",
    "\"properties\":{\"pack\":{\"type\":\"string\",\"minLength\":1},\"path\":{\"type\":\"string\",\"minLength\":1},\"format\":{\"type\":",
    "\"string\",\"minLength\":1},\"variants\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}},\"exclude\":{\"type\":",
    "\"boolean\"},\"primary\":{\"type\":\"boolean\"}},\"required\":[\"pack\",\"path\"]},\"original\":{\"type\":\"object\",\"properties\":{",
    "\"mount\":{\"type\":\"string\",\"minLength\":1},\"sourcePack\":{\"type\":\"string\"},\"assetPath\":{\"type\":\"string\",\"minLength\":",
    "1},\"sha256\":{\"type\":\"string\",\"minLength\":64,\"maxLength\":64},\"revision\":{\"type\":\"integer\",\"minimum\":0},\"licence\":",
    "{\"type\":\"string\"}},\"required\":[\"mount\",\"assetPath\",\"sha256\"]},\"picked\":{\"type\":\"object\",\"properties\":{\"stage\":{",
    "\"type\":\"string\",\"enum\":[\"original\",\"intermediate\",\"cooked\"]},\"target\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}",
    ",\"exactFile\":{\"type\":\"boolean\"},\"mount\":{\"type\":\"string\",\"minLength\":1},\"sha256\":{\"type\":\"string\",\"minLength\":64,",
    "\"maxLength\":64},\"folder\":{\"type\":\"boolean\"},\"without\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}}},\"required\":[\"stage\"]},\"link\":{\"type\":\"object\",\"properties\":{\"original\":{\"$ref\":",
    "\"#/$defs/original\"},\"picked\":{\"$ref\":\"#/$defs/picked\"},\"unresolvedPath\":{\"type\":\"string\"}}},\"step\":{\"type\":",
    "\"object\",\"properties\":{\"id\":{\"type\":\"string\",\"minLength\":1},\"op\":{\"type\":\"string\",\"enum\":[\"source\",\"fetch\",",
    "\"convert\",\"cook\",\"image\",\"texture\",\"audio\",\"video\",\"copy\",\"rewrite\",\"pack\"]},\"in\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"string\",\"minLength\":1}},\"pinned\":{\"type\":\"boolean\"}},\"required\":[\"id\",\"op\"]},\"workflow\":{\"type\":\"object\"",
    ",\"properties\":{\"plannerVersion\":{\"type\":\"integer\",\"minimum\":0},\"trunk\":{\"type\":\"array\",\"items\":{\"$ref\":",
    "\"#/$defs/step\"}},\"branches\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"variants\":{\"type\":\"array\",",
    "\"items\":{\"type\":\"string\",\"minLength\":1},\"minItems\":1},\"steps\":{\"type\":\"array\",\"items\":{\"$ref\":\"#/$defs/step\"}}},",
    "\"required\":[\"variants\",\"steps\"]}}},\"required\":[\"plannerVersion\"]},\"item\":{\"type\":\"object\",\"properties\":{\"id\":{",
    "\"type\":\"string\",\"minLength\":1},\"type\":{\"type\":\"string\",\"minLength\":1},\"required\":{\"type\":\"boolean\"},\"usage\":{",
    "\"type\":\"string\",\"enum\":[\"ui\",\"normalmap\",\"music\",\"effect\",\"speech\"]},\"notes\":{\"type\":\"string\"},\"placements\":{",
    "\"type\":\"array\",\"items\":{\"$ref\":\"#/$defs/placement\"}},\"link\":{\"$ref\":\"#/$defs/link\"},\"workflow\":{\"$ref\":",
    "\"#/$defs/workflow\"},\"parts\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"kind\":{\"type\":",
    "\"string\",\"enum\":[\"node\",\"submesh\",\"material\",\"joint\"]},\"name\":{\"type\":\"string\",\"minLength\":1},\"importance\":{",
    "\"type\":\"number\",\"minimum\":0,\"maximum\":4}},\"required\":[\"kind\",\"name\"]}}},\"required\":[\"id\",\"type\"]},\"index\":{\"type\":\"object\",\"properties\":{\"id\":{\"type\":\"string\",",
    "\"minLength\":1},\"item\":{\"type\":\"string\",\"minLength\":1},\"codec\":{\"type\":\"string\",\"minLength\":1},\"references\":{",
    "\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"select\":{\"type\":\"string\",\"minLength\":1},\"form\":{\"type\":",
    "\"string\",\"minLength\":1},\"also\":{\"type\":\"object\",\"additionalProperties\":{\"type\":\"string\"}}},\"required\":[\"select\"]",
    "}},\"roots\":{\"type\":\"object\",\"additionalProperties\":{\"type\":\"object\",\"properties\":{\"source\":{\"type\":\"string\",",
    "\"minLength\":1},\"pack\":{\"type\":\"string\"}},\"required\":[\"source\"]}},\"ignoreRoots\":{\"type\":\"array\",\"items\":{\"type\":",
    "\"string\",\"minLength\":1}},\"onMissing\":{\"type\":\"string\",\"enum\":[\"error\",\"removeEntry\"]}},\"required\":[\"id\",\"item\",",
    "\"codec\"]},\"savedLink\":{\"type\":\"object\",\"properties\":{\"id\":{\"type\":\"string\",\"minLength\":1},\"link\":{\"$ref\":",
    "\"#/$defs/link\"},\"note\":{\"type\":\"string\"},\"types\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}}},",
    "\"required\":[\"id\",\"link\"]}}}",
    GUCEF_NULL
};

const char* const PlatformProfileSchemaLines[] =
{
    "{\"$schema\":\"https://json-schema.org/draft/2020-12/schema\",\"title\":\"GUCEF platform profile\",\"type\":\"object\",",
    "\"properties\":{\"format\":{\"const\":\"gucef-platform-profile\"},\"formatVersion\":{\"const\":1},\"id\":{\"type\":\"string\",",
    "\"minLength\":1},\"extends\":{\"type\":\"string\",\"minLength\":1},\"displayName\":{\"type\":\"string\"},\"class\":{\"type\":",
    "\"string\",\"enum\":[\"phone\",\"tablet\",\"web\",\"pc\",\"handheld\",\"console\",\"headless\"]},\"tier\":{\"type\":\"string\",\"enum\":[",
    "\"low\",\"mid\",\"high\"]},\"year\":{\"type\":\"integer\",\"minimum\":1980,\"maximum\":2200},\"platforms\":{\"type\":\"array\",\"items\"",
    ":{\"type\":\"string\",\"minLength\":1}},\"architectures\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}},",
    "\"authoringOnly\":{\"type\":\"boolean\"},\"base\":{\"type\":\"boolean\"},\"facts\":{\"type\":\"object\",\"properties\":{\"cpu\":{",
    "\"type\":\"object\",\"properties\":{\"cores\":{\"type\":\"integer\",\"minimum\":0},\"threads\":{\"type\":\"integer\",\"minimum\":0},",
    "\"performanceCores\":{\"type\":\"integer\",\"minimum\":0},\"maxClockMHz\":{\"type\":\"integer\",\"minimum\":0}}},\"memory\":{",
    "\"type\":\"object\",\"properties\":{\"totalMiB\":{\"type\":\"integer\",\"minimum\":0},\"applicationMiB\":{\"type\":\"integer\",",
    "\"minimum\":0},\"videoMiB\":{\"type\":\"integer\",\"minimum\":0},\"unified\":{\"type\":\"boolean\"}}},\"gpu\":{\"type\":\"object\",",
    "\"properties\":{\"apis\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}},\"textureFamilies\":{\"type\":\"array\",",
    "\"items\":{\"type\":\"string\",\"enum\":[\"s3tc\",\"bptc\",\"etc2\",\"astc\",\"pvrtc\"]}}}},\"display\":{\"type\":\"object\",",
    "\"properties\":{\"width\":{\"type\":\"integer\",\"minimum\":0},\"height\":{\"type\":\"integer\",\"minimum\":0},\"refreshHz\":{\"type\"",
    ":\"integer\",\"minimum\":0}}},\"storage\":{\"type\":\"object\",\"properties\":{\"readMiBPerSecond\":{\"type\":\"integer\",",
    "\"minimum\":0},\"installBudgetMiB\":{\"type\":\"integer\",\"minimum\":0}}},\"videoDecoders\":{\"type\":\"array\",\"items\":{\"type\"",
    ":\"object\",\"properties\":{\"codec\":{\"type\":\"string\",\"minLength\":1},\"hardware\":{\"type\":\"boolean\"},\"maxWidth\":{\"type\"",
    ":\"integer\",\"minimum\":0},\"maxHeight\":{\"type\":\"integer\",\"minimum\":0},\"maxFps\":{\"type\":\"integer\",\"minimum\":0}},",
    "\"required\":[\"codec\"]}},\"runtimeCodecs\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}}}},\"defaults\":{",
    "\"type\":\"object\",\"properties\":{\"engine\":{\"type\":\"string\",\"minLength\":1},\"cookProfile\":{\"type\":[\"string\",\"object\"]",
    "},\"cook\":{\"type\":\"object\",\"properties\":{\"textureScale\":{\"type\":\"number\",\"exclusiveMinimum\":0,\"maximum\":1},",
    "\"texelsPerPixel\":{\"type\":\"number\",\"exclusiveMinimum\":0},\"pixelSizeAtNearest\":{\"type\":\"number\",\"minimum\":0}",
    "}},\"image\":{\"type\":\"object\",\"properties\":{\"maxSize\":{\"type\":\"integer\",\"minimum\":0}},\"additionalProperties\":{",
    "\"type\":\"string\",\"minLength\":1}},\"audio\":{\"type\":\"object\",\"additionalProperties\":{\"type\":\"object\",\"properties\":{",
    "\"format\":{\"type\":\"string\",\"minLength\":1},\"sampleRate\":{\"type\":\"integer\",\"minimum\":0},\"channels\":{\"type\":",
    "\"integer\",\"minimum\":0},\"quality\":{\"type\":\"number\",\"minimum\":0,\"maximum\":1},\"kilobitsPerSecond\":{\"type\":\"number\",",
    "\"minimum\":0}},\"required\":[\"format\"]}},\"video\":{\"type\":\"object\",\"properties\":{\"format\":{\"type\":\"string\",",
    "\"minLength\":1},\"maxWidth\":{\"type\":\"integer\",\"minimum\":0},\"maxHeight\":{\"type\":\"integer\",\"minimum\":0},\"maxFps\":{",
    "\"type\":\"integer\",\"minimum\":0},\"kilobitsPerSecond\":{\"type\":\"number\",\"minimum\":0}}},\"pack\":{\"type\":\"object\",",
    "\"properties\":{\"codec\":{\"type\":\"string\",\"enum\":[\"store\",\"zstd\",\"lz4\",\"zlib\"]},\"level\":{\"type\":\"integer\"},",
    "\"blockSizeLog2\":{\"type\":\"integer\",\"minimum\":14,\"maximum\":20}}}}},\"ratios\":{\"type\":\"object\",",
    "\"additionalProperties\":{\"type\":\"object\",\"properties\":{\"bitsPerPixel\":{\"type\":\"number\",\"minimum\":0},",
    "\"kilobitsPerSecond\":{\"type\":\"number\",\"minimum\":0}}}},\"sources\":{\"type\":\"object\",\"additionalProperties\":{\"type\":",
    "\"object\",\"properties\":{\"kind\":{\"type\":\"string\",\"enum\":[\"estimate\",\"source\",\"measured\"]},\"ref\":{\"type\":\"string\"}}",
    ",\"required\":[\"kind\"]}}},\"required\":[\"format\",\"formatVersion\",\"id\"]}",
    GUCEF_NULL
};

const char* const ScriptSchemaLines[] =
{
    "{\"$schema\":\"https://json-schema.org/draft/2020-12/schema\",\"title\":\"GUCEF pack script\",\"type\":\"object\",",
    "\"properties\":{\"format\":{\"const\":\"gucef-pack-script\"},\"formatVersion\":{\"const\":1},\"parameters\":{\"type\":\"object\"},",
    "\"steps\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"id\":{\"type\":\"string\",\"minLength\":1},\"op\":{\"type\"",
    ":\"string\",\"minLength\":1},\"with\":{\"type\":\"object\"},\"unless\":{\"type\":\"string\"},\"continueOnFailure\":{\"type\":",
    "\"boolean\"}},\"required\":[\"op\"]},\"minItems\":1}},\"required\":[\"format\",\"formatVersion\",\"steps\"]}",
    GUCEF_NULL
};

/** The text of a table of lines */
CORE::CString
JoinLines( const char* const* lines )
{GUCEF_TRACE;

    CORE::CString text;
    for ( ; GUCEF_NULL != *lines; ++lines )
        text += *lines;
    return text;
}

/** Compiles a schema of this file; one that does not compile stays empty, and then nothing validates */
void
CompileSchema( const CORE::CString& text, const char* name, CORE::CJsonSchema& schema )
{GUCEF_TRACE;

    CORE::CDataNode document;
    CORE::CString error;
    if ( !CCanonicalJson::Parse( text, document ) || !schema.Compile( document, error ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackProjectSchema: The schema \"" << name << "\" does not compile: " << error );
}

MT::CMutex g_schemaLock;
CORE::CJsonSchema g_projectSchema;
CORE::CJsonSchema g_platformProfileSchema;
CORE::CJsonSchema g_scriptSchema;

}

/*-------------------------------------------------------------------------*/

const CORE::CJsonSchema&
CPackProjectSchema::GetProjectSchema( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_schemaLock );
    if ( !g_projectSchema.IsCompiled() )
        CompileSchema( GetProjectSchemaText(), "project", g_projectSchema );
    return g_projectSchema;
}

/*-------------------------------------------------------------------------*/

const CORE::CJsonSchema&
CPackProjectSchema::GetPlatformProfileSchema( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_schemaLock );
    if ( !g_platformProfileSchema.IsCompiled() )
        CompileSchema( GetPlatformProfileSchemaText(), "platform profile", g_platformProfileSchema );
    return g_platformProfileSchema;
}

/*-------------------------------------------------------------------------*/

const CORE::CJsonSchema&
CPackProjectSchema::GetScriptSchema( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_schemaLock );
    if ( !g_scriptSchema.IsCompiled() )
        CompileSchema( GetScriptSchemaText(), "script", g_scriptSchema );
    return g_scriptSchema;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectSchema::GetProjectSchemaText( void )
{GUCEF_TRACE;

    return JoinLines( ProjectSchemaLines );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectSchema::GetPlatformProfileSchemaText( void )
{GUCEF_TRACE;

    return JoinLines( PlatformProfileSchemaLines );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProjectSchema::GetScriptSchemaText( void )
{GUCEF_TRACE;

    return JoinLines( ScriptSchemaLines );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectSchema::Validate( const CORE::CJsonSchema& schema, const CORE::CDataNode& document, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    CORE::CJsonSchemaValidator::TErrorVector errors;
    if ( CORE::CJsonSchemaValidator::Validate( schema, document, errors, 64, 0xFFFFFFFF ) )     // a project has thousands of items
        return true;
    for ( size_t i=0; i<errors.size(); ++i )
    {
        CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema, errors[ i ].message );
        problem.SetPlace( errors[ i ].instancePath );
        problems.push_back( problem );
    }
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
