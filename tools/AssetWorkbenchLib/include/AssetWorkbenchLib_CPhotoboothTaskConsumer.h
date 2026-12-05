/*
 *  AssetWorkbenchLib: the pool task of a photo: processing a tile, and finishing and writing the shot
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHTASKCONSUMER_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHTASKCONSUMER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHTASKDATA_H
#include "AssetWorkbenchLib_CPhotoboothTaskData.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHTASKDATA_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHTASKDATA_H ? */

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
 *  Runs the CPhotoboothTaskData of a task of CPhotoboothJob on a thread of a pool. A photo that was cancelled is not worked on.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothTaskConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;        /**< "AssetWorkbench.Photobooth" */

    CPhotoboothTaskConsumer( void );

    virtual ~CPhotoboothTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPhotoboothTaskConsumer( const CPhotoboothTaskConsumer& src );
    CPhotoboothTaskConsumer& operator=( const CPhotoboothTaskConsumer& src );
};

typedef CORE::CTFactory< CORE::CTaskConsumer, CPhotoboothTaskConsumer, MT::CMutex > TPhotoboothTaskConsumerFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHTASKCONSUMER_H ? */
