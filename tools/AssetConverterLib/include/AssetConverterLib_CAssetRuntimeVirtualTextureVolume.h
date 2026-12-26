/*
 *  AssetConverterLib: a volume that a runtime virtual texture covers (world height and surface of a terrain)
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

#ifndef ASSETCONVERTERLIB_CASSETRUNTIMEVIRTUALTEXTUREVOLUME_H
#define ASSETCONVERTERLIB_CASSETRUNTIMEVIRTUALTEXTUREVOLUME_H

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
 *  A box in the scene that a runtime virtual texture covers (an Unreal RuntimeVirtualTextureVolume): the world height of a
 *  terrain, the surface (base colour, normal, roughness) of what is drawn in the box, or both. The box is centred on 'node',
 *  follows its orientation and is 'size' long along the local x, y and z axis of the node in the local space of the node:
 *  the scale of the node and of its parents applies on top, so the world size along an axis is the size times the length of
 *  that axis of the world matrix of the node. The normalisation therefore scales the size with the units and swizzles it
 *  with the axes (ConvertSpace()), like the lengths of a terrain. A value type.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetRuntimeVirtualTextureVolume
{
    public:

    typedef GUCEF::vector< CAssetRuntimeVirtualTextureVolume > TRuntimeVirtualTextureVolumeVector;

    /** What the texture holds */
    enum EKind
    {
        KIND_WORLD_HEIGHT = 0,          /**< the heights of the terrain of 'terrainNode' over the box */
        KIND_SURFACE,                   /**< base colour, normal and roughness of what is drawn in the box, in a clipmap around the camera */
        KIND_WORLD_HEIGHT_AND_SURFACE
    };

    CORE::CString m_name;             /**< the name the volume is known by at run time; no spaces and no '=' (the cooked text is words) */
    Int32 m_node;                     /**< the node the box is centred on */
    Float32 m_size[ 3 ];              /**< full length along the local x, y, z axis of the node, in the local space of the node */
    EKind m_kind;
    Int32 m_terrainNode;              /**< the node that holds the terrain whose heights are the world height; -1: none */
    UInt32 m_levels;                  /**< levels of the surface clipmap; 0: the default of the runtime */
    UInt32 m_resolution;              /**< texels along a level of the surface clipmap; 0: the default of the runtime */
    Float32 m_firstLevelSide;         /**< width in scene units of the smallest level of the surface clipmap; 0: the runtime default (the box over 2^(levels-1)) */
    UInt32 m_mipCount;                /**< mipmaps of a level of the surface clipmap, 1 for the full size only; 0: the default of the runtime */
    bool m_isCompressed;              /**< whether the textures may be compressed, as far as the runtime and its render system do that; true by default */
    CORE::CDataNode m_extras;         /**< facts of the source that no field holds (material type, tile count, tile size, tile border, continuous update, ...) */

    CAssetRuntimeVirtualTextureVolume( void );

    bool HasWorldHeight( void ) const;
    bool HasSurface( void ) const;

    /** The name of a kind in the sidecar and the cooked text: "worldHeight", "surface" or "worldHeight+surface" */
    static CORE::CString GetKindName( EKind kind );

    bool Serialize( CORE::CDataNode& data ) const;

    /** Reads what Serialize() writes; a value that is not there is the default */
    bool Deserialize( const CORE::CDataNode& data );

    /** Multiplies the size and the first level side */
    void ScaleDistances( Float32 scale );

    /**
     *  Brings the size to the axes of another coordinate system: the lengths are those along the axes that 'p' (a column major
     *  3x3 matrix, as the normaliser has it) maps the local axes to, so an axis that is mirrored keeps its length. Then scales.
     */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETRUNTIMEVIRTUALTEXTUREVOLUME_H ? */
