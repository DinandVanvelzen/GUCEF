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

#ifndef GUCEF_INPUT_CTOUCHFRAME_H
#define GUCEF_INPUT_CTOUCHFRAME_H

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

/**
 *  The contacts of a touch surface in one input frame, changed and unchanged, as the platform groups them. A contact
 *  that ended or was cancelled is in the frame it ended in and not in later ones. Fixed size
 *  (GUCEF_INPUT_MAX_TOUCH_POINTS): copying it allocates nothing. The event data of CTouchSurface::TouchFrameEvent.
 */
class GUCEF_INPUT_PUBLIC_CPP CTouchFrame : public CORE::CICloneable
{
    public:

    CTouchFrame( void );

    CTouchFrame( const CTouchFrame& src );

    virtual ~CTouchFrame();

    CTouchFrame& operator=( const CTouchFrame& src );

    void Clear( void );

    /** False when the frame is full or holds the touch id already */
    bool AddPoint( const CTouchPoint& point );

    UInt32 GetPointCount( void ) const;

    const CTouchPoint& GetPoint( UInt32 index ) const;

    CTouchPoint& GetPoint( UInt32 index );

    /** The index of the contact with the touch id, or -1 */
    Int32 FindPoint( Int32 touchId ) const;

    /** The contacts that still touch after this frame */
    UInt32 GetActivePointCount( void ) const;

    void SetDeviceId( Int32 deviceId );
    Int32 GetDeviceId( void ) const;

    /** The input context (window) the positions belong to */
    void SetContextId( Int32 contextId );
    Int32 GetContextId( void ) const;

    void SetFrameSerial( UInt64 serial );
    UInt64 GetFrameSerial( void ) const;

    void SetTimestampInMicroseconds( UInt64 timestamp );
    UInt64 GetTimestampInMicroseconds( void ) const;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    Int32 m_deviceId;
    Int32 m_contextId;
    UInt64 m_frameSerial;
    UInt64 m_timestamp;
    UInt32 m_pointCount;
    CTouchPoint m_points[ GUCEF_INPUT_MAX_TOUCH_POINTS ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CTOUCHFRAME_H ? */
