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

#ifndef GUCEF_VFS_CVFSSUBARCHIVEUSE_H
#define GUCEF_VFS_CVFSSUBARCHIVEUSE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_VFS_MACROS_H
#include "gucefVFS_macros.h"
#define GUCEF_VFS_MACROS_H
#endif /* GUCEF_VFS_MACROS_H ? */

#ifndef GUCEF_VFS_ETYPES_H
#include "gucefVFS_ETypes.h"
#define GUCEF_VFS_ETYPES_H
#endif /* GUCEF_VFS_ETYPES_H ? */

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
 *  How much one mount of an archive that is open as a folder (CVfsSubArchiveHost) is in use: the number of holds on it, taken
 *  by CVfsSubArchivePin for the calls and the open files below the archive, and the time the last of them was let go. It is
 *  shared by the host and the holders, so a holder that outlives the mount is harmless. Thread safe.
 */
class GUCEF_VFS_PUBLIC_CPP CVfsSubArchiveUse
{
    public:

    CVfsSubArchiveUse( void );

    ~CVfsSubArchiveUse();

    void Hold( void );

    void Release( void );

    bool IsHeld( void ) const;

    /** The time of the latest Release(), on the clock of NowMs(); 0 when there was none */
    UInt64 GetLastReleaseMs( void ) const;

    /** Milliseconds on a clock that only goes forward */
    static UInt64 NowMs( void );

    private:

    CVfsSubArchiveUse( const CVfsSubArchiveUse& src );              /**< not implemented */
    CVfsSubArchiveUse& operator=( const CVfsSubArchiveUse& src );   /**< not implemented */

    MT::CTAtomic< UInt32 > m_holds;
    MT::CTAtomic< UInt64 > m_lastReleaseMs;
};

typedef CORE::CTSharedPtr< CVfsSubArchiveUse, MT::CMutex > CVfsSubArchiveUsePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFS_CVFSSUBARCHIVEUSE_H ? */
