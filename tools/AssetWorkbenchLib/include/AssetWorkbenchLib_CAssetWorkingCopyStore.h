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

#ifndef ASSETWORKBENCHLIB_CASSETWORKINGCOPYSTORE_H
#define ASSETWORKBENCHLIB_CASSETWORKINGCOPYSTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETWORKINGCOPY_H
#include "AssetWorkbenchLib_CAssetWorkingCopy.h"
#define ASSETWORKBENCHLIB_CASSETWORKINGCOPY_H
#endif /* ASSETWORKBENCHLIB_CASSETWORKINGCOPY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The working copies of store assets (CAssetWorkingCopy) in a folder of the disk, mounted writable in the VFS by Open(): one
 *  folder per asset, <root>/<service key>/<asset name>-<16 hex digits of the SHA-256 of the service path>, with the manifest
 *  working.json, the entries below intermediate/ and target/<targetId>/ and the entries of the base revision below base/.
 *  Every file is written atomically through the VFS, so a copy survives a restart of the workbench and a crash while writing.
 *
 *  Thread safe: the calls of one store are serialised.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CAssetWorkingCopyStore
{
    public:

    static const CORE::CString ManifestName;        /**< "working.json" */
    static const CORE::CString BaseFolderName;      /**< "base" */
    static const CORE::CString StagingFolderName;   /**< ".staging": content of publications, named by SHA-256 */

    CAssetWorkingCopyStore( void );

    ~CAssetWorkingCopyStore();

    /** Makes the folder of the disk and mounts it writable; false with the reason in the log */
    bool Open( const CORE::CString& diskFolder );

    void Close( void );

    bool IsOpen( void ) const;

    const CORE::CString& GetDiskFolder( void ) const;

    /** The VFS folder the store is mounted at, without a leading '/' */
    const CORE::CString& GetRootVfsPath( void ) const;

    /** The VFS folder of the copy of an asset */
    CORE::CString GetCopyFolder( const CORE::CString& serviceKey, const CORE::CString& servicePath ) const;

    /** The VFS path of an entry of the copy ("intermediate/<path>", "target/<targetId>/<path>"); 'base': of the base revision */
    CORE::CString GetFilePath( const CORE::CString& serviceKey, const CORE::CString& servicePath, const CORE::CString& entryKey, bool base ) const;

    bool Exists( const CORE::CString& serviceKey, const CORE::CString& servicePath ) const;

    /** False when there is no copy or its manifest cannot be read */
    bool Load( const CORE::CString& serviceKey, const CORE::CString& servicePath, CAssetWorkingCopy& copy ) const;

    /** Writes the manifest atomically */
    bool Save( const CAssetWorkingCopy& copy );

    /** The copies of a service ('serviceKey' empty: of every service), in the order of their folders */
    bool List( const CORE::CString& serviceKey, TAssetWorkingCopyVector& copies ) const;

    /** Takes the folder of the copy away with everything in it */
    bool Remove( const CORE::CString& serviceKey, const CORE::CString& servicePath );

    bool WriteFile( const CAssetWorkingCopy& copy, const CORE::CString& entryKey, bool base, const CORE::CDynamicBuffer& content );

    bool ReadFile( const CAssetWorkingCopy& copy, const CORE::CString& entryKey, bool base, CORE::CDynamicBuffer& content ) const;

    bool HasFile( const CAssetWorkingCopy& copy, const CORE::CString& entryKey, bool base ) const;

    bool DeleteFile( const CAssetWorkingCopy& copy, const CORE::CString& entryKey, bool base );

    /** The SHA-256 (lower case hexadecimal) and the size of a file of the copy */
    bool DigestFile( const CAssetWorkingCopy& copy, const CORE::CString& entryKey, bool base, CORE::CString& sha256, UInt64& sizeBytes ) const;

    /** A new empty folder below the staging folder of the store for the content of a publication; empty when it cannot be made */
    CORE::CString MakeStagingFolder( void );

    /** Takes a folder of MakeStagingFolder() away */
    void RemoveStagingFolder( const CORE::CString& folder );

    /** The SHA-256 of the content in lower case hexadecimal */
    static CORE::CString Sha256Of( const CORE::CDynamicBuffer& content );

    private:

    CAssetWorkingCopyStore( const CAssetWorkingCopyStore& src );
    CAssetWorkingCopyStore& operator=( const CAssetWorkingCopyStore& src );

    CORE::CString GetCopyFolderUnlocked( const CORE::CString& serviceKey, const CORE::CString& servicePath ) const;

    CORE::CString m_diskFolder;
    CORE::CString m_archiveName;
    CORE::CString m_root;
    UInt32 m_stagingSerial;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CASSETWORKINGCOPYSTORE_H ? */
