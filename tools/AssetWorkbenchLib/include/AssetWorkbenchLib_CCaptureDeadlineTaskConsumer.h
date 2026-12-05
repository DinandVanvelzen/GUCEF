/*
 *  AssetWorkbenchLib: the end of a capture run that takes longer than it may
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

#ifndef ASSETWORKBENCHLIB_CCAPTUREDEADLINETASKCONSUMER_H
#define ASSETWORKBENCHLIB_CCAPTUREDEADLINETASKCONSUMER_H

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
 *  The deadline of a capture run (--capture-deadline), watched on a thread of its own: when the time is over the process
 *  ends at once with ExitDeadlinePassed, also when its main thread hangs in a loader or a driver and when the program
 *  that started the capture is gone. Nothing is flushed or taken down then: the run has failed and what it has written
 *  is complete files only.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CCaptureDeadlineTaskConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;
    static const CORE::CString ThreadPoolName;
    static const Int32 ExitDeadlinePassed = 6;      /**< the exit code of the process */

    /** Starts the watch: the process ends 'milliSecondsFromNow' from now unless Stop() is called before that */
    static bool Start( UInt32 milliSecondsFromNow );

    /** Ends the watch; waits for its thread to notice. Without a watch nothing happens */
    static void Stop( void );

    CCaptureDeadlineTaskConsumer( void );

    virtual ~CCaptureDeadlineTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CCaptureDeadlineTaskConsumer( const CCaptureDeadlineTaskConsumer& src );
    CCaptureDeadlineTaskConsumer& operator=( const CCaptureDeadlineTaskConsumer& src );
};

typedef CORE::CTFactory< CORE::CTaskConsumer, CCaptureDeadlineTaskConsumer, MT::CMutex > TCaptureDeadlineTaskConsumerFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CCAPTUREDEADLINETASKCONSUMER_H ? */
