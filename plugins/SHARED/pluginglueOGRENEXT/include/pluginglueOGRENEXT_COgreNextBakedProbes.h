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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDPROBES_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDPROBES_H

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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"
#include "OgreVector3.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF { namespace MATERIAL { class CBakedLightingData; } }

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

class COgreNextHlmsPbs;

/**
 *  The light probes and the reflection probes of the baked lighting of a scene, for each pixel of the materials (GucefBakedProbes_piece_all.any).
 *
 *  The first light probe field is sampled into a volume of the irradiance over pi as a linear function of the normal: at most MaxVolumeTexels places,
 *  those of the grid itself when the field is a grid that fits. The volume takes the place of the ambient light and of the sky light on surfaces without a
 *  lightmap; a surface outside has the light of the nearest place at the edge.
 *
 *  The reflection probes have the influences and the order of MATERIAL::CReflectionProbeSelector and the projections, the levels of the roughness and the
 *  mixing with the baked light (source "unreal") that GucefBakedLightingPbr.glsl of pluginglueOGRE has. What the influences leave is the reflection of the
 *  sky or of the ambient light. A material with a cube of its own keeps it. The cubes are in one array, so they have one size: those of another size than the
 *  first are left out. A pass has the MaxPassProbes probes whose volumes are the nearest to the camera.
 *
 *  COgreNextBakedLighting has an object of this class.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextBakedProbes : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 520;
    static const UInt32 MaxPassProbes = 16;
    static const UInt32 MaxVolumeTexels = 65536;
    static const UInt32 MaxVolumeSide = 128;

    explicit COgreNextBakedProbes( COgreNextHlmsPbs& hlms );

    virtual ~COgreNextBakedProbes();

    /** 'data' has the probe fields; NULL leaves them out. False with the reason, nothing is applied then. True for a definition without probes */
    bool Apply( Ogre::SceneManager& sceneManager, const MATERIAL::CBakedLightingDefinition& definition, const CORE::CString& resourceGroup, const MATERIAL::CBakedLightingData* data, CORE::CString& problem );

    void Remove( void );

    /** Whether there is a volume or a reflection probe */
    bool IsApplied( void ) const;

    /** The number of reflection probes */
    UInt32 GetReflectionProbeCount( void ) const;

    /** The volume of the light probes, NULL without one */
    Ogre::TextureGpu* GetVolume( void ) const;

    /** Factors on the light of the volume and on the reflections, 1 at first */
    void SetIntensity( const Ogre::Vector3& light, Float32 reflection );

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum { ProbeFloatCount = 32 };

    /** A reflection probe in the world */
    class CProbe
    {
        public:

        CProbe( void );

        /** Whether this one comes before 'other' where both have influence */
        bool IsBefore( const CProbe& other ) const;

        Ogre::Vector3 centre;
        Float32 reach;                      /**< the radius of a sphere around the volume */
        Float32 size;                       /**< the radius, or the cubic root of the volume of the box */
        Int32 priority;
        Float32 data[ ProbeFloatCount ];    /**< the record of the shaders */
    };
    typedef GUCEF::vector< CProbe > TProbeVector;

    bool MakeVolume( const MATERIAL::CBakedLightingData& data, UInt32 fieldOffset, CORE::CString& problem );

    bool MakeProbes( const MATERIAL::CBakedLightingDefinition& definition, const CORE::CString& resourceGroup, CORE::CString& problem );

    COgreNextBakedProbes( const COgreNextBakedProbes& src );              /**< not implemented */
    COgreNextBakedProbes& operator=( const COgreNextBakedProbes& src );   /**< not implemented */

    private:

    COgreNextHlmsPbs* m_hlms;
    Ogre::SceneManager* m_sceneManager;     /**< NULL while nothing is applied */
    const Ogre::HlmsSamplerblock* m_samplerblock;
    Ogre::TextureGpu* m_volume;
    Ogre::TextureGpu* m_cubes;
    Float32 m_volumeMin[ 3 ];
    Float32 m_volumeSize[ 3 ];
    UInt32 m_volumeDims[ 3 ];
    TProbeVector m_probes;                  /**< in their order */
    bool m_isMixing;                        /**< the reflections follow the baked light */
    Float32 m_definitionReflection;
    Ogre::Vector3 m_lightFactor;
    Float32 m_reflectionFactor;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDPROBES_H ? */
