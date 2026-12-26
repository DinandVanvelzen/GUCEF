/*
 *  guidriverMyGUI_TestApp: Application for testing the CEGUI GUI driver and its Lua scripting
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

extern "C" {
#include "lua.h"
#include "lualib.h"
#include "lauxlib.h"
}

#include "guidriverCEGUI_TestCommon.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformLuaTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Lua library" );

    GUCEF_TESTFW_TESTCASE( "The library is the version its header names and runs a script with the standard libraries" )
    try
    {
        lua_State* state = luaL_newstate();
        ASSERT_TRUE( GUCEF_NULL != state );
        ASSERT_TRUE( (lua_Number) LUA_VERSION_NUM == lua_version( state ) );
        luaL_openlibs( state );

        ASSERT_TRUE( LUA_OK == luaL_dostring( state, "local sum = 0; for i, v in ipairs( { 1, 2, 3, 4 } ) do sum = sum + v end; return sum, string.rep( 'ab', 3 ), 7 // 2, math.type( 1 )" ) );
        ASSERT_TRUE( 4 == lua_gettop( state ) );
        ASSERT_TRUE( 10 == lua_tointeger( state, 1 ) );
        ASSERT_TRUE( GUCEF::CORE::CString( "ababab" ) == lua_tostring( state, 2 ) );
        ASSERT_TRUE( 3 == lua_tointeger( state, 3 ) );
        ASSERT_TRUE( GUCEF::CORE::CString( "integer" ) == lua_tostring( state, 4 ) );
        lua_close( state );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A script with an error gives a message and leaves the state usable" )
    try
    {
        lua_State* state = luaL_newstate();
        ASSERT_TRUE( GUCEF_NULL != state );
        luaL_openlibs( state );
        ASSERT_TRUE( LUA_ERRSYNTAX == luaL_loadstring( state, "this is not a script" ) );
        lua_pop( state, 1 );
        ASSERT_TRUE( LUA_OK != luaL_dostring( state, "error( 'on purpose' )" ) );
        ASSERT_TRUE( GUCEF::CORE::CString( lua_tostring( state, -1 ) ).HasSubstr( "on purpose" ) >= 0 );
        lua_settop( state, 0 );
        ASSERT_TRUE( LUA_OK == luaL_dostring( state, "return 5" ) );
        ASSERT_TRUE( 5 == lua_tointeger( state, -1 ) );
        lua_close( state );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
