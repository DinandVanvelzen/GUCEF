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

#ifndef GUCEF_CORE_CDYNAMICBUFFERSTRINGSTREAM_H
#include "gucefCORE_CDynamicBufferStringStream.h"
#define GUCEF_CORE_CDYNAMICBUFFERSTRINGSTREAM_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERSTRINGSTREAM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDynamicBufferSwap.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------*/

void
PerformDynamicBufferStringStreamTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING CDynamicBufferStringStream TESTS" );
    
    GUCEF_TESTFW_SUITE_SCOPE( "CDynamicBufferStringStream" );

    GUCEF_TESTFW_TESTCASE( "Test 1: Basic setup and stream operations" )
        try
        {       
            // Check basic setup
            
            CORE::CDynamicBufferStringStream stream;
            ASSERT_TRUE( GUCEF_NULL == stream.GetBufferPtr() );
            ASSERT_TRUE( 0 == stream.GetBufferSize() );
            ASSERT_TRUE( 0 == stream.GetDataSize() );                
            //ASSERT_TRUE( stream.eof() );  // false on init :/ 
            ASSERT_TRUE( stream.Eof() );
            ASSERT_TRUE( GUCEF_NULL != stream.CStyleAccess() );
            ASSERT_TRUE( 0 == stream.Tell() );

            // Attempt to write variables
            
            Int8     a = 1;
            UInt8    b = 2;
            Int16    c = 3;
            UInt16   d = 4;
            Int32    e = 5;
            UInt32   f = 6;
            Int64    g = 7;
            UInt64   h = 8;

            stream << (int)a << ',' << (int)b << ',' << c << ',' << d << ',' << e << ',' << f << ',' << g << ',' << h;

            // one byte per character, also for those that are written one at a time
            ASSERT_TRUE( 15 == stream.GetDataSize() );
            ASSERT_TRUE( 0 == memcmp( stream.GetConstBufferPtr(), "1,2,3,4,5,6,7,8", 15 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test 2: Reading one character at a time" )
        try
        {
            CORE::CDynamicBufferStringStream stream;
            stream << "12" << ',' << "a b";
            ASSERT_TRUE( 6 == stream.GetDataSize() );
            stream.seekg( 0 );

            ASSERT_TRUE( '1' == stream.peek() );
            ASSERT_TRUE( '1' == stream.peek() );    // a peek does not take the character
            int number = 0;
            stream >> number;
            ASSERT_TRUE( 12 == number );
            ASSERT_TRUE( ',' == stream.get() );
            std::string word;
            stream >> word;
            ASSERT_TRUE( "a" == word );
            stream >> word;
            ASSERT_TRUE( "b" == word );
            ASSERT_TRUE( stream.eof() );
            stream.clear();
            ASSERT_TRUE( std::char_traits< char >::eof() == stream.get() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL CDynamicBufferStringStream TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
