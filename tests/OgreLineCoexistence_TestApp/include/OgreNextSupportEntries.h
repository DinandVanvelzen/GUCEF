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

#ifndef GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRENEXTSUPPORTENTRIES_H
#define GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRENEXTSUPPORTENTRIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The entries of the support library of OgreNext that the tests use, reached through the exported names of the loaded
 *  module: the constructors and destructors of the stack objects that take the line lock (COgreNextLineLockScope, the
 *  lock of the threads that work on the managers of the Root, and COgreNextRenderContextScope, the entry of GUCEF code
 *  into the line, which takes the lock first) and the initialisation of the Root.
 */
class COgreNextSupportEntries
{
    public:

    COgreNextSupportEntries( void );

    ~COgreNextSupportEntries();

    /** Opens the support library of OgreNext by its module name and looks the constructors and destructors up */
    bool Attach( void );

    void Detach( void );

    /** Initialises the OgreNext Root on the first render system that is available, through the root setup of the support library. True when it is initialised */
    bool InitialiseRoot( void ) const;

    /** Registers the HLMS of OgreNext through the root setup of the support library, which a scene manager needs. True when they are registered */
    bool RegisterHlms( void ) const;

    private:

    friend class COgreNextEntryScope;

    COgreNextSupportEntries( const COgreNextSupportEntries& src );                /**< not implemented */
    COgreNextSupportEntries& operator=( const COgreNextSupportEntries& src );     /**< not implemented */

    private:

    void* m_module;
    void ( *m_makeLineLockScope )( void* storage );
    void ( *m_destroyLineLockScope )( void* storage );
    void ( *m_makeRenderContextScope )( void* storage );
    void ( *m_destroyRenderContextScope )( void* storage );
    void* ( *m_getGlobal )( void );
    void* ( *m_getRootSetup )( void* global );
    bool ( *m_initialiseRoot )( void* rootSetup );
    bool ( *m_registerHlms )( void* rootSetup );
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRENEXTSUPPORTENTRIES_H ? */
