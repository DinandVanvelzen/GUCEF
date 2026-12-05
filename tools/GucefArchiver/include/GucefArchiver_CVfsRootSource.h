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

#ifndef GUCEFARCHIVER_CVFSROOTSOURCE_H
#define GUCEFARCHIVER_CVFSROOTSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#include "gucefGUPPACK_IGupPackRootSource.h"
#define GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A root of the delta generator that is read through the VFS: a directory of a mounted file system or the content of an
 *  archive that is mounted, of any archive type that the VFS has a plugin for (including a chain of guppack patch packs
 *  that is mounted as one). The library does not depend on the VFS, the tool does, so this root source lives in the tool.
 */
class CGucefArchiverVfsRootSource : public GUPPACK::IGupPackRootSource
{
    public:

    /** @param vfsPath the VFS path of the directory that is the root, for example the mount path of an archive */
    CGucefArchiverVfsRootSource( VFS::CVFS& vfs, const CORE::CString& vfsPath, const CORE::CString& description );
    virtual ~CGucefArchiverVfsRootSource() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Enumerate( TEntryVector& entries ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::IOAccessPtr OpenFile( const CORE::CString& path ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetContentDigest( const CORE::CString& path, GUPPACK::UInt8* digest32 ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool AllowsParallelReads( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual GUPPACK::TGupPackReaderPtr GetPackReader( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetEntryBlocks( const CORE::CString& path, TBlockVector& blocks, GUPPACK::UInt32& offsetInFirstBlock ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ReadStoredBlock( GUPPACK::UInt32 blockIndex, CORE::CDynamicBuffer& stored ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const CORE::CString& GetErrorMessage( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGucefArchiverVfsRootSource( const CGucefArchiverVfsRootSource& src );
    CGucefArchiverVfsRootSource& operator=( const CGucefArchiverVfsRootSource& src );

    private:

    VFS::CVFS& m_vfs;
    CORE::CString m_vfsPath;
    CORE::CString m_description;
    CORE::CString m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEFARCHIVER_CVFSROOTSOURCE_H ? */
