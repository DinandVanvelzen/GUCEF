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

#ifndef GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINEFIXTUREMODULE_H
#define GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINEFIXTUREMODULE_H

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
#include "IOgreLineFixture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The fixture plugin of a line, loaded beside the test application; the test code reaches the line through its interface only */
class COgreLineFixtureModule
{
    public:

    explicit COgreLineFixtureModule( EOgreLine line );

    ~COgreLineFixtureModule();

    /** Loads the module and makes the fixture. False when the module or its entries are not there */
    bool Attach( void );

    /** Gives the fixture back and unloads the module */
    void Detach( void );

    EOgreLine GetLine( void ) const;

    /** The fixture, NULL while not attached */
    IOgreLineFixture* GetFixture( void ) const;

    private:

    COgreLineFixtureModule( const COgreLineFixtureModule& src );                /**< not implemented */
    COgreLineFixtureModule& operator=( const COgreLineFixtureModule& src );     /**< not implemented */

    private:

    EOgreLine m_line;
    void* m_module;
    IOgreLineFixture* m_fixture;
    void ( *m_destroy )( IOgreLineFixture* fixture );
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINEFIXTUREMODULE_H ? */
