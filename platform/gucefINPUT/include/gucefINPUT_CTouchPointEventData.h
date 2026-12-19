/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CTOUCHPOINTEVENTDATA_H
#define GUCEF_INPUT_CTOUCHPOINTEVENTDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

#ifndef GUCEF_INPUT_CTOUCHPOINT_H
#include "gucefINPUT_CTouchPoint.h"
#define GUCEF_INPUT_CTOUCHPOINT_H
#endif /* GUCEF_INPUT_CTOUCHPOINT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One contact that changed in a touch frame: CTouchSurface::TouchPointEvent */
class GUCEF_INPUT_PUBLIC_CPP CTouchPointEventData : public CORE::CICloneable
{
    public:

    CTouchPointEventData( Int32 deviceId, Int32 contextId, const CTouchPoint& point );

    virtual ~CTouchPointEventData();

    Int32 GetDeviceId( void ) const;

    Int32 GetContextId( void ) const;

    const CTouchPoint& GetPoint( void ) const;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    Int32 m_deviceId;
    Int32 m_contextId;
    CTouchPoint m_point;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CTOUCHPOINTEVENTDATA_H ? */
