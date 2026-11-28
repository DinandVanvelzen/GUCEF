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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CVfsDocumentFile.h"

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

const CORE::CString CVfsDocumentFile::TempSuffix = ".tmp";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
LookupCodec( const CORE::CString& codecName, CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{GUCEF_TRACE;

    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsDocumentFile: The data store codec \"" << codecName << "\" is not available" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVfsDocumentFile::NodeToBytes( const CORE::CDataNode& root    ,
                               const CORE::CString& codecName ,
                               CORE::CDynamicBuffer& bytes    )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupCodec( codecName, codec ) )
        return false;
    bytes.Clear( true );
    CORE::CDynamicBufferAccess access( bytes );
    return codec->StoreDataTree( &root, &access ) && bytes.GetDataSize() > 0;
}

/*-------------------------------------------------------------------------*/

bool
CVfsDocumentFile::BytesToNode( const CORE::CDynamicBuffer& bytes ,
                               const CORE::CString& codecName    ,
                               CORE::CDataNode& root             )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupCodec( codecName, codec ) )
        return false;
    if ( 0 == bytes.GetDataSize() )
        return false;
    CORE::CDynamicBuffer copy( bytes );
    CORE::CDynamicBufferAccess access( copy );
    return codec->BuildDataTree( &root, &access );
}

/*-------------------------------------------------------------------------*/

bool
CVfsDocumentFile::ToBytes( const CORE::CIDataNodeSerializable& document ,
                           const CORE::CString& codecName               ,
                           CORE::CDynamicBuffer& bytes                  )
{GUCEF_TRACE;

    CORE::CDataNode root;
    CORE::CDataNodeSerializableSettings settings;
    if ( !document.Serialize( root, settings ) )
        return false;
    return NodeToBytes( root, codecName, bytes );
}

/*-------------------------------------------------------------------------*/

bool
CVfsDocumentFile::FromBytes( const CORE::CDynamicBuffer& bytes      ,
                             const CORE::CString& codecName         ,
                             CORE::CIDataNodeSerializable& document )
{GUCEF_TRACE;

    CORE::CDataNode root;
    if ( !BytesToNode( bytes, codecName, root ) )
        return false;
    CORE::CDataNodeSerializableSettings settings;
    return document.Deserialize( root, settings );
}

/*-------------------------------------------------------------------------*/

bool
CVfsDocumentFile::StoreNodeAtomically( VFS::CVFS& vfs                 ,
                                       const CORE::CString& vfsPath   ,
                                       const CORE::CDataNode& root    ,
                                       const CORE::CString& codecName )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !NodeToBytes( root, codecName, bytes ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsDocumentFile: Failed to serialize the document for \"" << vfsPath << "\"" );
        return false;
    }
    return StoreBytesAtomically( vfs, vfsPath, bytes );
}

/*-------------------------------------------------------------------------*/

CVfsDocumentFile::TLoadResult
CVfsDocumentFile::LoadNode( VFS::CVFS& vfs                 ,
                            const CORE::CString& vfsPath   ,
                            const CORE::CString& codecName ,
                            CORE::CDataNode& root          )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    TLoadResult result = LoadBytes( vfs, vfsPath, bytes );
    if ( LOAD_OK != result )
        return result;
    if ( !BytesToNode( bytes, codecName, root ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "VfsDocumentFile: The document \"" << vfsPath << "\" cannot be read" );
        return LOAD_CORRUPT;
    }
    return LOAD_OK;
}

/*-------------------------------------------------------------------------*/

bool
CVfsDocumentFile::StoreBytesAtomically( VFS::CVFS& vfs                    ,
                                        const CORE::CString& vfsPath      ,
                                        const CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    // the archive writes a temporary file beside the target, syncs it, renames it over the target and syncs the
    // directory entry: the target is the old content or the new, whole
    if ( !vfs.StoreAsFileAtomically( vfsPath, bytes, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsDocumentFile: Failed to store \"" << vfsPath << "\" atomically" );
        return false;
    }

    // the temporary file with the plain name of an earlier store that was cut short
    const CORE::CString plainTemp = vfsPath + TempSuffix;
    if ( vfs.FileExists( plainTemp ) )
        vfs.DeleteFile( plainTemp, true );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CVfsDocumentFile::RemoveTempFiles( VFS::CVFS& vfs               ,
                                   const CORE::CString& vfsPath )
{GUCEF_TRACE;

    // the temporary files of a store have the name of the target, ".tmp" and what the file system archive adds to make
    // the name unique
    const CORE::CString dir = CORE::StripFilename( vfsPath );
    const CORE::CString prefix = CORE::ExtractFilename( vfsPath ) + TempSuffix;
    VFS::CVFS::TStringVector listed;
    vfs.GetFileList( listed, dir.IsNULLOrEmpty() ? CORE::CString( "/" ) : dir, false, false, CORE::CString::EmptyStringSet );

    UInt32 removed = 0;
    for ( VFS::CVFS::TStringVector::const_iterator i = listed.begin(); i != listed.end(); ++i )
    {
        if ( (*i).HasSubstr( prefix ) == 0 && vfs.DeleteFile( CORE::CombinePath( dir, *i ), true ) )
            ++removed;
    }
    return removed;
}

/*-------------------------------------------------------------------------*/

bool
CVfsDocumentFile::StoreAtomically( VFS::CVFS& vfs                               ,
                                   const CORE::CString& vfsPath                 ,
                                   const CORE::CIDataNodeSerializable& document ,
                                   const CORE::CString& codecName               )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !ToBytes( document, codecName, bytes ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsDocumentFile: Failed to serialize the document for \"" << vfsPath << "\"" );
        return false;
    }
    return StoreBytesAtomically( vfs, vfsPath, bytes );
}

/*-------------------------------------------------------------------------*/

CVfsDocumentFile::TLoadResult
CVfsDocumentFile::LoadBytes( VFS::CVFS& vfs               ,
                             const CORE::CString& vfsPath ,
                             CORE::CDynamicBuffer& bytes  )
{GUCEF_TRACE;

    bytes.Clear( true );
    if ( !vfs.FileExists( vfsPath ) )
        return LOAD_MISSING;
    if ( !vfs.LoadFile( bytes, vfsPath, "rb" ) )
        return LOAD_CORRUPT;
    return LOAD_OK;
}

/*-------------------------------------------------------------------------*/

CVfsDocumentFile::TLoadResult
CVfsDocumentFile::Load( VFS::CVFS& vfs                         ,
                        const CORE::CString& vfsPath           ,
                        const CORE::CString& codecName         ,
                        CORE::CIDataNodeSerializable& document )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    TLoadResult result = LoadBytes( vfs, vfsPath, bytes );
    if ( LOAD_OK != result )
        return result;
    if ( !FromBytes( bytes, codecName, document ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "VfsDocumentFile: The document \"" << vfsPath << "\" cannot be read" );
        return LOAD_CORRUPT;
    }
    return LOAD_OK;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CVfsDocumentFile::Sha256Hex( const CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    UInt8 digest[ 32 ];
    CORE::CSha256::Hash( bytes.GetConstBufferPtr(), bytes.GetDataSize(), digest );
    return CORE::Base16Encode( digest, 32 ).Lowercase();
}

/*-------------------------------------------------------------------------*/

const char*
CVfsDocumentFile::LoadResultToString( TLoadResult result )
{GUCEF_TRACE;

    switch ( result )
    {
        case LOAD_OK:       return "ok";
        case LOAD_MISSING:  return "missing";
        case LOAD_CORRUPT:  return "corrupt";
        default:            return "unknown";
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
