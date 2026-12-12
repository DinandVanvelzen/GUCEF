/*
 *  AssetConverterLib: a subsurface scattering profile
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

#ifndef ASSETCONVERTERLIB_CASSETSUBSURFACEPROFILE_H
#define ASSETCONVERTERLIB_CASSETSUBSURFACEPROFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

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
 *  How light scatters below a surface (skin, wax, leaves): the parameters of a Burley normalized diffusion profile in
 *  metres, with what the sources add (a tint, the lobes of the specular, the transmission of thin objects). A profile
 *  of Unreal (SubsurfaceProfile) and one of the HDRP (Diffusion Profile) both become this. A value type; the cooked
 *  ".gupsss" file is the object that Serialize() writes with the members "format": "gupsss" and "version": 1.
 *
 *  - surfaceAlbedo: the albedo the profile is fitted for; 1 where the albedo comes from the material (HDRP);
 *  - meanFreePath: the distance in metres a photon travels before it scatters, per colour channel;
 *  - tint, transmissionTint: colour factors of the scattered and the transmitted light;
 *  - thicknessRemap: the thickness range in metres that the thickness of the material maps onto (minimum, maximum);
 *  - ior, roughness0, roughness1, lobeMix: the dual specular lobes (the second lobe is mixed in with lobeMix) and the index of refraction;
 *  - extinctionScale, normalScale, scatteringDistribution, boundaryColorBleed: the controls of the engine of the source;
 *  - transmissionMode: "regular" (the thickness from the scattering) or "thin" (a thin object, the thickness from the material).
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetSubsurfaceProfile
{
    public:

    typedef GUCEF::vector< CAssetSubsurfaceProfile > TSubsurfaceProfileVector;

    CORE::CString name;
    CORE::CString source;                   /**< "unreal", "hdrp" or empty */
    CORE::CString model;                    /**< "burley" */
    Float32 surfaceAlbedo[ 3 ];
    Float32 meanFreePath[ 3 ];              /**< metres */
    Float32 tint[ 3 ];
    Float32 transmissionTint[ 3 ];
    Float32 thicknessRemap[ 2 ];            /**< metres */
    Float32 ior;
    Float32 roughness0;
    Float32 roughness1;
    Float32 lobeMix;
    Float32 extinctionScale;
    Float32 normalScale;
    Float32 scatteringDistribution;
    Float32 boundaryColorBleed[ 3 ];
    CORE::CString transmissionMode;         /**< "regular" or "thin" */

    CAssetSubsurfaceProfile( void );

    /** Whether the values make a profile: a known model and transmission mode, a mean free path and a thickness range that are not negative */
    bool IsValid( CORE::CString& problem ) const;

    /** Writes every member, so a reader needs no defaults */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a member that is not there is the default */
    bool Deserialize( const CORE::CDataNode& node );

    /** Whether the two describe the same scattering: every value, the names and the sources are not compared */
    bool HasSameValues( const CAssetSubsurfaceProfile& other ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETSUBSURFACEPROFILE_H ? */
