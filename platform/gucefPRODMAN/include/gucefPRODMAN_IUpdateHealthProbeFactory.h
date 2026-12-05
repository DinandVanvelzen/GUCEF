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

#ifndef GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H
#define GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#include "gucefPATCHER_IUpdateHealthProbe.h"
#define GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#endif /* GUCEF_PATCHER_IUPDATEHEALTHPROBE_H ? */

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

class CUpdateTargetSettings;

/**
 *  Makes the health probe of a target whose health type is EXTERNAL: a probe this module does not know, such as an
 *  HTTP endpoint that the service adds with gucefWEB, so the update coordinator does not depend on what the probe uses.
 *
 *  A probe is made right before every apply and every recovery of the target, so a probe that needs the time of the
 *  apply (a health file must be newer than it) gets it, and is given back with DestroyHealthProbe() once the engine
 *  is done with it: the factory owns what it makes. Both are called on the thread of the coordinator's owner. The
 *  probe itself is asked by the engine on the thread of the update job (PATCHER::IUpdateHealthProbe).
 */
class GUCEF_PRODMAN_PUBLIC_CPP IUpdateHealthProbeFactory
{
    public:

    IUpdateHealthProbeFactory( void );

    virtual ~IUpdateHealthProbeFactory();

    /**
     *  The probe for an apply of the target
     *
     *  @param target           the settings of the target, with its health parameters
     *  @param applyStartUtcMs  when the apply starts, in milliseconds since 1970-01-01 UTC
     *  @param error            receives why there is no probe
     *  @return the probe, or GUCEF_NULL when none can be made: the apply is then not started
     */
    virtual PATCHER::IUpdateHealthProbe* CreateHealthProbe( const CUpdateTargetSettings& target ,
                                                            UInt64 applyStartUtcMs              ,
                                                            CORE::CString& error                ) = 0;

    /** Takes back a probe of CreateHealthProbe() */
    virtual void DestroyHealthProbe( PATCHER::IUpdateHealthProbe* probe ) = 0;

    private:

    IUpdateHealthProbeFactory( const IUpdateHealthProbeFactory& src );              /**< not implemented */
    IUpdateHealthProbeFactory& operator=( const IUpdateHealthProbeFactory& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H ? */
