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

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

/** A folder and a name below it, joined with one '/'. Separators at the end of the folder are dropped first */
GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CORE::CString
JoinPath( const CORE::CString& folder, const CORE::CString& name );

/** The text without the blanks, tabs and line ends at its start and its end */
GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CORE::CString
TrimBlanks( const CORE::CString& text );

/** The folder as it is compared: every backslash is a '/', separators at the end are dropped (a root is kept); with 'foldCase' lower case as well */
GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CORE::CString
NormalizeFolder( const CORE::CString& folder, bool foldCase );

/** The text of a name that is shown or compared: control characters removed, trimmed, at most maxBytes bytes of it (cut at the start of a code point) */
GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CORE::CString
MakeSafeText( const CORE::CString& text, UInt32 maxBytes );

/** Whether the two texts are the same when letters are compared without regard to case */
GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP bool
EqualsNoCase( const CORE::CString& a, const CORE::CString& b );


/**
 *  The argument in the form CommandLineToArgvW() reads back as that argument: in double quotes when it is empty or has a
 *  blank or a quote in it, a quote after backslashes preceded by a backslash for each of them and one more. The result can
 *  hold a secret when the argument does: the caller wipes it (CORE::SecureWipeString()) when it is done.
 */
GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CORE::CString
QuoteArgument( const CORE::CString& argument );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */
