/*
 *  gucefINPUT: GUCEF module providing input device interaction
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

#ifndef GUCEF_INPUT_CINPUTDEVICE_H
#define GUCEF_INPUT_CINPUTDEVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CABSTRACTINPUTDEVICE_H
#include "gucefINPUT_CAbstractInputDevice.h"
#define GUCEF_INPUT_CABSTRACTINPUTDEVICE_H
#endif /* GUCEF_INPUT_CABSTRACTINPUTDEVICE_H ? */

#ifndef GUCEF_INPUT_CINPUTDEVICEBOOLSTATECHANGEDEVENTDATA_H
#include "gucefINPUT_CInputDeviceBoolStateChangedEventData.h"
#define GUCEF_INPUT_CINPUTDEVICEBOOLSTATECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CINPUTDEVICEBOOLSTATECHANGEDEVENTDATA_H ? */

#ifndef GUCEF_INPUT_CINPUTDEVICEVARSTATECHANGEDEVENTDATA_H
#include "gucefINPUT_CInputDeviceVarStateChangedEventData.h"
#define GUCEF_INPUT_CINPUTDEVICEVARSTATECHANGEDEVENTDATA_H
#endif /* GUCEF_INPUT_CINPUTDEVICEVARSTATECHANGEDEVENTDATA_H ? */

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
 *  In-software representation of a hardware input device that is neither a mouse, a keyboard nor a gamepad in the
 *  standard layout: a raw joystick (a flight stick, a wheel, a pad the mapping database cannot place). Its controls
 *  are indexed booleans (buttons) and indexed variables (axes, sliders, hats) as its driver numbers them.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputDevice : public CAbstractInputDevice
{
    public:

    static const CORE::CEvent BoolStateChangedEvent; /**< send when a device boolean state changes, data = CInputDeviceBoolStateChangedEventData */
    static const CORE::CEvent VarStateChangedEvent;  /**< send when a device variable state changes, data = CInputDeviceVarStateChangedEventData */

    static void RegisterEvents( void );

    static const char* DeviceType;

    public:

    typedef GUCEF::map< UInt32, bool > TBooleanStates;
    typedef GUCEF::map< UInt32, Float32 > TVariableStates;

    Int32 GetDeviceID( void ) const;

    /** False for an index that never reported */
    bool GetBoolState( const UInt32 index ) const;

    /** 0 for an index that never reported */
    Float32 GetVarState( const UInt32 index ) const;

    const TBooleanStates& GetBoolStates( void ) const;

    const TVariableStates& GetVarStates( void ) const;

    virtual const char* GetDeviceType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsDeviceType( const char* deviceType ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CInputDriver* GetInputDriver( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:
    friend class CInputController;

    CInputDevice( CInputDriver& inputDriver, const Int32 deviceID );

    virtual ~CInputDevice();

    void SetBoolState( const UInt32 index, const bool state );

    void SetVarState( const UInt32 index, const Float32 value );

    /** Releases every boolean and rests every variable at 0, with their events */
    void ResetStates( void );

    private:

    CInputDevice( const CInputDevice& src );            /**< cannot be used */
    CInputDevice& operator=( const CInputDevice& src ); /**< cannot be used */

    private:

    CInputDriver* m_inputDriver;
    Int32 m_deviceID;
    TBooleanStates m_boolStates;
    TVariableStates m_varStates;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTDEVICE_H ? */
