/*
 *  pluginglueOGRE: The 2D texture arrays of the layer pictures of a terrain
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreTexture.h"

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the 2D texture arrays that hold the layer pictures of a terrain, one slice per layer, so the number of layers a
 *  terrain pass samples does not depend on the number of texture units. Every slice is an RGBA picture of 8 bits per
 *  channel of the same size with its full chain of mipmaps (made on the CPU per slice, so a slice never bleeds into
 *  another): the size is the requested size, or else the largest side of the pictures rounded up to a power of two; each
 *  picture is resampled (bilinear) to it. A slice without a picture, or whose picture cannot be read or is compressed, is
 *  filled with a fill colour. An array is made once per list of pictures, size and fill colour and is kept by the Ogre
 *  texture manager (in the resource group of the pictures) under a name made from them, so the pages of one terrain
 *  share it; pictures that were compressed as slices beforehand are taken without a change, see GetCompressed(). A picture that changes later is not read again while the array exists.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGupTerrainLayerArrays
{
    public:

    typedef GUCEF::vector< Ogre::String > TStringVector;

    /** Whether the render system samples 2D texture arrays (RSC_TEXTURE_2D_ARRAY): GL3+, GLES 3, WebGL 2, D3D11, Vulkan, Metal */
    static bool IsSupported( void );

    /** Whether one of 'names' is not empty */
    static bool HasAny( const TStringVector& names );

    /** The smallest power of two of at least 'value' (1 for 0) */
    static UInt32 RoundUpToPowerOfTwo( UInt32 value );

    /** The number of mipmap levels of a square of 'size' texels: down to 1 texel */
    static UInt32 GetLevelCount( UInt32 size );

    /**
     *  The texture array of the pictures 'names' (resources of 'group'): slice i holds names[ i ], at 'size' texels along
     *  both sides, or for 0 the largest side of the pictures rounded up to a power of two; 'fill' (RGBA, 0..255) is the
     *  texel of a slice without a usable picture. Empty when the render system has no texture arrays or 'names' is empty
     */
    static Ogre::TexturePtr Get( const TStringVector& names, const Ogre::String& group, UInt32 size, const UInt8 fill[ 4 ] );

    /**
     *  The texture array of block compressed pictures: slice i holds names[ i ], its blocks and mipmaps are copied as they are.
     *  Empty, for Get() to serve, when a name is empty or not there, when the render system does not have the format, or when the
     *  pictures are not alike in format, size and number of mipmaps
     */
    static Ogre::TexturePtr GetCompressed( const TStringVector& names, const Ogre::String& group );

    private:

    CGupTerrainLayerArrays( void );                                             /**< not implemented: statics only */
    CGupTerrainLayerArrays( const CGupTerrainLayerArrays& src );                /**< not implemented */
    CGupTerrainLayerArrays& operator=( const CGupTerrainLayerArrays& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINLAYERARRAYS_H ? */
