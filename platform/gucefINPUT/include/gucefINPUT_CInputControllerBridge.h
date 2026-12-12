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

#ifndef GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H
#define GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#include "gucefINPUT_CInputActionEvaluator.h"
#define GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#endif /* GUCEF_INPUT_CINPUTACTIONEVALUATOR_H ? */

#ifndef GUCEF_INPUT_CGAMEPADLAYOUT_H
#include "gucefINPUT_CGamepadLayout.h"
#define GUCEF_INPUT_CGAMEPADLAYOUT_H
#endif /* GUCEF_INPUT_CGAMEPADLAYOUT_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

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
 *  Feeds an action evaluator with what the devices of the input controller report.
 *
 *  Keyboards and mice are followed as they come and go: keys become keyboard/... controls, mouse buttons
 *  mouse/...Button controls, the movement mouse/delta (x to the right, y upwards) and mouse/position (as the
 *  driver reports it), the wheels mouse/scroll (y the wheel, x the horizontal wheel). A control is down while
 *  any device holds it. When a device goes away its held controls are released.
 *
 *  Generic devices such as gamepads reach the bridge through OnDeviceButton() and OnDeviceVariable(): the gamepad
 *  layout registered for the type name of the device maps the button and variable indices to gamepad/... controls.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputControllerBridge : public CORE::CObserver
{
    public:

    /** The bridge does not own either, both have to outlive it */
    CInputControllerBridge( CInputActionEvaluator& evaluator, CInputController& controller );

    virtual ~CInputControllerBridge();

    /** Starts following the controller and the keyboards and mice that are attached */
    void Attach( void );

    /** Stops following, releases the controls that are held */
    void Detach( void );

    bool IsAttached( void ) const;

    /** Sets the layout for the generic devices of the given type name, an empty name sets the layout for all other types */
    void SetGamepadLayout( const CString& deviceTypeName, const CGamepadLayout& layout );

    /** The layout for the device type, the default layout when the type has none */
    const CGamepadLayout& GetGamepadLayout( const CString& deviceTypeName ) const;

    /** A button of a generic device changed, mapped through the layout of the device type */
    void OnDeviceButton( const CString& deviceTypeName, const Int32 deviceId, const UInt32 buttonIndex, const bool isPressed );

    /** A variable of a generic device changed to the raw value, mapped through the layout of the device type */
    void OnDeviceVariable( const CString& deviceTypeName, const Int32 deviceId, const UInt32 variableIndex, const Float32 rawValue );

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier           ,
                           const CORE::CEvent& eventId         ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::set< CString >                   TStringSet;
    typedef GUCEF::map< CString, TStringSet >       TPressedMap;
    typedef GUCEF::map< CString, CGamepadLayout >   TLayoutMap;

    private:

    CInputControllerBridge( const CInputControllerBridge& src );                /**< not implemented */
    CInputControllerBridge& operator=( const CInputControllerBridge& src );     /**< not implemented */

    static CString MakeDeviceKey( const CString& kind, const Int32 deviceId );

    void SetPressed( const CString& deviceKey, const CInputControlPath& path, const bool isPressed );

    void ReleaseDevice( const CString& deviceKey );

    bool IsPressedOnAnyDevice( const CInputControlPath& path ) const;

    private:

    CInputActionEvaluator* m_evaluator;
    CInputController* m_controller;
    TPressedMap m_pressed;
    TLayoutMap m_layouts;
    CGamepadLayout m_defaultLayout;
    bool m_isAttached;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTCONTROLLERBRIDGE_H ? */
