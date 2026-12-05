/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CGupPackContentUpdateSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CGupPackContentUpdateSettings::DefaultChannel;
const UInt32 CGupPackContentUpdateSettings::DefaultProfile;

/*-------------------------------------------------------------------------*/

CGupPackContentUpdateSettings::CGupPackContentUpdateSettings( void )
    : CORE::CIConfigurable()
    , trustedPackKeys()
    , channel( DefaultChannel )
    , requiredProfile( DefaultProfile )
    , signingKeyFile()
    , creatorTool( "gucefPATCHER" )
    , useWorkers( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackContentUpdateSettings::CGupPackContentUpdateSettings( const CGupPackContentUpdateSettings& src )
    : CORE::CIConfigurable( src )
    , trustedPackKeys( src.trustedPackKeys )
    , channel( src.channel )
    , requiredProfile( src.requiredProfile )
    , signingKeyFile( src.signingKeyFile )
    , creatorTool( src.creatorTool )
    , useWorkers( src.useWorkers )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackContentUpdateSettings::~CGupPackContentUpdateSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackContentUpdateSettings&
CGupPackContentUpdateSettings::operator=( const CGupPackContentUpdateSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        trustedPackKeys = src.trustedPackKeys;
        channel = src.channel;
        requiredProfile = src.requiredProfile;
        signingKeyFile = src.signingKeyFile;
        creatorTool = src.creatorTool;
        useWorkers = src.useWorkers;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackContentUpdateSettings::ParseKey( const CORE::CString& hex, UInt8* key32 )
{GUCEF_TRACE;

    if ( !CORE::IsLowerHexDigest( hex, 64 ) )
        return false;
    const char* chars = hex.C_String();
    for ( UInt32 i=0; i<32; ++i )
    {
        UInt32 value = 0;
        for ( UInt32 n=0; n<2; ++n )
        {
            const char c = chars[ i * 2 + n ];
            value = ( value << 4 ) | (UInt32) ( c >= 'a' ? c - 'a' + 10 : c - '0' );
        }
        key32[ i ] = (UInt8) value;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackContentUpdateSettings::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    for ( size_t i=0; i<trustedPackKeys.size(); ++i )
    {
        UInt8 key[ 32 ];
        if ( !ParseKey( trustedPackKeys[ i ], key ) )
        {
            problem = "the pack key \"" + trustedPackKeys[ i ] + "\" is not 64 lower case hex digits";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackContentUpdateSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    if ( !config.SetValuesOfChildByName( "trustedPackKeys", trustedPackKeys ) )
        return false;
    config.SetAttribute( "channel", channel );
    config.SetAttribute( "requiredProfile", requiredProfile );
    config.SetAttribute( "signingKeyFile", signingKeyFile );
    config.SetAttribute( "creatorTool", creatorTool );
    config.SetAttribute( "useWorkers", useWorkers );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackContentUpdateSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    CORE::CString::StringVector keys;
    if ( config.GetStringListByName( "trustedPackKeys", keys, ',' ) )
        trustedPackKeys = keys;
    channel = config.GetAttributeValueOrChildValueByName( "channel" ).AsUInt32( channel, true );
    requiredProfile = config.GetAttributeValueOrChildValueByName( "requiredProfile" ).AsUInt32( requiredProfile, true );
    signingKeyFile = config.GetAttributeValueOrChildValueByName( "signingKeyFile" ).AsString( signingKeyFile, true );
    creatorTool = config.GetAttributeValueOrChildValueByName( "creatorTool" ).AsString( creatorTool, true );
    useWorkers = config.GetAttributeValueOrChildValueByName( "useWorkers" ).AsBool( useWorkers, true );
    CORE::CString problem;
    return IsValid( problem );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackContentUpdateSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::CGupPackContentUpdateSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
