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

#ifndef GUCEF_VFS_CVFSSUBARCHIVEIOACCESS_H
#define GUCEF_VFS_CVFSSUBARCHIVEIOACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CPROGRESSREPORTINGIOACCESS_H
#include "gucefCORE_CProgressReportingIOAccess.h"
#define GUCEF_CORE_CPROGRESSREPORTINGIOACCESS_H
#endif /* GUCEF_CORE_CPROGRESSREPORTINGIOACCESS_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_VFS_CARCHIVE_H
#include "gucefVFS_CArchive.h"
#define GUCEF_VFS_CARCHIVE_H
#endif /* GUCEF_VFS_CARCHIVE_H ? */

#ifndef GUCEF_VFS_CVFSHANDLE_H
#include "gucefVFS_CVFSHandle.h"
#define GUCEF_VFS_CVFSHANDLE_H
#endif /* GUCEF_VFS_CVFSHANDLE_H ? */

#ifndef GUCEF_VFS_CVFSSUBARCHIVEPIN_H
#include "gucefVFS_CVfsSubArchivePin.h"
#define GUCEF_VFS_CVFSSUBARCHIVEPIN_H
#endif /* GUCEF_VFS_CVFSSUBARCHIVEPIN_H ? */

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
 *  The access of a file of an archive that is open as a folder: every call goes to the access the archive gave. While the
 *  object lives the archive is held (CVfsSubArchivePin), so it is not closed for being idle or to make room, and the objects
 *  the access depends on (the resource and the archive) stay, also when the archive is unmounted because its file changed.
 */
class GUCEF_VFS_PUBLIC_CPP CVfsSubArchiveIOAccess : public CORE::CProgressReportingIOAccess
{
    public:

    typedef CORE::CTBasicSharedPtr< CArchive, MT::CMutex > TArchiveRef;

    /** 'access' is the access of 'resource', which 'archive' gave; neither may be NULL */
    CVfsSubArchiveIOAccess( const CORE::IOAccessPtr& access          ,
                            const TBasicVfsResourcePtr& resource     ,
                            const TArchiveRef& archive               ,
                            const CVfsSubArchiveUsePtr& use          );

    virtual ~CVfsSubArchiveIOAccess() GUCEF_VIRTUAL_OVERRIDE;

    /** A second access with a position of its own, when the access of the archive can be cloned; NULL otherwise */
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CVfsSubArchiveIOAccess( const CVfsSubArchiveIOAccess& src );                /**< not implemented */
    CVfsSubArchiveIOAccess& operator=( const CVfsSubArchiveIOAccess& src );     /**< not implemented */

    // in this order: the access goes first, then the resource, then the archive, and the hold last
    CVfsSubArchivePin m_pin;
    TArchiveRef m_archive;
    TBasicVfsResourcePtr m_resource;
    CORE::IOAccessPtr m_access;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFS_CVFSSUBARCHIVEIOACCESS_H ? */
