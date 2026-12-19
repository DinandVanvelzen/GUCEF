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

#include <string>   /* the argument type of the scene manager entries of the engine, which are called through their mangled names */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "OgreLineProbe.h"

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

/** The mangled spelling of the argument that is a constant reference to the standard string */
const char* const ConstStringReferenceArgument = "RKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE";

/** The mangled spelling of the arguments of the window entry: a name, the size, the full screen flag and the optional parameters */
const char* const RenderWindowArguments = "RKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEEjjbPKNS_6StdMapIS6_S6_St4lessIS6_EEE";

/** The scene type mask of OgreNext that asks for the generic scene manager */
const unsigned short SceneTypeGeneric = 1;

template< typename FuncType >
FuncType
LookUpEntry( void* module, const CORE::CString& symbolName )
{GUCEF_TRACE;

    return reinterpret_cast< FuncType >( CORE::GetFunctionAddress( module, symbolName.C_String(), 0 ).funcPtr );
}

}

/*-------------------------------------------------------------------------*/

COgreLineProbe::COgreLineProbe( EOgreLine line )
    : m_line( line )
    , m_module( GUCEF_NULL )
    , m_getRoot( GUCEF_NULL )
    , m_getMeshManager( GUCEF_NULL )
    , m_removeAll( GUCEF_NULL )
    , m_createSceneManager( GUCEF_NULL )
    , m_destroySceneManager( GUCEF_NULL )
    , m_createRenderWindow( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreLineProbe::~COgreLineProbe()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreLineProbe::MangleName( const CORE::CString& className, const CORE::CString& functionName, const CORE::CString& argumentTypes ) const
{GUCEF_TRACE;

    const CORE::CString lineName = GetOgreLineName( m_line );
    return "_ZN" + CORE::UInt32ToString( lineName.ByteSize() - 1 ) + lineName +
                   CORE::UInt32ToString( className.ByteSize() - 1 ) + className +
                   CORE::UInt32ToString( functionName.ByteSize() - 1 ) + functionName + "E" + argumentTypes;
}

/*-------------------------------------------------------------------------*/

bool
COgreLineProbe::Attach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_module )
        return true;

    m_module = LoadTestModule( GetBuildModuleName( OGRELINE_OGRENEXT == m_line ? "OgreNextMain" : "Ogre" ) );
    if ( GUCEF_NULL == m_module )
        return false;

    m_getRoot = LookUpEntry< void* (*)( void ) >( m_module, MangleName( "Root", "getSingletonPtr", "v" ) );
    m_getMeshManager = LookUpEntry< void* (*)( void ) >( m_module, MangleName( "MeshManager", "getSingletonPtr", "v" ) );
    m_removeAll = LookUpEntry< void (*)( void* ) >( m_module, MangleName( "ResourceManager", "removeAll", "v" ) );
    if ( OGRELINE_OGRENEXT == m_line )
    {
        m_createSceneManager = LookUpEntry< void* (*)( void*, unsigned short, size_t, const void* ) >( m_module,
            MangleName( "Root", "createSceneManager", CORE::CString( "tm" ) + ConstStringReferenceArgument ) );
        m_destroySceneManager = LookUpEntry< void (*)( void*, void* ) >( m_module, MangleName( "Root", "destroySceneManager", "PNS_12SceneManagerE" ) );
        m_createRenderWindow = LookUpEntry< void* (*)( void*, const void*, unsigned int, unsigned int, bool, const void* ) >( m_module,
            MangleName( "Root", "createRenderWindow", RenderWindowArguments ) );
    }

    const bool complete = GUCEF_NULL != m_getRoot && GUCEF_NULL != m_getMeshManager && GUCEF_NULL != m_removeAll &&
        ( OGRELINE_OGRENEXT != m_line || ( GUCEF_NULL != m_createSceneManager && GUCEF_NULL != m_destroySceneManager && GUCEF_NULL != m_createRenderWindow ) );
    if ( !complete )
        Detach();
    return complete;
}

/*-------------------------------------------------------------------------*/

void
COgreLineProbe::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_module )
        CORE::UnloadModuleDynamicly( m_module );
    m_module = GUCEF_NULL;
    m_getRoot = GUCEF_NULL;
    m_getMeshManager = GUCEF_NULL;
    m_removeAll = GUCEF_NULL;
    m_createSceneManager = GUCEF_NULL;
    m_destroySceneManager = GUCEF_NULL;
    m_createRenderWindow = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

EOgreLine
COgreLineProbe::GetLine( void ) const
{GUCEF_TRACE;

    return m_line;
}

/*-------------------------------------------------------------------------*/

void*
COgreLineProbe::GetModule( void ) const
{GUCEF_TRACE;

    return m_module;
}

/*-------------------------------------------------------------------------*/

bool
COgreLineProbe::HasSymbol( const CORE::CString& symbolName ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_module && GUCEF_NULL != CORE::GetFunctionAddress( m_module, symbolName.C_String(), 0 ).funcPtr;
}

/*-------------------------------------------------------------------------*/

void*
COgreLineProbe::GetRoot( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_getRoot ? GUCEF_NULL : m_getRoot();
}

/*-------------------------------------------------------------------------*/

void*
COgreLineProbe::GetMeshManager( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == m_getMeshManager ? GUCEF_NULL : m_getMeshManager();
}

/*-------------------------------------------------------------------------*/

bool
COgreLineProbe::RemoveAllMeshResources( void ) const
{GUCEF_TRACE;

    void* meshManager = GetMeshManager();
    if ( GUCEF_NULL == meshManager || GUCEF_NULL == m_removeAll )
        return false;
    m_removeAll( meshManager );
    return true;
}

/*-------------------------------------------------------------------------*/

void*
COgreLineProbe::CreateRenderWindow( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    void* root = GetRoot();
    if ( GUCEF_NULL == root || GUCEF_NULL == m_createRenderWindow )
        return GUCEF_NULL;

    const std::string windowName = "OgreLineCoexistenceWindow";
    return m_createRenderWindow( root, &windowName, (unsigned int) width, (unsigned int) height, false, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void*
COgreLineProbe::CreateSceneManager( UInt32 workerThreadCount )
{GUCEF_TRACE;

    void* root = GetRoot();
    if ( GUCEF_NULL == root || GUCEF_NULL == m_createSceneManager )
        return GUCEF_NULL;

    const std::string instanceName;
    return m_createSceneManager( root, SceneTypeGeneric, (size_t) workerThreadCount, &instanceName );
}

/*-------------------------------------------------------------------------*/

void
COgreLineProbe::DestroySceneManager( void* sceneManager )
{GUCEF_TRACE;

    void* root = GetRoot();
    if ( GUCEF_NULL != root && GUCEF_NULL != m_destroySceneManager && GUCEF_NULL != sceneManager )
        m_destroySceneManager( root, sceneManager );
}

/*-------------------------------------------------------------------------*/
