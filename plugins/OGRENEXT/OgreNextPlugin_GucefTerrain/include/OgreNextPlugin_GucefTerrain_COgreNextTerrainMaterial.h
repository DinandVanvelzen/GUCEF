/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMATERIAL_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMATERIAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#include "OgreNextPlugin_GucefTerrain_CTerrainHeightField.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLAYER_H
#include "OgreNextPlugin_GucefTerrain_CTerrainLayer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLAYER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLAYER_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainGraphs.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINGRAPHS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H
#include "pluginglueOGRENEXT_COgreNextSurfaceMaterial.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#include "OgreNextPlugin_GucefTerrain_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The material of a terrain: a datablock of the PBS of GUCEF whose vertices take their height from a picture and whose surface is the layers of the
 *  ground (GucefTerrain_piece_all.any of pluginglueOGRENEXT). All lights, shadows, decals, fog and occlusion of the other materials work on it.
 *
 *  Changes of values are in the picture of the next frame. Changes of textures, of the number of layers and of what is on need Apply().
 *
 *  Release(), or the destructor, comes before the datablock, the textures or the HLMS go.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_EXPORT_CPP COgreNextTerrainMaterial : private COgreNextSurfaceMaterial
{
    public:

    static const UInt32 MaxPageLayers = 8;

    /** How the weights of the layers are read: the slices of a page follow each other, the layers 1 to 4 in the first and 5 to 7 in the second */
    static const UInt32 WeightsPerSlice = 4;

    COgreNextTerrainMaterial( void );

    virtual ~COgreNextTerrainMaterial();

    /** 'layerCount' is the number of different layers of the whole terrain. False with 'problem' when the parameter buffer is full */
    bool Create( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, UInt32 pageCount, UInt32 layerCount, CORE::CString& problem );

    using COgreNextSurfaceMaterial::Release;
    using COgreNextSurfaceMaterial::IsCreated;
    using COgreNextSurfaceMaterial::GetDatablock;
    using COgreNextSurfaceMaterial::Apply;

    /** Text behind that of the surface, see COgreNextSurfaceMaterial. The names of the terrain start with gucefTerrain */
    using COgreNextSurfaceMaterial::SetCode;
    using COgreNextSurfaceMaterial::SetUserValue;
    using COgreNextSurfaceMaterial::SetUserTexture;

    virtual UInt32 GetUserValueIndex( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetUserTexturePiece( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The place and size of the terrain; 'pageQuads' is the side of a page */
    void SetGround( const CTerrainHeightField& field, UInt32 pageQuads );

    /** The place of the eye in quads of the terrain and its height above the ground */
    void SetEye( Float32 x, Float32 z, Float32 height );

    void SetGroundTextures( Ogre::TextureGpu* heights, Ogre::TextureGpu* normals );

    /** NULL for a terrain without holes. A picture with one texel for each quad is not filtered, one with a texel for each vertex is; from 'threshold'
     *  on there is a hole */
    void SetHoles( Ogre::TextureGpu* holes, bool isPerQuad, Float32 threshold );

    /** The pictures of the weights. The middle of the first and of the last texel lie on the borders of a page */
    void SetWeights( Ogre::TextureGpu* weights );

    /** The pictures of the layers: colour with the smoothness in alpha, normal with the height in alpha, metalness, roughness and occlusion in red, green
     *  and blue. All NULL when graphs make all layers; 'surfaces' can be NULL alone */
    void SetPictures( Ogre::TextureGpu* colours, Ogre::TextureGpu* normals, Ogre::TextureGpu* surfaces );

    /** The slots of the datablock that nothing of the terrain is in, for COgreNextTerrainGraphs: after the textures are set */
    void GetFreeSlots( COgreNextTerrainGraphs::TSlotVector& slots ) const;

    /** The graphs of layers, whose numbers the layers name; NULL for none. They stay until Release() or another call. Needs Apply() */
    void SetGraphs( const COgreNextTerrainGraphs* graphs );

    /** Needs Apply() when the kind of blending changes */
    void SetLayer( UInt32 index, const CTerrainLayer& layer );

    /** The layers of a page from the lowest on and the slice of its first weights */
    void SetPage( UInt32 page, const UInt32* layers, UInt32 layerCount, UInt32 firstWeightSlice );

    /** Slow changes of the brightness: the share up to which it goes up and down, and the metres of a hill of it. 0 for none */
    void SetVariation( Float32 strength, Float32 size );

    /** Where a pixel has more than 'metresPerPixel' of the ground, up to 'share' of the colour comes from the picture drawn 1 / 'scale' times as large,
     *  in patches. It hides the repetition. A share of 0 for none */
    void SetFarPictures( Float32 share, Float32 scale, Float32 metresPerPixel );

    /** Places whose normal has less than 'start' upwards get the pictures from the side as well, from 'end' on only those. 'start' 0 for none */
    void SetSteepPictures( Float32 start, Float32 end );

    /** The specular value of the surface, 0.5 for 4 % */
    void SetSpecular( Float32 specular );

    protected:

    virtual void AddProperties( COgreNextMaterialExtension& extension ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** A map with smaller pictures lies on the world once, with an anisotropic filter */
    void SetMap( Ogre::PbsTextureTypes slot, Ogre::TextureGpu* texture );

    UInt32 GetLayerIndex( UInt32 layer ) const;

    COgreNextTerrainMaterial( const COgreNextTerrainMaterial& src );              /**< not implemented */
    COgreNextTerrainMaterial& operator=( const COgreNextTerrainMaterial& src );   /**< not implemented */

    private:

    UInt32 m_pageCount;
    UInt32 m_layerCount;
    UInt32 m_maxPageLayers;
    const COgreNextTerrainGraphs* m_graphs;
    bool m_hasHoles;
    bool m_hasPictures;
    bool m_hasSurfaces;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINMATERIAL_H ? */
