/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#include "gucefGUI_EAutoUpdateMode.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The names, made on first use so the order of the static initializers of the modules never matters */
struct SAutoUpdateModeNames
{
    CString names[ AUTOUPDATEMODE_COUNT ];
    CString displayNames[ AUTOUPDATEMODE_COUNT ];

    SAutoUpdateModeNames( void )
    {
        names[ AUTOUPDATEMODE_OFF ] = "off";
        names[ AUTOUPDATEMODE_DOWNLOAD_ONLY ] = "downloadOnly";
        names[ AUTOUPDATEMODE_INSTALL ] = "install";
        displayNames[ AUTOUPDATEMODE_OFF ] = "Off";
        displayNames[ AUTOUPDATEMODE_DOWNLOAD_ONLY ] = "Download only";
        displayNames[ AUTOUPDATEMODE_INSTALL ] = "Download and install";
    }
};

const SAutoUpdateModeNames&
GetAutoUpdateModeNames( void )
{
    static const SAutoUpdateModeNames names;
    return names;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString&
AutoUpdateModeToString( EAutoUpdateMode mode )
{GUCEF_TRACE;

    if ( (UInt32) mode >= (UInt32) AUTOUPDATEMODE_COUNT )
        return CString::Empty;
    return GetAutoUpdateModeNames().names[ mode ];
}

/*-------------------------------------------------------------------------*/

const CString&
AutoUpdateModeToDisplayString( EAutoUpdateMode mode )
{GUCEF_TRACE;

    if ( (UInt32) mode >= (UInt32) AUTOUPDATEMODE_COUNT )
        return CString::Empty;
    return GetAutoUpdateModeNames().displayNames[ mode ];
}

/*-------------------------------------------------------------------------*/

EAutoUpdateMode
StringToAutoUpdateMode( const CString& name, EAutoUpdateMode fallback )
{GUCEF_TRACE;

    const SAutoUpdateModeNames& names = GetAutoUpdateModeNames();
    for ( UInt32 i=0; i<(UInt32) AUTOUPDATEMODE_COUNT; ++i )
        if ( names.names[ i ].Equals( name, false ) )
            return (EAutoUpdateMode) i;
    return fallback;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
