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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#include "gucefMATERIAL_CBakedLightingDefinition.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDPROBES_H
#include "pluginglueOGRENEXT_COgreNextBakedProbes.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDPROBES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDPROBES_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#include "pluginglueOGRENEXT_COgreNextObjectData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H ? */

#include "OgrePrerequisites.h"
#include "OgreVector3.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF { namespace MATERIAL { class CBakedLightingData; } }

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextHlmsPbs;
class COgreNextInstanceBuilder;

/**
 *  The baked lighting of a scene (MATERIAL::CBakedLightingDefinition, the files .gupbake) on the PBS of GUCEF: lightmaps, with a dominant direction
 *  when the bake has it, and the shadow masks of mixed lights. All pages of a kind are slices of one texture array that the passes bind,
 *  and the place of an object in them is in its record (COgreNextObjectData), so no material is cloned and equal objects stay in one draw.
 *
 *  - The pages of a kind have one size, and one format when they are compressed. Lightmaps are linear light: the irradiance over pi.
 *  - A lit object gets the light of its page instead of the ambient light of the scene. The occlusion of its material applies.
 *  - A page with a dominant direction also gives specular light: that of a directional light with the light and the direction of the texel. The
 *    less of the light comes from one side, the weaker and the wider it is. Hair and the pass of the split subsurface light have none.
 *  - A page with a sky occlusion map adds the light of the sky (COgreNextSkyLight) along the bent normal, times the visibility.
 *  - The ambient occlusion mask of a page lowers the light that is not baked: ambient light, reflections and the specular light above.
 *  - A mixed directional light has, on an object with a mask, the lower one of its shadow map and its channel; when it is not the first
 *    light with a shadow map the two are multiplied. Of the directional lights of a scene the first 8 can have a channel.
 *  - A mixed spot or point light has its shadow map and its channel multiplied (COgreNextLightProfiles).
 *  - The light probes and the reflection probes are those of COgreNextBakedProbes.
 *  - A light that is baked entirely is hidden, also for objects without a lightmap.
 *
 *  Not there: the encodings of Unreal (their cook has to give linear pages and masks), levels of detail above 0.
 *  Apply() logs what of a definition is left out.
 *
 *  The objects, the lights and the scene manager have to stay until Remove(). Use from the thread that renders
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextBakedLighting : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 500;

    explicit COgreNextBakedLighting( COgreNextHlmsPbs& hlms );

    virtual ~COgreNextBakedLighting();

    /**
     *  Puts the baked light on the items and v1 entities of the nodes of the definition, and on the instance batches when 'batches' has
     *  them; 'data' has the place of each instance in the pages. False with the reason; the scene is as before then
     */
    bool Apply( Ogre::SceneManager& sceneManager, const MATERIAL::CBakedLightingDefinition& definition, const CORE::CString& resourceGroup, CORE::CString& problem,
                const COgreNextInstanceBuilder* batches = GUCEF_NULL, const MATERIAL::CBakedLightingData* data = GUCEF_NULL );

    /** Takes the baked light away, and gives the lights and the records of the objects back what they had */
    void Remove( void );

    bool IsApplied( void ) const;

    /** The number of objects with baked light */
    UInt32 GetObjectCount( void ) const;

    /** The light probes and the reflection probes of the definition */
    const COgreNextBakedProbes& GetProbes( void ) const;

    /** A factor on the light of the lightmaps and of the light probes, 1 at first */
    void SetIntensity( const Ogre::Vector3& intensity );

    /** A factor on the specular light of the dominant direction, 0 for none. Apply() sets that of the definition */
    void SetDirectionalSpecular( Float32 factor );

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The texture arrays */
    enum EArray
    {
        ARRAY_LIGHT = 0,
        ARRAY_DIRECTION,
        ARRAY_SHADOW,
        ARRAY_SKY_OCCLUSION,
        ARRAY_AMBIENT_OCCLUSION,
        ARRAY_COUNT
    };

    /** An object with baked light: its renderables share a record */
    class CTarget
    {
        public:

        CTarget( void );

        GUCEF::vector< Ogre::Renderable* > renderables;
        UInt32 record;
        bool isOwnRecord;               /**< the object had none before */
        COgreNextObjectData previous;
    };
    typedef GUCEF::vector< CTarget > TTargetVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    /** Makes an array of the textures 'names' */
    bool LoadArray( EArray array, const CORE::CString::StringVector& names, const CORE::CString& resourceGroup, CORE::CString& problem );

    bool LoadPages( const MATERIAL::CBakedLightingDefinition& definition, const CORE::CString& resourceGroup, CORE::CString& problem );

    void HideAndMaskLights( const MATERIAL::CBakedLightingDefinition& definition );

    /** The four values of the scale and bias of an instance come on top of those of the binding; NULL for none */
    void ApplyTo( Ogre::MovableObject& object, const MATERIAL::CBakedLightingDefinition::CBinding& binding, const Float32* bias );

    void DestroyTextures( void );

    bool IsPassOf( const Ogre::SceneManager& sceneManager, bool casterPass ) const;

    COgreNextBakedLighting( const COgreNextBakedLighting& src );              /**< not implemented */
    COgreNextBakedLighting& operator=( const COgreNextBakedLighting& src );   /**< not implemented */

    private:

    COgreNextHlmsPbs* m_hlms;
    COgreNextBakedProbes m_probes;
    Ogre::SceneManager* m_sceneManager;     /**< NULL while nothing is applied */
    const Ogre::HlmsSamplerblock* m_samplerblock;
    Ogre::TextureGpu* m_textures[ ARRAY_COUNT ];
    TInt32Vector m_lightSlices;             /**< of each page of the definition, -1 for none */
    TInt32Vector m_directionSlices;
    TInt32Vector m_shadowSlices;
    TInt32Vector m_skyOcclusionSlices;
    TInt32Vector m_ambientOcclusionSlices;
    GUCEF::vector< Float32 > m_directionScales;     /**< of each page of the definition */
    Float32 m_basis[ 9 ];
    TTargetVector m_targets;
    GUCEF::vector< Ogre::Light* > m_hiddenLights;
    GUCEF::vector< Ogre::Light* > m_maskedLights;   /**< mixed spot and point lights */
    GUCEF::vector< Ogre::Light* > m_mixedLights;
    TInt32Vector m_mixedChannels;           /**< of the mixed lights in the same order */
    Ogre::Vector3 m_intensity;
    Float32 m_directionalSpecular;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H ? */
