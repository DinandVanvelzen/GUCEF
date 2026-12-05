/*
 *  pluginglueSTEAM: Library that detects the Steam client, its libraries and the games installed through it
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

#ifndef GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#define GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_MACROS_H
#include "pluginglueSTEAM_macros.h"
#define GUCEF_PLUGINGLUE_STEAM_MACROS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUTHPLUGIN {
namespace STEAM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A folder and a name below it, joined with one '/'. Separators at the end of the folder are dropped first. The
 *  separator of Windows paths is accepted by every call that follows.
 */
GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CORE::CString
JoinPath( const CORE::CString& folder, const CORE::CString& name );

/** The text without the blanks, tabs and line ends at its start and its end */
GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CORE::CString
TrimBlanks( const CORE::CString& text );

/** Digits only, at most 20 of them, no sign: the text of a 64 bit number. False for anything else, and for a number that does not fit */
GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP bool
ParseDecimal( const CORE::CString& text, UInt64& value );

/**
 *  The folder as it is compared: every '\\' is a '/', separators at the end are dropped (a root is kept). With
 *  'foldCase' the letters are lower case as well, for platforms with file names that are not case sensitive.
 */
GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CORE::CString
NormalizeFolder( const CORE::CString& folder, bool foldCase );

/**
 *  Whether the text can be a single folder or file name of a file that came out of untrusted text: not empty, not
 *  "." or "..", no separator, no control character. A name that is not safe is never joined to a path.
 */
GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP bool
IsSafePathComponent( const CORE::CString& name );


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace AUTHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H ? */
