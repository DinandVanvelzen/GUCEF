/*
 *  devicecontrolpluginWIIM: Device control backend for WiiM (LinkPlay) streamers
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

#include <stdlib.h>
#include <map>
#include <string>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_WEB_CWEBJSON_H
#include "gucefWEB_CWebJson.h"
#define GUCEF_WEB_CWEBJSON_H
#endif /* GUCEF_WEB_CWEBJSON_H ? */

#include "devicecontrolpluginWIIM_CLinkPlayProtocol.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROLPLUGIN {
namespace WIIM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** An input of the LinkPlay API: its bit in plm_support, its switchmode name, the source name and its playback modes */
struct SInputDefinition
{
    UInt32 flag;
    const char* switchMode;
    const char* name;
    Int32 modes[ 3 ];               /**< ended by 0 */
};

/** The inputs as python-linkplay knows them (InputMode, PlayingMode, PLAY_MODE_SEND_MAP); Wi-Fi is always there */
const SInputDefinition g_inputs[] =
{
    { 0x0,      "wifi",             "Wi-Fi",                { 10, 20, 0 } },
    { 0x2,      "line-in",          "Line In",              { 40, 0, 0 } },
    { 0x4,      "bluetooth",        "Bluetooth",            { 41, 0, 0 } },
    { 0x8,      "udisk",            "USB",                  { 11, 21, 0 } },
    { 0x10,     "optical",          "Optical",              { 43, 0, 0 } },
    { 0x20,     "RCA",              "RCA",                  { 44, 0, 0 } },
    { 0x40,     "co-axial",         "Coaxial",              { 45, 0, 0 } },
    { 0x80,     "FM",               "FM",                   { 46, 0, 0 } },
    { 0x100,    "line-in2",         "Line In 2",            { 47, 0, 0 } },
    { 0x200,    "XLR",              "XLR",                  { 48, 0, 0 } },
    { 0x400,    "HDMI",             "HDMI",                 { 49, 0, 0 } },
    { 0x800,    "cd",               "CD",                   { 50, 0, 0 } },
    { 0x2000,   "TFcard",           "TF Card",              { 16, 52, 0 } },
    { 0x4000,   "extern_bluetooth", "External Bluetooth",   { 53, 0, 0 } },
    { 0x8000,   "PCUSB",            "USB DAC",              { 51, 0, 0 } },
    { 0x10000,  "phono",            "Phono",                { 54, 0, 0 } },
    { 0x40000,  "optical2",         "Optical 2",            { 56, 0, 0 } },
    { 0x80000,  "co-axial2",        "Coaxial 2",            { 57, 0, 0 } },
    { 0x400000, "ARC",              "ARC",                  { 58, 0, 0 } },
    { 0x0,      GUCEF_NULL,         GUCEF_NULL,             { 0, 0, 0 } }
};

/** The inputs a device that does not send plm_support has: those of the WiiM API document */
const UInt32 g_defaultInputFlags = 0x2 | 0x4 | 0x8 | 0x10;

/** Playback over the network that cannot be selected as an input */
struct SModeName
{
    Int32 mode;
    const char* name;
};
const SModeName g_streamModes[] =
{
    { 1, "AirPlay" },
    { 2, "DLNA" },
    { 3, "QPlay" },
    { 31, "Spotify" },
    { 32, "TIDAL" },
    { 36, "Qobuz" },
    { 60, "Talk" },
    { 99, "Group" },
    { 0, GUCEF_NULL }
};

/*-------------------------------------------------------------------------*/

CORE::CString
Text( const CORE::CDataNode& object, const char* name )
{GUCEF_TRACE;
    const CORE::CVariant& value = object.GetAttributeValue( name );
    if ( value.IsNULLOrEmpty() || value.IsNULL() )
        return CORE::CString::Empty;
    return value.AsString();
}

/*-------------------------------------------------------------------------*/

CORE::CString
Trimmed( const CORE::CString& text )
{GUCEF_TRACE;
    std::string value( text.C_String() );
    std::string::size_type first = value.find_first_not_of( " \t\r\n" );
    if ( std::string::npos == first )
        return CORE::CString::Empty;
    std::string::size_type last = value.find_last_not_of( " \t\r\n" );
    return CORE::CString( value.substr( first, last - first + 1 ).c_str() );
}

/*-------------------------------------------------------------------------*/

/** Text a device sends for "nothing": empty, "unknow", "un_known", "unknown" */
bool
IsUnknownText( const CORE::CString& text )
{GUCEF_TRACE;
    const CORE::CString lower = text.Lowercase();
    return text.IsNULLOrEmpty() || "unknow" == lower || "unknown" == lower || "un_known" == lower;
}

/*-------------------------------------------------------------------------*/

bool
ParseJsonObject( const CORE::CString& text, CORE::CDataNode& tree )
{GUCEF_TRACE;
    const CORE::CString trimmed = Trimmed( text );
    if ( !trimmed.StartsWith( "{" ) )
        return false;
    return WEB::CWebJson::FromText( trimmed, tree ) && GUCEF_DATATYPE_OBJECT == tree.GetNodeType();
}

/*-------------------------------------------------------------------------*/

Int32
HexDigit( char c )
{GUCEF_TRACE;
    if ( c >= '0' && c <= '9' ) return c - '0';
    if ( c >= 'a' && c <= 'f' ) return c - 'a' + 10;
    if ( c >= 'A' && c <= 'F' ) return c - 'A' + 10;
    return -1;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLinkPlayProtocol::CPreset::CPreset( void )
    : number( 0 )
    , name()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CLinkPlayProtocol::CPlayerStatus::CPlayerStatus( void )
    : state( DEVICECONTROL::MEDIAPLAYER_STATE_UNKNOWN )
    , mode( 0 )
    , hasVolume( false )
    , volume( 0.0f )
    , hasMuted( false )
    , isMuted( false )
    , title()
    , artist()
    , album()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLinkPlayProtocol::SourceOfMode( Int32 mode )
{GUCEF_TRACE;
    for ( UInt32 i=0; GUCEF_NULL != g_inputs[ i ].name; ++i )
    {
        for ( UInt32 m=0; m<3 && 0 != g_inputs[ i ].modes[ m ]; ++m )
            if ( g_inputs[ i ].modes[ m ] == mode )
                return g_inputs[ i ].name;
    }
    for ( UInt32 i=0; GUCEF_NULL != g_streamModes[ i ].name; ++i )
        if ( g_streamModes[ i ].mode == mode )
            return g_streamModes[ i ].name;
    // the other modes from 10 to 19 are playlists of the device, played over the network
    if ( mode >= 10 && mode <= 19 )
        return "Wi-Fi";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CLinkPlayProtocol::IsInputMode( Int32 mode )
{GUCEF_TRACE;
    // the network: playlists of the device (10..19), the API (20) and the streaming services; USB and TF card
    // playlists (11, 16, 21, 52) are inputs
    if ( 11 == mode || 16 == mode || 21 == mode )
        return true;
    if ( mode < 40 )
        return false;
    return 60 != mode && 99 != mode;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLinkPlayProtocol::BuildQuery( const CORE::CString& command )
{GUCEF_TRACE;
    static const char* const hex = "0123456789ABCDEF";
    std::string encoded( "command=" );
    const char* text = command.C_String();
    for ( UInt32 i=0; i<command.ByteSize()-1; ++i )
    {
        const unsigned char c = (unsigned char) text[ i ];
        if ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) ||
             '-' == c || '_' == c || '.' == c || '~' == c || ':' == c )
        {
            encoded += (char) c;
        }
        else
        {
            encoded += '%';
            encoded += hex[ c >> 4 ];
            encoded += hex[ c & 0x0F ];
        }
    }
    return CORE::CString( encoded.c_str() );
}

/*-------------------------------------------------------------------------*/

bool
CLinkPlayProtocol::ParseDeviceStatus( const CORE::CString& text, CDeviceStatus& status )
{GUCEF_TRACE;
    CORE::CDataNode tree;
    if ( !ParseJsonObject( text, tree ) )
        return false;
    status = CDeviceStatus();
    status.uuid = Text( tree, "uuid" );
    if ( status.uuid.IsNULLOrEmpty() )
        return false;
    status.name = Text( tree, "DeviceName" );
    if ( status.name.IsNULLOrEmpty() )
        status.name = Text( tree, "ssid" );
    if ( status.name.IsNULLOrEmpty() )
        status.name = status.uuid;
    status.model = Text( tree, "project" );
    status.firmware = Text( tree, "firmware" );
    const CORE::CString lowerModel = status.model.Lowercase();
    status.manufacturer = ( 0 <= lowerModel.HasSubstr( "wiim" ) || 0 <= lowerModel.HasSubstr( "muzo" ) ) ? "WiiM" : "LinkPlay";

    UInt32 flags = g_defaultInputFlags;
    const CORE::CString support = Text( tree, "plm_support" );
    if ( !support.IsNULLOrEmpty() )
        flags = (UInt32) strtoul( support.C_String(), GUCEF_NULL, 0 );
    for ( UInt32 i=0; GUCEF_NULL != g_inputs[ i ].name; ++i )
    {
        if ( 0 == g_inputs[ i ].flag || 0 != ( flags & g_inputs[ i ].flag ) )
        {
            CInput input;
            input.name = g_inputs[ i ].name;
            input.switchMode = g_inputs[ i ].switchMode;
            status.inputs.push_back( input );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLinkPlayProtocol::ParsePlayerStatus( const CORE::CString& text, CPlayerStatus& status )
{GUCEF_TRACE;
    CORE::CDataNode tree;
    if ( !ParseJsonObject( text, tree ) )
        return false;
    const CORE::CString word = Text( tree, "status" ).Lowercase();
    if ( word.IsNULLOrEmpty() )
        return false;
    status = CPlayerStatus();
    if ( "play" == word )
        status.state = DEVICECONTROL::MEDIAPLAYER_STATE_PLAYING;
    else
    if ( "pause" == word )
        status.state = DEVICECONTROL::MEDIAPLAYER_STATE_PAUSED;
    else
    if ( "load" == word || "loading" == word )
        status.state = DEVICECONTROL::MEDIAPLAYER_STATE_BUFFERING;
    else
        status.state = DEVICECONTROL::MEDIAPLAYER_STATE_IDLE;     // "stop", "none"
    status.mode = CORE::StringToInt32( Text( tree, "mode" ), 0 );

    const CORE::CString volume = Text( tree, "vol" );
    if ( !volume.IsNULLOrEmpty() )
    {
        Int32 level = CORE::StringToInt32( volume, -1 );
        if ( level >= 0 )
        {
            status.hasVolume = true;
            status.volume = (Float32) ( level > 100 ? 100 : level ) / 100.0f;
        }
    }
    const CORE::CString muted = Text( tree, "mute" );
    if ( !muted.IsNULLOrEmpty() )
    {
        status.hasMuted = true;
        status.isMuted = "1" == muted;
    }
    CORE::CString title = DecodeHexText( Text( tree, "Title" ) );
    CORE::CString artist = DecodeHexText( Text( tree, "Artist" ) );
    CORE::CString album = DecodeHexText( Text( tree, "Album" ) );
    status.title = IsUnknownText( title ) ? CORE::CString::Empty : title;
    status.artist = IsUnknownText( artist ) ? CORE::CString::Empty : artist;
    status.album = IsUnknownText( album ) ? CORE::CString::Empty : album;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLinkPlayProtocol::ParseMetaInfo( const CORE::CString& text, CPlayerStatus& status )
{GUCEF_TRACE;
    CORE::CDataNode tree;
    if ( !ParseJsonObject( text, tree ) )
        return false;
    const CORE::CDataNode* meta = tree.FindChild( "metaData" );
    if ( GUCEF_NULL == meta )
        return true;
    const CORE::CString title = Text( *meta, "title" );
    const CORE::CString artist = Text( *meta, "artist" );
    const CORE::CString album = Text( *meta, "album" );
    if ( !IsUnknownText( title ) )
        status.title = title;
    if ( !IsUnknownText( artist ) )
        status.artist = artist;
    if ( !IsUnknownText( album ) )
        status.album = album;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLinkPlayProtocol::ParsePresets( const CORE::CString& text, const TInputVector& inputs, TPresetVector& presets )
{GUCEF_TRACE;
    presets.clear();
    CORE::CDataNode tree;
    if ( !ParseJsonObject( text, tree ) )
        return false;
    const CORE::CDataNode* list = tree.FindChild( "preset_list" );
    if ( GUCEF_NULL == list )
        return true;

    CORE::CString::StringSet taken;
    for ( size_t i=0; i<inputs.size(); ++i )
        taken.insert( inputs[ i ].name.Lowercase() );

    // the names first, so that a name that occurs twice is numbered on both presets
    std::map< CORE::CString, UInt32 > nameCount;
    std::vector< std::pair< UInt32, CORE::CString > > entries;
    const CORE::CDataNode* entry = list->GetFirstChild();
    while ( GUCEF_NULL != entry )
    {
        Int32 number = CORE::StringToInt32( Text( *entry, "number" ), 0 );
        if ( number >= 1 && number <= 99 )
        {
            CORE::CString name = Trimmed( Text( *entry, "name" ) );
            if ( IsUnknownText( name ) )
                name.Clear();
            entries.push_back( std::pair< UInt32, CORE::CString >( (UInt32) number, name ) );
            if ( !name.IsNULLOrEmpty() )
                ++nameCount[ name.Lowercase() ];
        }
        entry = entry->GetNext();
    }
    for ( size_t i=0; i<entries.size(); ++i )
    {
        CPreset preset;
        preset.number = entries[ i ].first;
        const CORE::CString& name = entries[ i ].second;
        const CORE::CString lower = name.Lowercase();
        if ( name.IsNULLOrEmpty() || nameCount[ lower ] > 1 || taken.find( lower ) != taken.end() )
            preset.name = "Preset " + CORE::UInt32ToString( preset.number ) + ( name.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + name );
        else
            preset.name = name;
        presets.push_back( preset );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLinkPlayProtocol::IsCommandAccepted( const CORE::CString& text )
{GUCEF_TRACE;
    const CORE::CString trimmed = Trimmed( text );
    if ( trimmed.Equals( "OK", false ) )
        return true;
    CORE::CDataNode tree;
    if ( !ParseJsonObject( trimmed, tree ) )
        return false;
    return Text( tree, "status" ).Equals( "OK", false );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLinkPlayProtocol::DecodeHexText( const CORE::CString& text )
{GUCEF_TRACE;
    const UInt32 length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( 0 == length || 0 != ( length % 2 ) )
        return text;
    const char* chars = text.C_String();
    std::string decoded;
    decoded.reserve( length / 2 );
    for ( UInt32 i=0; i<length; i+=2 )
    {
        Int32 high = HexDigit( chars[ i ] );
        Int32 low = HexDigit( chars[ i+1 ] );
        if ( high < 0 || low < 0 )
            return text;
        decoded += (char) ( ( high << 4 ) | low );
    }
    // text of hex digits that does not decode to printable UTF-8 ("2024", "BEEF") is taken as it is
    for ( size_t i=0; i<decoded.size(); ++i )
        if ( (unsigned char) decoded[ i ] < 0x20 || 0x7F == (unsigned char) decoded[ i ] )
            return text;
    CORE::CString result( decoded.c_str() );
    if ( !result.IsFormattingValid() )
        return text;
    return result;
}

/*-------------------------------------------------------------------------*/

void
CLinkPlayProtocol::ToMediaPlayerState( const CPlayerStatus& status            ,
                                       const TInputVector& inputs             ,
                                       const TPresetVector& presets           ,
                                       const CORE::CString& activePreset      ,
                                       DEVICECONTROL::CMediaPlayerState& typed )
{GUCEF_TRACE;
    typedef DEVICECONTROL::CMediaPlayerState TState;
    typed = TState();
    typed.state = status.state;
    typed.hasVolume = status.hasVolume;
    typed.volume = status.volume;
    typed.hasMuted = status.hasMuted;
    typed.isMuted = status.isMuted;
    typed.source = activePreset.IsNULLOrEmpty() ? SourceOfMode( status.mode ) : activePreset;
    for ( size_t i=0; i<inputs.size(); ++i )
        typed.sources.push_back( inputs[ i ].name );
    for ( size_t i=0; i<presets.size(); ++i )
        typed.sources.push_back( presets[ i ].name );
    typed.mediaTitle = status.title;
    typed.mediaArtist = status.artist;
    typed.mediaAlbum = status.album;
    if ( !status.title.IsNULLOrEmpty() )
        typed.mediaContentType = "music";

    typed.supportedCommands.insert( TState::CommandPlay );
    typed.supportedCommands.insert( TState::CommandPause );
    typed.supportedCommands.insert( TState::CommandStop );
    typed.supportedCommands.insert( TState::CommandNextTrack );
    typed.supportedCommands.insert( TState::CommandPreviousTrack );
    typed.supportedCommands.insert( TState::CommandVolumeSet );
    typed.supportedCommands.insert( TState::CommandVolumeMute );
    if ( !typed.sources.empty() )
        typed.supportedCommands.insert( TState::CommandSelectSource );
}

/*-------------------------------------------------------------------------*/

void
CLinkPlayProtocol::ToRawState( const CPlayerStatus& status, CORE::CString& rawState, CORE::CDataNode& attributes )
{GUCEF_TRACE;
    rawState = DEVICECONTROL::MediaPlayerStateToString( status.state );
    attributes.Clear();
    attributes.SetNodeType( GUCEF_DATATYPE_OBJECT );
    attributes.SetAttribute( "mode", status.mode );
    if ( status.hasVolume )
        attributes.SetAttribute( "vol", (Int32) ( status.volume * 100.0f + 0.5f ) );
    if ( status.hasMuted )
        attributes.SetAttribute( "mute", status.isMuted );
    if ( !status.title.IsNULLOrEmpty() )
        attributes.SetAttribute( "title", status.title );
    if ( !status.artist.IsNULLOrEmpty() )
        attributes.SetAttribute( "artist", status.artist );
    if ( !status.album.IsNULLOrEmpty() )
        attributes.SetAttribute( "album", status.album );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WIIM */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
