/*
 *  AssetWorkbenchLib: the keyboard and pointer input of a workbench window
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHWINDOWINPUT_H
#define ASSETWORKBENCHLIB_CWORKBENCHWINDOWINPUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

namespace GUCEF { namespace GUI { class CGUIInputAdapter; } }
namespace GUCEF { namespace INPUT { class CInputContext; } }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Gives a GUI context the input of the platform window that its window context is made on: an input context of the input driver of
 *  the platform (XWINMSG, MSWINMSG) on the native window of the window context, and the adapter that forwards its events to the GUI
 *  context. Detach() (also done by the destructor) ends both; the GUI context and the window context are not owned.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchWindowInput
{
    public:

    CWorkbenchWindowInput( void );

    ~CWorkbenchWindowInput();

    /** The input driver of the platform window; empty on a platform without one */
    static CORE::CString GetPlatformDriverName( void );

    /** False without a driver for the platform, without a native window in the window context and when the driver cannot make the context */
    bool Attach( GUI::CGUIContext& context, const GUI::TWindowContextPtr& window );

    void Detach( void );

    bool IsAttached( void ) const;

    private:

    CWorkbenchWindowInput( const CWorkbenchWindowInput& src );
    CWorkbenchWindowInput& operator=( const CWorkbenchWindowInput& src );

    private:

    INPUT::CInputContext* m_input;
    GUI::CGUIInputAdapter* m_adapter;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHWINDOWINPUT_H ? */
