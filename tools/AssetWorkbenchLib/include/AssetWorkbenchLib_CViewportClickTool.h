/*
 *  AssetWorkbenchLib: tells a click on a viewport apart from a drag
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

#ifndef ASSETWORKBENCHLIB_CVIEWPORTCLICKTOOL_H
#define ASSETWORKBENCHLIB_CVIEWPORTCLICKTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#include "gucefGUI_CIViewportController.h"
#define GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#endif /* GUCEF_GUI_CIVIEWPORTCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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
 *  A viewport tool for a GUI::CViewportControllerChain that stands before the camera: it notifies ClickedEvent when the left
 *  button goes down and up again without Shift, Ctrl or Alt and without the pointer having moved more than ClickSlop pixels.
 *  It takes no event, so the camera orbits with the same button.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CViewportClickTool : public CORE::CNotifier
                                                      , public GUI::CIViewportController
{
    public:

    static const CORE::CEvent ClickedEvent;
    static void RegisterEvents( void );

    static const Int32 ClickSlop = 4;       /**< the pixels the pointer of a click may move */

    /** The data of ClickedEvent: where on the surface, in its pixels from the top left corner */
    struct SClick
    {
        Int32 x;
        Int32 y;
    };
    typedef struct SClick TClick;
    typedef CORE::CTCloneableObj< TClick > TClickedEventData;

    CViewportClickTool( void );

    virtual ~CViewportClickTool();

    virtual void OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerButton( Int32 x, Int32 y, GUI::TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerCaptureLost( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool IsNearPress( Int32 x, Int32 y ) const;

    CViewportClickTool( const CViewportClickTool& src );
    CViewportClickTool& operator=( const CViewportClickTool& src );

    private:

    Int32 m_pressX;
    Int32 m_pressY;
    bool m_armed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CVIEWPORTCLICKTOOL_H ? */
