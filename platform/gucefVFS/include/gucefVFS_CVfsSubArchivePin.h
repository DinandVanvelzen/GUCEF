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

#ifndef GUCEF_VFS_CVFSSUBARCHIVEPIN_H
#define GUCEF_VFS_CVFSSUBARCHIVEPIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFS_CVFSSUBARCHIVEUSE_H
#include "gucefVFS_CVfsSubArchiveUse.h"
#define GUCEF_VFS_CVFSSUBARCHIVEUSE_H
#endif /* GUCEF_VFS_CVFSSUBARCHIVEUSE_H ? */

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
 *  A hold on an archive that is open as a folder, for as long as the object lives: an archive that is held, and the archives
 *  around it, are not closed for being idle or to make room. One archive at a time: holding another one lets go of the one
 *  before. An object is used by one thread at a time.
 */
class GUCEF_VFS_PUBLIC_CPP CVfsSubArchivePin
{
    public:

    CVfsSubArchivePin( void );

    ~CVfsSubArchivePin();

    /** Holds the use of the mount, and lets go of what was held; NULL only lets go */
    void Hold( const CVfsSubArchiveUsePtr& use );

    void Release( void );

    bool IsHolding( void ) const;

    const CVfsSubArchiveUsePtr& GetUse( void ) const;

    private:

    CVfsSubArchivePin( const CVfsSubArchivePin& src );              /**< not implemented: it owns a hold */
    CVfsSubArchivePin& operator=( const CVfsSubArchivePin& src );   /**< not implemented: it owns a hold */

    CVfsSubArchiveUsePtr m_use;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFS_CVFSSUBARCHIVEPIN_H ? */
