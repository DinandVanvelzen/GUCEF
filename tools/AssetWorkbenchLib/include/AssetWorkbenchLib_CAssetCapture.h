/*
 *  AssetWorkbenchLib: renders assets from fixed views into contact sheets and thumbnails, with or without a window on the screen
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

#ifndef ASSETWORKBENCHLIB_CASSETCAPTURE_H
#define ASSETWORKBENCHLIB_CASSETCAPTURE_H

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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#include "AssetWorkbenchLib_CPhotoboothResult.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#include "AssetWorkbenchLib_CMeshInspector.h"
#define ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#endif /* ASSETWORKBENCHLIB_CMESHINSPECTOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

class CPhotoboothLimits;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The render path that the capture of the workbench (--capture) and its thumbnails share. It has a stage of its own, draws it
 *  inside a frame of a window of its stage backend (the window of the application, an offscreen one when there is no display) and reads the
 *  picture back; it needs no GUI and no window on the screen.
 *
 *  A contact sheet is the asset seen from four fixed views, in a grid of two by two tiles with a margin around and between them:
 *  front and side in the top row, top and three quarter below. A model is framed to fill its tile. Scenes and materials
 *  (on a sphere) are captured the same way; a texture is the picture itself, scaled to the sheet.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CAssetCapture
{
    public:

    enum ELayout
    {
        VIEWS_PER_SHEET = 4 ,
        SHEET_MARGIN = 4        /**< pixels around the tiles and between them */
    };

    /** What a contact sheet showed */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SSheetInfo
    {
        public:

        EAssetKind kind;
        bool hasBounds;                 /**< a 3D asset: boundsMin and boundsMax are its bounds */
        Float32 boundsMin[ 3 ];
        Float32 boundsMax[ 3 ];
        UInt32 meshCount;               /**< the meshes the statistics are of: 1 for a model, those of the entities of a scene */
        SMeshStatistics statistics;     /**< the sum over those meshes; zero without one */
        UInt32 pictureWidth;            /**< a texture or picture: its own size */
        UInt32 pictureHeight;

        SSheetInfo( void );
    };

    /**
     *  The window whose frames draw the stage, and the backend of that window (the backend of the cook target that the stage shows).
     *  A NULL window draws the frames with the Root of the backend alone (frame callbacks run, no window is drawn). The backend has
     *  to outlive the capture
     */
    CAssetCapture( GUI::TWindowContextPtr window, CIWorkbenchStageBackend& backend );

    ~CAssetCapture();

    /** Makes the stage with square tiles of this size */
    bool Initialize( UInt32 tileSize );

    /**
     *  Whether the picture of a model of a store is made from its current cooked output (CCookedOutputResolver) instead of the
     *  original through the Assimp codec; read at every capture. NULL (the start) or true prefers the cooked output
     */
    void SetPreferCookedFlag( const bool* preferCooked );

    void Shutdown( void );

    bool IsInitialized( void ) const;

    UInt32 GetTileSize( void ) const;

    CIWorkbenchStage& GetStage( void );

    /** The window whose frames draw, as given to the constructor; may be NULL */
    GUI::TWindowContextPtr GetWindow( void ) const;

    /** The backend as given to the constructor */
    CIWorkbenchStageBackend& GetBackend( void ) const;

    /** The width and height of the sheet for tiles of this size */
    static UInt32 GetSheetSize( UInt32 tileSize );

    /** The top left pixel of tile 0 to 3 (front, side, top, three quarter) on the sheet */
    static void GetTileOrigin( UInt32 tileSize, UInt32 tileIndex, UInt32& x, UInt32& y );

    /** The colour of the sheet between the tiles */
    static void GetSheetColour( UInt8& red, UInt8& green, UInt8& blue );

    /** Sets the alpha of every pixel of an 8 bit RGBA or BGRA picture to 255: a capture is a picture of the view, not a cut-out */
    static void MakeOpaque( IMAGE::TPixelMapPtr& pixels );

    /** Draws the stage in a frame and reads the picture back */
    bool RenderStage( IMAGE::TPixelMapPtr& pixels );

    /** The four views of the mesh of a resource group, on a sheet; 'fourViews' makes it the four view layout (see CaptureFourViewsOf()) */
    bool CaptureMeshSheet( const CORE::CString& groupName, const CORE::CString& meshName, IMAGE::TPixelMapPtr& sheet, bool fourViews = false );

    /** The four views of whatever is in the stage already (the model view and the framing are the caller's) */
    bool CaptureViewsOf( CModelView* model, COrbitController& controller, IMAGE::TPixelMapPtr& sheet );

    /**
     *  The four view layout of whatever is in the stage already: a perspective view (the three quarter view of the bounds) with the
     *  front, the side and the top view as orthographic views, in a grid of two by two on a sheet of the size of a contact sheet.
     *  It is one frame of one texture with four viewports, the sheet is the texture; the stage has its single view again after.
     */
    bool CaptureFourViewsOf( CModelView* model, COrbitController& controller, IMAGE::TPixelMapPtr& sheet );

    /** The contact sheet of an asset of the mounts: a model, scene, material or texture; false for other kinds. 'fourViews' draws the four view layout instead of the four fixed views of the contact sheet (not for textures). 'info' receives what the sheet showed */
    bool CaptureContactSheet( CAssetMounter& mounter, const CORE::CString& vfsPath, IMAGE::TPixelMapPtr& sheet, bool fourViews = false, SSheetInfo* info = GUCEF_NULL );

    /** One picture of an asset whose longest side is at most 'size': three quarter view of a model, scene or material, or the texture scaled */
    bool CaptureThumbnail( CAssetMounter& mounter, const CORE::CString& vfsPath, UInt32 size, IMAGE::TPixelMapPtr& pixels );

    /**
     *  A photo of an asset of the mounts, as the command line takes it: the model, scene, material or particle effect is loaded
     *  into the stage of the capture, the camera, the model transform, the projection and the light rig of the settings are
     *  applied, and CPhotoboothJob::Run() takes and writes the photo. False with the reason in the result
     */
    bool TakePhoto( CAssetMounter& mounter, const CORE::CString& vfsPath, const CPhotoboothSettings& settings, const CStageLightRig& rig,
                    const CPhotoboothLimits& limits, CPhotoboothResult& result );

    /** Writes a picture as PNG to a file of the disk; false with a logged reason */
    static bool WritePng( const IMAGE::TPixelMapPtr& pixels, const CORE::CString& path );

    static const UInt32 MaxSheetFileNameBytes = 200;    /**< file systems take 255 bytes, some of those that encrypt names fewer */

    /**
     *  The name of the sheet file of an asset: its path with the separators turned into '_', and ".png". A name of more
     *  than MaxSheetFileNameBytes bytes is a hash of the path followed by as much of its end as fits
     */
    static CORE::CString MakeSheetFileName( const CORE::CString& vfsPath );

    /**
     *  The resource group and the path in it that a model of the VFS is loaded from by the stage of a cook target: the cooked output
     *  of that target when 'preferCooked' and it is there and current, else the file itself. The output is a mesh, or with
     *  'acceptScene' the cooked scene of a model of several meshes (CAssetTypeResolver::IsCookedScene() tells), which a CSceneView
     *  loads. The material scripts next to a mesh are loaded first. 'cookTarget' empty is the default target of the cooked output
     *  resolver. False when the path is in no mount
     */
    static bool ResolveModelSource( CAssetMounter& mounter, CIWorkbenchStageBackend& backend, const CORE::CString& vfsPath, const CORE::CString& cookTarget,
                                    bool preferCooked, bool acceptScene, CORE::CString& meshGroup, CORE::CString& meshRelative );

    /**
     *  Loads into the view what ResolveModelSource() gave for the model of the VFS. A backend that imports no source formats shows a
     *  source built in memory by its cooker (CSourceModelReader). False with the reason
     */
    static bool LoadModelSource( CModelView& view, CIWorkbenchStageBackend& backend, const CORE::CString& vfsPath, const CORE::CString& meshGroup,
                                 const CORE::CString& meshRelative, CORE::CString& problem );

    private:

    CAssetCapture( const CAssetCapture& src );
    CAssetCapture& operator=( const CAssetCapture& src );

    bool CaptureTextureSheet( const CORE::CString& vfsPath, UInt32 size, bool square, IMAGE::TPixelMapPtr& pixels );
    /** A photo to take of what CaptureNonTexture() loads, instead of the sheet or the thumbnail */
    class SPhotoRequest
    {
        public:

        const CPhotoboothSettings* settings;
        const CStageLightRig* rig;
        const CPhotoboothLimits* limits;
        CPhotoboothResult* result;
    
        SPhotoRequest( void ) : settings( GUCEF_NULL ), rig( GUCEF_NULL ), limits( GUCEF_NULL ), result( GUCEF_NULL ) {}
    };

    bool CaptureNonTexture( CAssetMounter& mounter, const CORE::CString& vfsPath, EAssetKind kind, bool sheetNotThumbnail, UInt32 thumbnailSize, IMAGE::TPixelMapPtr& result, bool fourViews = false, const SPhotoRequest* photo = GUCEF_NULL );
    bool TakePhotoOfStage( const CORE::CString& vfsPath, CModelView* model, COrbitController& controller, const SPhotoRequest& photo );
    void CollectSceneInfo( SSheetInfo& info );

    private:

    GUI::TWindowContextPtr m_window;
    CIWorkbenchStageBackend& m_backend;
    CIWorkbenchStage* m_stage;      /**< made by the backend, given back to it */
    UInt32 m_tileSize;
    const bool* m_preferCooked;
    SSheetInfo* m_sheetInfo;        /**< what the running CaptureContactSheet() asked for, GUCEF_NULL otherwise */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CASSETCAPTURE_H ? */
