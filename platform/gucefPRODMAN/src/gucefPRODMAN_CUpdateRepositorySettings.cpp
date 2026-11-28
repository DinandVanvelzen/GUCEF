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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPRODMAN_CUpdateRepositorySettings.h"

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

const CORE::CString CUpdateRepositorySettings::PatcherType = "patcher";
const CORE::CString CUpdateRepositorySettings::DefaultMountRoot = "repositories";
const CORE::CString CUpdateRepositorySettings::UriSource = "uri";
const CORE::CString CUpdateRepositorySettings::HubShareSource = "hubShare";
const CORE::CString CUpdateRepositorySettings::DefaultHubShare = "releases";
const CORE::CString CUpdateRepositorySettings::HubShareMountRoot = "hub-shares";
const UInt32 CUpdateRepositorySettings::MaxIdLength;
const UInt32 CUpdateRepositorySettings::MaxMountSettings;
const UInt32 CUpdateRepositorySettings::DefaultRetryInitialMs;
const UInt32 CUpdateRepositorySettings::DefaultRetryMaxMs;
const UInt32 CUpdateRepositorySettings::DefaultRefreshIntervalMs;
const UInt32 CUpdateRepositorySettings::MaxIntervalMs;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The mount settings of vfspluginPATCHER, as its README lists them */
const char* const KnownPatcherSettings[] =
{
    "pointerUri", "manifestUri", "signatureUri", "product", "channel", "trustedKeys", "trustedKeysFile", "blobBase",
    "minimumSequence", "maxDocumentBytes", "documentCodec", "maxFiles", "verifyBlobs", "verifyInMemoryMaxBytes",
    "maxDecodedBlobBytes", "blobMemoryMaxBytes", "listReleaseFiles", "metadataTtlMs", "maxCachedEntries",
    "blockCacheFolder", "blockCacheMaxBytes", "blockCacheBlockBytes", "cacheIdentity", "readAheadAfterBlocks",
    "readAheadBlocks", "maxBlocksPerFetch", "maxBackgroundFetches", "maxQueuedFetches", "fetchThreadPool",
    "refetchPinned", "offlineListings"
};

/** The attributes that are this class's, not mount settings */
const char* const OwnKeys[] = { "id", "type", "source", "share", "mountPath", "retryInitialMs", "retryMaxMs", "refreshIntervalMs" };

/*-------------------------------------------------------------------------*/

UInt32
ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    // ByteSize() counts the terminating null
    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

bool
IsOwnKey( const CORE::CString& key )
{GUCEF_TRACE;

    for ( size_t i=0; i<sizeof( OwnKeys ) / sizeof( OwnKeys[ 0 ] ); ++i )
        if ( key == OwnKeys[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
IsDecimalNumber( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 bytes = ByteLength( text );
    if ( 0 == bytes || bytes > 20 )
        return false;
    const char* chars = text.C_String();
    for ( UInt32 i=0; i<bytes; ++i )
        if ( chars[ i ] < '0' || chars[ i ] > '9' )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsLeafValueNode( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const Int32 type = node.GetNodeType();
    return GUCEF_DATATYPE_OBJECT != type && GUCEF_DATATYPE_ARRAY != type && !node.HasChildren();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUpdateRepositorySettings::CUpdateRepositorySettings( void )
    : CORE::CIDataNodeSerializable()
    , id()
    , type( PatcherType )
    , source( UriSource )
    , share()
    , mountPath()
    , mountSettings()
    , retryInitialMs( DefaultRetryInitialMs )
    , retryMaxMs( DefaultRetryMaxMs )
    , refreshIntervalMs( DefaultRefreshIntervalMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateRepositorySettings::CUpdateRepositorySettings( const CUpdateRepositorySettings& src )
    : CORE::CIDataNodeSerializable( src )
    , id( src.id )
    , type( src.type )
    , source( src.source )
    , share( src.share )
    , mountPath( src.mountPath )
    , mountSettings( src.mountSettings )
    , retryInitialMs( src.retryInitialMs )
    , retryMaxMs( src.retryMaxMs )
    , refreshIntervalMs( src.refreshIntervalMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateRepositorySettings::~CUpdateRepositorySettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUpdateRepositorySettings&
CUpdateRepositorySettings::operator=( const CUpdateRepositorySettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        id = src.id;
        type = src.type;
        source = src.source;
        share = src.share;
        mountPath = src.mountPath;
        mountSettings = src.mountSettings;
        retryInitialMs = src.retryInitialMs;
        retryMaxMs = src.retryMaxMs;
        refreshIntervalMs = src.refreshIntervalMs;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateRepositorySettings::IsValidId( const CORE::CString& text )
{GUCEF_TRACE;

    const UInt32 bytes = ByteLength( text );
    if ( 0 == bytes || bytes > MaxIdLength )
        return false;
    const char* chars = text.C_String();
    for ( UInt32 i=0; i<bytes; ++i )
    {
        // bytes of UTF-8 sequences (128 and up) are allowed, ASCII controls, spaces and path separators are not
        const unsigned char c = (unsigned char) chars[ i ];
        if ( c <= 32 || 127 == c || '/' == c || '\\' == c || '*' == c || '?' == c || ':' == c )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateRepositorySettings::IsKnownPatcherSetting( const CORE::CString& key )
{GUCEF_TRACE;

    for ( size_t i=0; i<sizeof( KnownPatcherSettings ) / sizeof( KnownPatcherSettings[ 0 ] ); ++i )
        if ( key == KnownPatcherSettings[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateRepositorySettings::GetMountSetting( const CORE::CString& key ) const
{GUCEF_TRACE;

    CORE::CString::StringMap::const_iterator i = mountSettings.find( key );
    return i == mountSettings.end() ? CORE::CString::Empty : (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateRepositorySettings::IsHubShareSource( void ) const
{GUCEF_TRACE;

    return source.Equals( HubShareSource, false );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateRepositorySettings::GetHubShare( void ) const
{GUCEF_TRACE;

    return share.IsNULLOrEmpty() ? DefaultHubShare : share;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateRepositorySettings::GetHubShareMountPath( const CORE::CString& share )
{GUCEF_TRACE;

    return HubShareMountRoot + '/' + share;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateRepositorySettings::GetSourceUri( void ) const
{GUCEF_TRACE;

    // the root of the repository the share of the hub is, where it is mounted
    if ( IsHubShareSource() )
        return "vfs:///" + GetHubShareMountPath( GetHubShare() ) + '/';

    CORE::CString uri = GetMountSetting( "pointerUri" );
    if ( uri.IsNULLOrEmpty() )
        uri = GetMountSetting( "manifestUri" );
    if ( uri.IsNULLOrEmpty() )
        uri = GetMountSetting( "uri" );
    return uri;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateRepositorySettings::GetProduct( void ) const
{GUCEF_TRACE;

    return GetMountSetting( "product" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateRepositorySettings::GetChannel( void ) const
{GUCEF_TRACE;

    return GetMountSetting( "channel" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateRepositorySettings::GetEffectiveMountPath( void ) const
{GUCEF_TRACE;

    if ( !mountPath.IsNULLOrEmpty() )
        return mountPath;
    return DefaultMountRoot + '/' + id;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUpdateRepositorySettings::GetArchiveName( void ) const
{GUCEF_TRACE;

    return "gup-repository-" + id;
}

/*-------------------------------------------------------------------------*/

VFS::CArchiveSettings
CUpdateRepositorySettings::GetArchiveSettings( void ) const
{GUCEF_TRACE;

    VFS::CArchiveSettings settings;
    settings.SetArchiveName( GetArchiveName() );
    settings.SetArchiveType( type );
    settings.SetActualArchivePath( GetSourceUri() );
    settings.SetArchivePath( GetSourceUri() );
    settings.SetMountPath( GetEffectiveMountPath() );
    settings.SetWriteableRequested( false );
    settings.SetReadableRequested( true );
    settings.SetAutoMountSubArchives( false );
    CORE::CValueList& specific = settings.GetArchiveSpecificSettings();
    for ( CORE::CString::StringMap::const_iterator i = mountSettings.begin(); i != mountSettings.end(); ++i )
        specific.Set( (*i).first, (*i).second );
    if ( IsHubShareSource() )
        specific.Set( "pointerUri", GetSourceUri() );
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateRepositorySettings::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    if ( !IsValidId( id ) )
    {
        reason = "the repository id \"" + id + "\" is empty, too long or has spaces, control characters or path characters";
        return false;
    }
    const CORE::CString who = "the repository \"" + id + "\" ";
    if ( type.IsNULLOrEmpty() )
    {
        reason = who + "names no type";
        return false;
    }
    if ( 0 == retryInitialMs || retryInitialMs > MaxIntervalMs || retryMaxMs < retryInitialMs || retryMaxMs > MaxIntervalMs )
    {
        reason = who + "has a retry interval of 0, above one day, or a largest retry interval below the first";
        return false;
    }
    if ( refreshIntervalMs > MaxIntervalMs )
    {
        reason = who + "has a refresh interval above one day";
        return false;
    }
    if ( mountSettings.size() > MaxMountSettings )
    {
        reason = who + "has too many mount settings";
        return false;
    }
    const bool hubShare = IsHubShareSource();
    if ( !hubShare && !source.Equals( UriSource, false ) )
    {
        reason = who + "has the source \"" + source + "\": it is \"" + UriSource + "\" or \"" + HubShareSource + "\"";
        return false;
    }
    if ( !hubShare && !share.IsNULLOrEmpty() )
    {
        reason = who + "names the share \"" + share + "\", which only a repository of the source \"" + HubShareSource + "\" reads";
        return false;
    }
    if ( hubShare )
    {
        if ( !IsValidId( GetHubShare() ) )
        {
            reason = who + "names the share \"" + share + "\", which is too long or has spaces, control characters or path characters";
            return false;
        }
        if ( !GetMountSetting( "pointerUri" ).IsNULLOrEmpty() || !GetMountSetting( "manifestUri" ).IsNULLOrEmpty() || !GetMountSetting( "uri" ).IsNULLOrEmpty() )
        {
            reason = who + "reads the share of the hub (the source \"" + HubShareSource + "\"): it names no pointerUri, manifestUri or uri";
            return false;
        }
        if ( GetProduct().IsNULLOrEmpty() || GetChannel().IsNULLOrEmpty() )
        {
            reason = who + "reads the share of the hub (the source \"" + HubShareSource + "\"): it names the product and the channel";
            return false;
        }
    }
    if ( GetSourceUri().IsNULLOrEmpty() )
    {
        reason = who + "names no URI to mount (pointerUri or manifestUri)";
        return false;
    }
    if ( PatcherType != type )
        return true;

    for ( CORE::CString::StringMap::const_iterator i = mountSettings.begin(); i != mountSettings.end(); ++i )
    {
        if ( !IsKnownPatcherSetting( (*i).first ) )
        {
            reason = who + "has the setting \"" + (*i).first + "\", which a repository of the type \"patcher\" does not know";
            return false;
        }
    }
    const bool hasPointer = hubShare || !GetMountSetting( "pointerUri" ).IsNULLOrEmpty();
    const bool hasManifest = !GetMountSetting( "manifestUri" ).IsNULLOrEmpty();
    if ( hasPointer == hasManifest )
    {
        reason = who + "has to name exactly one of pointerUri and manifestUri";
        return false;
    }
    if ( GetMountSetting( "trustedKeys" ).IsNULLOrEmpty() && GetMountSetting( "trustedKeysFile" ).IsNULLOrEmpty() )
    {
        reason = who + "trusts no key: give trustedKeys or trustedKeysFile";
        return false;
    }
    if ( GetProduct().IsNULLOrEmpty() != GetChannel().IsNULLOrEmpty() )
    {
        reason = who + "names only one of product and channel: give both or neither";
        return false;
    }
    const CORE::CString minimum = GetMountSetting( "minimumSequence" );
    if ( !minimum.IsNULLOrEmpty() && !IsDecimalNumber( minimum ) )
    {
        reason = who + "has the minimumSequence \"" + minimum + "\", which is not a number";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateRepositorySettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    return Serialize( config, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateRepositorySettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    return Deserialize( config, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CUpdateRepositorySettings::Serialize( CORE::CDataNode& domRootNode                        ,
                                      const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "id", id );
    domRootNode.SetAttribute( "type", type );
    if ( !source.Equals( UriSource, false ) )
        domRootNode.SetAttribute( "source", source );
    if ( !share.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "share", share );
    if ( !mountPath.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "mountPath", mountPath );
    domRootNode.SetAttribute( "retryInitialMs", retryInitialMs );
    domRootNode.SetAttribute( "retryMaxMs", retryMaxMs );
    domRootNode.SetAttribute( "refreshIntervalMs", refreshIntervalMs );
    for ( CORE::CString::StringMap::const_iterator i = mountSettings.begin(); i != mountSettings.end(); ++i )
        domRootNode.SetAttribute( (*i).first, (*i).second );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUpdateRepositorySettings::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    id = domRootNode.GetAttributeValueOrChildValueByName( "id" ).AsString( id, true );
    type = domRootNode.GetAttributeValueOrChildValueByName( "type" ).AsString( type, true );
    source = domRootNode.GetAttributeValueOrChildValueByName( "source" ).AsString( source, true );
    share = domRootNode.GetAttributeValueOrChildValueByName( "share" ).AsString( share, true );
    mountPath = domRootNode.GetAttributeValueOrChildValueByName( "mountPath" ).AsString( mountPath, true );
    retryInitialMs = domRootNode.GetAttributeValueOrChildValueByName( "retryInitialMs" ).AsUInt32( retryInitialMs, true );
    retryMaxMs = domRootNode.GetAttributeValueOrChildValueByName( "retryMaxMs" ).AsUInt32( retryMaxMs, true );
    refreshIntervalMs = domRootNode.GetAttributeValueOrChildValueByName( "refreshIntervalMs" ).AsUInt32( refreshIntervalMs, true );

    // everything else is a mount setting: attributes, and child nodes that hold one value (the form a codec may give)
    bool allRead = true;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = domRootNode.AttributeBegin(); a != domRootNode.AttributeEnd(); ++a )
    {
        if ( !IsOwnKey( (*a).first ) )
            mountSettings[ (*a).first ] = (*a).second.AsString( CORE::CString::Empty, true );
    }
    for ( CORE::CDataNode::const_iterator c = domRootNode.ConstBegin(); c != domRootNode.ConstEnd(); ++c )
    {
        const CORE::CDataNode& child = *(*c);
        if ( IsOwnKey( child.GetName() ) )
            continue;
        if ( !IsLeafValueNode( child ) )
        {
            // a mount setting is one value
            allRead = false;
            continue;
        }
        mountSettings[ child.GetName() ] = child.GetValue().AsString( CORE::CString::Empty, true );
    }
    return allRead;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CUpdateRepositorySettings::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CUpdateRepositorySettings( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUpdateRepositorySettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CUpdateRepositorySettings";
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
