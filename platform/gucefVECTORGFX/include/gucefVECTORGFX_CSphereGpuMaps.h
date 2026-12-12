/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CSPHEREGPUMAPS_H
#define GUCEF_VECTORGFX_CSPHEREGPUMAPS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The channels of a CSphereMap packed for a GPU (CSphereShader::PackGpuMaps()): cube textures of RGBA with 8 bits per channel, the
 *  channels the shading of the recipe reads, the elevation (and the overlay) over two channels for 16 bits. Each texture holds its
 *  levels of detail one after the other ( 6 faces each, +X, -X, +Y, -Y, +Z, -Z, the GL order, rows from t = 0), down to 1 texel,
 *  averaged from the values themselves, not from the bytes.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSphereGpuMaps
{
    public:

    typedef GUCEF::vector< IMAGE::TPixelMapPtr > TPixelMapVector;
    typedef GUCEF::vector< TPixelMapVector > TTextureVector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;

    CSphereGpuMaps( void );

    /** The side of a face of the largest level in texels */
    void SetFaceSize( UInt32 faceSize );

    UInt32 GetFaceSize( void ) const;

    /** The levels of detail of each texture */
    void SetLevelCount( UInt32 levelCount );

    UInt32 GetLevelCount( void ) const;

    /** Per texture its faces of all levels */
    void SetTextures( const TTextureVector& textures );

    const TTextureVector& GetTextures( void ) const;

    TTextureVector& GetTextures( void );

    /** Per channel of the shader: the value of 0 and the span to 1 */
    void SetRanges( const TFloat32Vector& ranges );

    const TFloat32Vector& GetRanges( void ) const;

    TFloat32Vector& GetRanges( void );

    private:

    UInt32 m_faceSize;
    UInt32 m_levelCount;
    TTextureVector m_textures;
    TFloat32Vector m_ranges;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHEREGPUMAPS_H ? */
