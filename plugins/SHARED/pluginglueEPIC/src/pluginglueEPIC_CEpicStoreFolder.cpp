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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#include "pluginglueEPIC_CEpicStoreFolder.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CEpicStoreFolder::MaxIdentityFileBytes;

/** The most files of the store folder that are looked at */
static const UInt32 MaxFilesLooked = 256;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Whether the lower case name ends in the suffix */
static bool
EndsWithSuffix( const CORE::CString& name, const char* suffix )
{GUCEF_TRACE;

    const CORE::CString lower = name.Lowercase();
    const size_t bytes = strlen( lower.C_String() );
    const size_t suffixBytes = strlen( suffix );
    return bytes > suffixBytes && 0 == strcmp( lower.C_String() + bytes - suffixBytes, suffix );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEpicStoreFolder::CEpicStoreFolder( void )
    : present( false )
    , manifestFiles()
    , hasStagedFiles( false )
    , hasIdentity( false )
    , identity()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEpicStoreFolder::Clear( void )
{GUCEF_TRACE;

    present = false;
    manifestFiles.clear();
    hasStagedFiles = false;
    hasIdentity = false;
    identity.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CEpicStoreFolder::Examine( const IEpicHostView& view, const CORE::CString& installRoot )
{GUCEF_TRACE;

    Clear();
    if ( installRoot.IsNULLOrEmpty() )
        return false;

    const CORE::CString folder = JoinPath( installRoot, ".egstore" );
    if ( !view.DirectoryExists( folder ) )
        return false;
    present = true;

    CORE::CString::StringVector names;
    view.ListDirectory( folder, names );
    for ( size_t i=0; i<names.size() && i<MaxFilesLooked; ++i )
    {
        if ( EndsWithSuffix( names[ i ], ".manifest" ) )
            manifestFiles.push_back( names[ i ] );
        else
        if ( !hasIdentity && EndsWithSuffix( names[ i ], ".mancpn" ) )
        {
            CORE::CString content;
            if ( view.ReadTextFile( JoinPath( folder, names[ i ] ), MaxIdentityFileBytes, content ) && identity.ReadStoreFolderIdentity( content ) )
                hasIdentity = true;
        }
    }

    CORE::CString::StringVector pending;
    hasStagedFiles = view.ListDirectory( JoinPath( folder, "Pending" ), pending ) && !pending.empty();
    return true;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
