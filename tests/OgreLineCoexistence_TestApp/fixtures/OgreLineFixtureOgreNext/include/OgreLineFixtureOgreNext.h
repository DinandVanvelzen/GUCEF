/*
 *  OgreLineFixtureOgreNext: fixture plugin of the coexistence test, drives OgreNext without OgreNext types in its interface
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

#ifndef OGRELINEFIXTUREOGRENEXT_H
#define OGRELINEFIXTUREOGRENEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef OGRELINEFIXTUREOGRENEXT_MACROS_H
#include "OgreLineFixtureOgreNext_macros.h"
#define OGRELINEFIXTUREOGRENEXT_MACROS_H
#endif /* OGRELINEFIXTUREOGRENEXT_MACROS_H ? */

#include "IOgreLineFixture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Makes the fixture of OgreNext; the caller gives it back to OgreLineFixtureOgreNext_Destroy() */
extern "C" OGRELINEFIXTUREOGRENEXT_EXPORTSPEC IOgreLineFixture*
OgreLineFixtureOgreNext_Create( void );

extern "C" OGRELINEFIXTUREOGRENEXT_EXPORTSPEC void
OgreLineFixtureOgreNext_Destroy( IOgreLineFixture* fixture );

/*-------------------------------------------------------------------------*/

#endif /* OGRELINEFIXTUREOGRENEXT_H ? */
