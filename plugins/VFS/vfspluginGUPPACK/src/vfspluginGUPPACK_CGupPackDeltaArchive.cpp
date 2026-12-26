/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSHANDLE_H
#include "gucefVFS_CVFSHandle.h"
#define GUCEF_VFS_CVFSHANDLE_H
#endif /* GUCEF_VFS_CVFSHANDLE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H
#include "gucefGUPPACK_CGupPackDeltaContentAccess.h"
#define GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLOADER_H
#include "gucefGUPPACK_CGupPackLoader.h"
#define GUCEF_GUPPACK_CGUPPACKLOADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKLOADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#include "gucefGUPPACK_CGupPackPackRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#include "gucefGUPPACK_CGupPackRootVersion.h"
#define GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKROOTVERSION_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#include "gucefGUPPACK_CGupPackContentDigester.h"
#define GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H
#include "gucefGUPPACK_CGupPackDeltaStatistics.h"
#define GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H
#include "vfspluginGUPPACK_CGupPackMountPolicy.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKMOUNTPOLICY_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H
#include "vfspluginGUPPACK_CGupPackTreeLister.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTREELISTER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDELTAARCHIVE_H
#include "vfspluginGUPPACK_CGupPackDeltaArchive.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDELTAARCHIVE_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDELTAARCHIVE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const VFS::CString CGupPackDeltaArchive::GupPackDeltaArchiveTypeName = "guppackdelta";

static const char* SettingBase = "guppackdelta.base";
static const char* DeletedFolder = ".deleted";
static const char* AttributesFolder = ".attributes";
static const char* InfoFolder = ".guppackdelta";
static const char* InfoFile = ".guppackdelta/info.txt";
static const char* EntriesFile = ".guppackdelta/entries.txt";

/*-------------------------------------------------------------------------*/

static CORE::CString
HexText( const UInt8* bytes, UInt32 count )
{GUCEF_TRACE;

    static const char digits[] = "0123456789abcdef";
    CORE::CString text;
    for ( UInt32 i = 0; i < count; ++i )
    {
        text += CORE::CString( digits + ( bytes[ i ] >> 4 ), 1 );
        text += CORE::CString( digits + ( bytes[ i ] & 15 ), 1 );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

static const char*
KindText( PACKLIB::EGupPackVersionKind kind )
{GUCEF_TRACE;

    return kind == PACKLIB::GUPPACK_VERSION_SIGNED_ROOT ? "signed root" : ( kind == PACKLIB::GUPPACK_VERSION_CONTENT_CATALOG ? "content catalog" : "unknown" );
}

/*-------------------------------------------------------------------------*/

static const char*
OperationText( PACKLIB::CGupPackDeltaFormat::EOperation operation )
{GUCEF_TRACE;

    switch ( operation )
    {
        case PACKLIB::CGupPackDeltaFormat::OpAdd: return "add";
        case PACKLIB::CGupPackDeltaFormat::OpDelete: return "delete";
        case PACKLIB::CGupPackDeltaFormat::OpChange: return "change";
        default: return "attributes";
    }
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaArchive::CGupPackDeltaArchive( void )
    : VFS::CArchive()
    , m_archiveName()
    , m_archivePath()
    , m_resource()
    , m_delta()
    , m_base()
    , m_tree()
    , m_nodes()
    , m_info()
    , m_entries()
    , m_loadFailure()
    , m_readRefusal()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackDeltaArchive::~CGupPackDeltaArchive()
{GUCEF_TRACE;

    UnloadArchive();
}

/*-------------------------------------------------------------------------*/

PACKLIB::TGupPackDeltaReaderPtr
CGupPackDeltaArchive::GetDeltaReader( void ) const
{GUCEF_TRACE;

    return m_delta;
}

/*-------------------------------------------------------------------------*/

PACKLIB::TGupPackReaderPtr
CGupPackDeltaArchive::GetBaseReader( void ) const
{GUCEF_TRACE;

    return m_base;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackDeltaArchive::GetLastLoadFailureReason( void ) const
{GUCEF_TRACE;

    return m_loadFailure;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackDeltaArchive::GetLastReadRefusalReason( void ) const
{GUCEF_TRACE;

    return m_readRefusal;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::LoadBase( const CORE::CString& basePath, const PACKLIB::CGupPackTrustPolicy* policy )
{GUCEF_TRACE;

    PACKLIB::CGupPackLoader loader;
    if ( GUCEF_NULL != policy )
        loader.SetPolicy( *policy );
    m_base = loader.LoadReaderFromFile( basePath );
    if ( m_base.IsNULL() )
    {
        m_loadFailure = "The base pack \"" + basePath + "\" is not accepted: " + loader.GetErrorMessage();
        return false;
    }

    // the base has to be the one that the delta applies to, which is a question of its identity and not of its file name
    PACKLIB::CGupPackPackRootSource root( m_base, basePath );
    PACKLIB::IGupPackRootSource::TEntryVector entries;
    PACKLIB::CGupPackContentDigester digester( root, true );
    PACKLIB::CGupPackVersionId fallback, actual;
    CORE::CString error;
    if ( !root.Enumerate( entries ) || !PACKLIB::CGupPackRootVersion::Resolve( root, entries, digester, fallback, actual, error ) )
    {
        m_loadFailure = "The base pack \"" + basePath + "\" cannot be identified: " + ( error.IsNULLOrEmpty() ? root.GetErrorMessage() : error );
        m_base.Unlink();
        return false;
    }
    CORE::CString reason;
    if ( !m_delta->CheckBase( actual, reason ) )
    {
        m_loadFailure = "The base pack \"" + basePath + "\" is not the one the delta pack applies to: " + reason;
        m_base.Unlink();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackDeltaArchive::MakeInfoText( void ) const
{GUCEF_TRACE;

    const PACKLIB::CGupPackDeltaReader& d = *m_delta.GetPointerAlways();
    CORE::CString text;
    text += "pack: " + HexText( d.GetBaseVersion().GetPackId(), 16 ) + "\n";
    text += "title: " + HexText( d.GetBaseVersion().GetTitleId(), 16 ) + "\n";
    text += "format: " + CORE::UInt32ToString( (UInt32) ( d.GetFormatVersion() >> 16 ) ) + "." + CORE::UInt32ToString( (UInt32) ( d.GetFormatVersion() & 0xFFFF ) ) + "\n";
    text += CORE::CString( "signed: " ) + ( d.IsSigned() ? "yes" : "no" ) + ", verified: " + ( d.IsVerified() ? "yes" : "no" ) + "\n";
    text += CORE::CString( "protected sections: " ) + ( d.IsProtected() ? "yes" : "no" ) + ", encrypted blocks: " + ( d.HasEncryptedBlocks() ? "yes" : "no" ) + "\n";
    text += "channel: " + CORE::UInt32ToString( d.GetChannel() ) + ", claimed profile: " + CORE::UInt32ToString( d.GetClaimedProfile() ) + "\n";
    text += "base generation: " + CORE::UInt64ToString( d.GetBaseVersion().GetGeneration() ) + ", identified by " + KindText( d.GetBaseVersion().GetKind() ) + ", digest " + HexText( d.GetBaseVersion().GetDigest(), 32 ) + "\n";
    text += "result generation: " + CORE::UInt64ToString( d.GetResultVersion().GetGeneration() ) + ", identified by " + KindText( d.GetResultVersion().GetKind() ) + ", digest " + HexText( d.GetResultVersion().GetDigest(), 32 ) + "\n";
    text += CORE::CString( "chunking: " ) + ( d.HasVariableBlocks() ? "content defined" : "fixed" ) + ", nominal block size " + CORE::UInt32ToString( (UInt32) 1 << d.GetNominalBlockSizeLog2() ) + "\n";
    text += CORE::CString( "result index carried: " ) + ( d.HasResultIndex() ? "yes" : "no" ) + "\n";
    text += "creator: " + d.GetCreatorTool() + "\n";
    PACKLIB::CGupPackDeltaStatistics stats;
    d.GetStatistics( stats );
    text += "file size: " + CORE::UInt64ToString( d.GetSourceSize() ) + "\n";
    text += stats.Describe() + "\n";
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackDeltaArchive::MakeEntriesText( void ) const
{GUCEF_TRACE;

    const PACKLIB::CGupPackDeltaReader& d = *m_delta.GetPointerAlways();
    CORE::CString text;
    for ( UInt32 i = 0; i < d.GetEntryCount(); ++i )
    {
        const PACKLIB::CGupPackDeltaEntry& entry = d.GetEntry( i );
        UInt32 carried = 0, referenced = 0;
        for ( UInt32 b = 0; b < entry.GetBlockRefCount(); ++b )
        {
            if ( 0 != ( d.GetBlockRef( entry.GetFirstBlockRef() + b ).flags & PACKLIB::CGupPackDeltaFormat::BlockRefNew ) )
                ++carried;
            else
                ++referenced;
        }
        text += CORE::CString( OperationText( entry.GetOperation() ) ) + "\t" + ( entry.GetDirectory() ? "directory" : "file" ) + "\t" + entry.GetName() + "\t" +
                CORE::UInt64ToString( entry.GetBaseSize() ) + "\t" + CORE::UInt64ToString( entry.GetResultSize() ) + "\t" +
                CORE::UInt32ToString( carried ) + "\t" + CORE::UInt32ToString( referenced ) + "\n";
    }
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::BuildTree( void )
{GUCEF_TRACE;

    m_tree.Clear();
    m_nodes.clear();
    const PACKLIB::CGupPackDeltaReader& d = *m_delta.GetPointerAlways();

    // the folders of the archive are not paths of the delta
    for ( UInt32 i = 0; i < d.GetEntryCount(); ++i )
    {
        const CORE::CString& name = d.GetEntry( i ).GetName();
        const CORE::CString top = name.SubstrToChar( '/', true );
        if ( top == DeletedFolder || top == AttributesFolder || top == InfoFolder )
        {
            m_loadFailure = "The delta pack has an instruction below the folder " + top + ", which the archive uses for itself";
            return false;
        }
    }

    // the tree has its root, also when the delta holds nothing
    m_tree.AddPath( InfoFile, false, 0 );
    SNode info;
    info.kind = SNode::KIND_TEXT;
    info.entryIndex = 0;
    m_nodes[ InfoFile ] = info;
    m_tree.AddPath( EntriesFile, false, 0 );
    SNode entries;
    entries.kind = SNode::KIND_TEXT;
    entries.entryIndex = 1;
    m_nodes[ EntriesFile ] = entries;

    for ( UInt32 i = 0; i < d.GetEntryCount(); ++i )
    {
        const PACKLIB::CGupPackDeltaEntry& entry = d.GetEntry( i );
        SNode node;
        node.entryIndex = i;
        CORE::CString path = entry.GetName();
        switch ( entry.GetOperation() )
        {
            case PACKLIB::CGupPackDeltaFormat::OpAdd:
            case PACKLIB::CGupPackDeltaFormat::OpChange:
                node.kind = SNode::KIND_CONTENT;
                break;
            case PACKLIB::CGupPackDeltaFormat::OpDelete:
                node.kind = SNode::KIND_DELETED;
                path = CORE::CString( DeletedFolder ) + "/" + path;
                break;
            default:
                node.kind = SNode::KIND_ATTRIBUTES;
                path = CORE::CString( AttributesFolder ) + "/" + path;
                break;
        }
        m_tree.AddPath( path, entry.GetDirectory(), i );
        if ( !entry.GetDirectory() )
            m_nodes[ path ] = node;
    }
    m_info = MakeInfoText();
    m_entries = MakeEntriesText();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::LoadFromAccess( const VFS::CString& archiveName               ,
                                      const VFS::CString& archivePath               ,
                                      CORE::IOAccessPtr access                      ,
                                      const VFS::CArchiveSettings* settings         )
{GUCEF_TRACE;

    UnloadArchive();
    m_loadFailure.Clear();

    // the application's policy is looked up by the mount path and the settings of the mount add to it, as for a pack
    PACKLIB::CGupPackTrustPolicy policy;
    bool havePolicy = false;
    if ( !CGupPackMountPolicy::Resolve( archiveName, settings, policy, havePolicy, m_loadFailure ) )
        return false;

    m_delta = PACKLIB::TGupPackDeltaReaderPtr( GUCEF_NEW PACKLIB::CGupPackDeltaReader() );
    if ( !m_delta->Load( access, havePolicy ? &policy : GUCEF_NULL ) )
    {
        m_loadFailure = m_delta->GetErrorMessage();
        m_delta.Unlink();
        return false;
    }

    if ( GUCEF_NULL != settings && settings->GetArchiveSpecificSettings().HasKey( SettingBase ) )
    {
        if ( !LoadBase( settings->GetArchiveSpecificSettings().GetValue( SettingBase ).AsString(), havePolicy ? &policy : GUCEF_NULL ) )
        {
            m_delta.Unlink();
            return false;
        }
    }

    if ( !BuildTree() )
    {
        m_delta.Unlink();
        m_base.Unlink();
        return false;
    }
    m_archiveName = archiveName;
    m_archivePath = archivePath;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GupPackDeltaArchive: Loaded delta pack \"" << m_archiveName << "\" with " << m_delta->GetEntryCount() << " instructions" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::LoadArchive( const VFS::CArchiveSettings& settings )
{GUCEF_TRACE;

    if ( settings.GetWriteableRequested() )
    {
        m_loadFailure = "A delta pack is read only";
        return false;
    }

    // the vfs hands over the actual path of the file
    CORE::IOAccessPtr access = PACKLIB::CGupPackNativeFileAccess::Make()->OpenForRead( settings.GetActualArchivePath() );
    if ( access.IsNULL() )
    {
        m_loadFailure = "The delta pack cannot be opened: " + settings.GetActualArchivePath();
        return false;
    }
    return LoadFromAccess( settings.GetArchiveName(), settings.GetArchivePath(), access, &settings );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::LoadArchive( const VFS::CString& archiveName       ,
                                   VFS::TBasicVfsResourcePtr vfsResource ,
                                   const bool writeableRequest           )
{GUCEF_TRACE;

    if ( writeableRequest || vfsResource.IsNULL() || vfsResource->GetAccess().IsNULL() )
        return false;
    if ( !LoadFromAccess( archiveName, vfsResource->GetFilePath(), vfsResource->GetAccess(), GUCEF_NULL ) )
        return false;
    m_resource = vfsResource;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::LoadArchive( const VFS::CArchiveSettings& settings ,
                                   VFS::TBasicVfsResourcePtr vfsResource )
{GUCEF_TRACE;

    if ( settings.GetWriteableRequested() || vfsResource.IsNULL() || vfsResource->GetAccess().IsNULL() )
        return false;
    if ( !LoadFromAccess( settings.GetArchiveName(), vfsResource->GetFilePath(), vfsResource->GetAccess(), &settings ) )
        return false;
    m_resource = vfsResource;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::UnloadArchive( void )
{GUCEF_TRACE;

    m_tree.Clear();
    m_nodes.clear();
    m_base.Unlink();
    m_delta.Unlink();
    m_resource.Unlink();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::FindNode( const VFS::CString& path, SNode& node ) const
{GUCEF_TRACE;

    CORE::CString canonical;
    if ( !PACKLIB::CGupPackFormat::ToCanonicalPath( path, canonical ) )
        return false;
    TNodeMap::const_iterator i = m_nodes.find( canonical );
    if ( i == m_nodes.end() )
        return false;
    node = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::GetNodeSize( const SNode& node, UInt64& size ) const
{GUCEF_TRACE;

    if ( node.kind == SNode::KIND_TEXT )
    {
        size = PACKLIB::CGupPackFormat::ByteLength( node.entryIndex == 0 ? m_info : m_entries );
        return true;
    }
    const PACKLIB::CGupPackDeltaEntry& entry = m_delta->GetEntry( node.entryIndex );
    size = node.kind == SNode::KIND_DELETED ? entry.GetBaseSize() : entry.GetResultSize();
    return true;
}

/*-------------------------------------------------------------------------*/

VFS::TBasicVfsResourcePtr
CGupPackDeltaArchive::GetFile( const VFS::CString& file      ,
                               const char* mode              ,
                               const VFS::UInt32 memLoadSize ,
                               const bool overwrite          )
{GUCEF_TRACE;

    m_readRefusal.Clear();
    if ( GUCEF_NULL == mode || *mode != 'r' )
    {
        m_readRefusal = "A delta pack is read only";
        return VFS::TBasicVfsResourcePtr();
    }
    SNode node;
    if ( m_delta.IsNULL() || !FindNode( file, node ) )
    {
        m_readRefusal = "The delta pack shows no such file";
        return VFS::TBasicVfsResourcePtr();
    }

    CORE::CString canonical;
    PACKLIB::CGupPackFormat::ToCanonicalPath( file, canonical );
    const CORE::CString baseName = canonical.SubstrToChar( '/', false );
    CORE::CString filePath = m_archivePath;
    CORE::AppendToPath( filePath, file );

    if ( node.kind == SNode::KIND_TEXT )
    {
        const CORE::CString& text = node.entryIndex == 0 ? m_info : m_entries;
        VFS::CVFSHandle::TDynamicBufferPtr buffer( GUCEF_NEW CORE::CDynamicBuffer( PACKLIB::CGupPackFormat::ByteLength( text ) + 1, true ) );
        buffer->Append( text.C_String(), PACKLIB::CGupPackFormat::ByteLength( text ) );
        CORE::IOAccessPtr access( GUCEF_NEW CORE::CDynamicBufferAccess( static_cast< const CORE::CDynamicBuffer& >( *buffer ) ) );
        return VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( access, baseName, filePath, buffer ), this );
    }
    if ( node.kind == SNode::KIND_DELETED )
    {
        m_readRefusal = "The path is deleted by the delta pack: there is no content, only the mark of the deletion";
        return VFS::TBasicVfsResourcePtr();
    }
    if ( node.kind == SNode::KIND_ATTRIBUTES )
    {
        m_readRefusal = "The delta pack changes only the attributes of this file: it carries no content";
        return VFS::TBasicVfsResourcePtr();
    }

    // the content is put together from the blocks that the delta carries and, when there are such, those of the base
    PACKLIB::CGupPackDeltaContentAccess* content = GUCEF_NEW PACKLIB::CGupPackDeltaContentAccess( m_delta, node.entryIndex, m_base );
    CORE::IOAccessPtr access( content );
    if ( !content->IsResolvable() )
    {
        m_readRefusal = content->GetRefusalReason() + ( m_base.IsNULL() ? ": set guppackdelta.base to the pack that the delta pack applies to" : CORE::CString::Empty );
        return VFS::TBasicVfsResourcePtr();
    }
    return VFS::TVfsResourcePtr( GUCEF_NEW VFS::CVFSHandle( access, baseName, filePath ), this );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::StoreAsFile( const CORE::CString& filepath    ,
                                   const CORE::CDynamicBuffer& data ,
                                   const CORE::UInt64 offset        ,
                                   const bool overwrite             )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaArchive::GetFileList( TStringVector& outputList                   ,
                                   const CORE::CString& mountLocation          ,
                                   const CORE::CString& archiveLocation        ,
                                   bool recursive                              ,
                                   bool includePathInFilename                  ,
                                   const CORE::CString::StringSet& nameFilters ,
                                   UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    if ( m_delta.IsNULL() )
        return;
    const CORE::CString dirKey = PACKLIB::CGupPackDirectoryTree::NormalizeDirectoryPath( archiveLocation );
    CGupPackTreeLister::Append( m_tree, outputList, dirKey, dirKey, CORE::CString::Empty, mountLocation, false, recursive, includePathInFilename, nameFilters, maxListEntries );
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaArchive::GetDirList( TStringVector& outputList                   ,
                                  const CORE::CString& mountLocation          ,
                                  const CORE::CString& archiveLocation        ,
                                  bool recursive                              ,
                                  bool includeParentDirInName                 ,
                                  const CORE::CString::StringSet& nameFilters ,
                                  UInt32 maxListEntries                       ) const
{GUCEF_TRACE;

    if ( m_delta.IsNULL() )
        return;
    const CORE::CString dirKey = PACKLIB::CGupPackDirectoryTree::NormalizeDirectoryPath( archiveLocation );
    CGupPackTreeLister::Append( m_tree, outputList, dirKey, dirKey, CORE::CString::Empty, mountLocation, true, recursive, includeParentDirInName, nameFilters, maxListEntries );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::DeleteFile( const VFS::CString& filePath )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::MoveFile( const VFS::CString& oldFilePath ,
                                const VFS::CString& newFilePath ,
                                const bool overwrite            )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

static bool
EntryModificationTimeMs( const PACKLIB::CGupPackDeltaEntry& entry, UInt64& unixMs )
{GUCEF_TRACE;

    const CORE::CDynamicBuffer& ext = entry.GetExtensions();
    const UInt8* data = static_cast< const UInt8* >( ext.GetConstBufferPtr() );
    UInt32 pos = 0;
    for ( ;; )
    {
        UInt16 type = 0, flags = 0;
        const UInt8* value = GUCEF_NULL;
        UInt32 length = 0;
        if ( PACKLIB::CGupPackFormat::NextTlv( data, ext.GetDataSize(), pos, type, flags, value, length ) <= 0 )
            return false;
        if ( type == PACKLIB::CGupPackFormat::ExtModificationTime && length == 8 )
        {
            unixMs = PACKLIB::CGupPackFormat::ReadU64( value );
            return true;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::GetFileMetaData( const VFS::CString& filePath      ,
                                       CORE::CResourceMetaData& metaData ) const
{GUCEF_TRACE;

    metaData.Clear();
    SNode node;
    if ( m_delta.IsNULL() || !FindNode( filePath, node ) )
        return false;
    CORE::CString name;
    PACKLIB::CGupPackFormat::ToCanonicalPath( filePath, name );
    UInt64 size = 0;
    GetNodeSize( node, size );
    metaData.resourceExists = true;
    metaData.name = name.SubstrToChar( '/', false );
    metaData.hasName = true;
    metaData.resourceSizeInBytes = size;
    metaData.hasResourceSizeInBytes = true;
    metaData.isReadOnly = true;
    metaData.hasIsReadOnly = true;
    if ( node.kind != SNode::KIND_TEXT )
    {
        UInt64 unixMs = 0;
        if ( EntryModificationTimeMs( m_delta->GetEntry( node.entryIndex ), unixMs ) )
        {
            metaData.modifiedDateTime.FromUnixEpochBasedTicksInMillisecs( unixMs );
            metaData.hasModifiedDateTime = true;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::FileExists( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    SNode node;
    return !m_delta.IsNULL() && FindNode( filePath, node );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::DirExists( const VFS::CString& dirPath ) const
{GUCEF_TRACE;

    return !m_delta.IsNULL() && m_tree.DirectoryExists( dirPath );
}

/*-------------------------------------------------------------------------*/

VFS::UInt64
CGupPackDeltaArchive::GetFileSize( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    SNode node;
    UInt64 size = 0;
    if ( m_delta.IsNULL() || !FindNode( filePath, node ) || !GetNodeSize( node, size ) )
        return 0;
    return size;
}

/*-------------------------------------------------------------------------*/

VFS::CString
CGupPackDeltaArchive::GetFileHash( const VFS::CString& file ) const
{GUCEF_TRACE;

    return VFS::CString::Empty;
}

/*-------------------------------------------------------------------------*/

VFS::CVfsDigest
CGupPackDeltaArchive::GetFileDigest( const VFS::CString& file ) const
{GUCEF_TRACE;

    SNode node;
    if ( m_delta.IsNULL() || !FindNode( file, node ) || node.kind != SNode::KIND_CONTENT )
        return VFS::CVfsDigest();
    const PACKLIB::CGupPackDeltaEntry& entry = m_delta->GetEntry( node.entryIndex );
    if ( !entry.GetHasContentDigest() )
        return VFS::CVfsDigest();
    return VFS::CVfsDigest( VFS::CVfsDigest::ALGORITHM_SHA256, VFS::CString( HexText( entry.GetContentDigest(), 32 ) ) );
}

/*-------------------------------------------------------------------------*/

CORE::CDateTime
CGupPackDeltaArchive::GetFileModificationTime( const VFS::CString& filePath ) const
{GUCEF_TRACE;

    CORE::CDateTime time;
    SNode node;
    UInt64 unixMs = 0;
    if ( !m_delta.IsNULL() && FindNode( filePath, node ) && node.kind != SNode::KIND_TEXT && EntryModificationTimeMs( m_delta->GetEntry( node.entryIndex ), unixMs ) )
        time.FromUnixEpochBasedTicksInMillisecs( unixMs );
    return time;
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CGupPackDeltaArchive::GetArchiveName( void ) const
{GUCEF_TRACE;

    return m_archiveName;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaArchive::IsWriteable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

const VFS::CString&
CGupPackDeltaArchive::GetType( void ) const
{GUCEF_TRACE;

    return GupPackDeltaArchiveTypeName;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaArchive::DestroyObject( VFS::CVFSHandle* objectToBeDestroyed ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != objectToBeDestroyed )
    {
        objectToBeDestroyed->GetAccess().Unlink();
        GUCEF_DELETE objectToBeDestroyed;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
