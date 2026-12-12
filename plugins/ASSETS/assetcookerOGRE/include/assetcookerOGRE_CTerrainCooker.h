/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CTERRAINCOOKER_H
#define GUCEF_ASSETCOOKER_OGRE_CTERRAINCOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTERRAIN_H
#include "AssetConverterLib_CAssetTerrain.h"
#define ASSETCONVERTERLIB_CASSETTERRAIN_H
#endif /* ASSETCONVERTERLIB_CASSETTERRAIN_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H
#include "assetcookerOGRE_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H
#include "assetcookerOGRE_CTextureCooker.h"
#define GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CTEXTURECOOKER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Cooks one terrain of the intermediate (lengths in metres, as the normaliser leaves them) into the files the runtime
 *  builds an Ogre terrain from (PLUGINGLUE::OGRE::CTerrainDefinition):
 *
 *    - <stem>.<terrain>.gupterrain: the definition;
 *    - a raw height file of the padded grid (16 bit little endian, row major): the grid is cut into square pages of
 *      pageQuads quads (a power of two of at most 512, see ComputePages()), the far edges repeat the last row and column;
 *    - per page and per layer after the first of the page a blend image (8 bit grey, pageQuads + 1 square);
 *    - per layer an albedo_specular and a normal_height texture (the layout of the Ogre terrain material: albedo in RGB
 *      and 1 - roughness in A; the normal in RGB and 1 in A, so no parallax).
 *
 *  The columns and rows of the terrain run along +X and +Z in the local space of its node after the normalisation. A
 *  terrain whose axes run the other way (a negative axis, or the columns along Z) is read mirrored or transposed into
 *  that layout; a mirrored terrain lies on the negative side of its node origin, which GetOffset() gives.
 *
 *  A page uses the layers that have weight in it, in the order of the terrain, at most the cook setting terrainMaxLayers
 *  (CAssetCook): the layers with the smallest weight are left out then, which is reported. The weights are converted
 *  to the sequential blend of Ogre (ConvertWeights()). Approximations are reported and kept in the definition: height
 *  blend layers are blended by weight, the holes are not cut, a layer rotation and an unequal repeat along the rows are
 *  not applied.
 *
 *  The grass types of a layer (extras "grassTypes") that name a grass type of the foliage definition are linked by that
 *  name.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CTerrainCooker
{
    public:

    /** Receives a cooked file: the resource name, its bytes and the resource names of the files it references. False when it cannot be written */
    typedef bool ( *TFileCallback )( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references );

    /** Reports a file that is on disk already (a texture, a blend image): the resource name and the resource names it references */
    typedef void ( *TReferenceCallback )( void* context, const CORE::CString& name, const CORE::CString::StringVector& references );

    static const UInt32 DefaultMaxLayers = 5;
    static const UInt32 MaxPageQuads = 512;

    CTerrainCooker( COutputNames& names                         ,
                    CTextureCooker& textures                    ,
                    const CORE::CString& resourcePath           ,
                    ASSETCONVERTER::CConversionReport& report   );

    /** The most layers one page uses (the cook setting terrainMaxLayers); at least 1 */
    void SetMaxLayers( UInt32 maxLayers );

    /**
     *  Cooks the terrain. 'foliageFile' is the resource name of the foliage definition of the asset (empty for none) and
     *  'grassTypes' its grass types, which the layers link to. The resource name of the definition is in 'definitionName' and
     *  the files it was written with in 'files'. False, reported, when the terrain cannot be cooked
     */
    bool Cook( const ASSETCONVERTER::CAssetTerrain& terrain                                 ,
               const ASSETCONVERTER::CAssetScene& scene                                     ,
               const CORE::CString& foliageFile                                             ,
               const ASSETCONVERTER::CAssetGrassType::TGrassTypeVector& grassTypes          ,
               CORE::CString& definitionName                                                ,
               CORE::CString::StringVector& files                                           ,
               TFileCallback addFile                                                        ,
               TReferenceCallback addReference                                              ,
               void* context                                                                );

    /** The offset of the origin of the cooked grid from the origin of the node (x, z): not 0 for a terrain read mirrored; of the last Cook() */
    const Float32* GetOffset( void ) const;

    /**
     *  The page layout of a grid of 'columns' by 'rows' vertices: 'quads' is the number of quads of a page, a power of two of
     *  2 to MaxPageQuads that covers the longest side up to that maximum, and the grid is 'pagesX' by 'pagesZ' pages
     */
    static void ComputePages( UInt32 columns, UInt32 rows, UInt32& quads, UInt32& pagesX, UInt32& pagesZ );

    /**
     *  The blend values of the layers of a page at one vertex from the weights (0..255) of its 'count' layers, the first
     *  being the base. 'alpha' holds per layer 1 when its weight is its own alpha, else 0. 'blend' receives count - 1 values for the layers
     *  after the first. The weights of the other layers are normalised (all zero: the base shows) and converted from the top:
     *  blend[ k ] = weight[ k ] / ( total - weights above k )
     */
    static void ConvertWeights( const UInt8* weights, const UInt8* alpha, UInt32 count, UInt8* blend );

    /**
     *  Chooses the layers of a page from the weight sum of every layer of the terrain: the layers with a sum above zero, and when
     *  there are more than 'maxLayers' of them without the layers with the smallest sums. 'kept' and 'dropped' hold layer indices in
     *  ascending order; 'kept' is never empty when 'sums' is not (the first layer when none has weight)
     */
    static void SelectLayers( const GUCEF::vector< Float64 >& sums, UInt32 maxLayers, GUCEF::vector< UInt32 >& kept, GUCEF::vector< UInt32 >& dropped );

    private:

    struct SGrid;
    struct SLayerTextures;

    bool MakeFlatTextures( const ASSETCONVERTER::CAssetMaterial* material, SLayerTextures& textures );

    bool CookLayerTextures( const ASSETCONVERTER::CAssetTerrainLayer& layer, const ASSETCONVERTER::CAssetScene& scene, SLayerTextures& textures );

    CORE::CString WriteFlatTexture( const CORE::CString& stem, UInt8 r, UInt8 g, UInt8 b, UInt8 a );

    static bool LoadWeights( const ASSETCONVERTER::CAssetTerrainLayer& layer, UInt32 columns, UInt32 rows, GUCEF::vector< UInt8 >& weights );

    CTerrainCooker( const CTerrainCooker& src );              /**< not implemented */
    CTerrainCooker& operator=( const CTerrainCooker& src );   /**< not implemented */

    private:

    COutputNames& m_names;
    CTextureCooker& m_textures;
    CORE::CString m_resourcePath;
    ASSETCONVERTER::CConversionReport& m_report;
    UInt32 m_maxLayers;
    Float32 m_offset[ 2 ];
    CORE::CString::StringSet m_reported;        /**< the resource names of the textures reported already */
    TReferenceCallback m_addReference;
    void* m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CTERRAINCOOKER_H ? */
