/*
 *  AssetStoreConverterHook: the bounded cache of the contact sheets of the render hook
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#include "AssetStoreConverterHook_CCaptureCache.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const CacheFormat = "gucef.capture-cache";
const UInt32 KeyLength = 64;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCaptureCache::CCaptureCache( void )
    : m_lock()
    , m_folder()
    , m_maxBytes( 0 )
    , m_maxEntries( 0 )
    , m_entries()
    , m_bytes( 0 )
    , m_storesSinceScan( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCaptureCache::~CCaptureCache()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCaptureCache::IsValidKey( const CORE::CString& key )
{GUCEF_TRACE;

    if ( key.Length() != KeyLength )
        return false;
    for ( UInt32 i=0; i<KeyLength; ++i )
    {
        const char c = key[ i ];
        if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCaptureCache::PngPath( const CORE::CString& key ) const
{GUCEF_TRACE;

    return m_folder + "/" + key + ".png";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCaptureCache::DocumentPath( const CORE::CString& key ) const
{GUCEF_TRACE;

    return m_folder + "/" + key + ".json";
}

/*-------------------------------------------------------------------------*/

void
CCaptureCache::Open( const CORE::CString& vfsFolder, UInt64 maxBytes, UInt32 maxEntries )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_folder = vfsFolder;
    m_maxBytes = maxBytes;
    m_maxEntries = maxEntries;
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( m_folder );
    ScanLocked();
    EvictLocked();
}

/*-------------------------------------------------------------------------*/

bool
CCaptureCache::LoadDocumentLocked( const CORE::CString& key, SEntry& entry, CORE::CString& digest, CORE::CDataNode& info ) const
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString path = DocumentPath( key );
    if ( !vfs.FileExists( path ) || vfs.GetFileSize( path ) > MaxEntryDocumentBytes )
        return false;
    CORE::CDynamicBuffer content;
    if ( !vfs.LoadFile( content, path ) )
        return false;
    CORE::CString text;
    text.Set( (const char*) content.GetConstBufferPtr(), content.GetDataSize() );
    CORE::CDataNode document;
    if ( !COM::CJsonRpcEndpoint::ParseJsonText( text, document ) )
        return false;
    if ( CacheFormat != document.GetAttributeValueOrChildValueByName( "format" ).AsString( CORE::CString::Empty, true ) ||
         key != document.GetAttributeValueOrChildValueByName( "key" ).AsString( CORE::CString::Empty, true ) )
        return false;
    digest = document.GetAttributeValueOrChildValueByName( "sha256" ).AsString( CORE::CString::Empty, true );
    entry.bytes = document.GetAttributeValueOrChildValueByName( "bytes" ).AsUInt64( 0, true );
    entry.lastUsedMs = document.GetAttributeValueOrChildValueByName( "usedMs" ).AsUInt64( 0, true );
    CORE::CString::StringVector owners;
    document.GetValuesOfChildByName( "owners", owners );
    entry.owners.clear();
    for ( size_t i=0; i<owners.size(); ++i )
        entry.owners.insert( owners[ i ] );
    const CORE::CDataNode* infoNode = document.FindChild( "info" );
    info.Clear();
    if ( GUCEF_NULL != infoNode )
        info.Copy( *infoNode );
    info.SetName( "info" );
    return entry.bytes > 0 && entry.bytes <= MaxSheetBytes && IsValidKey( digest );
}

/*-------------------------------------------------------------------------*/

bool
CCaptureCache::WriteDocumentLocked( const CORE::CString& key, const SEntry& entry, const CORE::CString& digest, const CORE::CDataNode& info ) const
{GUCEF_TRACE;

    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "format", CORE::CString( CacheFormat ) );
    document.SetAttribute( "version", (UInt32) 1 );
    document.SetAttribute( "key", key );
    document.SetAttribute( "sha256", digest );
    document.SetAttribute( "bytes", entry.bytes );
    document.SetAttribute( "usedMs", entry.lastUsedMs );
    CORE::CString::StringVector owners( entry.owners.begin(), entry.owners.end() );
    document.SetValuesOfChildByName( "owners", owners );
    CORE::CDataNode* infoNode = document.AddChild( info );
    if ( GUCEF_NULL != infoNode )
        infoNode->SetName( "info" );
    CORE::CString text;
    if ( !COM::CJsonRpcEndpoint::ToJsonText( document, text ) )
        return false;
    CORE::CDynamicBuffer content;
    content.CopyFrom( text.ByteSize() - 1, text.C_String() );
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFileAtomically( DocumentPath( key ), content, true );
}

/*-------------------------------------------------------------------------*/

void
CCaptureCache::RemoveLocked( const CORE::CString& key )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.DeleteFile( DocumentPath( key ), true );
    vfs.DeleteFile( PngPath( key ), true );
    TEntryMap::iterator i = m_entries.find( key );
    if ( i != m_entries.end() )
    {
        m_bytes -= (*i).second.bytes < m_bytes ? (*i).second.bytes : m_bytes;
        m_entries.erase( i );
    }
}

/*-------------------------------------------------------------------------*/

void
CCaptureCache::ScanLocked( void )
{GUCEF_TRACE;

    m_entries.clear();
    m_bytes = 0;
    m_storesSinceScan = 0;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, m_folder, false, false, CORE::CString::Empty );

    CORE::CString::StringSet names;
    for ( VFS::CVFS::TStringVector::const_iterator f=files.begin(); f!=files.end(); ++f )
        names.insert( (*f) );
    for ( CORE::CString::StringSet::const_iterator n=names.begin(); n!=names.end(); ++n )
    {
        // only what is named as the cache names its files is touched
        const CORE::CString& name = (*n);
        if ( name.Length() <= KeyLength )
            continue;
        const CORE::CString key = name.SubstrToIndex( KeyLength, true );
        const CORE::CString rest = name.CutChars( KeyLength, true );
        if ( !IsValidKey( key ) )
            continue;
        if ( ".json" == rest )
        {
            SEntry entry;
            CORE::CString digest;
            CORE::CDataNode info;
            if ( LoadDocumentLocked( key, entry, digest, info ) && vfs.FileExists( PngPath( key ) ) )
            {
                m_bytes += entry.bytes;
                m_entries[ key ] = entry;
            }
            else
                RemoveLocked( key );
        }
        else
        if ( ".png" == rest )
        {
            // a picture without its entry: the write of the entry did not happen
            if ( names.end() == names.find( key + ".json" ) )
                vfs.DeleteFile( PngPath( key ), true );
        }
        else
        if ( 0 == rest.HasSubstr( ".png.tmp", true ) || 0 == rest.HasSubstr( ".json.tmp", true ) )
        {
            vfs.DeleteFile( m_folder + "/" + name, true );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CCaptureCache::EvictLocked( void )
{GUCEF_TRACE;

    while ( !m_entries.empty() && ( m_bytes > m_maxBytes || m_entries.size() > m_maxEntries ) )
    {
        TEntryMap::const_iterator oldest = m_entries.begin();
        for ( TEntryMap::const_iterator i=m_entries.begin(); i!=m_entries.end(); ++i )
            if ( (*i).second.lastUsedMs < (*oldest).second.lastUsedMs )
                oldest = i;
        const CORE::CString key = (*oldest).first;
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CCaptureCache: Removing the least recently used sheet " << key );
        RemoveLocked( key );
    }
}

/*-------------------------------------------------------------------------*/

bool
CCaptureCache::Find( const CORE::CString& key, const CORE::CString::StringSet& owners, CCaptureSheet& sheet )
{GUCEF_TRACE;

    sheet.Clear();
    if ( !IsValidKey( key ) )
        return false;
    MT::CScopeMutex lock( m_lock );
    if ( 0 == m_maxEntries || 0 == m_maxBytes )
        return false;

    // the folder is asked, not only the memory: another process may have stored or removed the sheet
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    SEntry entry;
    CORE::CString digest;
    CORE::CDataNode info;
    if ( !LoadDocumentLocked( key, entry, digest, info ) || !vfs.FileExists( PngPath( key ) ) ||
         vfs.GetFileSize( PngPath( key ) ) != entry.bytes || !vfs.LoadFile( sheet.png, PngPath( key ) ) ||
         !CCaptureSheet::IsPng( sheet.png ) ||
         digest != ASSETCONVERTER::CContentHash::HashBuffer( sheet.png.GetConstBufferPtr(), sheet.png.GetDataSize() ) )
    {
        sheet.Clear();
        if ( m_entries.end() != m_entries.find( key ) || vfs.FileExists( DocumentPath( key ) ) )
            RemoveLocked( key );
        return false;
    }
    entry.owners.insert( owners.begin(), owners.end() );
    entry.lastUsedMs = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    TEntryMap::iterator known = m_entries.find( key );
    if ( known == m_entries.end() )
        m_bytes += entry.bytes;
    m_entries[ key ] = entry;
    WriteDocumentLocked( key, entry, digest, info );
    sheet.info.Copy( info );
    sheet.info.SetName( "info" );
    sheet.owners = entry.owners;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureCache::Store( const CORE::CString& key, const CCaptureSheet& sheet )
{GUCEF_TRACE;

    if ( !IsValidKey( key ) || !CCaptureSheet::IsPng( sheet.png ) || sheet.png.GetDataSize() > MaxSheetBytes )
        return false;
    MT::CScopeMutex lock( m_lock );
    if ( 0 == m_maxEntries || (UInt64) sheet.png.GetDataSize() > m_maxBytes )
        return false;

    SEntry entry;
    CORE::CString earlierDigest;
    CORE::CDataNode earlierInfo;
    if ( LoadDocumentLocked( key, entry, earlierDigest, earlierInfo ) )
        entry.owners.insert( sheet.owners.begin(), sheet.owners.end() );
    else
        entry.owners = sheet.owners;
    entry.bytes = sheet.png.GetDataSize();
    entry.lastUsedMs = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();

    const CORE::CString digest = ASSETCONVERTER::CContentHash::HashBuffer( sheet.png.GetConstBufferPtr(), sheet.png.GetDataSize() );
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFileAtomically( PngPath( key ), sheet.png, true ) ||
         !WriteDocumentLocked( key, entry, digest, sheet.info ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CCaptureCache: A sheet cannot be written to the cache" );
        RemoveLocked( key );
        return false;
    }
    TEntryMap::iterator known = m_entries.find( key );
    if ( known != m_entries.end() )
        m_bytes -= (*known).second.bytes < m_bytes ? (*known).second.bytes : m_bytes;
    m_bytes += entry.bytes;
    m_entries[ key ] = entry;
    if ( ++m_storesSinceScan >= StoresBetweenScans )
        ScanLocked();
    EvictLocked();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CCaptureCache::PurgeOwner( const CORE::CString& owner )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_folder.IsNULLOrEmpty() )
        return 0;
    // what other processes stored is purged too
    ScanLocked();
    CORE::CString::StringVector keys;
    for ( TEntryMap::const_iterator i=m_entries.begin(); i!=m_entries.end(); ++i )
        if ( (*i).second.owners.end() != (*i).second.owners.find( owner ) )
            keys.push_back( (*i).first );
    for ( size_t i=0; i<keys.size(); ++i )
        RemoveLocked( keys[ i ] );
    return (UInt32) keys.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CCaptureCache::GetEntryCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

UInt64
CCaptureCache::GetByteCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_bytes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
