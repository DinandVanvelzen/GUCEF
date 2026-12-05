/*
 *  AssetWorkbenchLib: what the viewport tools that add bones have in common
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

#ifndef ASSETWORKBENCHLIB_CRIGAUTHORINGTOOL_H
#define ASSETWORKBENCHLIB_CRIGAUTHORINGTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#ifndef GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#include "gucefGUI_CIViewportController.h"
#define GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#endif /* GUCEF_GUI_CIVIEWPORTCONTROLLER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H
#include "pluginglueOGRE_COgreDebugDrawRenderer.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREDEBUGDRAWRENDERER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSELECTION_H
#include "AssetWorkbenchLib_CRigSelection.h"
#define ASSETWORKBENCHLIB_CRIGSELECTION_H
#endif /* ASSETWORKBENCHLIB_CRIGSELECTION_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#include "AssetWorkbenchLib_CRigEditSession.h"
#define ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSION_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H
#include "AssetWorkbenchLib_CRigSurfaceProbe.h"
#define ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H
#endif /* ASSETWORKBENCHLIB_CRIGSURFACEPROBE_H ? */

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

class COrbitController;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The base of the modal viewport tools that add bones, for a GUI::CViewportControllerChain
 *  before the joint pick tool and the camera. While a tool is active:
 *
 *  - a click (the left button down and up again within ClickSlop pixels, no Alt) on the model is a point of the surface, found
 *    with the surface probe of the rig edit session; what that point means is the tool's (PickSurface()). A drag still orbits:
 *    the tool takes no event but the keys below;
 *  - Enter accepts what the tool previews (Accept()), Esc cancels the tool;
 *  - the preview is drawn over the model in the space of the model, through the model (x-ray), every frame by Update();
 *  - GetInstruction() is the line the view shows: what to do next.
 *
 *  Every step is also a function, so the rig console command and tests do what a click does. Use it on the thread of the renderer.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigAuthoringTool : public CORE::CNotifier
                                                    , public GUI::CIViewportController
{
    public:

    /** The tool started, ended, or its preview or instruction changed */
    static const CORE::CEvent StateChangedEvent;
    /** The tool committed its operations; GetLastCommitted() names the bones it added */
    static const CORE::CEvent CommittedEvent;
    static void RegisterEvents( void );

    static const Int32 ClickSlop = 4;
    /** The draw list layer of the preview */
    enum { PreviewLayer = 2 };

    typedef CRigSurfaceProbe::TPoint TPoint;
    typedef CRigSurfaceProbe::TVector TVector;
    typedef CRigSurfaceProbe::TRay TRay;

    /** None of them is owned */
    CRigAuthoringTool( CWorkbenchStage& stage, const COrbitController& controller, CRigSelection& selection, CRigEditSession& session );
    virtual ~CRigAuthoringTool();

    /** Starts the tool on the rig edit session that runs; false with the reason (no session, no surface, no joint selected, ...) */
    virtual bool Start( CORE::CString& problem ) = 0;

    /** Commits what the tool previews; false with the reason, the tool stays active */
    virtual bool Accept( CORE::CString& message ) = 0;

    /** A point of the surface of the model with its normal (in the space of the model): the step of a click; false with the reason */
    virtual bool PickSurface( const TPoint& point, const TVector& normal, CORE::CString& message ) = 0;

    /** Ends the tool without committing anything */
    void Cancel( void );

    bool IsActive( void ) const;

    /** What to do next, for the view; empty while the tool is not active */
    const CORE::CString& GetInstruction( void ) const;

    /** The bones the last commit added */
    const CORE::CString::StringVector& GetLastCommitted( void ) const;

    /** A click at a point of the surface of the viewport: the surface of the model under it, then PickSurface(); false with the reason */
    bool ClickAt( Int32 surfaceX, Int32 surfaceY, CORE::CString& message );

    /** The ray of the camera through a point of the surface of the viewport, in the space of the model; false outside the 3D view */
    bool GetModelRay( Int32 surfaceX, Int32 surfaceY, TRay& ray ) const;

    /** The point of the surface of the viewport where a point of the model is seen; false when it is behind the camera or not in a view */
    bool GetSurfacePoint( const TPoint& modelPoint, Int32& surfaceX, Int32& surfaceY ) const;

    /** Per frame, before the stage renders: draws the preview when it changed */
    void Update( void );

    /** Takes the preview out of the stage: before the scene manager of the stage is cleared */
    void Shutdown( void );

    /** What was drawn last */
    const GEOMETRY::CDebugDrawList& GetDrawList( void ) const;

    /*
     *  GUI::CIViewportController
     */
    virtual void OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerButton( Int32 x, Int32 y, GUI::TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerCaptureLost( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSurfaceResized( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** The subclass draws its preview into the list, on layer PreviewLayer, in the space of the model */
    virtual void BuildPreview( GEOMETRY::CDebugDrawList& list ) = 0;

    /** The subclass forgets its preview: the tool ends */
    virtual void OnEnded( void ) = 0;

    /** Makes the tool active with the instruction; the surface probe of the session must be there */
    void Activate( const CORE::CString& instruction );
    void SetInstruction( const CORE::CString& instruction );
    /** Ends the tool after a commit that added these bones (they are selected, the first one primary) */
    void FinishCommitted( const CORE::CString::StringVector& added );
    /** The preview is drawn again at the next Update() */
    void InvalidatePreview( void );

    /** The joint position of a bone of the scene of the session (its bind); false for an unknown bone */
    bool GetJointPosition( const CORE::CString& bone, TPoint& position ) const;
    /** The up axis of the bind of a bone (its local +Z), unit; +Z when unknown */
    TVector GetJointUp( const CORE::CString& bone ) const;

    /** The colours of the preview */
    static const UInt32 PreviewJointColour;
    static const UInt32 PreviewBoneColour;
    static const UInt32 PreviewMarkColour;

    CWorkbenchStage& m_stage;
    const COrbitController& m_controller;
    CRigSelection& m_selection;
    CRigEditSession& m_session;

    private:

    void Draw( void );
    bool GetPerspectiveView( UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const;

    CRigAuthoringTool( const CRigAuthoringTool& src );
    CRigAuthoringTool& operator=( const CRigAuthoringTool& src );

    private:

    PLUGINGLUE::OGRE::COgreDebugDrawRenderer m_renderer;
    GEOMETRY::CDebugDrawList m_list;
    CORE::CString m_instruction;
    CORE::CString::StringVector m_lastCommitted;
    UInt32 m_surfaceWidth;
    UInt32 m_surfaceHeight;
    Int32 m_pressX;
    Int32 m_pressY;
    bool m_armed;
    bool m_active;
    bool m_previewDirty;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGAUTHORINGTOOL_H ? */
