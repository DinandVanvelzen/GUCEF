/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CVOLUMETRICFOGSETTINGS_H
#include "gucefMATERIAL_CVolumetricFogSettings.h"
#define GUCEF_MATERIAL_CVOLUMETRICFOGSETTINGS_H
#endif /* GUCEF_MATERIAL_CVOLUMETRICFOGSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgreMaterial.h"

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
 *  The volumetric fog of the look of a scene (MATERIAL::CVolumetricFogSettings) in a node of the compositor, with the grid and the formulas of
 *  CVolumetricFogCompositor of pluginglueOGRE. The grid is an atlas of the slices of the view, drawn with quads: the light that each cell scatters to the
 *  camera, and the light and the transmittance up to each slice (GucefPostProcess.any).
 *
 *  The opaque scene and the sky get the fog in a pass over the picture; what is drawn after it gets the same formulas as a feature of the PBS of GUCEF
 *  (GucefVolumetricFog_piece_all.any).
 *
 *  The lights are the directional, point and spot lights of the scene manager, the strongest ones when there are more than 'maxLights'. A directional light or a spot
 *  light with a shadow map in the shadow node of the scene has its shafts from there; the light of a point light goes through what is in its way.
 *
 *  The owner of the node calls Create(), AddTextures() and AddPasses() when it makes the node, SetShadowNode() after its shadow maps are drawn
 *  (PassIdentifier is the pass before which that has to be) and Update() before a frame.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextVolumetricFog : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 1100;
    static const UInt32 MaxLights = 16;
    static const UInt32 MaxShadowMaps = 8;
    static const UInt32 PassIdentifier = 0x47554656;

    COgreNextVolumetricFog( void );

    virtual ~COgreNextVolumetricFog();

    /** Makes the materials. False with the reason */
    bool Create( const CORE::CString& name, CORE::CString& problem );

    void Release( void );

    bool IsCreated( void ) const;

    static void AddTextures( Ogre::CompositorNodeDef& node, const MATERIAL::CVolumetricFogSettings& settings );

    /** The passes of the grid, and that over the picture 'scene' with the view depth 'viewDepth'. The result is in 'target' */
    void AddPasses( Ogre::CompositorNodeDef& node, const char* scene, const char* viewDepth, const char* target ) const;

    /** The textures of the node, after the workspace is made */
    void SetTextures( Ogre::CompositorNode* node, Ogre::TextureGpu* viewDepth );

    void Update( const Ogre::Camera& camera, const MATERIAL::CVolumetricFogSettings& settings, UInt32 width, UInt32 height );

    /** Collects the lights and their shadow maps, NULL without shadow maps. Before the pass PassIdentifier prepares */
    void UpdateLights( Ogre::SceneManager& sceneManager, const Ogre::Camera& camera, const Ogre::CompositorShadowNode* shadowNode );

    /** Whether the materials of the passes that are drawn have the fog */
    void SetActive( bool isActive );

    bool IsActive( void ) const;

    /** How many lights and shadow maps UpdateLights() has found last */
    UInt32 GetLightCount( void ) const;
    UInt32 GetShadowMapCount( void ) const;

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    /** The names of the textures of the tables: light and density, radiance, transmittance */
    static const char* const* GetTableNames( void );
    static const UInt32 TableCount = 3;

    private:

    enum EMaterial
    {
        MATERIAL_INJECT = 0,
        MATERIAL_RADIANCE,
        MATERIAL_TRANSMITTANCE,
        MATERIAL_COMPOSITE,

        MATERIAL_COUNT
    };

    /** The constants of the lights as the shader has them: a memory layout */
    struct SLightConstants
    {
        Float32 position[ MaxLights ][ 4 ];
        Float32 colour[ MaxLights ][ 4 ];
        Float32 direction[ MaxLights ][ 4 ];
        Float32 attenuation[ MaxLights ][ 4 ];
        Float32 spot[ MaxLights ][ 4 ];
        Float32 shadowRows[ MaxShadowMaps * 4 ][ 4 ];
        Float32 shadowInfo[ MaxShadowMaps ][ 4 ];
    };

    static UInt32 GetSlicesPerRow( const MATERIAL::CVolumetricFogSettings& settings );
    CORE::CString GetMaterialName( UInt32 material ) const;
    void AddShadowMaps( const Ogre::CompositorShadowNode& shadowNode, const Ogre::Light& light, UInt32 index );

    COgreNextVolumetricFog( const COgreNextVolumetricFog& src );              /**< not implemented */
    COgreNextVolumetricFog& operator=( const COgreNextVolumetricFog& src );   /**< not implemented */

    private:

    CORE::CString m_name;
    Ogre::MaterialPtr m_materials[ MATERIAL_COUNT ];
    Ogre::TextureGpu* m_tables[ TableCount ];
    Ogre::TextureGpu* m_viewDepth;
    const Ogre::HlmsSamplerblock* m_samplerblock;
    MATERIAL::CVolumetricFogSettings m_settings;
    Float32 m_size[ 2 ];
    SLightConstants m_lights;
    UInt32 m_lightCount;
    UInt32 m_shadowMapCount;
    bool m_isActive;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H ? */
