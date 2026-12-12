/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_CANDROIDLOOPERPULSEGENERATORDRIVER_H
#define GUCEF_CORE_CANDROIDLOOPERPULSEGENERATORDRIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CILOOPERSOURCEHANDLER_H
#include "android/gucefCORE_CILooperSourceHandler.h"
#define GUCEF_CORE_CILOOPERSOURCEHANDLER_H
#endif /* GUCEF_CORE_CILOOPERSOURCEHANDLER_H ? */

#ifndef GUCEF_CORE_CBUSYWAITPULSEGENERATORDRIVER_H
#include "gucefCORE_CBusyWaitPulseGeneratorDriver.h"
#define GUCEF_CORE_CBUSYWAITPULSEGENERATORDRIVER_H
#endif /* GUCEF_CORE_CBUSYWAITPULSEGENERATORDRIVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Pulse generator driver for applications on Android. It is the busy wait driver, with a wait that is the event
 *  queue (ALooper) of the thread instead of a sleep: the events of the activity (window, input, lifecycle) and any
 *  file descriptor added to the looper wake it, so those are handled at once and the thread is idle in between.
 *  The thread of the loop gets a looper if it has none.
 */
class GUCEF_CORE_PUBLIC_CPP CAndroidLooperPulseGeneratorDriver : public CBusyWaitPulseGeneratorDriver
{
    public:

    CAndroidLooperPulseGeneratorDriver( void );

    virtual ~CAndroidLooperPulseGeneratorDriver();

    virtual void RequestImmediatePulse( CPulseGenerator& pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void QueueImmediatePulse( CPulseGenerator& pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void RequestStopOfPeriodicUpdates( CPulseGenerator& pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Run( CPulseGenerator& pulseGenerator                 ,
                      UInt32 forcedMinimalCycleDeltaInMilliSecs  = 25 ,
                      UInt32 desiredMaximumCycleDeltaInMilliSecs = 100 ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The handler that gets the sources that are ready, NULL for none. It is not owned and has to be removed before it
     *  is destroyed. Sources are consumed (and dropped) while there is no handler.
     *  @return the handler that was installed before
     */
    static CILooperSourceHandler* SetLooperSourceHandler( CILooperSourceHandler* handler );

    /**
     *  While idle (the application is in the background) the loop waits at least a second per cycle, since only the events
     *  of the looper matter then. Wakes the loop so that the new setting is used at once.
     */
    static void SetIdle( bool idle );

    /** Wakes the loop from any thread: the wait ends and a cycle runs */
    void Wake( void );

    protected:

    virtual void WaitForNextCycle( CPulseGenerator& pulseGenerator            ,
                                   UInt32 forcedMinimalCycleDeltaInMilliSecs  ,
                                   UInt32 desiredMaximumCycleDeltaInMilliSecs ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAndroidLooperPulseGeneratorDriver( const CAndroidLooperPulseGeneratorDriver& src );
    CAndroidLooperPulseGeneratorDriver& operator=( const CAndroidLooperPulseGeneratorDriver& src );

    MT::CTAtomic< void* > m_looper;   /**< the ALooper* of the thread of Run(), NULL when it does not run */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CANDROIDLOOPERPULSEGENERATORDRIVER_H ? */
