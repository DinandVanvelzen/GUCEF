/*
 *  AssetWorkbenchLib: a photo of the stage, taken synchronously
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHCAPTURE_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHCAPTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CWINDOWCONTEXT_H
#include "gucefGUI_CWindowContext.h"
#define GUCEF_GUI_CWINDOWCONTEXT_H
#endif /* GUCEF_GUI_CWINDOWCONTEXT_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H
#include "AssetWorkbenchLib_CPhotoboothShot.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#include "AssetWorkbenchLib_CPhotoboothResult.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H ? */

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

class CStageCaptureScope;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Takes a photo of what the stage shows, on the renderer thread. Run() takes it in one call (the tests); CPhotoboothJob runs
 *  the same steps spread over frames and tasks: Begin(), RenderTile() for every tile of the plan of the shot, EndRendering(),
 *  while CPhotoboothShot processes what was rendered.
 *
 *  The scene is frozen for the photo (CStageCaptureScope), the capture target of the stage copies the main camera and renders the
 *  tiles of a CPhotoTilePlan inside frames of the window, without the grid, the axes, the bounds and the overlays. Every tile
 *  is rendered over black and over white and matted (CDifferenceMatte), or once over the background colour when the photo is
 *  opaque and no mask is wanted, then processed (CPhotoTileProcessor) and written into the picture over the background
 *  (CPhotoBackgroundCompositor); a background picture is read through the VFS and fitted before anything is rendered. A photo
 *  with alpha has straight alpha and, with dilateColour, the colour of the nearest covered pixel in its transparent pixels.
 *  The result has the coverage of the model of matted photos, its box, the pivot and the light rig; CPhotoOutputWriter writes
 *  the files of the shot.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothCapture
{
    public:

    /** 'window' draws the frames, NULL draws them with the Root of the backend alone; 'backend' is the one of the window and has to outlive this */
    CPhotoboothCapture( CIWorkbenchStage& stage, GUI::TWindowContextPtr window, CIWorkbenchStageBackend& backend );

    ~CPhotoboothCapture();

    /** Takes the photo; false with the reason in the result */
    bool Run( const CPhotoboothSettings& settings, CPhotoboothResult& result );

    /**
     *  Prepares the photo of the settings of the shot: checks them, plans the tiles, reads and fits a background picture, makes
     *  the picture and the capture target, freezes the scene (CStageCaptureScope) and copies the main camera. False with the
     *  reason in the result of the shot. For a shot with an animation it is called once, with the camera of all its frames; the
     *  tiles are then those of the shots of the frames (CPhotoboothShot::MakeFrameShot())
     */
    bool Begin( CPhotoboothShot& shot );

    /**
     *  Renders a tile of the plan, over black and over white for a matte (otherwise over the background colour, and 'overWhite'
     *  stays NULL), and reads it back. Draws frames of the window. False with the reason in the result of the shot
     */
    bool RenderTile( CPhotoboothShot& shot, UInt32 tileIndex, IMAGE::TPixelMapPtr& overBlack, IMAGE::TPixelMapPtr& overWhite );

    /** Gives the scene back; called when the last tile was read, or when the photo is given up */
    void EndRendering( void );

    /** Whether the scene is frozen for a photo: between Begin() and EndRendering() */
    bool IsRendering( void ) const;

    /**
     *  Writes a picture as PNG to a path of the VFS, atomically and without replacing a file that is there; false with the
     *  reason. The folder of the path has to exist in a writeable mount
     */
    static bool WritePng( const IMAGE::CPixelMap& picture, const CORE::CString& vfsPath, CORE::CString& problem );

    private:

    CPhotoboothCapture( const CPhotoboothCapture& src );
    CPhotoboothCapture& operator=( const CPhotoboothCapture& src );

    bool RenderPass( Float32 red, Float32 green, Float32 blue, IMAGE::TPixelMapPtr& pixels );

    private:

    CIWorkbenchStage& m_stage;
    GUI::TWindowContextPtr m_window;
    CIWorkbenchStageBackend& m_backend;
    CStageCaptureScope* m_scope;
    Float32 m_fullRight;                /**< the half extents of the frustum of the whole picture */
    Float32 m_fullTop;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHCAPTURE_H ? */
