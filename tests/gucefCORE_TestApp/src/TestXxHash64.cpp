/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CXXHASH64_H
#include "gucefCORE_CXxHash64.h"
#define GUCEF_CORE_CXXHASH64_H
#endif /* GUCEF_CORE_CXXHASH64_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestXxHash64.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformXxHash64Tests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING XxHash64 TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "XxHash64" );

    GUCEF_TESTFW_TESTCASE( "XxHash64: Short inputs give the values of the reference implementation" )
    try
    {
        ASSERT_TRUE( 0xEF46DB3751D8E999ULL == CORE::CXxHash64::Hash( "", 0 ) );
        ASSERT_TRUE( 0x44BC2CF5AD770999ULL == CORE::CXxHash64::Hash( "abc", 3 ) );
        ASSERT_TRUE( 0xBEA9CA8199328908ULL == CORE::CXxHash64::Hash( "abc", 3, 1 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "XxHash64: Inputs past the 32 byte stripes give the values of the reference implementation" )
    try
    {
        const char* key = "Type:GameObject->//RootNode/root0";
        ASSERT_TRUE( 0x0CC169D1E40D3D51ULL == CORE::CXxHash64::Hash( key, 33 ) );

        UInt8 bytes[ 100 ];
        for ( UInt32 i=0; i<100; ++i )
            bytes[ i ] = (UInt8) i;
        ASSERT_TRUE( 0x6AC1E58032166597ULL == CORE::CXxHash64::Hash( bytes, 100 ) );
        ASSERT_TRUE( 0x3B97D91EBA03E785ULL == CORE::CXxHash64::Hash( bytes, 100, 0x9E3779B97F4A7C15ULL ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
