/*
 *  AssetConverterLib: a decal projected onto the surfaces of a scene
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
#ifndef ASSETCONVERTERLIB_CASSETDECAL_H
#define ASSETCONVERTERLIB_CASSETDECAL_H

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
 *  A decal: a box that projects a material onto the surfaces inside it (an Unreal DecalComponent, a Unity
 *  DecalProjector). The decal sits on a node, which points along the forward axis of the scene like a light does: the
 *  box is projected along that axis, the texture u runs along the right axis and v along the up axis of the node.
 *  'size' and 'offset' are lengths along the right, up and forward axis of the node, so the normalisation only scales
 *  them. The decal material is a material of the scene (CAssetMaterial::DOMAIN_DECAL). A value type; Serialize()
 *  writes only the values that differ from the defaults of the constructor.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetDecal
{
    public:

    typedef GUCEF::vector< CAssetDecal > TDecalVector;

    /** The surface properties that the decal changes; the others of the receiver stay */
    enum EAffects
    {
        AFFECTS_BASECOLOUR = 1,
        AFFECTS_NORMAL     = 2,
        AFFECTS_ROUGHNESS  = 4,
        AFFECTS_METALLIC   = 8,
        AFFECTS_OCCLUSION  = 16,
        AFFECTS_EMISSIVE   = 32
    };

    /** Base colour, normal, roughness and metallic: what a translucent decal changes */
    static const UInt32 AffectsDefault = 15;

    CORE::CString name;
    Int32 material;                         /**< index into CAssetScene::materials; -1: none */
    Float32 size[ 3 ];                      /**< full size of the box along the right (u), up (v) and forward (projection depth) axis of the node, scene units */
    Float32 offset[ 3 ];                    /**< the centre of the box along the same axes, from the node (the Unity pivot), scene units */
    Float32 uvScale[ 2 ];
    Float32 uvOffset[ 2 ];                  /**< texture convention of glTF: v runs down */
    Int32 sortOrder;                        /**< a higher value is drawn later */
    Float32 opacity;
    Float32 fadeScreenSize;                 /**< the decal fades out below this fraction of the screen; 0: never */
    Float32 fadeStartDelay;                 /**< seconds after the scene starts */
    Float32 fadeDuration;                   /**< seconds; 0: no timed fade */
    Float32 drawDistance;                   /**< scene units; 0: no limit */
    Float32 fadeScale;                      /**< the fraction of the draw distance before the fade starts */
    Float32 startAngleFade;                 /**< degrees between the projection direction and the surface normal where the fade starts; 180: none */
    Float32 endAngleFade;                   /**< degrees where the decal is gone */
    UInt32 affects;                         /**< EAffects bits */
    bool affectsTransparency;
    UInt32 layerMask;

    CAssetDecal( void );

    /** Writes the values that differ from the defaults; the name and the material are always written */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a value that is not there is the default */
    bool Deserialize( const CORE::CDataNode& node );

    /** Multiplies the size, the offset and the draw distance */
    void ScaleDistances( Float32 scale );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETDECAL_H ? */
