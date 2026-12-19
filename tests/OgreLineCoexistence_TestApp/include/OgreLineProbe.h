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

#ifndef GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINEPROBE_H
#define GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINEPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "OgreLineCoexistenceTestSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reaches the core library of one engine line without a header of the engine and without linking it: the library is
 *  opened by name and the few entries that the tests need are looked up by their mangled names, which carry the
 *  namespace of the line ("Ogre" or "OgreNext"). Every entry is a function that the engine exports.
 */
class COgreLineProbe
{
    public:

    explicit COgreLineProbe( EOgreLine line );

    ~COgreLineProbe();

    /** Opens the core library of the line and looks the entries up. False when the library is not there or an entry is not */
    bool Attach( void );

    void Detach( void );

    EOgreLine GetLine( void ) const;

    /** The core library of the line, NULL while not attached */
    void* GetModule( void ) const;

    /** The mangled name of a function of a class in the namespace of the line, for the argument types that the caller appends */
    GUCEF::CORE::CString
    MangleName( const GUCEF::CORE::CString& className, const GUCEF::CORE::CString& functionName, const GUCEF::CORE::CString& argumentTypes ) const;

    /** True when the core library of the line exports the symbol */
    bool HasSymbol( const GUCEF::CORE::CString& symbolName ) const;

    /** The Root of the line, NULL when there is none */
    void* GetRoot( void ) const;

    /** The mesh manager of the line, NULL when there is none */
    void* GetMeshManager( void ) const;

    /** Calls the entry of the resource manager that removes all resources, on the mesh manager. False when there is no mesh manager */
    bool RemoveAllMeshResources( void ) const;

    /** Makes a window on the Root of OgreNext, which the first window of the Root completes the initialisation with. NULL when it cannot be made */
    void* CreateRenderWindow( GUCEF::UInt32 width, GUCEF::UInt32 height );

    /** Makes a scene manager with the given number of worker threads on the Root of OgreNext, NULL when it cannot be made */
    void* CreateSceneManager( GUCEF::UInt32 workerThreadCount );

    /** Destroys a scene manager that CreateSceneManager made */
    void DestroySceneManager( void* sceneManager );

    private:

    COgreLineProbe( const COgreLineProbe& src );                /**< not implemented */
    COgreLineProbe& operator=( const COgreLineProbe& src );     /**< not implemented */

    private:

    EOgreLine m_line;
    void* m_module;
    void* ( *m_getRoot )( void );
    void* ( *m_getMeshManager )( void );
    void ( *m_removeAll )( void* resourceManager );
    void* ( *m_createSceneManager )( void* root, unsigned short typeMask, size_t workerThreadCount, const void* instanceName );
    void ( *m_destroySceneManager )( void* root, void* sceneManager );
    void* ( *m_createRenderWindow )( void* root, const void* name, unsigned int width, unsigned int height, bool fullScreen, const void* miscParams );
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINEPROBE_H ? */
