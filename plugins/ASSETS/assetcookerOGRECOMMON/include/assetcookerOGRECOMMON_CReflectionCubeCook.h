/*
 *  assetcookerOGRECOMMON: Makes the cube texture of a baked reflection probe: the faces of a picture with floating point channels,
 *  in the frame of the scene, prefiltered for specular image based lighting, as a DDS cube of half floats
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_IMAGE_CCUBEMAPPREFILTER_H
#include "gucefIMAGE_CCubemapPrefilter.h"
#define GUCEF_IMAGE_CCUBEMAPPREFILTER_H
#endif /* GUCEF_IMAGE_CCUBEMAPPREFILTER_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The cube of a baked reflection probe as the runtime reads it: a DDS cube map of half floats (R16G16B16A16_FLOAT) with
 *  the mip chain of the specular prefilter of a convention (IMAGE::CCubemapPrefilter), the faces +X, -X, +Y, -Y, +Z, -Z
 *  of the Direct3D cube layout (the face directions are those of IMAGE::CCubemapPrefilter::GetTexelDirection()) in the
 *  frame of the scene.
 *
 *  The source is a picture with floating point channels (EXR, HDR) that holds the six faces of the cube in the same
 *  layout and order, side by side (width = 6 * height) or one above the other (height = 6 * width), each face with its
 *  top row up. That is the layout of the baked reflection probes of Unity (ReflectionProbe-<n>.exr): checked against
 *  real files, in which the seams between the faces continue the picture in exactly the Direct3D layout, in the axes
 *  of Unity. The faces are resampled by direction into the frame of the scene with the basis (a signed permutation
 *  of the axes: every texel of a scene face is a texel of a source face, no filtering); a basis that is not a signed
 *  permutation, and any other layout (a 2:1 picture in a lat-long mapping, a cross), is refused by name because
 *  converting it would resample the picture. The source holds the unfiltered radiance: mip 0 is that picture, the other
 *  mips are made with the convention of the probe.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CReflectionCubeCook
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;

    enum ELayout
    {
        LAYOUT_UNKNOWN = 0      ,   /**< the size of the picture is no strip of six faces */
        LAYOUT_STRIP_HORIZONTAL ,   /**< width = 6 * height: the faces from left to right */
        LAYOUT_STRIP_VERTICAL       /**< height = 6 * width: the faces from top to bottom */
    };

    /** The layout of a picture of this size and the size of its faces (0 for LAYOUT_UNKNOWN) */
    static ELayout GetLayout( UInt32 width, UInt32 height, UInt32& faceSize );

    /** Cuts the six faces (size x size texels of 4 floats) out of the picture (4 floats per texel, rows top to bottom); false for a layout that is not a strip or a picture of another size */
    static bool ExtractFaces( const TFloatVector& rgba, UInt32 width, UInt32 height, ELayout layout, TFloatVector faces[ 6 ] );

    /** Whether the row major 3x3 matrix has exactly one 1 or -1 in every row and column and zeros elsewhere */
    static bool IsSignedPermutation( const Float32 basis[ 9 ] );

    /**
     *  The faces of a cube in the source frame as the faces of the same cube in the scene frame: 'basis' is the row major
     *  3x3 matrix that maps a direction of the source frame to the scene frame (a signed permutation). False for another matrix.
     */
    static bool Reorient( const TFloatVector sourceFaces[ 6 ], UInt32 size, const Float32 basis[ 9 ], TFloatVector sceneFaces[ 6 ] );

    /** The prefilter convention of the convention name of the intermediate: "unreal", "unity" or "filament" */
    static bool GetConvention( const CORE::CString& name, IMAGE::CCubemapPrefilter::TConvention& convention );

    /**
     *  Writes the levels as a DDS cube of half floats, or of R11G11B10 floats where the profile asks for them and the cube has
     *  neither alpha nor values below 0: values beyond the range of the format are limited to it (counted in 'limited'), not a
     *  number becomes 0.
     */
    static bool WriteDds( const IMAGE::CCubemapPrefilter::TLevelVector& levels, const ASSETCONVERTER::CCookProfile& profile, CORE::CDynamicBuffer& bytes, UInt32& limited, CORE::CString& problem );

    /**
     *  Reads the picture at the VFS path, brings its faces to the scene frame, prefilters them with 'convention' and writes
     *  the DDS cube into 'bytes'. 'size' is the size of the faces, 'mipCount' the number of mips. False with the reason in
     *  'problem' for a file that cannot be read, a layout that is refused or a basis that is no signed permutation.
     */
    static bool Cook( const CORE::CString& vfsPath, const Float32 basis[ 9 ], IMAGE::CCubemapPrefilter::TConvention convention,
                      const ASSETCONVERTER::CCookProfile& profile, CORE::CDynamicBuffer& bytes, UInt32& size, UInt32& mipCount, UInt32& limited, CORE::CString& problem );

    private:

    CReflectionCubeCook( void );
    ~CReflectionCubeCook();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CREFLECTIONCUBECOOK_H ? */
