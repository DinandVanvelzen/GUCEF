/*
 *  AssetWorkbenchLib: the render tiles of a photo and their off-centre projections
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

#ifndef ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H
#define ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  Cuts a photo of W x H output pixels, rendered at supersample factor s, into render tiles of at most T x T render pixels.
 *
 *  The output is cut into tiles of Tout = floor( T / s ) - 2g output pixels per side (g is the guard band, the last row and
 *  column smaller); a picture whose sides both fit in floor( T / s ) is one tile without guard. The render rectangle of a tile
 *  is its output rectangle grown by g on every side that is interior to the picture, times s: it starts on a multiple of s, so
 *  the downsampling kernel has the phase of a single render, and every output pixel of the tile is computed from render pixels
 *  inside the rectangle (the guard covers the support of the kernel). Each tile is rendered with the part of the full frustum
 *  that its render rectangle covers (GetTileExtents()).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoTilePlan
{
    public:

    static const UInt32 DefaultGuard = 4;   /**< output pixels: the Kaiser and Lanczos3 kernels reach 3 output pixels when downscaling */

    class ASSETWORKBENCHLIB_PUBLIC_CPP STile
    {
        public:

        UInt32 outputLeft, outputTop, outputRight, outputBottom;    /**< [left, right) x [top, bottom) in output pixels */
        UInt32 renderLeft, renderTop, renderRight, renderBottom;    /**< [left, right) x [top, bottom) in render pixels */
        UInt32 cropLeft, cropTop;                                   /**< output pixels of guard band at the left and the top of the processed render rectangle */

        STile( void );

        UInt32 GetOutputWidth( void ) const;
        UInt32 GetOutputHeight( void ) const;
        UInt32 GetRenderWidth( void ) const;
        UInt32 GetRenderHeight( void ) const;
    };

    CPhotoTilePlan( void );

    /**
     *  Plans the tiles; false with the reason when the sizes do not allow it: a side of 0, a supersample factor of 0, or a render
     *  tile too small for the guard band at this factor (Tout below 1)
     */
    bool Plan( UInt32 width, UInt32 height, UInt32 supersample, UInt32 renderTile, UInt32 guard, CORE::CString& reason );

    bool Plan( UInt32 width, UInt32 height, UInt32 supersample, UInt32 renderTile, CORE::CString& reason );

    UInt32 GetTileCount( void ) const;

    const STile& GetTile( UInt32 index ) const;

    UInt32 GetWidth( void ) const;
    UInt32 GetHeight( void ) const;
    UInt32 GetSupersample( void ) const;
    UInt32 GetRenderTile( void ) const;
    UInt32 GetGuard( void ) const;

    /** The largest render rectangle of the tiles: the size the capture texture needs */
    void GetLargestRenderSize( UInt32& width, UInt32& height ) const;

    /**
     *  The half extents of the full frustum at the near plane for the picture: perspective top = near * tan( fovY / 2 ),
     *  orthographic top = orthoHeight / 2, and right = top * W / H in both
     */
    void GetFullExtents( bool orthographic, Float32 fieldOfViewYDegrees, Float32 nearDistance, Float32 orthoHeight, Float32& right, Float32& top ) const;

    /** The frustum extents of a tile, for Ogre::Frustum::setFrustumExtents(), from the half extents of the full frustum */
    void GetTileExtents( const STile& tile, Float32 fullRight, Float32 fullTop, Float32& left, Float32& right, Float32& top, Float32& bottom ) const;

    private:

    typedef GUCEF::vector< STile > TTileVector;

    UInt32 m_width;
    UInt32 m_height;
    UInt32 m_supersample;
    UInt32 m_renderTile;
    UInt32 m_guard;
    TTileVector m_tiles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H ? */
