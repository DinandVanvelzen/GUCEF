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

#ifndef GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H
#define GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H
#include "gucefPRODMAN_CIUpdateTelemetrySink.h"
#define GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H
#endif /* GUCEF_PRODMAN_CIUPDATETELEMETRYSINK_H ? */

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

/** The telemetry sink of the public repository: reports nothing, so telemetry is disabled. Registered as "null" by CProdManGlobal */
class GUCEF_PRODMAN_PUBLIC_CPP CNullUpdateTelemetrySink : public CIUpdateTelemetrySink
{
    public:

    CNullUpdateTelemetrySink( void );

    virtual ~CNullUpdateTelemetrySink();

    virtual const CORE::CString& GetSinkId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReportOutcome( const CUpdateOutcomeReport& report ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CNULLUPDATETELEMETRYSINK_H ? */
