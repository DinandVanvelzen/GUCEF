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


#ifndef GUCEF_PATCHER_CHEALTHPROBEALWAYS_H
#define GUCEF_PATCHER_CHEALTHPROBEALWAYS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#include "gucefPATCHER_IUpdateHealthProbe.h"
#define GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#endif /* GUCEF_PATCHER_IUPDATEHEALTHPROBE_H ? */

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

/** No health condition: an update is healthy as soon as it is applied */
class GUCEF_PATCHER_EXPORT_CPP CHealthProbeAlways : public IUpdateHealthProbe
{
    public:

    CHealthProbeAlways( void );

    virtual ~CHealthProbeAlways() GUCEF_VIRTUAL_OVERRIDE;

    virtual THealth Check( UInt64 nowMs, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CHEALTHPROBEALWAYS_H ? */
