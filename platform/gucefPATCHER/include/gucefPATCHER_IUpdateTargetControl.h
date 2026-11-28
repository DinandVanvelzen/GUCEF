/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_PATCHER_IUPDATETARGETCONTROL_H
#define GUCEF_PATCHER_IUPDATETARGETCONTROL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How CProductUpdater stops and starts what it updates (GUPPatchingService design section 5): the updater stops the
 *  target right before the apply transaction changes the install and starts it right after, and on a rollback by the
 *  health gate it stops it again, rolls back and starts the previous release. A service, a process or a launcher
 *  implements it; the default implementation does nothing and succeeds, for a target that is not running while it
 *  is updated (a launcher updates a game before it starts it).
 *
 *  Both functions are called on the thread that runs the job of the updater and may block until the target has
 *  stopped or started. StopTarget() of a target that is not running and StartTarget() of a target that runs already
 *  succeed. A failure says why in 'reason'.
 */
class GUCEF_PATCHER_EXPORT_CPP IUpdateTargetControl
{
    public:

    IUpdateTargetControl( void );

    virtual ~IUpdateTargetControl();

    /** Stops the target; true when it is not running when the call returns */
    virtual bool StopTarget( CORE::CString& reason );

    /** Starts the target; true when it runs, or was started, when the call returns */
    virtual bool StartTarget( CORE::CString& reason );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_IUPDATETARGETCONTROL_H ? */
