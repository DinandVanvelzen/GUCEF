/*
 *  GucefArchiver: Tool to manipulate archives
 *
 *  Copyright (C) 1998 - 2024.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEFARCHIVER_CVFSROOTSOURCE_H
#include "GucefArchiver_CVfsRootSource.h"
#define GUCEFARCHIVER_CVFSROOTSOURCE_H
#endif /* GUCEFARCHIVER_CVFSROOTSOURCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** a stream that keeps the VFS resource that it reads from alive: the resource closes its file when it goes */
class CVfsFileAccess : public CORE::CIOAccess
{
    public:

    explicit CVfsFileAccess( VFS::TBasicVfsResourcePtr resource ) : CORE::CIOAccess(), m_resource( resource ), m_access( resource->GetAccess() ) {}
    virtual ~CVfsFileAccess() GUCEF_VIRTUAL_OVERRIDE {}

    virtual void Open( void ) GUCEF_VIRTUAL_OVERRIDE { m_access->Open(); }
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE { m_access->Close(); }
    virtual bool Opened( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_access->Opened(); }
    virtual CORE::UInt32 Read( void* dest, CORE::UInt32 esize, CORE::UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE { return m_access->Read( dest, esize, elements ); }
    virtual CORE::UInt64 Tell( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_access->Tell(); }
    virtual CORE::Int32 Seek( CORE::Int64 offset, CORE::Int32 origin ) GUCEF_VIRTUAL_OVERRIDE { return m_access->Seek( offset, origin ); }
    virtual CORE::UInt32 Setpos( CORE::UInt64 position ) GUCEF_VIRTUAL_OVERRIDE { return m_access->Setpos( position ); }
    virtual char GetChar( void ) GUCEF_VIRTUAL_OVERRIDE { return m_access->GetChar(); }
    virtual bool IsValid( void ) GUCEF_VIRTUAL_OVERRIDE { return m_access->IsValid(); }
    virtual bool Eof( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_access->Eof(); }
    virtual bool IsReadable( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_access->IsReadable(); }
    virtual bool IsWriteable( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual void Flush( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual CORE::UInt64 GetSize( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_access->GetSize(); }
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CVfsFileAccess( m_resource ); }

    private:

    VFS::TBasicVfsResourcePtr m_resource;
    CORE::IOAccessPtr m_access;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGucefArchiverVfsRootSource::CGucefArchiverVfsRootSource( VFS::CVFS& vfs, const CORE::CString& vfsPath, const CORE::CString& description )
    : GUPPACK::IGupPackRootSource()
    , m_vfs( vfs )
    , m_vfsPath( vfsPath )
    , m_description( description )
    , m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGucefArchiverVfsRootSource::~CGucefArchiverVfsRootSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGucefArchiverVfsRootSource::Enumerate( TEntryVector& entries )
{GUCEF_TRACE;

    const CORE::CString prefix = "/" + m_vfsPath + "/";
    VFS::CVFS::TStringVector files, dirs;
    m_vfs.GetFileList( files, m_vfsPath, true, true, CORE::CString::EmptyStringSet );
    m_vfs.GetDirList( dirs, m_vfsPath, true, true, CORE::CString::EmptyStringSet );
    for ( int pass = 0; pass < 2; ++pass )
    {
        const VFS::CVFS::TStringVector& names = pass == 0 ? files : dirs;
        for ( VFS::CVFS::TStringVector::const_iterator i = names.begin(); i != names.end(); ++i )
        {
            CORE::CString name = (*i).ReplaceChar( '\\', '/' );
            if ( 0 == name.HasSubstr( prefix, true ) )
                name = name.CutChars( prefix.Length(), true );
            else if ( name.Length() > 0 && name.C_String()[ 0 ] == '/' )
                name = name.CutChars( 1, true );
            if ( pass == 1 && name.Length() > 0 && name.C_String()[ name.Length() - 1 ] == '/' )
                name = name.SubstrToIndex( name.Length() - 1, true );
            if ( name.IsNULLOrEmpty() )
                continue;
            if ( !GUPPACK::CGupPackFormat::IsCanonicalPath( name ) )
            {
                m_error = "The name cannot be an entry of a pack: " + name;
                return false;
            }
            GUPPACK::CGupPackRootEntry entry;
            entry.SetPath( name );
            entry.SetDirectory( pass == 1 );
            if ( pass == 0 )
                entry.SetSize( m_vfs.GetFileSize( CORE::CombinePath( m_vfsPath, name ) ) );
            entries.push_back( entry );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::IOAccessPtr
CGucefArchiverVfsRootSource::OpenFile( const CORE::CString& path )
{GUCEF_TRACE;

    VFS::TBasicVfsResourcePtr resource = m_vfs.GetFile( CORE::CombinePath( m_vfsPath, path ), "rb", false );
    if ( resource.IsNULL() || resource->GetAccess().IsNULL() )
    {
        m_error = "The file cannot be opened: " + path;
        return CORE::IOAccessPtr();
    }
    return CORE::IOAccessPtr( GUCEF_NEW CVfsFileAccess( resource ) );
}

/*-------------------------------------------------------------------------*/

bool
CGucefArchiverVfsRootSource::GetContentDigest( const CORE::CString& path, GUPPACK::UInt8* digest32 )
{GUCEF_TRACE;

    CORE::IOAccessPtr file = OpenFile( path );
    if ( file.IsNULL() )
        return false;
    CORE::CSha256 sha;
    CORE::CDynamicBuffer buffer( 65536, true );
    buffer.SetDataSize( 65536 );
    for ( ;; )
    {
        const CORE::UInt32 got = file->Read( buffer.GetBufferPtr(), 1, 65536 );
        if ( got == 0 )
            break;
        sha.Update( buffer.GetConstBufferPtr(), got );
    }
    sha.Final( digest32 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGucefArchiverVfsRootSource::AllowsParallelReads( void ) const
{GUCEF_TRACE;

    // the VFS serves one file at a time to one thread here: archives of other plugins are not made for parallel readers
    return false;
}

/*-------------------------------------------------------------------------*/

GUPPACK::TGupPackReaderPtr
CGucefArchiverVfsRootSource::GetPackReader( void )
{GUCEF_TRACE;

    return GUPPACK::TGupPackReaderPtr();
}

/*-------------------------------------------------------------------------*/

bool
CGucefArchiverVfsRootSource::GetEntryBlocks( const CORE::CString& path, TBlockVector& blocks, GUPPACK::UInt32& offsetInFirstBlock )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGucefArchiverVfsRootSource::ReadStoredBlock( GUPPACK::UInt32 blockIndex, CORE::CDynamicBuffer& stored )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGucefArchiverVfsRootSource::GetDescription( void ) const
{GUCEF_TRACE;

    return m_description;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGucefArchiverVfsRootSource::GetErrorMessage( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
