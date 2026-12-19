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

#ifndef OGRELINEFIXTUREOGRE_H
#define OGRELINEFIXTUREOGRE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef OGRELINEFIXTUREOGRE_MACROS_H
#include "OgreLineFixtureOgre_macros.h"
#define OGRELINEFIXTUREOGRE_MACROS_H
#endif /* OGRELINEFIXTUREOGRE_MACROS_H ? */

#include "IOgreLineFixture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Makes the fixture of Ogre 1.x; the caller gives it back to OgreLineFixtureOgre_Destroy() */
extern "C" OGRELINEFIXTUREOGRE_EXPORTSPEC IOgreLineFixture*
OgreLineFixtureOgre_Create( void );

extern "C" OGRELINEFIXTUREOGRE_EXPORTSPEC void
OgreLineFixtureOgre_Destroy( IOgreLineFixture* fixture );

/*-------------------------------------------------------------------------*/

#endif /* OGRELINEFIXTUREOGRE_H ? */
