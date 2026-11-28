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


#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A data document (a CIDataNodeSerializable) kept as a file of the VFS that is replaced atomically through
 *  CVFS::StoreAsFileAtomically: the archive writes a temporary file beside the target, syncs it, renames it over the
 *  target and syncs the directory entry. A reader of the path sees the old document or the new one, never a part, and
 *  a crash in the middle leaves at most a temporary file (the name of the target plus TempSuffix plus what the archive
 *  adds), which RemoveTempFiles() removes.
 *
 *  The target has to be in a writeable mount whose archive renames atomically (a file system mount). The bytes are
 *  made by a data store codec of the codec registry, named by the caller.
 */
class GUCEF_PATCHER_EXPORT_CPP CVfsDocumentFile
{
    public:

    enum TLoadResult
    {
        LOAD_OK = 0         ,   /**< read and understood */
        LOAD_MISSING        ,   /**< no such file */
        LOAD_CORRUPT            /**< the file is there but the codec or the document refuses its bytes */
    };

    /** What a temporary file has after the name of its target, before what the archive adds to make it unique: ".tmp" */
    static const CORE::CString TempSuffix;

    /** The bytes of a data tree through the data store codec; false when the codec is not registered or refuses */
    static bool NodeToBytes( const CORE::CDataNode& root                 ,
                             const CORE::CString& codecName              ,
                             CORE::CDynamicBuffer& bytes                 );

    /** Reads a data tree from bytes through the data store codec; false when the codec refuses them */
    static bool BytesToNode( const CORE::CDynamicBuffer& bytes           ,
                             const CORE::CString& codecName              ,
                             CORE::CDataNode& root                       );

    /** Stores a data tree at the path atomically, as StoreBytesAtomically() */
    static bool StoreNodeAtomically( VFS::CVFS& vfs                      ,
                                     const CORE::CString& vfsPath        ,
                                     const CORE::CDataNode& root         ,
                                     const CORE::CString& codecName      );

    /** The data tree of the file; LOAD_CORRUPT when it is there but the codec refuses it */
    static TLoadResult LoadNode( VFS::CVFS& vfs                          ,
                                 const CORE::CString& vfsPath            ,
                                 const CORE::CString& codecName          ,
                                 CORE::CDataNode& root                   );

    /** The bytes of the document through the data store codec; false when the codec is not registered or refuses */
    static bool ToBytes( const CORE::CIDataNodeSerializable& document ,
                         const CORE::CString& codecName               ,
                         CORE::CDynamicBuffer& bytes                  );

    /** Reads the document from bytes through the data store codec; false when the codec or the document refuses */
    static bool FromBytes( const CORE::CDynamicBuffer& bytes          ,
                           const CORE::CString& codecName             ,
                           CORE::CIDataNodeSerializable& document     );

    /** Stores the bytes at the path, replacing the file, through CVFS::StoreAsFileAtomically(). False leaves the target as it was */
    static bool StoreBytesAtomically( VFS::CVFS& vfs                    ,
                                      const CORE::CString& vfsPath      ,
                                      const CORE::CDynamicBuffer& bytes );

    /**
     *  Removes the temporary files that a store of the path left when it was cut short: the files beside it whose name
     *  starts with the name of the path plus TempSuffix. Not for use while a store of the path is running.
     *  @return the number of files removed
     */
    static UInt32 RemoveTempFiles( VFS::CVFS& vfs               ,
                                   const CORE::CString& vfsPath );

    /** ToBytes() and StoreBytesAtomically() */
    static bool StoreAtomically( VFS::CVFS& vfs                                ,
                                 const CORE::CString& vfsPath                  ,
                                 const CORE::CIDataNodeSerializable& document  ,
                                 const CORE::CString& codecName                );

    /** The bytes of the file; LOAD_CORRUPT when it is there but cannot be read */
    static TLoadResult LoadBytes( VFS::CVFS& vfs                ,
                                  const CORE::CString& vfsPath  ,
                                  CORE::CDynamicBuffer& bytes   );

    /** LoadBytes() and FromBytes() */
    static TLoadResult Load( VFS::CVFS& vfs                         ,
                             const CORE::CString& vfsPath           ,
                             const CORE::CString& codecName         ,
                             CORE::CIDataNodeSerializable& document );

    /** The SHA-256 of the bytes as 64 lower case hex digits */
    static CORE::CString Sha256Hex( const CORE::CDynamicBuffer& bytes );

    static const char* LoadResultToString( TLoadResult result );

    private:

    CVfsDocumentFile( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */
