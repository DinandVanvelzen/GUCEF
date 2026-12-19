/*
 *  OgreLineFixtureOgre: fixture plugin of the coexistence test, drives Ogre 1.x without Ogre types in its interface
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

#include "OgreLineFixtureOgre.h"
#include "OgreLineFixtureOgre_CFixture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

IOgreLineFixture*
OgreLineFixtureOgre_Create( void )
{GUCEF_TRACE;

    return new GUCEF::OGRELINEFIXTUREOGRE::CFixture();
}

/*-------------------------------------------------------------------------*/

void
OgreLineFixtureOgre_Destroy( IOgreLineFixture* fixture )
{GUCEF_TRACE;

    delete fixture;
}

/*-------------------------------------------------------------------------*/
