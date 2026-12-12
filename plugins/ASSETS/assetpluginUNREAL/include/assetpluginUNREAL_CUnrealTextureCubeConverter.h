/*
 *  assetpluginUNREAL: Puts a TextureCube into the scene as a cube texture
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts a TextureCube export into the six face images of a cube texture of the scene (ASSETCONVERTER::TEXTURESHAPE_CUBE), written as
 *  PNG files to the intermediate folder, named '<texture>_<face>.png' with the face names of CAssetTexture::GetFaceName().
 *
 *  Sources:
 *   - six slices of equal square size (raw, TSCF_None): the engine's face table of the texture compressor (TransformSideToWorldSpace: the
 *     faces of Direct3D with the Y and Z axes of Unreal swapped) maps every texel of a face to a direction of the Unreal world; the faces
 *     of the result are sampled by direction, so the result shows what a viewer in the Unreal world sees: the face 'forward' is the
 *     source face that looks along +X, 'right' the one along +Y, 'up' the one along +Z. The face size is the size of the source.
 *   - one slice (a long-lat panorama, raw or a PNG or JPEG file): u = atan2( y, x ) / 2 pi + 0.5 and v = acos( z ) / pi of the Unreal
 *     direction, bilinear, wrapping horizontally. The face size is the next power of two of a quarter of the width, as the engine
 *     chooses it for a long-lat source.
 *
 *  Pixel formats are those of CUnrealTextureConverter::DecodeRawPixels; 16 bit and floating point sources are reduced to 8 bits per
 *  channel and the report says so. The faces have three channels when the source has no alpha, else four.
 *
 *  Not done: the mips of the source (only mip 0 is used), the delta form (TSCF_UEDELTA) and other slice counts than 1 and 6, which
 *  are reported as skipped with the reason.
 *
 *  Direction helpers are public for the tests: the Unreal world is +X forward, +Y right, +Z up.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealTextureCubeConverter
{
    public:

    /** The direction of the Unreal world a texel of a face of the result looks at: face 0..5 as CAssetTexture::GetFaceName(), u and v in -1..1 (v down) */
    static void FaceDirection( UInt32 face, Float32 u, Float32 v, Float32 ( &direction )[ 3 ] );

    /** The face (0..5 of the engine order: +X, -X, +Y, -Y, +Z, -Z of the engine's cube space) and the position in -1..1 (v down) of a direction of the Unreal world in the source cube */
    static UInt32 SourceFaceOfDirection( const Float32 ( &direction )[ 3 ], Float32& u, Float32& v );

    /** Converts the TextureCube export and adds the cube texture to the scene; the index of the texture is -1 and false the result when nothing was added */
    static bool AddToScene( CUnrealPackage& package, UInt32 exportIndex, CIUnrealOodleProvider* provider, const CORE::CString& folder, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, Int32& textureIndex );

    private:
    CUnrealTextureCubeConverter( void );    /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECUBECONVERTER_H ? */
