/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALDETAILMAPS_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALDETAILMAPS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETMATERIAL_H
#include "AssetConverterLib_CAssetMaterial.h"
#define ASSETCONVERTERLIB_CASSETMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H
#include "AssetConverterLib_CAssetTextureReference.h"
#define ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The detail maps of a material: a second base colour and normal map that repeat over the surface, and a mask that weighs them
 *  (the extension GUCEF_materials_detail of the intermediate)
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CMaterialDetailMaps
{
    public:

    CMaterialDetailMaps( void );

    /** Reads the detail maps of the material; false, and no maps, when it has none */
    bool Read( const ASSETCONVERTER::CAssetMaterial& material );

    /** The base colour detail; without transform, the tiling and offset of both maps are GetTiling() and GetOffset() */
    const ASSETCONVERTER::CAssetTextureReference& GetAlbedo( void ) const;

    const ASSETCONVERTER::CAssetTextureReference& GetNormal( void ) const;

    /** The weight of both maps, in the alpha channel */
    const ASSETCONVERTER::CAssetTextureReference& GetMask( void ) const;

    /** Two values each */
    const Float32* GetTiling( void ) const;
    const Float32* GetOffset( void ) const;

    Float32 GetAlbedoScale( void ) const;

    Float32 GetNormalScale( void ) const;

    private:

    ASSETCONVERTER::CAssetTextureReference m_albedo;
    ASSETCONVERTER::CAssetTextureReference m_normal;
    ASSETCONVERTER::CAssetTextureReference m_mask;
    Float32 m_tiling[ 2 ];
    Float32 m_offset[ 2 ];
    Float32 m_albedoScale;
    Float32 m_normalScale;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALDETAILMAPS_H ? */
