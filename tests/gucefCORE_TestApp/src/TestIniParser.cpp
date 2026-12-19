/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CINIPARSER_H
#include "gucefCORE_CIniParser.h"
#define GUCEF_CORE_CINIPARSER_H
#endif /* GUCEF_CORE_CINIPARSER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CINIDATASTORECODEC_H
#include "gucefCORE_CIniDataStoreCodec.h"
#define GUCEF_CORE_CINIDATASTORECODEC_H
#endif /* GUCEF_CORE_CINIDATASTORECODEC_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestIniParser.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const CORE::CString testIni1 =
"[SectionHeader1]\n"
"myKey1=myValue1\n"
"myKey2=myValue2\n\n"
"[SectionHeader2]\n"
"myKey3=myValue3\n"
"myKey4=myValue4";

static const CORE::CString testIni2 =
"[SectionHeader1\\SubSection1]\n"
"myKey1=myValue1\n"
"myKey2=myValue2\n\n"
"[SectionHeader1\\SubSection2]\n"
"myKey3=myValue3\n"
"myKey4=myValue4"
"[SectionHeader2]\n"
"myKey5=myValue5\n"
"myKey6=myValue6";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformIniParserTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING CIniParser TESTS" );
    
    GUCEF_TESTFW_SUITE_SCOPE( "CIniParser" );

    GUCEF_TESTFW_TESTCASE( "Test: INI file parsing" )
        try
        {
            CORE::CIniParser iniParser;
            ASSERT_TRUE( iniParser.LoadFrom( testIni1 ) );
            ASSERT_TRUE( iniParser.LoadFrom( testIni2 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // The text is handed to the parser by its bytes: Length() counts code points, so the end of a text with multi byte
    // characters was cut off
    GUCEF_TESTFW_TESTCASE( "Test: INI text with multi byte characters is parsed to its last byte" )
        try
        {
            CORE::CIniParser iniParser;
            const CORE::CString text( "[first]\nname=Gr\xC3\xBC\xC3\x9F" "e \xE2\x82\xAC\nlast=\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E\nend=done" );
            ASSERT_TRUE( iniParser.LoadFrom( text ) );
            ASSERT_TRUE( 1 == iniParser.GetData().size() );
            const CORE::CIniParser::TIniSection& section = iniParser.GetData()[ 0 ];
            ASSERT_TRUE( section.sectionData.GetValueAlways( "name" ).AsString() == "Gr\xC3\xBC\xC3\x9F" "e \xE2\x82\xAC" );
            ASSERT_TRUE( section.sectionData.GetValueAlways( "end" ).AsString() == "done" );
            ASSERT_TRUE( section.sectionData.GetValueAlways( "last" ).AsString() == "\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    // The sections of a nested tree are appended to the ini data while the sections above them are still being filled:
    // the entries after a nested section land in their own section, however many sections were added in between
    GUCEF_TESTFW_TESTCASE( "Test: nested data node tree is loaded into ini sections" )
        try
        {
            const UInt32 nestedSectionCount = 40;

            CORE::CDataNode root;
            CORE::CDataNode* outer = root.AddChild( "outer" );
            outer->AddChildWithValue( "first", "1" );
            for ( UInt32 i=0; i<nestedSectionCount; ++i )
            {
                CORE::CDataNode* inner = outer->AddChild( "inner" + CORE::ToString( i ) );
                inner->AddChildWithValue( "key", "value" + CORE::ToString( i ) );
                inner->AddChildWithValue( "more", "more" + CORE::ToString( i ) );
            }
            outer->AddChildWithValue( "last", "2" );

            CORE::CIniParser iniParser;
            ASSERT_TRUE( iniParser.LoadFrom( root ) );
            ASSERT_TRUE( nestedSectionCount+1 == iniParser.GetData().size() );

            const CORE::CIniParser::TIniSection& outerSection = iniParser.GetData()[ 0 ];
            ASSERT_TRUE( outerSection.sectionName == "outer" );
            ASSERT_TRUE( outerSection.sectionData.GetValueAlways( "first" ).AsString() == "1" );
            ASSERT_TRUE( outerSection.sectionData.GetValueAlways( "last" ).AsString() == "2" );

            for ( UInt32 i=0; i<nestedSectionCount; ++i )
            {
                const CORE::CIniParser::TIniSection& innerSection = iniParser.GetData()[ i+1 ];
                ASSERT_TRUE( innerSection.sectionName == "outer\\inner" + CORE::ToString( i ) );
                ASSERT_TRUE( innerSection.sectionData.GetValueAlways( "key" ).AsString() == "value" + CORE::ToString( i ) );
                ASSERT_TRUE( innerSection.sectionData.GetValueAlways( "more" ).AsString() == "more" + CORE::ToString( i ) );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: nested data node tree stored through the ini codec" )
        try
        {
            const UInt32 nestedSectionCount = 40;

            CORE::CDataNode root( "root" );
            CORE::CDataNode* outer = root.AddChild( "outer" );
            outer->AddChildWithValue( "first", "1" );
            for ( UInt32 i=0; i<nestedSectionCount; ++i )
            {
                CORE::CDataNode* inner = outer->AddChild( "inner" + CORE::ToString( i ) );
                inner->AddChildWithValue( "key", "value" + CORE::ToString( i ) );
            }
            outer->AddChildWithValue( "last", "2" );

            CORE::CDynamicBuffer buffer;
            CORE::CDynamicBufferAccess bufferAccess( &buffer, false );
            CORE::CIniDataStoreCodec codec;
            ASSERT_TRUE( codec.StoreDataTree( &root, &bufferAccess ) );
            ASSERT_TRUE( buffer.GetDataSize() > 0 );

            const CORE::CString iniText( buffer.AsConstTypePtr< char >(), buffer.GetDataSize() );

            CORE::CIniParser iniParser;
            ASSERT_TRUE( iniParser.LoadFrom( iniText ) );
            ASSERT_TRUE( nestedSectionCount+1 == iniParser.GetData().size() );
            ASSERT_TRUE( iniParser.GetData()[ 0 ].sectionData.GetValueAlways( "last" ).AsString() == "2" );
            ASSERT_TRUE( iniParser.GetData()[ nestedSectionCount ].sectionData.GetValueAlways( "key" ).AsString() == "value" + CORE::ToString( nestedSectionCount-1 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL CIniParser TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
