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

#ifndef GUCEF_GUI_TESTFAKESOFTKEYBOARDWINDOW_H
#define GUCEF_GUI_TESTFAKESOFTKEYBOARDWINDOW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A window without a screen that counts what is asked of its platform on-screen keyboard, which it has or has not */
class CFakeSoftKeyboardWindow : public GUCEF::GUI::CWindowContext
{
    public:

    bool hasSoftKeyboard;
    GUCEF::UInt32 showCount;
    GUCEF::UInt32 hideCount;

    explicit CFakeSoftKeyboardWindow( bool hasKeyboard ) : GUCEF::GUI::CWindowContext(), hasSoftKeyboard( hasKeyboard ), showCount( 0 ), hideCount( 0 ) {}

    virtual GUCEF::UInt32 GetWidth( void ) const GUCEF_VIRTUAL_OVERRIDE { return 640; }
    virtual GUCEF::UInt32 GetHeight( void ) const GUCEF_VIRTUAL_OVERRIDE { return 480; }
    virtual GUCEF::UInt32 GetID( void ) const GUCEF_VIRTUAL_OVERRIDE { return 1; }
    virtual bool IsActive( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual GUCEF::CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "FakeSoftKeyboardWindow"; }
    virtual void SetGuiContext( GUCEF::GUI::TGuiContextPtr& context ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual GUCEF::GUI::TGuiContextPtr GetGuiContext( void ) GUCEF_VIRTUAL_OVERRIDE { return GUCEF::GUI::TGuiContextPtr(); }
    virtual GUCEF::CORE::CString GetProperty( const GUCEF::CORE::CString& propertyName ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF::CORE::CString::Empty; }

    virtual bool HasSoftKeyboard( void ) const GUCEF_VIRTUAL_OVERRIDE { return hasSoftKeyboard; }
    virtual bool ShowSoftKeyboard( void ) GUCEF_VIRTUAL_OVERRIDE { ++showCount; return hasSoftKeyboard; }
    virtual bool HideSoftKeyboard( void ) GUCEF_VIRTUAL_OVERRIDE { ++hideCount; return hasSoftKeyboard; }
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_TESTFAKESOFTKEYBOARDWINDOW_H ? */
