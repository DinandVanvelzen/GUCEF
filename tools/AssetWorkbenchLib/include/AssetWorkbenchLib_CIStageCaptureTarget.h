/*
 *  AssetWorkbenchLib: the render target of the photos of a stage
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

#ifndef ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H
#define ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#include "AssetWorkbenchLib_CWorkbenchViewLayout.h"
#define ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHVIEWLAYOUT_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H
#include "AssetWorkbenchLib_CStageCameraState.h"
#define ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H ? */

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

/** The half float render target with a camera of its own that the photos of a stage are drawn in */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageCaptureTarget
{
    public:

    virtual ~CIStageCaptureTarget();

    /** Makes the target at least this size; false when it cannot be made */
    virtual bool Ensure( UInt32 width, UInt32 height ) = 0;

    virtual void Release( void ) = 0;

    virtual bool IsValid( void ) const = 0;

    /** Takes the pose, the field of view and the clip distances of the main camera of the stage, with the given projection */
    virtual void CopyMainCamera( CWorkbenchViewLayout::EProjection projection ) = 0;

    /** The pose and the lens that the target draws with, as CopyMainCamera() set them; the extents set by SetFrustumExtents() are not part of it */
    virtual void GetCameraState( CStageCameraState& camera ) const = 0;

    /** The kinds of objects the target draws, as the bits of EStageVisibilityKind (see CStageVisibilityMask) */
    virtual void SetVisibilityMask( UInt32 mask ) = 0;

    /** The part of the target that is drawn and read: its top left corner and this size; false (nothing changes) when that is larger than the target */
    virtual bool SetTileRect( UInt32 width, UInt32 height ) = 0;

    virtual void SetFrustumExtents( Float32 left, Float32 right, Float32 top, Float32 bottom ) = 0;

    /**
     *  The extents of the whole picture, for a tile that is a part of it: what is fitted to the view (the shadow maps) is fitted to
     *  the whole picture then, so that the tiles meet without a seam. Without it the extents of the tile count.
     *  CopyMainCamera() and ResetFrustumExtents() take it back
     */
    virtual void SetPictureExtents( Float32 left, Float32 right, Float32 top, Float32 bottom ) = 0;

    virtual void ResetFrustumExtents( void ) = 0;

    virtual void SetClearColour( Float32 red, Float32 green, Float32 blue ) = 0;

    /** Inside a frame */
    virtual bool Render( void ) = 0;

    /** The picture of the tile as RGBA Float32, the first row at the top */
    virtual bool Read( IMAGE::TPixelMapPtr& pixels ) = 0;

    protected:

    CIStageCaptureTarget( void );

    private:

    CIStageCaptureTarget( const CIStageCaptureTarget& src );
    CIStageCaptureTarget& operator=( const CIStageCaptureTarget& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGECAPTURETARGET_H ? */
