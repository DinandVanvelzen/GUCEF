/*
 *  inputdriverDIRECTINPUT8: GUCEF input driver for DirectInput 8 and XInput devices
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

#ifndef GUCEF_INPUT_DI8_CXINPUTLIBRARY_H
#define GUCEF_INPUT_DI8_CXINPUTLIBRARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_ETYPES_H
#include "gucefINPUT_ETypes.h"
#define GUCEF_INPUT_ETYPES_H
#endif /* GUCEF_INPUT_ETYPES_H ? */

#ifndef GUCEF_INPUT_DI8_XINPUTLAYOUT_H
#include "inputdriverDIRECTINPUT8_XInputLayout.h"
#define GUCEF_INPUT_DI8_XINPUTLAYOUT_H
#endif /* GUCEF_INPUT_DI8_XINPUTLAYOUT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {
namespace DI8 {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The XInput library of the system, loaded at run time: xinput1_4.dll, else xinput1_3.dll, else xinput9_1_0.dll.
 *  Without one the driver runs without XInput pads.
 */
class GUCEF_INPUT_PLUGIN_PUBLIC_CPP CXInputLibrary
{
    public:

    CXInputLibrary( void );

    ~CXInputLibrary();

    /** Loads the first XInput library found; true when one is loaded */
    bool Load( void );

    void Unload( void );

    bool IsLoaded( void ) const;

    /** The file name of the loaded library */
    const CString& GetModuleName( void ) const;

    /** The calls of the loaded library; the getState of the table is NULL while none is loaded */
    TXInputFunctions GetFunctions( void );

    private:

    CXInputLibrary( const CXInputLibrary& src );                /**< not implemented */
    CXInputLibrary& operator=( const CXInputLibrary& src );     /**< not implemented */

    static UInt32 GetState( void* userData, UInt32 slot, TXInputStateLayout* state );
    static UInt32 SetState( void* userData, UInt32 slot, UInt16 leftMotorSpeed, UInt16 rightMotorSpeed );

    typedef UInt32 ( GUCEF_CALLSPEC_STD_PREFIX *TXInputGetStateCall )( UInt32 userIndex, TXInputStateLayout* state ) GUCEF_CALLSPEC_STD_SUFFIX;
    typedef UInt32 ( GUCEF_CALLSPEC_STD_PREFIX *TXInputSetStateCall )( UInt32 userIndex, TXInputVibrationLayout* vibration ) GUCEF_CALLSPEC_STD_SUFFIX;

    void* m_module;
    CString m_moduleName;
    TXInputGetStateCall m_getState;
    TXInputSetStateCall m_setState;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DI8 */
}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_DI8_CXINPUTLIBRARY_H ? */
