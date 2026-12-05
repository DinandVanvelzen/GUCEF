/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CIUPDATESOURCEAVAILABILITY_H
#define GUCEF_PRODMAN_CIUPDATESOURCEAVAILABILITY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Whether the sources of the targets of an update coordinator are there, for those who start the jobs of the
 *  targets on behalf of others (the fleet handler: CUpdateCoordinatorFleetHandler). A source that is away (a repository
 *  that is not mounted: unreachable, the hub of a share away) is a transient fault: a prepare is held back until a
 *  source of the target is there, and a prepare that failed while a source went away is made again, instead of
 *  ending the order. Implemented by CUpdateServiceMounts.
 *
 *  Called on the thread that drives the coordinator: an implementation answers at once, without waiting.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIUpdateSourceAvailability
{
    public:

    CIUpdateSourceAvailability( void );

    virtual ~CIUpdateSourceAvailability();

    /**
     *  Whether at least one source of the target is there now; true for a target this object does not know (its
     *  sources are someone else's business)
     *
     *  @param reason receives why not; empty when a source is there
     */
    virtual bool IsTargetSourceAvailable( const CORE::CString& targetId, CORE::CString& reason ) const = 0;

    /** How often a source of the target went away since the start: a prepare during which this changed lost a source */
    virtual UInt64 GetTargetSourceLossCount( const CORE::CString& targetId ) const = 0;

    private:

    CIUpdateSourceAvailability( const CIUpdateSourceAvailability& src );              /**< not implemented */
    CIUpdateSourceAvailability& operator=( const CIUpdateSourceAvailability& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CIUPDATESOURCEAVAILABILITY_H ? */
