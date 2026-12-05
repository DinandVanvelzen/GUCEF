/*
 *  AssetWorkbenchLib: the folder of the working copies of store assets in the cache of the workbench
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#include "gucefASSETSTORE_CAssetStoreSafeNames.h"
#define GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESAFENAMES_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetWorkbenchLib_CAssetWorkingCopyStore.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetWorkingCopyStore::ManifestName = "working.json";
const CORE::CString CAssetWorkingCopyStore::BaseFolderName = "base";
const CORE::CString CAssetWorkingCopyStore::StagingFolderName = ".staging";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Every store has a mount of its own, so stores of tests and of several shells in one process do not meet */
MT::CMutex g_serialLock;
UInt32 g_mountSerial = 0;

UInt32
NextMountSerial( void )
{
    MT::CScopeMutex lock( g_serialLock );
    return ++g_mountSerial;
}

/** An entry key names a file below the copy: relative, without "..", empty parts or a drive */
bool
IsSafeEntryKey( const CORE::CString& entryKey )
{
    return !entryKey.IsNULLOrEmpty() && ASSETSTORE::CAssetStoreSafeNames::IsSafeRelativeName( entryKey ) &&
           ( 0 == entryKey.HasSubstr( "intermediate/", true ) || 0 == entryKey.HasSubstr( "target/", true ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetWorkingCopyStore::CAssetWorkingCopyStore( void )
    : m_diskFolder()
    , m_archiveName()
    , m_root()
    , m_stagingSerial( 0 )
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetWorkingCopyStore::~CAssetWorkingCopyStore()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::Open( const CORE::CString& diskFolder )
{GUCEF_TRACE;

    Close();
    MT::CScopeMutex lock( m_lock );
    const CORE::CString folder = CORE::RelativePath( diskFolder );
    if ( folder.IsNULLOrEmpty() || ( !CORE::DirExists( folder ) && !CORE::CreateDirs( folder ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetWorkingCopyStore: The folder " << folder << " cannot be made" );
        return false;
    }
    const UInt32 serial = NextMountSerial();
    const CORE::CString archiveName = "AssetWorkbench/workingcopies/" + CORE::UInt32ToString( serial );
    const CORE::CString root = "wbworkingcopies" + CORE::UInt32ToString( serial );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.MountArchive( archiveName, folder, VFS::CVFS::FileSystemArchiveTypeName, root, true, false, folder ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetWorkingCopyStore: The folder " << folder << " cannot be mounted" );
        return false;
    }
    m_diskFolder = folder;
    m_archiveName = archiveName;
    m_root = root;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAssetWorkingCopyStore: The working copies are in " << folder << " (mounted at " << root << ")" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetWorkingCopyStore::Close( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_archiveName.IsNULLOrEmpty() )
        return;
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_archiveName );
    m_archiveName.Clear();
    m_root.Clear();
    m_diskFolder.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::IsOpen( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return !m_root.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetWorkingCopyStore::GetDiskFolder( void ) const
{GUCEF_TRACE;

    return m_diskFolder;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetWorkingCopyStore::GetRootVfsPath( void ) const
{GUCEF_TRACE;

    return m_root;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetWorkingCopyStore::Sha256Of( const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    ASSETSTORE::CAssetDigest digest( ASSETSTORE::CAssetDigest::Sha256 );
    digest.Update( content.GetConstBufferPtr(), content.GetDataSize() );
    return digest.FinalHex();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetWorkingCopyStore::GetCopyFolderUnlocked( const CORE::CString& serviceKey, const CORE::CString& servicePath ) const
{GUCEF_TRACE;

    if ( m_root.IsNULLOrEmpty() || serviceKey.IsNULLOrEmpty() || servicePath.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    ASSETSTORE::CAssetDigest digest( ASSETSTORE::CAssetDigest::Sha256 );
    digest.Update( servicePath.C_String(), servicePath.ByteSize() - 1 );
    const CORE::CString name = ASSETSTORE::CAssetStoreSafeNames::MakeSafePart( ASSETCONVERTER::CVfsPaths::StemOf( servicePath ), 40 ) + "-" +
                               digest.FinalHex().SubstrToIndex( 16, true );
    return m_root + "/" + ASSETSTORE::CAssetStoreSafeNames::MakeSafePart( serviceKey, 64 ) + "/" + name;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetWorkingCopyStore::GetCopyFolder( const CORE::CString& serviceKey, const CORE::CString& servicePath ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return GetCopyFolderUnlocked( serviceKey, servicePath );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetWorkingCopyStore::GetFilePath( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& entryKey, bool base ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CORE::CString folder = GetCopyFolderUnlocked( serviceKey, servicePath );
    if ( folder.IsNULLOrEmpty() || !IsSafeEntryKey( entryKey ) )
        return CORE::CString::Empty;
    return base ? folder + "/" + BaseFolderName + "/" + entryKey : folder + "/" + entryKey;
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::Exists( const CORE::CString& serviceKey, const CORE::CString& servicePath ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CORE::CString folder = GetCopyFolderUnlocked( serviceKey, servicePath );
    return !folder.IsNULLOrEmpty() && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( folder + "/" + ManifestName );
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::Load( const CORE::CString& serviceKey, const CORE::CString& servicePath, CAssetWorkingCopy& copy ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    copy.Clear();
    const CORE::CString folder = GetCopyFolderUnlocked( serviceKey, servicePath );
    if ( folder.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( folder + "/" + ManifestName ) )
        return false;
    CORE::CDataNode tree;
    CORE::CDataNodeSerializableSettings settings;
    if ( !ASSETCONVERTER::CCanonicalJson::Load( folder + "/" + ManifestName, tree ) || !copy.Deserialize( tree, settings ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetWorkingCopyStore: The manifest " << folder << "/" << ManifestName << " cannot be read" );
        copy.Clear();
        return false;
    }
    return copy.serviceKey == serviceKey && copy.servicePath == servicePath;
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::Save( const CAssetWorkingCopy& copy )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CORE::CString folder = GetCopyFolderUnlocked( copy.serviceKey, copy.servicePath );
    if ( folder.IsNULLOrEmpty() )
        return false;
    CORE::CDataNode tree( "workingCopy", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    if ( !copy.Serialize( tree, settings ) )
        return false;
    CORE::CDynamicBuffer buffer( 4096, true );
    ASSETCONVERTER::CCanonicalJson::ToJson( tree, buffer );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( folder );
    if ( !vfs.StoreAsFileAtomically( folder + "/" + ManifestName, buffer, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetWorkingCopyStore: The manifest of " << folder << " cannot be written" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::List( const CORE::CString& serviceKey, TAssetWorkingCopyVector& copies ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    copies.clear();
    if ( m_root.IsNULLOrEmpty() )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector services;
    if ( serviceKey.IsNULLOrEmpty() )
        vfs.GetDirList( services, m_root, false, false, CORE::CString::Empty );
    else
        services.push_back( ASSETSTORE::CAssetStoreSafeNames::MakeSafePart( serviceKey, 64 ) );
    CORE::CDataNodeSerializableSettings settings;
    for ( size_t s=0; s<services.size(); ++s )
    {
        const CORE::CString serviceFolder = m_root + "/" + ASSETCONVERTER::CVfsPaths::NameOf( services[ s ] );
        if ( StagingFolderName == ASSETCONVERTER::CVfsPaths::NameOf( services[ s ] ) || !vfs.DirExists( serviceFolder ) )
            continue;
        VFS::CVFS::TStringVector folders;
        vfs.GetDirList( folders, serviceFolder, false, false, CORE::CString::Empty );
        for ( size_t f=0; f<folders.size(); ++f )
        {
            const CORE::CString manifest = serviceFolder + "/" + ASSETCONVERTER::CVfsPaths::NameOf( folders[ f ] ) + "/" + ManifestName;
            if ( !vfs.FileExists( manifest ) )
                continue;
            CORE::CDataNode tree;
            CAssetWorkingCopy copy;
            if ( !ASSETCONVERTER::CCanonicalJson::Load( manifest, tree ) || !copy.Deserialize( tree, settings ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAssetWorkingCopyStore: The manifest " << manifest << " cannot be read; the copy is left out" );
                continue;
            }
            copies.push_back( copy );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::Remove( const CORE::CString& serviceKey, const CORE::CString& servicePath )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CORE::CString folder = GetCopyFolderUnlocked( serviceKey, servicePath );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( folder.IsNULLOrEmpty() )
        return false;
    if ( !vfs.DirExists( folder ) )
        return true;
    return vfs.DeleteDir( folder, true );
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::WriteFile( const CAssetWorkingCopy& copy, const CORE::CString& entryKey, bool base, const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    const CORE::CString path = GetFilePath( copy.serviceKey, copy.servicePath, entryKey, base );
    if ( path.IsNULLOrEmpty() )
        return false;
    MT::CScopeMutex lock( m_lock );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !vfs.StoreAsFileAtomically( path, content, true ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetWorkingCopyStore: The file " << path << " cannot be written" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::ReadFile( const CAssetWorkingCopy& copy, const CORE::CString& entryKey, bool base, CORE::CDynamicBuffer& content ) const
{GUCEF_TRACE;

    const CORE::CString path = GetFilePath( copy.serviceKey, copy.servicePath, entryKey, base );
    MT::CScopeMutex lock( m_lock );
    content.Clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    return !path.IsNULLOrEmpty() && vfs.FileExists( path ) && vfs.LoadFile( content, path, "rb" );
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::HasFile( const CAssetWorkingCopy& copy, const CORE::CString& entryKey, bool base ) const
{GUCEF_TRACE;

    const CORE::CString path = GetFilePath( copy.serviceKey, copy.servicePath, entryKey, base );
    MT::CScopeMutex lock( m_lock );
    return !path.IsNULLOrEmpty() && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path );
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::DeleteFile( const CAssetWorkingCopy& copy, const CORE::CString& entryKey, bool base )
{GUCEF_TRACE;

    const CORE::CString path = GetFilePath( copy.serviceKey, copy.servicePath, entryKey, base );
    MT::CScopeMutex lock( m_lock );
    return !path.IsNULLOrEmpty() && VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( path, true );
}

/*-------------------------------------------------------------------------*/

bool
CAssetWorkingCopyStore::DigestFile( const CAssetWorkingCopy& copy, const CORE::CString& entryKey, bool base, CORE::CString& sha256, UInt64& sizeBytes ) const
{GUCEF_TRACE;

    const CORE::CString path = GetFilePath( copy.serviceKey, copy.servicePath, entryKey, base );
    MT::CScopeMutex lock( m_lock );
    sha256.Clear();
    sizeBytes = 0;
    return !path.IsNULLOrEmpty() && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) &&
           ASSETSTORE::CAssetDigest::ComputeVfsFileDigest( path, ASSETSTORE::CAssetDigest::Sha256, sha256, &sizeBytes );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetWorkingCopyStore::MakeStagingFolder( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_root.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( UInt32 attempt=0; attempt<1000; ++attempt )
    {
        const CORE::CString folder = m_root + "/" + StagingFolderName + "/" + CORE::UInt64ToString( MT::PrecisionTickCount() ) + "_" + CORE::UInt32ToString( ++m_stagingSerial );
        if ( vfs.DirExists( folder ) )
            continue;
        if ( vfs.CreateDir( folder ) || vfs.DirExists( folder ) )
            return folder;
        break;
    }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CAssetWorkingCopyStore: No staging folder can be made below " << m_root );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CAssetWorkingCopyStore::RemoveStagingFolder( const CORE::CString& folder )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( folder.IsNULLOrEmpty() || m_root.IsNULLOrEmpty() || 0 != folder.HasSubstr( m_root + "/" + StagingFolderName + "/", true ) )
        return;
    VFS::CVfsGlobal::Instance()->GetVfs().DeleteDir( folder, true );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
