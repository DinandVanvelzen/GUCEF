/*
 *  AssetWorkbenchLib: what the thread of the interface and the tasks of a photo share: cancel and progress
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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
 *  The state of a running photo that the thread of the interface and the tasks of the photo share. All calls are safe on any
 *  thread. A cancel is honoured until the first file of the shot is written: TryBeginWriting() and RequestCancel() exclude
 *  one another, so a shot is either absent or complete.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothControl
{
    public:

    CPhotoboothControl( void );

    ~CPhotoboothControl();

    /** Asks the photo to stop; false when its files are being written already, which then completes */
    bool RequestCancel( void );

    bool IsCancelled( void ) const;

    /** Called before the first file of the shot is written: false when the photo was cancelled, no cancel is taken afterwards */
    bool TryBeginWriting( void );

    bool IsWriting( void ) const;

    void NoteTileProcessed( void );
    UInt32 GetTilesProcessed( void ) const;

    void NoteFileWritten( void );
    UInt32 GetFilesWritten( void ) const;

    private:

    CPhotoboothControl( const CPhotoboothControl& src );
    CPhotoboothControl& operator=( const CPhotoboothControl& src );

    private:

    mutable MT::CMutex m_lock;
    bool m_cancelled;
    bool m_writing;
    UInt32 m_tilesProcessed;
    UInt32 m_filesWritten;
};

typedef CORE::CTSharedPtr< CPhotoboothControl, MT::CMutex > TPhotoboothControlPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H ? */
