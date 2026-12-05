/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#ifndef GUCEF_ANIMATION_TESTAPP_TESTANIMATIONSUPPORT_H
#define GUCEF_ANIMATION_TESTAPP_TESTANIMATIONSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Loads the JSON data store codec plugin from the module directory when it is not registered yet */
bool
LoadJsonCodecForTests( void );

bool
WriteJsonText( const GUCEF::CORE::CDataNode& tree, GUCEF::CORE::CString& text );

bool
ParseJsonText( const GUCEF::CORE::CString& text, GUCEF::CORE::CDataNode& tree );

/** The first node of the tree, the given one included, that has an attribute or child with this name */
const GUCEF::CORE::CDataNode*
FindNodeWithMember( const GUCEF::CORE::CDataNode& node, const char* name );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_TESTAPP_TESTANIMATIONSUPPORT_H ? */
