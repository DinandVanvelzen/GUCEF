/*
 *  assetpluginUNREAL: Converts a RuntimeVirtualTextureVolume actor and its RuntimeVirtualTexture asset into a runtime virtual texture volume of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRUNTIMEVIRTUALTEXTURECONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRUNTIMEVIRTUALTEXTURECONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#include "assetpluginUNREAL_CUnrealLandscapeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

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
 *  An Unreal RuntimeVirtualTextureVolume is a box: the unit cube of the local space of its actor (corner at the origin of the
 *  actor, as URuntimeVirtualTextureComponent::SetTransformToBounds() places it), scaled by the actor, whose RuntimeVirtualTexture
 *  asset (the property VirtualTexture of the RuntimeVirtualTextureComponent) says what is stored in it. The scale of the actor
 *  is the size of the box (UNVERIFIED without the engine source: the unit cube at the corner, which SetTransformToBounds is
 *  remembered to produce).
 *
 *  The volume of the intermediate is a box centred on a node, so AddToScene() adds a child node "<actor>.rvt" of the actor node at
 *  the centre of the unit cube (0.5, 0.5, 0.5 in the local space of the actor, which carries the scale) and a volume of size 1
 *  along each local axis; the volume is named after the RuntimeVirtualTexture asset, which materials refer to.
 *
 *  Material types: WorldHeight is the world height of a terrain; BaseColor, BaseColor_Normal_Roughness, BaseColor_Normal_Specular
 *  and BaseColor_Normal_Specular_YCoCg (a storage encoding of the same channels) are the surface (the clipmap holds the base colour,
 *  the normal, the roughness and the metallic value). Refused by name: BaseColor_Normal_Specular_Mask_YCoCg (the clipmap has no mask
 *  channel), Displacement (the runtime has no displacement texture) and a type the converter does not know. The tile layout of
 *  the engine (TileCount, TileSize, TileBorderSize, bContinuousUpdate, bSinglePhysicalSpace, bPrivateSpace, bAdaptive, ...)
 *  is kept as extras of the volume and not mapped: the runtime texture is a camera centred clipmap with its own levels and
 *  resolution, which stay the defaults of the runtime, and the report says so with the effective size of the virtual texture. The
 *  effective tile layout is read as far as real assets verify it: the saved TileCount is log2 of the tile count (10 and 11 saved,
 *  1024 and 2048 in the asset registry tags of the engine), unsaved values are the defaults 256 tiles of 256 texels with a border
 *  of 4, and the size is tile count * tile size (65536, 262144 and 524288 in those tags). A saved TileSize or TileBorderSize has an
 *  encoding that no real asset shows (all of them keep the defaults): the layout is then not known and the report says so.
 *  The box of the volume is the unit cube at the origin of the actor: the actors of real levels sit at the corner of the landscape
 *  and are as long as its extent (the origin x and y equal the landscape origin, the scale equals (columns - 1) * spacing).
 *
 *  The terrain of a world height volume is the terrain of the landscape that lists the RuntimeVirtualTexture of the volume in its
 *  RuntimeVirtualTextures property (the landscape renders its height into it): AddToScene() leaves terrainNode -1 and
 *  LinkTerrains() sets it once the landscapes of the level are in the scene.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealRuntimeVirtualTextureConverter
{
    public:

    /** The settings of a RuntimeVirtualTexture asset as the package holds them */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SAsset
    {
        public:

        CORE::CString name;
        CORE::CString materialType;     /**< without the enum prefix; "BaseColor_Normal_Specular" when the asset saves none: the default of the engine (the asset registry tags of 15 assets that save no MaterialType all give BaseColor_Normal_Specular) */
        bool isMaterialTypeSaved;
        CORE::CDataNode settings;       /**< the other saved properties, as attributes */
        Int32 tileCount;                /**< tiles along the longest axis (the engine saves log2 of it: 10 is 1024); 256 when the asset saves none; 0: not known */
        Int32 tileSize;                 /**< texels of a tile along an axis; 256 when the asset saves none; 0: not known (a saved TileSize has an encoding no real asset shows) */
        Int32 tileBorderSize;           /**< border texels of a tile; 4 when the asset saves none; 0: not known */
        Int64 sizeTexels;               /**< texels along the longest axis of the virtual texture, tileCount * tileSize (what the asset registry of the engine lists as Size); 0: not known */

        SAsset( void );
    };

    /** Reads the asset that an object path names; false with the reason in 'problem' when it is not in the pack or holds no RuntimeVirtualTexture */
    static bool ReadAsset( const CUnrealObjectPathResolver& resolver, const CORE::CString& objectPath, SAsset& asset, CORE::CString& problem );

    /** The kind of volume a material type gives; false with the reason in 'refusal' for a type that cannot be converted */
    static bool MapMaterialType( const CORE::CString& materialType, ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::EKind& kind, CORE::CString& refusal );

    /**
     *  Adds the volume of the actor on 'actorNode' whose RuntimeVirtualTextureComponent has the saved properties 'component'.
     *  @return the index of the volume, -1 when the volume is refused (named in the report)
     */
    static Int32 AddToScene( const CUnrealObjectProperties& component, const CUnrealObjectPathResolver& resolver, UInt32 actorNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Sets the terrain node of every world height volume of the scene that has none, from the landscapes that list its virtual
     *  texture (the object path in the extras "virtualTexture"). A terrain whose volume range holds the volume is preferred over
     *  one of another placement of the level; when several terrains list the texture the first is linked and the others are named
     *  in a warning (a volume holds one terrain); a world height volume that no landscape lists is named in a warning and kept.
     *  @return the number of volumes that got a terrain
     */
    static UInt32 LinkTerrains( const CUnrealLandscapeConverter::TTerrainLinkVector& terrains, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    private:
    CUnrealRuntimeVirtualTextureConverter( void );            /**< only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRUNTIMEVIRTUALTEXTURECONVERTER_H ? */
