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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#include "pluginglueSTEAM_CSystemSteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H
#include "pluginglueSTEAM_CSteamLocalDetector.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#include "pluginglueSTEAM_TextUtils.h"
#define GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H ? */

#include "pluginglueSTEAM_CSteamDeckDetector.h"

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

/** The value of 'key' in the text of an os-release style file (KEY=value or KEY="value" per line), without quotes; empty when there is no such line */
static CORE::CString
GetOsReleaseValue( const CORE::CString& text, const char* key )
{GUCEF_TRACE;

    const char* chars = text.C_String();
    if ( GUCEF_NULL == chars )
        return CORE::CString::Empty;
    const size_t keyBytes = strlen( key );
    const char* line = chars;
    while ( '\0' != *line )
    {
        const char* end = line;
        while ( '\0' != *end && '\n' != *end )
            ++end;
        if ( (size_t)( end - line ) > keyBytes && 0 == strncmp( line, key, keyBytes ) && '=' == line[ keyBytes ] )
        {
            // the line end of a file with CRLF line ends and blanks around the value are not part of it
            const CORE::CString trimmed = TrimBlanks( CORE::CString( line + keyBytes + 1, (UInt32)( end - line - keyBytes - 1 ) ) );
            const char* value = trimmed.C_String();
            size_t valueBytes = strlen( value );
            if ( valueBytes >= 2 && ( ( '"' == value[ 0 ] && '"' == value[ valueBytes - 1 ] ) || ( '\'' == value[ 0 ] && '\'' == value[ valueBytes - 1 ] ) ) )
                return CORE::CString( value + 1, (UInt32)( valueBytes - 2 ) );
            return trimmed;
        }
        line = '\0' == *end ? end : end + 1;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSteamDeckDetector::CSteamDeckDetector( const ISteamHostView* view )
    : m_view( view )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_view )
        m_view = &CSystemSteamHostView::Instance();
}

/*-------------------------------------------------------------------------*/

CSteamDeckDetector::~CSteamDeckDetector()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteamDeckDetector::SetHostView( const ISteamHostView* view )
{GUCEF_TRACE;

    m_view = GUCEF_NULL != view ? view : &CSystemSteamHostView::Instance();
}

/*-------------------------------------------------------------------------*/

bool
CSteamDeckDetector::Detect( CSteamDeckInfo& info ) const
{GUCEF_TRACE;

    info.Clear();
    if ( STEAMHOST_LINUX != m_view->GetPlatform() )
        return false;

    info.steamDeckVariable = "1" == TrimBlanks( m_view->GetEnvironmentValue( "SteamDeck" ) );
    info.steamOsVariable = "1" == TrimBlanks( m_view->GetEnvironmentValue( "SteamOS" ) );
    info.gamepadUiVariable = "1" == TrimBlanks( m_view->GetEnvironmentValue( "SteamGamepadUI" ) );

    CORE::CString content;
    if ( m_view->ReadTextFile( "/etc/os-release", 16 * 1024, content ) )
    {
        info.osReleaseSteamOs = GetOsReleaseValue( content, "ID" ).Lowercase() == "steamos" ||
                                GetOsReleaseValue( content, "VARIANT_ID" ).Lowercase() == "steamdeck";
    }
    if ( m_view->ReadTextFile( "/sys/devices/virtual/dmi/id/board_vendor", 256, content ) )
        info.boardVendorValve = TrimBlanks( content ).Lowercase() == "valve";
    if ( m_view->ReadTextFile( "/sys/devices/virtual/dmi/id/board_name", 256, content ) )
        info.boardName = CSteamLocalDetector::MakeSafeName( content, 64 );

    return info.IsSteamDeck() || info.IsSteamOs();
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace AUTHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
