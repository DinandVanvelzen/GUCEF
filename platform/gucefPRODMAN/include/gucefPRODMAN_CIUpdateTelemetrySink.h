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

#ifndef GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H
#define GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#include "gucefPRODMAN_CTProviderRegistry.h"
#define GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#endif /* GUCEF_PRODMAN_CTPROVIDERREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CUPDATEOUTCOMEREPORT_H
#include "gucefPRODMAN_CUpdateOutcomeReport.h"
#define GUCEF_PRODMAN_CUPDATEOUTCOMEREPORT_H
#endif /* GUCEF_PRODMAN_CUPDATEOUTCOMEREPORT_H ? */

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
 *  Optional reporting of the outcome of update jobs (gucefPRODMAN design section 8): where the product layer
 *  reports every job that ended. The public default is CNullUpdateTelemetrySink, which reports nothing: nothing
 *  leaves the machine unless a plugin of the owner of the cloud infrastructure registers a sink and the application
 *  selects it. The report (CUpdateOutcomeReport) holds no identity of the player or of the machine.
 *
 *  ReportOutcome() is called on the owner's thread, once per job end; it must not block: a sink that sends over a
 *  network queues the report and sends it on a pool.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIUpdateTelemetrySink
{
    public:

    CIUpdateTelemetrySink( void );

    virtual ~CIUpdateTelemetrySink();

    /** The name the sink is registered under: an identifier, "null" for the built in one */
    virtual const CORE::CString& GetSinkId( void ) const = 0;

    virtual void ReportOutcome( const CUpdateOutcomeReport& report ) = 0;

    private:

    CIUpdateTelemetrySink( const CIUpdateTelemetrySink& src );                  /**< not implemented */
    CIUpdateTelemetrySink& operator=( const CIUpdateTelemetrySink& src );       /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIUpdateTelemetrySink, MT::CMutex > CUpdateTelemetrySinkPtr;

/** The sinks by id and the one in use ("null" by default), see CTProviderRegistry */
typedef CTProviderRegistry< CIUpdateTelemetrySink > CUpdateTelemetrySinkRegistry;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H ? */
