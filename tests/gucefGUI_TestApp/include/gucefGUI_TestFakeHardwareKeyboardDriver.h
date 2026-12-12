/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_GUI_TESTFAKEHARDWAREKEYBOARDDRIVER_H
#define GUCEF_GUI_TESTFAKEHARDWAREKEYBOARDDRIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFINPUT_H
#include "gucefINPUT.h"
#define GUCEFINPUT_H
#endif /* GUCEFINPUT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** An input driver that tells whether a physical text keyboard is attached, as the flag says */
class CFakeHardwareKeyboardDriver : public GUCEF::INPUT::CInputDriver
{
    public:

    bool hardwareKeyboard;

    CFakeHardwareKeyboardDriver( void ) : GUCEF::INPUT::CInputDriver(), hardwareKeyboard( false ) {}

    virtual const GUCEF::CORE::TVersion* GetVersion( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        static GUCEF::CORE::TVersion version = { 1, 0, 0, 0 };
        return &version;
    }

    virtual GUCEF::CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "TestFakeHardwareKeyboard"; }

    virtual bool HasHardwareKeyboard( void ) const GUCEF_VIRTUAL_OVERRIDE { return hardwareKeyboard; }

    protected:

    virtual bool OnUpdate( const GUCEF::UInt64 tickcount, const GUCEF::Float64 updateDeltaInMilliSecs, GUCEF::INPUT::CInputContext* context ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual GUCEF::INPUT::CInputContext* CreateContext( const GUCEF::CORE::CValueList& params ) GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW GUCEF::INPUT::CInputContext( *this, params ); }
    virtual void DeleteContext( GUCEF::INPUT::CInputContext* context ) GUCEF_VIRTUAL_OVERRIDE { GUCEF_DELETE context; }
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_TESTFAKEHARDWAREKEYBOARDDRIVER_H ? */
