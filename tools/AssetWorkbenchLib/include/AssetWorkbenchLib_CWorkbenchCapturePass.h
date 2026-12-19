/*
 *  AssetWorkbenchLib: the capture of the backend of a cook target, on the window of the application or on a hidden window of its own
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


#ifndef ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H
#define ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETCAPTURE_H
#include "AssetWorkbenchLib_CAssetCapture.h"
#define ASSETWORKBENCHLIB_CASSETCAPTURE_H
#endif /* ASSETWORKBENCHLIB_CASSETCAPTURE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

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
 *  The capture that renders for one cook target during a pass of captures (a photo, a sheet, a set of thumbnails). A capture for
 *  a target never renders with the backend of another target. Open() with the target of the capture of the application, or with
 *  no target, gives that capture. For any other registered target it makes a hidden window of the window backend of that line (an
 *  offscreen surface when the settings say so), a capture of the backend on it and initialises it; Close() and the destructor give
 *  the capture and the window back, so no window of the other line stays after the pass.
 *
 *  Open() fails, with the reason in 'problem' and without any fallback to another target, when the backend of the target is not
 *  registered ("target <target> is not loaded in this workbench") or cannot be used for captures (the same text and the reason that
 *  CIWorkbenchStageBackend::CheckUsable() gives). The calls are on the render thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchCapturePass
{
    public:

    /**
     *  'ownCapture' is the capture of the application for its own target (not owned, may be NULL: every target then gets a hidden
     *  window); 'tileSize' is the tile size the captures of other targets are initialised with
     */
    CWorkbenchCapturePass( const CWorkbenchStageBackendRegistry& registry, CAssetCapture* ownCapture, UInt32 tileSize );

    ~CWorkbenchCapturePass();

    /** The settings of the hidden windows and whether they are made on the offscreen surface of their line (no display) */
    void SetWindowSettings( const GUI::CVideoSettings& settings, bool offscreen );

    /**
     *  Makes the capture for the cook target ready; an empty target is the target of 'ownCapture'. A capture that was open is closed
     *  first. False with the reason in 'problem'
     */
    bool Open( const CORE::CString& cookTarget, CORE::CString& problem );

    /** Gives the hidden window and its capture back; the capture of the application is not touched */
    void Close( void );

    /** The capture of the open target; NULL when none is open */
    CAssetCapture* GetCapture( void ) const;

    /** The cook target of the open capture, in lower case; empty when none is open */
    const CORE::CString& GetCookTarget( void ) const;

    /** Whether the open capture is one of a hidden window made by this pass */
    bool IsHiddenWindowOpen( void ) const;

    /** The text of the failure for a target that has no backend, or one that cannot capture ('reason' empty for the first) */
    static CORE::CString MakeNotLoadedProblem( const CORE::CString& cookTarget, const CORE::CString& reason );

    private:

    CWorkbenchCapturePass( const CWorkbenchCapturePass& src );
    CWorkbenchCapturePass& operator=( const CWorkbenchCapturePass& src );

    private:

    const CWorkbenchStageBackendRegistry& m_registry;
    CAssetCapture* m_ownCapture;
    UInt32 m_tileSize;
    GUI::CVideoSettings m_windowSettings;
    bool m_offscreen;
    CAssetCapture* m_capture;
    CAssetCapture* m_hiddenCapture;
    GUI::TWindowContextPtr m_hiddenWindow;
    CIWorkbenchStageBackend* m_hiddenBackend;
    CORE::CString m_cookTarget;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHCAPTUREPASS_H ? */
