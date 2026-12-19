/*
 *  AssetWorkbenchLib: one photo as it goes from the renderer thread through the tasks to its files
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H
#include "AssetWorkbenchLib_CPhotoboothAnimation.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#include "AssetWorkbenchLib_CPhotoboothResult.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHRESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H
#include "AssetWorkbenchLib_CPhotoTilePlan.h"
#define ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H
#endif /* ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#include "AssetWorkbenchLib_CPhotoBackgroundCompositor.h"
#define ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H
#include "AssetWorkbenchLib_CPhotoboothControl.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHCONTROL_H ? */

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
 *  Everything of one photo that its steps work on: the settings and the model as asked for, the tile plan, the fitted background
 *  and the result with the picture as it grows. CPhotoboothCapture fills it on the renderer thread (Begin()); ProcessTile() of
 *  different tiles may run at the same time on any thread, each writes its own pixels of the picture; FinishPicture() and
 *  Write() follow once all tiles are processed, on one thread.
 *
 *  An animated photo is a shot with an 'animation' and without a picture of its own. Every frame of it is rendered as a shot made with
 *  MakeFrameShot(), whose picture goes into the animation, in the sizes that are kept, with the last of its tiles.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothShot
{
    public:

    CPhotoboothSettings settings;
    CORE::CString modelPath;                    /**< the VFS path of what is photographed, which names the files */
    CPhotoTilePlan plan;
    CPhotoBackgroundCompositor background;
    CPhotoboothResult result;
    UInt32 thumbnailSize;                       /**< the longest side of result.thumbnail; 0: no thumbnail */
    TPhotoboothAnimationPtr animation;          /**< the frames of an animated photo; NULL for a still */

    CPhotoboothShot( void );

    ~CPhotoboothShot();

    /** The shot of a frame of a direction of this animated photo, once CPhotoboothCapture::Begin() prepared this one; NULL for a still */
    CORE::CTSharedPtr< CPhotoboothShot, MT::CMutex > MakeFrameShot( UInt32 frame, UInt32 direction ) const;

    /**
     *  Mattes, filters and composes a rendered tile into the picture; 'overWhite' is NULL without a matte. 'glowPixels' gets
     *  the pixels of light without coverage of the tile. False with the reason
     */
    bool ProcessTile( UInt32 tileIndex, const IMAGE::CPixelMap& overBlack, const IMAGE::CPixelMap* overWhite, UInt32& glowPixels, CORE::CString& problem );

    /** Dilates the colour into the transparent pixels and finds the bounds: the result is a success afterwards, or has the reason */
    bool FinishPicture( void );

    /**
     *  FinishPicture() and the files of the shot (CPhotoOutputWriter). With a control the write is not started when the photo
     *  was cancelled, and each file that is written is counted. 'writeLock' (may be NULL) is held while the output folder is open
     */
    bool Finish( CPhotoboothControl* control, MT::CMutex* writeLock );

    private:

    CPhotoboothShot( const CPhotoboothShot& src );
    CPhotoboothShot& operator=( const CPhotoboothShot& src );

    void FindBounds( void );

    /** What FinishPicture() is for an animated photo: the picture of the result is its first frame */
    bool FinishAnimation( void );

    void MakeThumbnail( void );

    private:

    bool m_isFrame;                             /**< a frame of 'animation' */
    UInt32 m_frame;
    UInt32 m_direction;
    MT::CTAtomic< UInt32 > m_tilesComposed;     /**< of a frame: the task of the last tile hands the picture over */
};

typedef CORE::CTSharedPtr< CPhotoboothShot, MT::CMutex > TPhotoboothShotPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSHOT_H ? */
