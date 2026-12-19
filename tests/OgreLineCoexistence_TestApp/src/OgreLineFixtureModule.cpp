/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "OgreLineFixtureModule.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreLineFixtureModule::COgreLineFixtureModule( EOgreLine line )
    : m_line( line )
    , m_module( GUCEF_NULL )
    , m_fixture( GUCEF_NULL )
    , m_destroy( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreLineFixtureModule::~COgreLineFixtureModule()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

bool
COgreLineFixtureModule::Attach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_fixture )
        return true;

    const CORE::CString moduleName = OGRELINE_OGRENEXT == m_line ? "OgreLineFixtureOgreNext" : "OgreLineFixtureOgre";
    m_module = LoadTestModule( GetBuildModuleName( moduleName ) );
    if ( GUCEF_NULL == m_module )
        return false;

    typedef IOgreLineFixture* ( *TCreateFunction )( void );
    TCreateFunction create = reinterpret_cast< TCreateFunction >( CORE::GetFunctionAddress( m_module, ( moduleName + "_Create" ).C_String(), 0 ).funcPtr );
    m_destroy = reinterpret_cast< void ( * )( IOgreLineFixture* ) >( CORE::GetFunctionAddress( m_module, ( moduleName + "_Destroy" ).C_String(), 0 ).funcPtr );
    if ( GUCEF_NULL == create || GUCEF_NULL == m_destroy )
    {
        Detach();
        return false;
    }
    m_fixture = create();
    if ( GUCEF_NULL == m_fixture )
    {
        Detach();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreLineFixtureModule::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_fixture && GUCEF_NULL != m_destroy )
        m_destroy( m_fixture );
    m_fixture = GUCEF_NULL;
    m_destroy = GUCEF_NULL;
    if ( GUCEF_NULL != m_module )
        CORE::UnloadModuleDynamicly( m_module );
    m_module = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

EOgreLine
COgreLineFixtureModule::GetLine( void ) const
{GUCEF_TRACE;

    return m_line;
}

/*-------------------------------------------------------------------------*/

IOgreLineFixture*
COgreLineFixtureModule::GetFixture( void ) const
{GUCEF_TRACE;

    return m_fixture;
}

/*-------------------------------------------------------------------------*/
