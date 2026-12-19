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

#include <string.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "OgreLineCoexistenceTestSupport.h"
#include "OgreNextSupportEntries.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef void ( *TScopeFunc )( void* storage );

/** The mangled name of the constructor or the destructor of a class of GUCEF::PLUGINGLUE::OGRENEXT, the form without arguments */
CORE::CString
MangleSpecialMember( const CORE::CString& className, const CORE::CString& kind )
{GUCEF_TRACE;

    return "_ZN5GUCEF10PLUGINGLUE8OGRENEXT" + CORE::UInt32ToString( className.ByteSize() - 1 ) + className + kind + "Ev";
}

/*-------------------------------------------------------------------------*/

TScopeFunc
LookUpScopeFunc( void* module, const CORE::CString& symbolName )
{GUCEF_TRACE;

    return reinterpret_cast< TScopeFunc >( CORE::GetFunctionAddress( module, symbolName.C_String(), 0 ).funcPtr );
}

}

/*-------------------------------------------------------------------------*/

COgreNextSupportEntries::COgreNextSupportEntries( void )
    : m_module( GUCEF_NULL )
    , m_makeLineLockScope( GUCEF_NULL )
    , m_destroyLineLockScope( GUCEF_NULL )
    , m_makeRenderContextScope( GUCEF_NULL )
    , m_destroyRenderContextScope( GUCEF_NULL )
    , m_getGlobal( GUCEF_NULL )
    , m_getRootSetup( GUCEF_NULL )
    , m_initialiseRoot( GUCEF_NULL )
    , m_registerHlms( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextSupportEntries::~COgreNextSupportEntries()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSupportEntries::Attach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_module )
        return true;

    m_module = LoadTestModule( GetBuildModuleName( GetOgreLineSupportModuleName( OGRELINE_OGRENEXT ) ) );
    if ( GUCEF_NULL == m_module )
        return false;

    m_makeLineLockScope = LookUpScopeFunc( m_module, MangleSpecialMember( "COgreNextLineLockScope", "C1" ) );
    m_destroyLineLockScope = LookUpScopeFunc( m_module, MangleSpecialMember( "COgreNextLineLockScope", "D1" ) );
    m_makeRenderContextScope = LookUpScopeFunc( m_module, MangleSpecialMember( "COgreNextRenderContextScope", "C1" ) );
    m_destroyRenderContextScope = LookUpScopeFunc( m_module, MangleSpecialMember( "COgreNextRenderContextScope", "D1" ) );

    m_getGlobal = reinterpret_cast< void* (*)( void ) >( CORE::GetFunctionAddress( m_module,
        "_ZN5GUCEF10PLUGINGLUE8OGRENEXT15COgreNextGlobal8InstanceEv", 0 ).funcPtr );
    m_getRootSetup = reinterpret_cast< void* (*)( void* ) >( CORE::GetFunctionAddress( m_module,
        "_ZN5GUCEF10PLUGINGLUE8OGRENEXT15COgreNextGlobal12GetRootSetupEv", 0 ).funcPtr );
    m_initialiseRoot = reinterpret_cast< bool (*)( void* ) >( CORE::GetFunctionAddress( m_module,
        "_ZN5GUCEF10PLUGINGLUE8OGRENEXT18COgreNextRootSetup14InitialiseRootEv", 0 ).funcPtr );

    m_registerHlms = reinterpret_cast< bool (*)( void* ) >( CORE::GetFunctionAddress( m_module,
        "_ZN5GUCEF10PLUGINGLUE8OGRENEXT18COgreNextRootSetup12RegisterHlmsEv", 0 ).funcPtr );

    const bool complete = GUCEF_NULL != m_registerHlms && GUCEF_NULL != m_getGlobal && GUCEF_NULL != m_getRootSetup && GUCEF_NULL != m_initialiseRoot &&
                          GUCEF_NULL != m_makeLineLockScope && GUCEF_NULL != m_destroyLineLockScope &&
                          GUCEF_NULL != m_makeRenderContextScope && GUCEF_NULL != m_destroyRenderContextScope;
    if ( !complete )
        Detach();
    return complete;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSupportEntries::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_module )
        CORE::UnloadModuleDynamicly( m_module );
    m_module = GUCEF_NULL;
    m_makeLineLockScope = GUCEF_NULL;
    m_destroyLineLockScope = GUCEF_NULL;
    m_makeRenderContextScope = GUCEF_NULL;
    m_destroyRenderContextScope = GUCEF_NULL;
    m_getGlobal = GUCEF_NULL;
    m_getRootSetup = GUCEF_NULL;
    m_initialiseRoot = GUCEF_NULL;
    m_registerHlms = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSupportEntries::InitialiseRoot( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_module )
        return false;
    return m_initialiseRoot( m_getRootSetup( m_getGlobal() ) );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSupportEntries::RegisterHlms( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_module )
        return false;
    return m_registerHlms( m_getRootSetup( m_getGlobal() ) );
}

/*-------------------------------------------------------------------------*/
