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

#ifndef GUCEF_INPUT_CTOUCHSURFACE_H
#define GUCEF_INPUT_CTOUCHSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CABSTRACTINPUTDEVICE_H
#include "gucefINPUT_CAbstractInputDevice.h"
#define GUCEF_INPUT_CABSTRACTINPUTDEVICE_H
#endif /* GUCEF_INPUT_CABSTRACTINPUTDEVICE_H ? */

#ifndef GUCEF_INPUT_CTOUCHFRAME_H
#include "gucefINPUT_CTouchFrame.h"
#define GUCEF_INPUT_CTOUCHFRAME_H
#endif /* GUCEF_INPUT_CTOUCHFRAME_H ? */

#ifndef GUCEF_INPUT_CTOUCHPOINTEVENTDATA_H
#include "gucefINPUT_CTouchPointEventData.h"
#define GUCEF_INPUT_CTOUCHPOINTEVENTDATA_H
#endif /* GUCEF_INPUT_CTOUCHPOINTEVENTDATA_H ? */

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
 *  A touch screen, or a touch pad that reports absolute contacts, of one input context (window): touch positions
 *  belong to a window. Drivers report the contacts that changed and then end the frame; the surface completes the
 *  frame with the contacts that did not change (stationary), fills previous and start positions, and raises
 *  TouchPointEvent for each changed contact and TouchFrameEvent with the whole frame. Nothing is allocated per frame.
 */
class GUCEF_INPUT_PUBLIC_CPP CTouchSurface : public CAbstractInputDevice
{
    public:

    static const CORE::CEvent TouchPointEvent;  /**< a contact changed, data = CTouchPointEventData */
    static const CORE::CEvent TouchFrameEvent;  /**< a frame ended, data = CTouchFrame */

    static void RegisterEvents( void );

    static const char* DeviceType;

    public:

    Int32 GetDeviceId( void ) const;

    /** The input context the surface belongs to */
    Int32 GetContextId( void ) const;

    /** The last frame that ended */
    const CTouchFrame& GetLastFrame( void ) const;

    /** The contacts that touch now */
    UInt32 GetActiveContactCount( void ) const;

    virtual const char* GetDeviceType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsDeviceType( const char* deviceType ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CInputDriver* GetInputDriver( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:
    friend class CInputController;

    CTouchSurface( CInputDriver& inputDriver, Int32 deviceId, Int32 contextId );

    virtual ~CTouchSurface();

    /** A contact of the frame in progress; position, pressure and the rest as the driver reports them */
    void SetPendingPoint( const CTouchPoint& point, UInt64 timestamp );

    /** Ends the frame in progress */
    void EndFrame( UInt64 timestamp );

    /** Cancels every contact that touches, as one frame */
    void CancelAll( UInt64 timestamp );

    private:

    CTouchSurface( const CTouchSurface& src );            /**< cannot be used */
    CTouchSurface& operator=( const CTouchSurface& src ); /**< cannot be used */

    private:

    CInputDriver* m_inputDriver;
    Int32 m_deviceId;
    Int32 m_contextId;
    CTouchFrame m_pending;
    CTouchFrame m_lastFrame;
    CTouchFrame m_frame;
    UInt64 m_frameSerial;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CTOUCHSURFACE_H ? */
