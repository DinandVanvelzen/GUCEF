/*
 *  GUPPatchingService: headless updater of the products of a machine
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

#ifndef GUPPATCHINGSERVICE_CHTTPHEALTHPROBEFACTORY_H
#define GUPPATCHINGSERVICE_CHTTPHEALTHPROBEFACTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H
#include "gucefPRODMAN_IUpdateHealthProbeFactory.h"
#define GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H
#endif /* GUCEF_PRODMAN_IUPDATEHEALTHPROBEFACTORY_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#include "gucefPRODMAN_CUpdateTargetSettings.h"
#define GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPATCHINGSERVICE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The probes of the targets whose health type is "external": an HTTP endpoint (CHttpHealthProbe). The health
 *  parameters of the target are
 *      url             the URL to GET (http or https), required
 *      expectedStatus  the status that means healthy, default 200
 *      timeout         milliseconds for one request, default 5000 ("timeoutMs" is taken too)
 *
 *  The factory owns the probes it makes until they are given back. Thread safe.
 */
class CHttpHealthProbeFactory : public PRODMAN::IUpdateHealthProbeFactory
{
    public:

    CHttpHealthProbeFactory( void );

    /** Destroys the probes that were not given back */
    virtual ~CHttpHealthProbeFactory();

    /** Whether the health parameters of the target make a probe; for the check of the settings at start-up */
    static bool AreParametersValid( const PRODMAN::CUpdateTargetSettings& target, CORE::CString& error );

    virtual PATCHER::IUpdateHealthProbe* CreateHealthProbe( const PRODMAN::CUpdateTargetSettings& target ,
                                                            UInt64 applyStartUtcMs                       ,
                                                            CORE::CString& error                         ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyHealthProbe( PATCHER::IUpdateHealthProbe* probe ) GUCEF_VIRTUAL_OVERRIDE;

    /** The probes made and not given back */
    UInt32 GetLiveProbeCount( void ) const;

    private:

    typedef GUCEF::set< PATCHER::IUpdateHealthProbe* > TProbeSet;

    static bool ReadParameters( const PRODMAN::CUpdateTargetSettings& target, CORE::CString& url, Int32& expectedStatus, UInt32& timeoutMs, CORE::CString& error );

    CHttpHealthProbeFactory( const CHttpHealthProbeFactory& src );              /**< not implemented */
    CHttpHealthProbeFactory& operator=( const CHttpHealthProbeFactory& src );   /**< not implemented */

    TProbeSet m_probes;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPATCHINGSERVICE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUPPATCHINGSERVICE_CHTTPHEALTHPROBEFACTORY_H ? */
