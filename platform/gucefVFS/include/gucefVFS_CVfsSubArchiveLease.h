/*
 *  gucefVFS: GUCEF module implementing a Virtual File System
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

#ifndef GUCEF_VFS_CVFSSUBARCHIVELEASE_H
#define GUCEF_VFS_CVFSSUBARCHIVELEASE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VFS_CVFSCALLRESULT_H
#include "gucefVFS_CVfsCallResult.h"
#define GUCEF_VFS_CVFSCALLRESULT_H
#endif /* GUCEF_VFS_CVFSCALLRESULT_H ? */

#ifndef GUCEF_VFS_MACROS_H
#include "gucefVFS_macros.h"
#define GUCEF_VFS_MACROS_H
#endif /* GUCEF_VFS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The leases of one owner on the archive files that a piece of work reads from: the files are opened as folders in the VFS
 *  (CVFS::OpenSubArchive()) and every lease the object holds is released by Close() or by the destructor, whatever way the work
 *  ended. An archive that somebody else holds open stays open for them: a lease is one owner of an open archive, not the archive.
 *
 *  An object is used by one thread at a time. The owner name is the owner in the VFS, so no two objects that live at the same time
 *  may have the same one.
 */
class GUCEF_VFS_PUBLIC_CPP CVfsSubArchiveLease
{
    public:

    explicit CVfsSubArchiveLease( const CORE::CString& leaseOwner );

    ~CVfsSubArchiveLease();

    /**
     *  The archive files a relative path passes through, the outermost first ("a/b.zip/inner.zip/c.txt" gives "a/b.zip" and
     *  "a/b.zip/inner.zip"). A part is an archive file when an archive type of the VFS claims its name; the last part is the file
     *  itself and never counts, and the parts from the first wildcard on are not looked at. Empty for a path that is not below an
     *  archive file.
     */
    static void GetArchiveFilesOfPath( const CORE::CString& relativePath, CORE::CString::StringVector& archiveFiles );

    /**
     *  Opens the archive file at the VFS path as a folder and keeps a lease on it. A success also when the object holds it already,
     *  and when there is no file to open because the place only shows the folder of an archive that is open.
     */
    CVfsCallResult Open( const CORE::CString& filePath );

    /**
     *  Opens the archive files that 'relativePath' below 'rootFolder' passes through, the outermost first (GetArchiveFilesOfPath()).
     *  A success when every one of them is open; else 'failedFile' is the relative path of the one that is not.
     */
    CVfsCallResult OpenPath( const CORE::CString& rootFolder, const CORE::CString& relativePath, CORE::CString& failedFile );

    /** Releases every lease of the object, the innermost first */
    void Close( void );

    /** The archive files that are held open now, as VFS paths, in the order they were opened */
    const CORE::CString::StringVector& GetOpenFiles( void ) const;

    private:

    CVfsSubArchiveLease( const CVfsSubArchiveLease& src );              /**< not implemented: it owns leases */
    CVfsSubArchiveLease& operator=( const CVfsSubArchiveLease& src );   /**< not implemented: it owns leases */

    CORE::CString m_leaseOwner;
    CORE::CString::StringVector m_openFiles;
    CORE::CString::StringSet m_openSet;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFS_CVFSSUBARCHIVELEASE_H ? */
