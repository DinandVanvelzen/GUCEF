/*
 *  AssetWorkbenchLib: picks the joints of a skeleton in a viewport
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

#ifndef ASSETWORKBENCHLIB_CJOINTPICKTOOL_H
#define ASSETWORKBENCHLIB_CJOINTPICKTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#include "gucefGUI_CIViewportController.h"
#define GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#endif /* GUCEF_GUI_CIVIEWPORTCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CSKELETONOVERLAY_H
#include "AssetWorkbenchLib_CSkeletonOverlay.h"
#define ASSETWORKBENCHLIB_CSKELETONOVERLAY_H
#endif /* ASSETWORKBENCHLIB_CSKELETONOVERLAY_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSELECTION_H
#include "AssetWorkbenchLib_CRigSelection.h"
#define ASSETWORKBENCHLIB_CRIGSELECTION_H
#endif /* ASSETWORKBENCHLIB_CRIGSELECTION_H ? */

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
 *  The viewport tool of the Joints selection mode, for a GUI::CViewportControllerChain before the camera. When it is active a
 *  click (the left button down and up again within ClickSlop pixels) picks the joint under the pointer through the skeleton
 *  overlay and applies it to the rig selection: alone, Shift adds, Ctrl toggles; a click on nothing clears the selection. The
 *  joint under the pointer is shown as hovered. Tab switches between the Model and the Joints mode (ModeChangedEvent).
 *  It takes no pointer event, so a drag still orbits the camera.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CJointPickTool : public CORE::CNotifier
                                                  , public GUI::CIViewportController
{
    public:

    /** The mode changed by a key of the viewport (not by SetActive()) */
    static const CORE::CEvent ModeChangedEvent;
    static void RegisterEvents( void );

    static const Int32 ClickSlop = 4;

    /** The stage and the camera map a point of the surface to a ray; none of them is owned */
    CJointPickTool( CIWorkbenchStage& stage, const COrbitController& controller, CSkeletonOverlay& overlay, CRigSelection& selection );

    virtual ~CJointPickTool();

    /** Joints mode on (picks) or off (Model mode) */
    void SetActive( bool active );
    bool IsActive( void ) const;

    /** The joint at a point of the surface, -1 for none */
    Int32 PickAt( Int32 surfaceX, Int32 surfaceY ) const;

    virtual void OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerButton( Int32 x, Int32 y, GUI::TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerCaptureLost( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSurfaceResized( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool IsNearPress( Int32 x, Int32 y ) const;

    CJointPickTool( const CJointPickTool& src );
    CJointPickTool& operator=( const CJointPickTool& src );

    private:

    CIWorkbenchStage& m_stage;
    const COrbitController& m_controller;
    CSkeletonOverlay& m_overlay;
    CRigSelection& m_selection;
    UInt32 m_surfaceWidth;
    UInt32 m_surfaceHeight;
    Int32 m_pressX;
    Int32 m_pressY;
    UInt32 m_pressModifiers;
    bool m_armed;
    bool m_active;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CJOINTPICKTOOL_H ? */
