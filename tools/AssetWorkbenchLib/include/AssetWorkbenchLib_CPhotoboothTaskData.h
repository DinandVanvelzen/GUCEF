/*
 *  AssetWorkbenchLib: what a task of a photo is asked to do, and what came of it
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHTASKDATA_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHTASKDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H
#include "AssetWorkbenchLib_CPhotoboothShot.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H
#include "AssetWorkbenchLib_CPhotoboothControl.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H ? */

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
 *  The data of a task of CPhotoboothJob: either one rendered tile to process, or the end of the shot (assembly, mips, encoding
 *  and writing). The shot and the control are shared with the job; the outcome is left in the data of the task.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothTaskData : public CORE::CICloneable
{
    public:

    enum EKind
    {
        KIND_TILE = 0   ,
        KIND_FINISH
    };

    EKind kind;
    TPhotoboothShotPtr shot;
    TPhotoboothControlPtr control;
    MT::CMutex* writeLock;              /**< of the job, held while the finishing task has the output folder open; may be NULL */
    UInt32 tileIndex;
    IMAGE::TPixelMapPtr overBlack;      /**< the rendered tile; let go of when it was processed */
    IMAGE::TPixelMapPtr overWhite;      /**< NULL without a matte */
    bool succeeded;                     /**< filled when the task ran */
    CORE::CString problem;              /**< filled when a tile cannot be processed */
    UInt32 glowPixels;
    UInt32 processMs;

    CPhotoboothTaskData( void );

    CPhotoboothTaskData( const CPhotoboothTaskData& src );

    virtual ~CPhotoboothTaskData() GUCEF_VIRTUAL_OVERRIDE;

    CPhotoboothTaskData& operator=( const CPhotoboothTaskData& src );

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHTASKDATA_H ? */
