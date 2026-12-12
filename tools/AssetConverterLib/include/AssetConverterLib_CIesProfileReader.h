/*
 *  AssetConverterLib: the reader of light profiles (IES files, Unreal light profile textures)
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

#ifndef ASSETCONVERTERLIB_CIESPROFILEREADER_H
#define ASSETCONVERTERLIB_CIESPROFILEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H
#include "AssetConverterLib_CAssetLightProfile.h"
#define ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H
#endif /* ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the sources of light distributions into a CAssetLightProfile.
 *
 *  Read() takes the text of an IES photometric file (ANSI/IES LM-63 of 1986, 1991, 1995 and 2002: the keyword lines and
 *  the lines before TILT are skipped, TILT=NONE, TILT=INCLUDE (the tilt table is read and skipped: it applies to lamp
 *  orientations the profile does not describe) and TILT=<file> are accepted, then the numbers of the photometric data
 *  separated by blanks, commas or line ends). The intensities are multiplied by the candela multiplier, the ballast factor
 *  and the ballast-lamp photometric factor; the profile gets the largest one as 'maxCandela', the intensities relative
 *  to it, 'lumens' as lamp count times lumens per lamp (0 for the absolute photometry of -1 lumens) and the product of
 *  the factors as 'multiplier'.
 *
 *  Photometric type C (1) is taken as it is: the vertical angle from 0 at the nadir (the forward axis of the light),
 *  the horizontal angles about it. Files that describe a quadrant (horizontal angles 0 .. 90), a half (0 .. 180) or the
 *  half from 90 to 270 are mirrored to the full circle, one angle at a time; one horizontal angle is a symmetric
 *  profile. Types B (2) and A (3) are resampled to type C at 1 degree vertical and 5 degrees horizontal steps. With the
 *  forward axis z, the type C direction of the vertical angle g and the horizontal angle c is ( sin g cos c, sin g sin c, cos g );
 *  type B is read with the horizontal angle about the y axis (atan2( x, z )) and the vertical angle as the elevation towards +y
 *  (asin( y )), type A with the horizontal angle about the x axis (atan2( y, z )) and the vertical angle as the elevation
 *  towards +x. A source that has no negative angles is mirrored about zero. Directions outside the measured angles get 0.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CIesProfileReader
{
    public:

    /** Reads the text of a file; false with the reason in 'problem' for data that is not LM-63 photometry */
    static bool Read( const CORE::CString& text, CAssetLightProfile& profile, CORE::CString& problem );

    /** Reads the bytes of a file (text, 'size' bytes) */
    static bool Read( const void* data, UInt32 size, CAssetLightProfile& profile, CORE::CString& problem );

    /**
     *  Makes the profile of an Unreal light profile texture from one value per texel (row major, 'width' by 'height', for
     *  instance the red channel of the half float texture). A texture one texel high is a vertical profile: texel i is
     *  the vertical angle 180 * ( 1 - ( i + 0.5 ) / width ). A taller texture has the vertical angle along x as well and the horizontal
     *  angle 360 * ( j + 0.5 ) / height along y. The values are made relative to the largest one; 'maxCandela' is that
     *  value times 'textureMultiplier', 'lumens' is 'brightness' and 'multiplier' is 'textureMultiplier'.
     */
    static bool FromTexture( const Float32* values, UInt32 width, UInt32 height, Float32 brightness, Float32 textureMultiplier,
                             CAssetLightProfile& profile, CORE::CString& problem );

    private:

    CIesProfileReader( void );
    ~CIesProfileReader();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CIESPROFILEREADER_H ? */
