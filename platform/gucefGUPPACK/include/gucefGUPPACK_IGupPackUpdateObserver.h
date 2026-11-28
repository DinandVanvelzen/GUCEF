/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_IGUPPACKUPDATEOBSERVER_H
#define GUCEF_GUPPACK_IGUPPACKUPDATEOBSERVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The stages of an update (the application of a delta, or a compaction), in the order in which they are passed */
enum EGupPackUpdateStage
{
    GUPPACK_UPDATE_RECOVERING = 0,      /**< an update that was cut is completed or taken back */
    GUPPACK_UPDATE_CHECKING_BASE,       /**< the installed version is identified and checked against the binding of the delta */
    GUPPACK_UPDATE_CHECKING_DELTA,      /**< the delta, its signed index and the blocks that it needs are checked */
    GUPPACK_UPDATE_STAGING,             /**< the new version is made beside the installed one: done and total are bytes */
    GUPPACK_UPDATE_VERIFYING,           /**< the new version is checked against the signed index or the catalog digest of the result */
    GUPPACK_UPDATE_SWITCHING,           /**< the new version is moved into place; a cancellation is no longer possible */
    GUPPACK_UPDATE_FINISHING            /**< what is left of the old version and of the work files is removed */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Told about an update while it runs. The calls are made on the thread that runs the update.
 *  A cancellation is honoured up to the switch; once the switch has started the update is carried to its end, which is
 *  short, because a half switched version must never stay.
 */
class GUCEF_GUPPACK_EXPORT_CPP IGupPackUpdateObserver
{
    public:

    virtual ~IGupPackUpdateObserver() {}

    /**
     *  How far a stage is. Not every stage has a total.
     *  @return false to cancel the update: what was made is removed and the installed version is as it was
     */
    virtual bool OnProgress( EGupPackUpdateStage stage, UInt64 done, UInt64 total )
    {GUCEF_TRACE;

        return true;
    }

    /**
     *  Called right before every write of the journal of the update and every step that changes what is installed: the
     *  numbered steps of the crash safe procedure. A test, or a tool that wants a trace, takes them.
     *  @param step the number of the step, counted from 1 for an update
     *  @return false to stop the update at this step, as if the process had ended there: nothing is cleaned up, and
     *          the next start recovers from the journal. Not for production use.
     */
    virtual bool OnJournalStep( UInt32 step, const CORE::CString& description )
    {GUCEF_TRACE;

        return true;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_IGUPPACKUPDATEOBSERVER_H ? */
