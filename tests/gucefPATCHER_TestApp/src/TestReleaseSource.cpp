/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATER_H
#include "gucefPATCHER_CProductUpdater.h"
#define GUCEF_PATCHER_CPRODUCTUPDATER_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATER_H ? */

#include "TestPatcherUtils.h"
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestReleaseSource.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherTest {

/*-------------------------------------------------------------------------*/

PATCHER::CReleaseManifest
MakeRelease( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseFileVector& files )
{GUCEF_TRACE;

    PATCHER::CReleaseManifest manifest = MakeManifest( product, channel, sequence );
    PATCHER::CReleaseComponent& component = AddComponent( manifest, "main" );
    for ( size_t i=0; i<files.size(); ++i )
        component.files.push_back( MakeEntry( files[ i ].path, files[ i ].content, files[ i ].executable ) );
    return manifest;
}

/*-------------------------------------------------------------------------*/

SDiskTree
ExpectedTree( const TReleaseFileVector& files )
{GUCEF_TRACE;

    SDiskTree tree;
    for ( size_t i=0; i<files.size(); ++i )
    {
        const bool executable = CScratchInstall::PlatformHasExecutableBit() && files[ i ].executable;
        tree.files[ files[ i ].path ] = SDiskFile( files[ i ].content, executable );
        CORE::CString parent = PATCHER::CReleaseDocumentRules::GetParentPath( files[ i ].path );
        while ( !parent.IsNULLOrEmpty() )
        {
            tree.dirs.insert( parent );
            parent = PATCHER::CReleaseDocumentRules::GetParentPath( parent );
        }
    }
    return tree;
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakePattern( UInt32 length, UInt32 seed )
{GUCEF_TRACE;

    if ( 0 == length )
        return CORE::CString::Empty;
    CORE::CDynamicBuffer buffer( length, true );
    char* text = static_cast< char* >( buffer.GetBufferPtr() );
    CTestRandom random( seed );
    for ( UInt32 i=0; i<length; ++i )
        text[ i ] = (char) ( 'a' + random.Below( 26 ) );
    return CORE::CString( text, length );
}

/*-------------------------------------------------------------------------*/

bool
WritePatternFile( const CORE::CString& diskPath, UInt64 size, UInt32 seed, CORE::CString& sha256Hex )
{GUCEF_TRACE;

    if ( !CORE::CreateDirs( CORE::StripFilename( diskPath ) ) )
        return false;
    CORE::CFileAccess file;
    if ( !file.Open( diskPath, "wb" ) )
        return false;
    const UInt32 chunkSize = 1024 * 1024;
    CORE::CDynamicBuffer buffer( chunkSize, true );
    UInt8* chunk = static_cast< UInt8* >( buffer.GetBufferPtr() );
    CTestRandom random( seed );
    CORE::CSha256 sha256;
    UInt64 written = 0;
    while ( written < size )
    {
        const UInt32 now = size - written < chunkSize ? (UInt32) ( size - written ) : chunkSize;
        for ( UInt32 i=0; i<now; i+=4 )
        {
            const UInt32 value = random.Next();
            for ( UInt32 b=0; b<4 && i+b<now; ++b )
                chunk[ i + b ] = (UInt8) ( value >> ( 8 * b ) );
        }
        sha256.Update( chunk, now );
        if ( now != file.Write( chunk, 1, now ) )
            return false;
        written += now;
    }
    file.Close();
    UInt8 digest[ CORE::CSha256::DigestSize ];
    sha256.Final( digest );
    sha256Hex = CORE::ConvertBytesToLowerHexString( digest, CORE::CSha256::DigestSize );
    return true;
}

/*-------------------------------------------------------------------------*/

static void
VisitFiles( const CORE::CString& diskDir, const CORE::CString& suffix, bool& found, UInt32& count )
{GUCEF_TRACE;

    CORE::CString::StringVector subDirs;
    CORE::CFileSystemIterator it;
    if ( it.FindFirst( diskDir ) )
    {
        do
        {
            const CORE::CString name = it.GetResourceName();
            if ( name.IsNULLOrEmpty() || "." == name || ".." == name )
                continue;
            if ( it.IsADirectory() )
                subDirs.push_back( name );
            else
            {
                ++count;
                if ( !suffix.IsNULLOrEmpty() && name.EndsWith( suffix ) )
                    found = true;
            }
        }
        while ( it.FindNext() );
        it.FindClose();
    }
    for ( size_t i=0; i<subDirs.size(); ++i )
        VisitFiles( CORE::CombinePath( diskDir, subDirs[ i ] ), suffix, found, count );
}

/*-------------------------------------------------------------------------*/

bool
HasFileWithSuffix( const CORE::CString& diskDir, const CORE::CString& suffix )
{GUCEF_TRACE;

    bool found = false;
    UInt32 count = 0;
    VisitFiles( diskDir, suffix, found, count );
    return found;
}

/*-------------------------------------------------------------------------*/

UInt32
CountFiles( const CORE::CString& diskDir )
{GUCEF_TRACE;

    bool found = false;
    UInt32 count = 0;
    VisitFiles( diskDir, CORE::CString::Empty, found, count );
    return count;
}

/*-------------------------------------------------------------------------*/

CTestReleaseSource::CTestReleaseSource( const CORE::CString& name )
    : m_dir( "Source" + name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTestReleaseSource::IsMounted( void ) const
{GUCEF_TRACE;

    return m_dir.IsMounted();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTestReleaseSource::GetPrefix( void ) const
{GUCEF_TRACE;

    return m_dir.GetRoot();
}

/*-------------------------------------------------------------------------*/

CScratchInstall&
CTestReleaseSource::Dir( void )
{GUCEF_TRACE;

    return m_dir;
}

/*-------------------------------------------------------------------------*/

bool
CTestReleaseSource::Publish( const PATCHER::CReleaseManifest& manifest, const TReleaseFileVector& files, bool withPointer )
{GUCEF_TRACE;

    for ( size_t i=0; i<files.size(); ++i )
        if ( !m_dir.WriteFile( files[ i ].path, files[ i ].content, files[ i ].executable ) )
            return false;
    return WriteDocuments( manifest, withPointer );
}

/*-------------------------------------------------------------------------*/

bool
CTestReleaseSource::WriteDocuments( const PATCHER::CReleaseManifest& manifest, bool withPointer )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString documents = m_dir.VfsPath( PATCHER::CProductUpdater::ReleaseDocumentDir );
    if ( !vfs.DirExists( documents ) && !vfs.CreateDir( documents ) )
        return false;

    CORE::CDynamicBuffer bytes;
    if ( !PATCHER::CVfsDocumentFile::ToBytes( manifest, JsonCodec, bytes ) ||
         !PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, documents + '/' + PATCHER::CProductUpdater::ManifestFileName, bytes ) )
        return false;
    if ( !withPointer )
        return true;

    PATCHER::CChannelPointer pointer;
    pointer.product = manifest.product;
    pointer.channel = manifest.channel;
    pointer.sequence = manifest.sequence;
    pointer.manifestSha256 = PATCHER::CVfsDocumentFile::Sha256Hex( bytes );
    PATCHER::CRepositoryLayout::GetManifestName( manifest.sequence, pointer.manifestSha256, pointer.manifestName );
    pointer.createdUtc = manifest.createdUtc;
    return PATCHER::CVfsDocumentFile::StoreAtomically( vfs, documents + '/' + PATCHER::CProductUpdater::PointerFileName, pointer, JsonCodec );
}

/*-------------------------------------------------------------------------*/

CFailingReadHook::CFailingReadHook( UInt32 failures, const CORE::CString& prefix )
    : m_failuresLeft( failures )
    , m_prefix( prefix )
    , m_reads( 0 )
    , m_failed( 0 )
    , m_paths()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFailingReadHook::OnSourceRead( const CORE::CString& sourcePrefix, const CORE::CString& path, UInt64 offset, UInt32 bytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_reads;
    m_paths.insert( path );
    if ( m_failuresLeft > 0 && ( m_prefix.IsNULLOrEmpty() || m_prefix == sourcePrefix ) )
    {
        --m_failuresLeft;
        ++m_failed;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CFailingReadHook::GetReads( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_reads;
}

/*-------------------------------------------------------------------------*/

UInt32
CFailingReadHook::GetFailed( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_failed;
}

/*-------------------------------------------------------------------------*/

UInt32
CFailingReadHook::GetDistinctPaths( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_paths.size();
}

/*-------------------------------------------------------------------------*/

CCancellingReadHook::CCancellingReadHook( UInt32 readsBeforeCancel, ICancel* cancel )
    : m_readsBeforeCancel( readsBeforeCancel )
    , m_cancel( cancel )
    , m_reads( 0 )
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCancellingReadHook::OnSourceRead( const CORE::CString& sourcePrefix, const CORE::CString& path, UInt64 offset, UInt32 bytes )
{GUCEF_TRACE;

    bool cancel = false;
    {
        MT::CScopeMutex lock( m_lock );
        ++m_reads;
        cancel = m_reads == m_readsBeforeCancel;
    }
    if ( cancel && GUCEF_NULL != m_cancel )
        m_cancel->Cancel();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CCancellingReadHook::GetReads( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_reads;
}

/*-------------------------------------------------------------------------*/

} /* namespace PatcherTest */

/*-------------------------------------------------------------------------*/
