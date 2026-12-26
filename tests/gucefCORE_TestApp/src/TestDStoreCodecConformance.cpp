/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCanonicalText.h"
#include "TestJsonCodecConformance.h"
#include "TestXmlCodecConformance.h"
#include "TestDStoreCodecStoreResult.h"
#include "TestDStoreCodecConformance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace CORETEST {

bool
ReadWithCodec( const TConformanceCodecPtr& codec, const char* bytes, UInt32 byteCount, CORE::CDataNode& tree )
{GUCEF_TRACE;

    tree.Clear();
    CORE::CDynamicBuffer buffer;
    if ( byteCount > 0 )
        buffer.CopyFrom( byteCount, bytes );
    CORE::CDynamicBufferAccess access( buffer );
    TConformanceCodecPtr reader( codec );
    return reader->BuildDataTree( &tree, &access );
}

/*-------------------------------------------------------------------------*/

bool
WriteWithCodec( const TConformanceCodecPtr& codec, const CORE::CDataNode& tree, CORE::CDynamicBuffer& document )
{GUCEF_TRACE;

    document.Clear();
    CORE::CDynamicBufferAccess access( &document, false );
    TConformanceCodecPtr writer( codec );
    return writer->StoreDataTree( &tree, &access );
}

/*-------------------------------------------------------------------------*/

CORE::CString
DocumentForLog( const char* bytes, UInt32 byteCount )
{GUCEF_TRACE;

    const UInt32 shown = byteCount > 400 ? 400 : byteCount;
    CORE::CString text = CanonicalText( bytes, shown );
    if ( shown < byteCount )
        text += " ...";
    return text;
}

}; /* namespace CORETEST */

/*-------------------------------------------------------------------------*/

using namespace CORETEST;

/*-------------------------------------------------------------------------*/

// the group the plugins are loaded in by these tests, its own so that unloading it touches nothing else
static const char* ConformancePluginGroup = "dstore_conformance_tests";

typedef void ( *TConformanceTests )( const TConformanceCodecPtr& codec );

/*-------------------------------------------------------------------------*/

static void
TestStoreResult( const TConformanceCodecPtr& codec )
{GUCEF_TRACE;

    PerformDStoreCodecStoreResultTests( codec );
}

/*-------------------------------------------------------------------------*/

static void
TestStoreRefused( const TConformanceCodecPtr& codec )
{GUCEF_TRACE;

    PerformDStoreCodecStoreRefusedTests( codec );
}

/*-------------------------------------------------------------------------*/

static bool
LoadProvider( const CORE::CString& pluginName )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString firstPluginPath = CORE::CString( "$MODULEDIR$/" ) + pluginName + "_d";
    const CORE::CString secondPluginPath = CORE::CString( "$MODULEDIR$/" ) + pluginName;
    #else
    const CORE::CString firstPluginPath = CORE::CString( "$MODULEDIR$/" ) + pluginName;
    const CORE::CString secondPluginPath = CORE::CString( "$MODULEDIR$/" ) + pluginName + "_d";
    #endif

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( firstPluginPath, ConformancePluginGroup, true ) ||
           pluginControl.AddPluginFromDir( secondPluginPath, ConformancePluginGroup, true );
}

/*-------------------------------------------------------------------------*/

/** Tests every codec registered for the type, whatever the case of the name it is registered with. Gives their number */
static UInt32
TestRegisteredCodecs( const CORE::CString& codecType, TConformanceTests tests )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    CORE::CString::StringVector names;
    registry.GetRegisteredObjNames( names );
    UInt32 count = 0;
    for ( size_t i=0; i<names.size(); ++i )
    {
        TConformanceCodecPtr codec;
        if ( !registry.TryLookup( names[ i ], codec, true ) || codec.IsNULL() )
            continue;
        if ( !names[ i ].Equals( codecType, false ) && !codec->GetTypeName().Equals( codecType, false ) )
            continue;

        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Conformance of codec type \"" << names[ i ] << "\": " << codec->GetName() );
        tests( codec );
        ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/**
 *  Tests the codecs that are registered and then those of each provider that is not loaded yet. The registry holds one
 *  codec per name: a second provider is only registered while the first is not loaded, so each is unloaded after its tests
 */
static void
TestCodecType( const CORE::CString& codecType, const char* const* providers, TConformanceTests tests )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();

    UInt32 count = TestRegisteredCodecs( codecType, tests );
    const bool isProvidedByOthers = count > 0;
    CORE::CString providerNames;
    for ( const char* const* provider=providers; GUCEF_NULL != *provider; ++provider )
    {
        providerNames += CORE::CString( " " ) + *provider;
        if ( isProvidedByOthers )
            continue;
        TConformanceCodecPtr codec;
        if ( LoadProvider( *provider ) && registry.TryLookup( codecType, codec, false ) )
        {
            codec.Unlink();
            count += TestRegisteredCodecs( codecType, tests );
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Conformance of codec type \"" << codecType << "\": plugin " << *provider << " is not available" );
        }
        pluginControl.UnloadPluginGroup( ConformancePluginGroup );
    }

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "Codec conformance: a codec for \"" ) + codecType + "\" was tested" ).C_String() )
        GUCEF_TESTFW_SKIP_IF( 0 == count, ( CORE::CString( "no codec of type " ) + codecType + " is registered, NOTHING of its conformance is tested. Plugins:" + providerNames ).C_String() );
        ASSERT_TRUE( count > 0 );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformDStoreCodecConformanceTests( void )
{GUCEF_TRACE;

    static const char* const jsonProviders[] = { "dstorepluginJSONPARSER", GUCEF_NULL };
    static const char* const xmlProviders[] = { "dstorepluginPARSIFALXML", GUCEF_NULL };
    static const char* const yamlProviders[] = { "dstorepluginYAML", GUCEF_NULL };
    static const char* const noProviders[] = { GUCEF_NULL };

    GUCEF_TESTFW_SUITE_SCOPE( "DStoreCodecConformance" );

    TestCodecType( "json", jsonProviders, &PerformJsonCodecConformanceTests );
    TestCodecType( "xml", xmlProviders, &PerformXmlCodecConformanceTests );

    TestCodecType( "json", jsonProviders, &TestStoreResult );
    TestCodecType( "xml", xmlProviders, &TestStoreResult );
    TestCodecType( "ini", noProviders, &TestStoreResult );
    TestCodecType( "dnc", noProviders, &TestStoreResult );
    TestCodecType( "yaml", yamlProviders, &TestStoreRefused );

    CORE::CLogStreamScope::FlushLogs();
}

/*-------------------------------------------------------------------------*/

