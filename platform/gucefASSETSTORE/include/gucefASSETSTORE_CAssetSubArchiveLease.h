/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H
#define GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VFS_CVFSSUBARCHIVELEASE_H
#include "gucefVFS_CVfsSubArchiveLease.h"
#define GUCEF_VFS_CVFSSUBARCHIVELEASE_H
#endif /* GUCEF_VFS_CVFSSUBARCHIVELEASE_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The leases of one owner on the archive files that the assets of a piece of work are in (VFS::CVfsSubArchiveLease): the files
 *  are opened as folders in the VFS and every lease the object holds is released by Close() or by the destructor, whatever way
 *  the work ended. A pack that a client holds open stays open for that client: a lease is one owner of a pack, not the pack.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetSubArchiveLease
{
    public:

    /** 'leaseOwner' is the name of the owner of the leases, for example "job:pj12" */
    explicit CAssetSubArchiveLease( const CORE::CString& leaseOwner );

    ~CAssetSubArchiveLease();

    /**
     *  Opens the archive files that 'assetPaths' (paths below 'originalFolder', globs allowed) pass through, the outermost of a path
     *  first, and keeps a lease on each (see CPackStorageLayout::GetArchiveFilesOfAssetPath()). True when every one of them that is
     *  there is open; 'problem' says which one cannot be opened and why. A path that is not below an archive file needs nothing,
     *  and neither does one whose archive file is not there.
     */
    bool OpenFor( const CORE::CString& originalFolder, const CORE::CString::StringVector& assetPaths, CORE::CString& problem );

    /** Releases every lease of the object, the innermost first */
    void Close( void );

    /** The archive files that are held open now, as VFS paths */
    const CORE::CString::StringVector& GetOpenFiles( void ) const;

    private:

    CAssetSubArchiveLease( const CAssetSubArchiveLease& src );
    CAssetSubArchiveLease& operator=( const CAssetSubArchiveLease& src );

    CORE::CString m_leaseOwner;
    VFS::CVfsSubArchiveLease m_lease;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H ? */
