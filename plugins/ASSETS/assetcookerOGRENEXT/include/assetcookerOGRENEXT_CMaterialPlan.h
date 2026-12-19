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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H
#include "assetcookerOGRENEXT_CMaterialGraphFacts.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALDETAILMAPS_H
#include "assetcookerOGRENEXT_CMaterialDetailMaps.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALDETAILMAPS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALDETAILMAPS_H ? */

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
 *  What the mesh cooker and the material writer have to agree on for a material: the kind of its datablock, and the UV set of
 *  the cooked mesh that each of its textures reads.
 *
 *  - The PBS of OgreNext has no texture transform on its main maps. The transforms (KHR_texture_transform: scale, rotation and
 *    offset) are applied to the texture coordinates of the mesh. A UV set whose textures share one transform is changed in
 *    place; for other transforms the mesh gets more sets, up to CAssetSubMesh::MaxUvSets. A transform without a set left is
 *    reported and its texture reads the set as it is.
 *  - The Unlit of OgreNext has a matrix per texture: its meshes keep their texture coordinates.
 *  - The Unlit has no skinning. An unlit material that a skinned submesh uses is a PBS datablock that only emits.
 *  - A material with a cooked graph is a PBS datablock without textures of its own: the graph reads the UV sets as they are.
 *  - Detail maps have an offset and scale in the PBS; their UV set is planned without a transform.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CMaterialPlan
{
    public:

    enum EDatablock
    {
        DATABLOCK_PBS = 0,          /**< a lit surface */
        DATABLOCK_PBS_EMISSIVE,     /**< an unlit surface on a skinned mesh: a PBS datablock that only emits */
        DATABLOCK_UNLIT
    };
    typedef enum EDatablock TDatablock;

    enum ETextureSlot
    {
        TEXTURESLOT_COLOUR = 0,     /**< the base colour; the emission for a decal that adds light */
        TEXTURESLOT_METALROUGHNESS,
        TEXTURESLOT_NORMAL,
        TEXTURESLOT_EMISSIVE,
        TEXTURESLOT_DETAIL_ALBEDO,
        TEXTURESLOT_DETAIL_NORMAL,
        TEXTURESLOT_DETAIL_MASK,
        TEXTURESLOT_OCCLUSION,      /**< the last to get a UV set of its own */
        TEXTURESLOT_COUNT
    };
    typedef enum ETextureSlot TTextureSlot;

    /** The plan of a submesh without material: a lit surface without textures */
    CMaterialPlan( void );

    /** The plan of a material of the scene; an index outside its materials gives the plan of a submesh without one */
    void Build( const ASSETCONVERTER::CAssetScene& scene, Int32 materialIndex, ASSETCONVERTER::CConversionReport& report );

    /** The plan of a material that is drawn with a graph */
    void Build( const CMaterialGraphFacts& graph );

    TDatablock GetDatablock( void ) const;

    /** Whether the graph of the material reads the colours of the vertices in its nodes */
    bool ReadsVertexColours( void ) const;

    /** Whether light falls on the surface, so its meshes need normals */
    bool IsLit( void ) const;

    /** The texture of the slot; not used (CAssetTextureReference::IsUsed()) when the datablock has none there */
    const ASSETCONVERTER::CAssetTextureReference& GetTexture( TTextureSlot slot ) const;

    /** The UV set of the cooked mesh that the texture of the slot reads */
    UInt32 GetUvSet( TTextureSlot slot ) const;

    const CMaterialDetailMaps& GetDetailMaps( void ) const;

    /** Whether the datablock has a normal map, so its meshes need tangents; 'uvSet' is the cooked UV set they follow then */
    bool NeedsTangents( UInt32& uvSet ) const;

    /** The number of UV sets the meshes of the material need at least */
    UInt32 GetNeededUvSets( void ) const;

    /**
     *  Gives the submesh the texture coordinates of the plan. A set the material reads and the submesh does not have becomes 0
     *  for every vertex: OgreNext refuses a mesh without it. False when there was such a set.
     */
    bool ApplyUvSets( ASSETCONVERTER::CAssetSubMesh& subMesh ) const;

    /** The transform of the texture coordinates of a reference, the identity when it has none: scale, then rotation, then offset */
    static MATH::TFloat32Matrix3D GetUvTransform( const ASSETCONVERTER::CAssetTextureReference& reference );

    static bool IsIdentity( const MATH::TFloat32Matrix3D& transform );

    /** Whether the reference is to a texture of the scene that is a picture (no cube map) and not missing */
    static bool IsPicture( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetTextureReference& reference );

    private:

    void PlanUvSets( UInt32 sourceSets, const CORE::CString& materialName, ASSETCONVERTER::CConversionReport& report );

    private:

    TDatablock m_datablock;
    ASSETCONVERTER::CAssetTextureReference m_textures[ TEXTURESLOT_COUNT ];
    UInt32 m_textureUvSets[ TEXTURESLOT_COUNT ];
    CMaterialDetailMaps m_detailMaps;
    bool m_hasGraph;
    CMaterialGraphFacts m_graph;
    GUCEF::vector< ASSETCONVERTER::CAssetTextureReference > m_uvSets;    /**< per UV set of the cooked mesh the set it comes from and its transform */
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H ? */
