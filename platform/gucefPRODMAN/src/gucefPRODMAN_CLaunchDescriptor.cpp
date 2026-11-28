/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CLaunchDescriptor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CLaunchDescriptor::CurrentVersion;
const UInt32 CLaunchDescriptor::MaxArguments;
const UInt32 CLaunchDescriptor::MaxEnvironmentEntries;
const UInt32 CLaunchDescriptor::MaxOverrides;
const UInt32 CLaunchDescriptor::MaxPathBytes;
const UInt32 CLaunchDescriptor::MaxArgumentBytes;
const UInt32 CLaunchDescriptor::MaxExitTimeoutMs;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The bytes of the UTF-8 text: Length() counts code points, which is not what is checked or handed to the system */
UInt32
ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

bool
HasControlCharacters( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 bytes = ByteLength( text );
    const char* chars = text.C_String();
    for ( UInt32 i=0; i<bytes; ++i )
    {
        const unsigned char c = (unsigned char) chars[ i ];
        if ( c < 0x20 || 0x7F == c )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
IsValidEnvironmentName( const CORE::CString& name )
{GUCEF_TRACE;

    const UInt32 bytes = ByteLength( name );
    if ( 0 == bytes || bytes > 256 )
        return false;
    const char* chars = name.C_String();
    for ( UInt32 i=0; i<bytes; ++i )
    {
        const unsigned char c = (unsigned char) chars[ i ];
        if ( c <= 0x20 || '=' == c || 0x7F == c )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether the text is the platform key (the part before the first dash) or the part after it: lower case letters, digits and underscores */
bool
IsKeyPart( const CORE::CString& text, UInt32 from, UInt32 to )
{GUCEF_TRACE;

    if ( to <= from )
        return false;
    const char* chars = text.C_String();
    for ( UInt32 i=from; i<to; ++i )
    {
        const char c = chars[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) || '_' == c ) )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLaunchDescriptor::SOverride::SOverride( void )
    : executable()
    , hasArguments( false )
    , arguments()
    , workingDirectory()
    , environment()
    , hasWaitForExit( false )
    , waitForExit( false )
    , hasDetach( false )
    , detach( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::SOverride::operator==( const SOverride& other ) const
{GUCEF_TRACE;

    return executable == other.executable                   &&
           hasArguments == other.hasArguments               &&
           arguments == other.arguments                     &&
           workingDirectory == other.workingDirectory       &&
           environment == other.environment                 &&
           hasWaitForExit == other.hasWaitForExit           &&
           waitForExit == other.waitForExit                 &&
           hasDetach == other.hasDetach                     &&
           detach == other.detach;
}

/*-------------------------------------------------------------------------*/

CLaunchDescriptor::SPlan::SPlan( void )
    : executable()
    , arguments()
    , workingDirectory()
    , environment()
    , waitForExit( false )
    , detach( true )
    , exitTimeoutMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLaunchDescriptor::CLaunchDescriptor( void )
    : CORE::CIDataNodeSerializable()
    , executable()
    , arguments()
    , workingDirectory()
    , environment()
    , waitForExit( false )
    , detach( true )
    , exitTimeoutMs( 0 )
    , platforms()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLaunchDescriptor::CLaunchDescriptor( const CLaunchDescriptor& src )
    : CORE::CIDataNodeSerializable( src )
    , executable( src.executable )
    , arguments( src.arguments )
    , workingDirectory( src.workingDirectory )
    , environment( src.environment )
    , waitForExit( src.waitForExit )
    , detach( src.detach )
    , exitTimeoutMs( src.exitTimeoutMs )
    , platforms( src.platforms )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLaunchDescriptor::~CLaunchDescriptor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLaunchDescriptor&
CLaunchDescriptor::operator=( const CLaunchDescriptor& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        executable = src.executable;
        arguments = src.arguments;
        workingDirectory = src.workingDirectory;
        environment = src.environment;
        waitForExit = src.waitForExit;
        detach = src.detach;
        exitTimeoutMs = src.exitTimeoutMs;
        platforms = src.platforms;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::operator==( const CLaunchDescriptor& other ) const
{GUCEF_TRACE;

    return executable == other.executable               &&
           arguments == other.arguments                 &&
           workingDirectory == other.workingDirectory   &&
           environment == other.environment             &&
           waitForExit == other.waitForExit             &&
           detach == other.detach                       &&
           exitTimeoutMs == other.exitTimeoutMs         &&
           platforms == other.platforms;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::operator!=( const CLaunchDescriptor& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::IsEmpty( void ) const
{GUCEF_TRACE;

    if ( !executable.IsNULLOrEmpty() )
        return false;
    for ( TOverrideMap::const_iterator i = platforms.begin(); i != platforms.end(); ++i )
        if ( !(*i).second.executable.IsNULLOrEmpty() )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::IsRelativePathBelowRoot( const CORE::CString& path )
{GUCEF_TRACE;

    const UInt32 bytes = ByteLength( path );
    if ( 0 == bytes || bytes > MaxPathBytes || HasControlCharacters( path ) )
        return false;
    const char* chars = path.C_String();
    if ( '/' == chars[ 0 ] || '\\' == chars[ 0 ] )
        return false;
    if ( bytes >= 2 && ':' == chars[ 1 ] )
        return false;

    // no element of the path is ".."
    UInt32 start = 0;
    for ( UInt32 i=0; i<=bytes; ++i )
    {
        if ( i == bytes || '/' == chars[ i ] || '\\' == chars[ i ] )
        {
            if ( 2 == i - start && '.' == chars[ start ] && '.' == chars[ start + 1 ] )
                return false;
            start = i + 1;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::IsValidPlatformKey( const CORE::CString& key )
{GUCEF_TRACE;

    const UInt32 bytes = ByteLength( key );
    if ( 0 == bytes || bytes > 64 )
        return false;
    const char* chars = key.C_String();
    UInt32 dash = bytes;
    for ( UInt32 i=0; i<bytes; ++i )
    {
        if ( '-' == chars[ i ] )
        {
            dash = i;
            break;
        }
    }
    if ( !IsKeyPart( key, 0, dash ) )
        return false;
    return dash == bytes || IsKeyPart( key, dash + 1, bytes );
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::IsValidEntry( const CORE::CString& entryExecutable                   ,
                                 const CORE::CString& entryWorkingDirectory             ,
                                 const CORE::CString::StringVector* entryArguments      ,
                                 const CORE::CString::StringMap& entryEnvironment       ,
                                 const CORE::CString& where                             ,
                                 CORE::CString& reason                                  )
{GUCEF_TRACE;

    if ( !entryExecutable.IsNULLOrEmpty() && !IsRelativePathBelowRoot( entryExecutable ) )
    {
        reason = where + "names the executable \"" + entryExecutable + "\", which is not a path below the content root of the install";
        return false;
    }
    if ( !entryWorkingDirectory.IsNULLOrEmpty() && !IsRelativePathBelowRoot( entryWorkingDirectory ) )
    {
        reason = where + "names the working directory \"" + entryWorkingDirectory + "\", which is not a path below the content root of the install";
        return false;
    }
    if ( GUCEF_NULL != entryArguments )
    {
        if ( entryArguments->size() > MaxArguments )
        {
            reason = where + "has more than " + CORE::ToString( MaxArguments ) + " arguments";
            return false;
        }
        for ( size_t i=0; i<entryArguments->size(); ++i )
        {
            if ( ByteLength( (*entryArguments)[ i ] ) > MaxArgumentBytes )
            {
                reason = where + "has an argument of more than " + CORE::ToString( MaxArgumentBytes ) + " bytes";
                return false;
            }
        }
    }
    if ( entryEnvironment.size() > MaxEnvironmentEntries )
    {
        reason = where + "sets more than " + CORE::ToString( MaxEnvironmentEntries ) + " environment variables";
        return false;
    }
    for ( CORE::CString::StringMap::const_iterator i = entryEnvironment.begin(); i != entryEnvironment.end(); ++i )
    {
        if ( !IsValidEnvironmentName( (*i).first ) )
        {
            reason = where + "sets the environment variable \"" + (*i).first + "\", which is not a name of one";
            return false;
        }
        if ( ByteLength( (*i).second ) > MaxArgumentBytes )
        {
            reason = where + "sets the environment variable \"" + (*i).first + "\" to a value that is too long";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( IsEmpty() && *this != CLaunchDescriptor() )
    {
        reason = "the launch plan names no executable, neither of its own nor for any platform";
        return false;
    }
    if ( !IsValidEntry( executable, workingDirectory, &arguments, environment, "the launch plan ", reason ) )
        return false;
    if ( exitTimeoutMs > MaxExitTimeoutMs )
    {
        reason = "the launch plan waits for the exit longer than a day";
        return false;
    }
    if ( platforms.size() > MaxOverrides )
    {
        reason = "the launch plan has more than " + CORE::ToString( MaxOverrides ) + " platform entries";
        return false;
    }
    for ( TOverrideMap::const_iterator i = platforms.begin(); i != platforms.end(); ++i )
    {
        const CORE::CString& key = (*i).first;
        if ( !IsValidPlatformKey( key ) )
        {
            reason = "the launch plan has the platform entry \"" + key + "\", which is not \"platform\" or \"platform-architecture\" in lower case";
            return false;
        }
        const SOverride& entry = (*i).second;
        if ( !IsValidEntry( entry.executable, entry.workingDirectory, entry.hasArguments ? &entry.arguments : GUCEF_NULL, entry.environment,
                            "the platform entry \"" + key + "\" of the launch plan ", reason ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::Resolve( const CORE::CString& platform, const CORE::CString& architecture, SPlan& plan, CORE::CString& error ) const
{GUCEF_TRACE;

    plan = SPlan();
    plan.executable = executable;
    plan.arguments = arguments;
    plan.workingDirectory = workingDirectory;
    plan.environment = environment;
    plan.waitForExit = waitForExit;
    plan.detach = detach;
    plan.exitTimeoutMs = exitTimeoutMs;

    // the platform first, the platform with the architecture on top of it
    CORE::CString keys[ 2 ];
    keys[ 0 ] = platform.Lowercase();
    keys[ 1 ] = architecture.IsNULLOrEmpty() ? CORE::CString::Empty : platform.Lowercase() + '-' + architecture.Lowercase();
    for ( UInt32 k=0; k<2; ++k )
    {
        if ( keys[ k ].IsNULLOrEmpty() )
            continue;
        TOverrideMap::const_iterator found = platforms.find( keys[ k ] );
        if ( found == platforms.end() )
            continue;
        const SOverride& entry = (*found).second;
        if ( !entry.executable.IsNULLOrEmpty() )
            plan.executable = entry.executable;
        if ( entry.hasArguments )
            plan.arguments = entry.arguments;
        if ( !entry.workingDirectory.IsNULLOrEmpty() )
            plan.workingDirectory = entry.workingDirectory;
        for ( CORE::CString::StringMap::const_iterator e = entry.environment.begin(); e != entry.environment.end(); ++e )
            plan.environment[ (*e).first ] = (*e).second;
        if ( entry.hasWaitForExit )
            plan.waitForExit = entry.waitForExit;
        if ( entry.hasDetach )
            plan.detach = entry.detach;
    }

    if ( plan.executable.IsNULLOrEmpty() )
    {
        error = "the launch plan names no executable for " + platform + ( architecture.IsNULLOrEmpty() ? CORE::CString::Empty : "-" + architecture );
        return false;
    }
    error.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::Resolve( SPlan& plan, CORE::CString& error ) const
{GUCEF_TRACE;

    return Resolve( CORE::GetPlatformName(), CORE::GetArchitectureName(), plan, error );
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "version", CurrentVersion );
    domRootNode.SetAttribute( "executable", executable );
    domRootNode.SetAttribute( "workingDirectory", workingDirectory );
    domRootNode.SetAttribute( "waitForExit", waitForExit );
    domRootNode.SetAttribute( "detach", detach );
    domRootNode.SetAttribute( "exitTimeoutMs", exitTimeoutMs );
    if ( !domRootNode.SetValuesOfChildByName( "arguments", arguments ) )
        return false;
    PATCHER::CReleaseDocumentRules::WriteStringMap( domRootNode, "environment", environment );

    if ( !platforms.empty() )
    {
        CORE::CDataNode* platformsNode = domRootNode.AddChild( "platforms", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == platformsNode )
            return false;
        for ( TOverrideMap::const_iterator i = platforms.begin(); i != platforms.end(); ++i )
        {
            const SOverride& entry = (*i).second;
            CORE::CDataNode* node = platformsNode->AddChild( (*i).first, GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == node )
                return false;
            if ( !entry.executable.IsNULLOrEmpty() )
                node->SetAttribute( "executable", entry.executable );
            if ( !entry.workingDirectory.IsNULLOrEmpty() )
                node->SetAttribute( "workingDirectory", entry.workingDirectory );
            if ( entry.hasWaitForExit )
                node->SetAttribute( "waitForExit", entry.waitForExit );
            if ( entry.hasDetach )
                node->SetAttribute( "detach", entry.detach );
            if ( entry.hasArguments && !node->SetValuesOfChildByName( "arguments", entry.arguments ) )
                return false;
            PATCHER::CReleaseDocumentRules::WriteStringMap( *node, "environment", entry.environment );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescriptor::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( CurrentVersion, true );
    if ( version < 1 || version > CurrentVersion )
        return false;

    bool known = true;
    executable = domRootNode.GetAttributeValueOrChildValueByName( "executable" ).AsString( executable, true );
    workingDirectory = domRootNode.GetAttributeValueOrChildValueByName( "workingDirectory" ).AsString( workingDirectory, true );
    waitForExit = domRootNode.GetAttributeValueOrChildValueByName( "waitForExit" ).AsBool( waitForExit, true );
    detach = domRootNode.GetAttributeValueOrChildValueByName( "detach" ).AsBool( detach, true );
    exitTimeoutMs = domRootNode.GetAttributeValueOrChildValueByName( "exitTimeoutMs" ).AsUInt32( exitTimeoutMs, true );
    if ( GUCEF_NULL != domRootNode.FindChild( "arguments" ) || !domRootNode.GetAttributeValueOrChildValueByName( "arguments" ).IsNULLOrEmpty() )
    {
        arguments.clear();
        domRootNode.GetStringListByName( "arguments", arguments );
    }
    if ( GUCEF_NULL != domRootNode.FindChild( "environment" ) )
        known = PATCHER::CReleaseDocumentRules::ReadStringMap( domRootNode, "environment", MaxEnvironmentEntries, environment ) && known;

    platforms.clear();
    const CORE::CDataNode* platformsNode = domRootNode.FindChild( "platforms" );
    if ( GUCEF_NULL != platformsNode )
    {
        for ( CORE::CDataNode::const_iterator i = platformsNode->ConstBegin(); i != platformsNode->ConstEnd(); ++i )
        {
            const CORE::CDataNode& node = *(*i);
            SOverride entry;
            entry.executable = node.GetAttributeValueOrChildValueByName( "executable" ).AsString( CORE::CString::Empty, true );
            entry.workingDirectory = node.GetAttributeValueOrChildValueByName( "workingDirectory" ).AsString( CORE::CString::Empty, true );
            if ( !node.GetAttributeValueOrChildValueByName( "waitForExit" ).IsNULLOrEmpty() )
            {
                entry.hasWaitForExit = true;
                entry.waitForExit = node.GetAttributeValueOrChildValueByName( "waitForExit" ).AsBool( false, true );
            }
            if ( !node.GetAttributeValueOrChildValueByName( "detach" ).IsNULLOrEmpty() )
            {
                entry.hasDetach = true;
                entry.detach = node.GetAttributeValueOrChildValueByName( "detach" ).AsBool( true, true );
            }
            if ( GUCEF_NULL != node.FindChild( "arguments" ) || !node.GetAttributeValueOrChildValueByName( "arguments" ).IsNULLOrEmpty() )
            {
                entry.hasArguments = true;
                node.GetStringListByName( "arguments", entry.arguments );
            }
            if ( GUCEF_NULL != node.FindChild( "environment" ) )
                known = PATCHER::CReleaseDocumentRules::ReadStringMap( node, "environment", MaxEnvironmentEntries, entry.environment ) && known;
            platforms[ node.GetName() ] = entry;
        }
    }
    return known;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLaunchDescriptor::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLaunchDescriptor( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLaunchDescriptor::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CLaunchDescriptor";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
