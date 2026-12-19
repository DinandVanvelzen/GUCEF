/*
 *  pluginglueOGRE: The material generator of the Ogre terrain for the pages of a ".gupterrain" definition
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreComponents.h"

#ifdef OGRE_BUILD_COMPONENT_TERRAIN
#include "OgreTerrainMaterialGeneratorA.h"
#include "OgreShaderSubRenderState.h"
#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

#ifdef OGRE_BUILD_COMPONENT_TERRAIN

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The material generator of the Ogre terrain that CTerrainBuilder installs as the default generator of the terrain
 *  options. It builds the materials of TerrainMaterialGeneratorA with the sub render state "GupTerrainSurface"
 *  (CGupTerrainSurface) in the place of Ogre's "TerrainSurface" and the RTSS Cook Torrance lighting (metal roughness
 *  workflow) in the place of the per pixel lighting. The layer declaration is {albedo_specular, normal_height, surface}.
 *
 *  The pages of a terrain definition are registered with SetPage(): their terrain then gets the layer offsets, rotations,
 *  repeat lengths along z, blend modes and the hole picture of its page. A terrain that is not registered is drawn with
 *  its Ogre layer sizes, weight blending and no holes. The technique of the composite map at a distance discards the
 *  holes too. The level of detail distance of the composite map is the compositeMapDistance of the definition when it is
 *  set.
 *
 *  When the terrain options cast dynamic shadows, both techniques get the shadow caster material "<terrain material>/Caster":
 *  the fixed pass state of a template caster material (default "Ogre/TextureShadowCaster"), the vertex decoding of the
 *  terrain ("TerrainTransform", compressed vertices included) and the hole discard of "GupTerrainSurface", so a hole casts
 *  no shadow. The factory of "GupTerrainSurface" is registered by COgreShaderExtensions.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGupTerrainMaterialGenerator : public Ogre::TerrainMaterialGeneratorA
{
    public:

    typedef Ogre::SharedPtr< const CTerrainDefinition > TDefinitionPtr;

    CGupTerrainMaterialGenerator( void );

    virtual ~CGupTerrainMaterialGenerator() GUCEF_VIRTUAL_OVERRIDE;

    /** The generator of the terrain options when it is a CGupTerrainMaterialGenerator; NULL without options or for another generator */
    static CGupTerrainMaterialGenerator* GetDefault( void );

    /** Links 'terrain' with the page 'page' of 'definition' (an index into its pages) */
    void SetPage( const Ogre::Terrain* terrain, const TDefinitionPtr& definition, UInt32 page );

    /** Forgets the page of 'terrain' */
    void RemovePage( const Ogre::Terrain* terrain );

    /** The page of 'terrain'; false when it has none */
    bool FindPage( const Ogre::Terrain* terrain, TDefinitionPtr& definition, UInt32& page ) const;

    /** The number of terrains that have a page */
    UInt32 GetPageCount( void ) const;

    /** Whether the materials use the Cook Torrance lighting of the RTSS (default true); false: the per pixel lighting of Ogre's terrain */
    void SetPbrEnabled( bool enabled );
    bool IsPbrEnabled( void ) const;

    /**
     *  Whether the layer pictures are sampled from 2D texture arrays (default true), which the render system must support
     *  (CGupTerrainLayerArrays::IsSupported()); then getMaxLayers() is limited by the texture units of the blend textures
     *  (4 layers each) and the uniforms, else by the texture units of the layer pictures (about 5 layers)
     */
    void SetTextureArraysEnabled( bool enabled );
    bool IsTextureArraysEnabled( void ) const;

    /** Whether texture arrays are enabled and the render system has them */
    bool IsUsingTextureArrays( void ) const;

    /** The material whose first pass gives the fixed state (colours, depth bias, culling) of the shadow casters; default "Ogre/TextureShadowCaster" */
    void SetShadowCasterTemplate( const Ogre::String& materialName );
    const Ogre::String& GetShadowCasterTemplate( void ) const;

    /**
     *  The users of the technique of the runtime virtual textures (CRuntimeVirtualTexture::GetSchemeName(): the surface
     *  without lighting, CGupTerrainSurface "virtual_texture"): while there is one, the materials have it. The first user
     *  and the last that goes mark the materials of the default generator changed, so the terrains make them again.
     */
    static void AddVirtualTextureUser( void );
    static void RemoveVirtualTextureUser( void );
    static bool HasVirtualTextureTechnique( void );

    virtual Ogre::MaterialPtr generate( const Ogre::Terrain* terrain ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::MaterialPtr generateForCompositeMap( const Ogre::Terrain* terrain ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::uint8 getMaxLayers( const Ogre::Terrain* terrain ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateParams( const Ogre::MaterialPtr& mat, const Ogre::Terrain* terrain ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void updateParamsForCompositeMap( const Ogre::MaterialPtr& mat, const Ogre::Terrain* terrain ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef std::pair< TDefinitionPtr, UInt32 > TPageReference;
    typedef GUCEF::map< const Ogre::Terrain*, TPageReference > TPageMap;
    typedef GUCEF::vector< Ogre::String > TStringVector;

    bool HasHoles( const Ogre::Terrain* terrain ) const;

    bool IsShadowing( const Ogre::Terrain* terrain, bool lowLod ) const;

    /** Whether the layers of 'terrain' have normal pictures: with texture arrays one of the layers (of its definition), else the base layer */
    bool HasLayerNormals( const Ogre::Terrain* terrain ) const;

    /** The template of the surface state for a pass, with its parameters */
    Ogre::RTShader::SubRenderState* CreateSurfaceState( bool holesOnly, bool forCompositeMap, bool normalMapping, bool surfaceTextures, bool cloudShadow = false ) const;

    /** Updates the surface states of the first pass of the technique 'technique' of 'mat' */
    static void UpdateSurfaceStates( const Ogre::MaterialPtr& mat, unsigned short technique );

    /** The shadow caster material of 'terrain'; empty when it cannot be made */
    Ogre::MaterialPtr GenerateShadowCaster( const Ogre::Terrain* terrain ) const;

    /** Updates the hole state and the vertex decoding constants of the shadow caster material 'caster' of 'terrain' */
    static void UpdateShadowCaster( const Ogre::MaterialPtr& caster, const Ogre::Terrain* terrain );

    /** Sets the vertex decoding constants of "TerrainTransform" in the vertex program of 'pass' for 'terrain' */
    static void SetTerrainTransformConstants( Ogre::Pass* pass, const Ogre::Terrain* terrain );

    /** The look schemes of COgreShaderTechniqueResolver with sub render states and per scheme the types of those states */
    static void GetLookSchemes( TStringVector& schemes, GUCEF::vector< TStringVector >& types );

    /** The texture units that the sub render states 'lookTypes' of a look scheme add to a terrain pass */
    static UInt32 GetLookTextureUnits( const TStringVector& lookTypes );

    /** Adds the main technique of 'terrain' in the scheme 'schemeName' (empty: the default scheme) with the look states 'lookTypes' */
    bool CreateMainTechnique( Ogre::Material& mat, const Ogre::Terrain* terrain, const Ogre::String& schemeName,
                              const TStringVector& lookTypes, bool normalMapping, bool surfaceTextures ) const;

    /** Adds the technique of the runtime virtual textures of 'terrain' */
    bool CreateVirtualTextureTechnique( Ogre::Material& mat, const Ogre::Terrain* terrain, bool normalMapping, bool surfaceTextures ) const;

    /** Adds the technique of the composite map at a distance in the scheme 'schemeName' with the height fog and exposure of 'lookTypes' */
    bool CreateDistantTechnique( Ogre::Material& mat, const Ogre::Terrain* terrain, const Ogre::String& schemeName,
                                 const TStringVector& lookTypes ) const;

    CGupTerrainMaterialGenerator( const CGupTerrainMaterialGenerator& src );                 /**< not implemented */
    CGupTerrainMaterialGenerator& operator=( const CGupTerrainMaterialGenerator& src );      /**< not implemented */

    private:

    TPageMap m_pages;
    bool m_pbr;
    bool m_textureArrays;
    Ogre::String m_shadowCasterTemplate;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H ? */
