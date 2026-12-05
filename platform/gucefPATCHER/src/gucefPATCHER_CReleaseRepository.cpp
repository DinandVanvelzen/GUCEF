/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CReleaseRepository.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CReleaseRepository::PartialSuffix = ".partial-";
const UInt32 CReleaseRepository::MaxDocumentSize = CSignedDocument::DefaultMaxDocumentSize;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
EndsWith( const CORE::CString& text, const char* suffix )
{GUCEF_TRACE;

    // in bytes: a name may hold characters of several bytes
    const UInt32 suffixLength = (UInt32) ::strlen( suffix );
    const UInt32 textLength = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    return textLength > suffixLength && 0 == ::strcmp( text.C_String() + ( textLength - suffixLength ), suffix );
}

/*-------------------------------------------------------------------------*/

/** The names of a listing of one directory, without a directory part and without a trailing '/' */
void
BareNames( const CORE::CString::StringVector& listed, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    for ( size_t i=0; i<listed.size(); ++i )
    {
        CORE::CString name = CReleaseRepository::NormaliseVfsPath( listed[ i ] );
        Int32 slash = name.HasChar( '/', false );
        if ( slash >= 0 )
            name = name.CutChars( (UInt32) slash + 1, true );
        if ( !name.IsNULLOrEmpty() )
            names.push_back( name );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleaseRepository::CReleaseRepository( VFS::CVFS& vfs, const CORE::CString& repositoryVfsPath )
    : m_vfs( &vfs )
    , m_repositoryVfsPath( NormaliseVfsPath( repositoryVfsPath ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

VFS::CVFS&
CReleaseRepository::GetVfs( void ) const
{GUCEF_TRACE;

    return *m_vfs;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CReleaseRepository::GetRepositoryVfsPath( void ) const
{GUCEF_TRACE;

    return m_repositoryVfsPath;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleaseRepository::GetVfsPath( const CORE::CString& repositoryPath ) const
{GUCEF_TRACE;

    return JoinVfsPath( m_repositoryVfsPath, repositoryPath );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::IsWriteable( void ) const
{GUCEF_TRACE;

    return m_vfs->IsWriteable( m_repositoryVfsPath );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::ListProducts( CORE::CString::StringVector& products ) const
{GUCEF_TRACE;

    products.clear();
    CORE::CString::StringVector listed;
    if ( !m_vfs->GetDirList( listed, m_repositoryVfsPath, false, false, CORE::CString::EmptyStringSet ) )
        return false;
    CORE::CString::StringVector names;
    BareNames( listed, names );
    CORE::CString::StringSet unique;
    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( !CRepositoryLayout::IsReservedTopLevelName( names[ i ] ) && CReleaseDocumentRules::IsIdentifier( names[ i ] ) && unique.insert( names[ i ] ).second )
            products.push_back( names[ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::ListFileNames( const CORE::CString& directory, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    const CORE::CString vfsDirectory = GetVfsPath( directory );
    if ( !m_vfs->DirExists( vfsDirectory ) )
        return true;
    CORE::CString::StringVector listed;
    if ( !m_vfs->GetFileList( listed, vfsDirectory, false, false, CORE::CString::EmptyStringSet ) )
        return false;
    BareNames( listed, names );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::ListChannels( const CORE::CString& product, CORE::CString::StringVector& channels ) const
{GUCEF_TRACE;

    channels.clear();
    if ( !CReleaseDocumentRules::IsIdentifier( product ) )
        return false;
    const CORE::CString directory = GetVfsPath( product + "/channels" );
    if ( !m_vfs->DirExists( directory ) )
        return true;
    CORE::CString::StringVector listed;
    if ( !m_vfs->GetFileList( listed, directory, false, false, CORE::CString::EmptyStringSet ) )
        return false;
    CORE::CString::StringVector names;
    BareNames( listed, names );
    CORE::CString::StringSet unique;
    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( !EndsWith( names[ i ], ".json" ) )
            continue;
        const CORE::CString channel = names[ i ].CutChars( 5, false );
        if ( CReleaseDocumentRules::IsIdentifier( channel ) && unique.insert( channel ).second )
            channels.push_back( channel );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::ListManifestNames( const CORE::CString& product, CORE::CString::StringVector& manifestNames ) const
{GUCEF_TRACE;

    manifestNames.clear();
    if ( !CReleaseDocumentRules::IsIdentifier( product ) )
        return false;
    const CORE::CString directory = GetVfsPath( product + "/manifests" );
    if ( !m_vfs->DirExists( directory ) )
        return true;
    CORE::CString::StringVector listed;
    if ( !m_vfs->GetFileList( listed, directory, false, false, CORE::CString::EmptyStringSet ) )
        return false;
    CORE::CString::StringVector names;
    BareNames( listed, names );
    CORE::CString::StringSet unique;
    for ( size_t i=0; i<names.size(); ++i )
    {
        CORE::CString path;
        if ( EndsWith( names[ i ], ".json" ) && CRepositoryLayout::GetManifestPath( product, names[ i ], path ) && unique.insert( names[ i ] ).second )
            manifestNames.push_back( names[ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::ListBlobDirectoryFiles( CORE::CString::StringVector& paths ) const
{GUCEF_TRACE;

    paths.clear();
    const CORE::CString directory = GetVfsPath( CRepositoryLayout::GetBlobsDirectory() );
    if ( !m_vfs->DirExists( directory ) )
        return true;
    CORE::CString::StringVector listed;
    if ( !m_vfs->GetFileList( listed, directory, true, true, CORE::CString::EmptyStringSet ) )
        return false;
    CORE::CString::StringVector relative;
    MakeRelativeList( listed, directory, relative );
    for ( size_t i=0; i<relative.size(); ++i )
        paths.push_back( JoinVfsPath( CRepositoryLayout::GetBlobsDirectory(), relative[ i ] ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::FileExists( const CORE::CString& path ) const
{GUCEF_TRACE;

    return m_vfs->FileExists( GetVfsPath( path ) );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::GetFileSize( const CORE::CString& path, UInt64& size ) const
{GUCEF_TRACE;

    size = 0;
    CORE::CResourceMetaData metaData;
    const CORE::CString vfsPath = GetVfsPath( path );
    if ( !m_vfs->FileExists( vfsPath ) || !m_vfs->GetFileMetaData( vfsPath, metaData ) || !metaData.hasResourceSizeInBytes )
        return false;
    size = metaData.resourceSizeInBytes;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::DeleteFile( const CORE::CString& path ) const
{GUCEF_TRACE;

    return m_vfs->DeleteFile( GetVfsPath( path ), true );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::ReadDocument( const CORE::CString& path, CORE::CDynamicBuffer& bytes, CORE::CString& error ) const
{GUCEF_TRACE;

    bytes.Clear( true );
    UInt64 size = 0;
    if ( !GetFileSize( path, size ) )
    {
        error = "\"" + path + "\" is not there";
        return false;
    }
    if ( size > MaxDocumentSize )
    {
        error = "\"" + path + "\" is larger than a document may be";
        return false;
    }
    if ( 0 == size )
        return true;
    if ( !m_vfs->LoadFile( bytes, GetVfsPath( path ), "rb" ) || bytes.GetDataSize() != size )
    {
        error = "\"" + path + "\" cannot be read";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::ReadSignedDocument( const CORE::CString& path, CSignedDocument& document, bool& hasSignature, CORE::CString& error ) const
{GUCEF_TRACE;

    hasSignature = false;
    document = CSignedDocument();
    CORE::CDynamicBuffer bytes;
    if ( !ReadDocument( path, bytes, error ) )
        return false;
    document.SetDocument( bytes );

    const CORE::CString signaturePath = CRepositoryLayout::GetSignaturePath( path );
    UInt64 signatureSize = 0;
    if ( !GetFileSize( signaturePath, signatureSize ) )
        return true;
    hasSignature = true;
    CORE::CDynamicBuffer signatureBytes;
    CORE::CString signatureError;
    if ( signatureSize > CSignedDocument::MaxSignatureFileSize || !ReadDocument( signaturePath, signatureBytes, signatureError ) )
        return true;
    document.DeserializeSignatureFile( signatureBytes.GetConstBufferPtr(), signatureBytes.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::WriteFileAtomically( const CORE::CString& path, const CORE::CDynamicBuffer& bytes, CORE::CString& error ) const
{GUCEF_TRACE;

    const CORE::CString partialPath = GetVfsPath( MakePartialPath( path ) );
    const CORE::CString targetPath = GetVfsPath( path );
    if ( !m_vfs->StoreAsFile( partialPath, bytes, 0, true ) )
    {
        m_vfs->DeleteFile( partialPath, true );
        error = "cannot write \"" + partialPath + "\"";
        return false;
    }
    if ( !m_vfs->MoveFileAtomically( partialPath, targetPath, true ) )
    {
        m_vfs->DeleteFile( partialPath, true );
        error = "cannot rename \"" + partialPath + "\" to \"" + targetPath + "\"";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::WriteSignedDocument( const CORE::CString& path, const CSignedDocument& document, CORE::CString& error ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer signatureFile;
    if ( !document.SerializeSignatureFile( signatureFile ) )
    {
        error = "the document \"" + path + "\" has no signature to write";
        return false;
    }
    return WriteFileAtomically( CRepositoryLayout::GetSignaturePath( path ), signatureFile, error ) &&
           WriteFileAtomically( path, document.GetDocument(), error );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::DocumentToBytes( const CORE::CIDataNodeSerializable& document, const CORE::CString& codecName, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    bytes.Clear( true );
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
        return false;
    CORE::CDataNode root;
    CORE::CDataNodeSerializableSettings settings;
    if ( !document.Serialize( root, settings ) )
        return false;
    CORE::CDynamicBufferAccess access( bytes );
    return codec->StoreDataTree( &root, &access ) && bytes.GetDataSize() > 0;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::DocumentFromBytes( const CORE::CDynamicBuffer& bytes, const CORE::CString& codecName, CORE::CIDataNodeSerializable& document )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( 0 == bytes.GetDataSize() || !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
        return false;
    CORE::CDynamicBuffer copy( bytes );
    CORE::CDynamicBufferAccess access( copy );
    CORE::CDataNode root;
    if ( !codec->BuildDataTree( &root, &access ) )
        return false;
    CORE::CDataNodeSerializableSettings settings;
    return document.Deserialize( root, settings );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleaseRepository::Sha256Hex( const CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    UInt8 digest[ DRN::CDRNCrypto::HashSize ];
    DRN::CDRNCrypto::Sha256( bytes.GetConstBufferPtr(), bytes.GetDataSize(), digest );
    return CORE::ConvertBytesToLowerHexString( digest, DRN::CDRNCrypto::HashSize );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleaseRepository::MakePartialPath( const CORE::CString& path )
{GUCEF_TRACE;

    static MT::CTAtomic< UInt32 > counter( 0 );
    UInt8 token[ 8 ];
    if ( !DRN::CDRNCrypto::RandomBytes( token, sizeof( token ) ) )
    {
        // no randomness: unique in this process, which is what matters to the writers of one publish
        const UInt64 ticks = MT::PrecisionTickCount();
        const UInt32 count = counter.FetchAdd( 1 );
        ::memcpy( token, &ticks, 4 );
        ::memcpy( token + 4, &count, 4 );
    }
    return path + PartialSuffix + CORE::ConvertBytesToLowerHexString( token, sizeof( token ) );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::IsTemporaryPath( const CORE::CString& path )
{GUCEF_TRACE;

    return path.HasSubstr( PartialSuffix ) >= 0 || EndsWith( path, ".tmp" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleaseRepository::NormaliseVfsPath( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString result = path.ReplaceChar( '\\', '/' ).CompactRepeatingChar( '/' );
    while ( !result.IsNULLOrEmpty() && '/' == result[ 0 ] )
        result = result.CutChars( 1, true );
    while ( !result.IsNULLOrEmpty() && '/' == result[ result.Length() - 1 ] )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleaseRepository::JoinVfsPath( const CORE::CString& base, const CORE::CString& relative )
{GUCEF_TRACE;

    const CORE::CString left = NormaliseVfsPath( base );
    const CORE::CString right = NormaliseVfsPath( relative );
    if ( left.IsNULLOrEmpty() )
        return right;
    if ( right.IsNULLOrEmpty() )
        return left;
    return left + "/" + right;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseRepository::MakeRelativeVfsPath( const CORE::CString& path, const CORE::CString& baseDirectory, CORE::CString& relative )
{GUCEF_TRACE;

    relative.Clear();
    const CORE::CString full = NormaliseVfsPath( path );
    const CORE::CString base = NormaliseVfsPath( baseDirectory );
    if ( base.IsNULLOrEmpty() )
    {
        relative = full;
        return !relative.IsNULLOrEmpty();
    }
    // in bytes: a name may hold characters of several bytes
    const UInt32 fullBytes = full.ByteSize() > 0 ? full.ByteSize() - 1 : 0;
    const UInt32 baseBytes = base.ByteSize() > 0 ? base.ByteSize() - 1 : 0;
    if ( fullBytes <= baseBytes + 1 || 0 != ::memcmp( full.C_String(), base.C_String(), baseBytes ) || '/' != full.C_String()[ baseBytes ] )
        return false;
    relative = CORE::CString( full.C_String() + baseBytes + 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CReleaseRepository::MakeRelativeList( const CORE::CString::StringVector& listed, const CORE::CString& baseDirectory, CORE::CString::StringVector& relative )
{GUCEF_TRACE;

    relative.clear();
    for ( size_t i=0; i<listed.size(); ++i )
    {
        CORE::CString path;
        if ( MakeRelativeVfsPath( listed[ i ], baseDirectory, path ) )
            relative.push_back( path );
        else
        {
            // a mount that lists relative to the directory already
            path = NormaliseVfsPath( listed[ i ] );
            if ( !path.IsNULLOrEmpty() )
                relative.push_back( path );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
