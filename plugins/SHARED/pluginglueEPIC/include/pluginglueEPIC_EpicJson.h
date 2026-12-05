/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#ifndef GUCEF_PLUGINGLUE_EPIC_EPICJSON_H
#define GUCEF_PLUGINGLUE_EPIC_EPICJSON_H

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

#ifndef GUCEF_PLUGINGLUE_EPIC_MACROS_H
#include "pluginglueEPIC_macros.h"
#define GUCEF_PLUGINGLUE_EPIC_MACROS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Parses the json text with the json codec of the process (a data store codec plugin that the application loads). The
 *  syntax is checked first, with a nesting limit, so that text that is cut short, has too much nesting or is not json at
 *  all never reaches the codec. False for that, for text larger than maxBytes and when the process has no json codec.
 */
GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP bool
ParseJsonText( const CORE::CString& text, UInt32 maxBytes, CORE::CDataNode& root );

/** The node of the document that has the member: the root, or one of its children when the codec gives the document as the only child. GUCEF_NULL when there is none */
GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP const CORE::CDataNode*
FindNodeWithMember( const CORE::CDataNode& root, const CORE::CString& name );

/** The text of the member (not case sensitive), control characters removed, at most maxBytes bytes; empty when there is none */
GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CORE::CString
GetJsonText( const CORE::CDataNode& node, const CORE::CString& name, UInt32 maxBytes );

/** The boolean member (not case sensitive): true, "true" or 1 is true; the default when the member is not there */
GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP bool
GetJsonBool( const CORE::CDataNode& node, const CORE::CString& name, bool defaultValue );


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_EPIC_EPICJSON_H ? */
