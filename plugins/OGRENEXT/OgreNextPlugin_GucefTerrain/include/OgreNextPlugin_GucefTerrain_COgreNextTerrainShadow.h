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

/*
 *  The shadow of the ground comes from the class ShadowMapper of the terrain sample of OGRE-Next:
 *
 *  Copyright (c) 2000-2021 Torus Knot Software Ltd
 *
 *  Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"),
 *  to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
 *  and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
 *
 *  The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
 *
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 *  THE SOFTWARE.
 */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINSHADOW_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINSHADOW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreHlmsCompute.h"
#include "OgreResourceTransition.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#include "OgreNextPlugin_GucefTerrain_CTerrainHeightField.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H ? */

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
 *  The shadow that a terrain throws on itself and on what stands on it, for one directional light: a picture of the whole terrain that compute shaders make
 *  from its heights. All materials of the PBS of GUCEF multiply the light by it, at any distance. It is made again only when the light has turned or after
 *  SetGround().
 *
 *  Register it with COgreNextHlmsPbs::GetListener(). It is on in the passes of its scene while SetActive() is true and Update() has made a picture. A scene
 *  has the shadow of one terrain, the first that is registered.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_EXPORT_CPP COgreNextTerrainShadow : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 720;
    static const UInt32 DefaultMaxSize = 2049;      /**< texels along the longer side */
    static const UInt32 MaxDirectionalLights = 8;   /**< the light is looked for among the first of a pass */

    COgreNextTerrainShadow( void );

    virtual ~COgreNextTerrainShadow();

    /** Whether the render system has the compute shaders that this needs */
    static bool IsSupported( void );

    /** 'heights' is the texture of COgreNextTerrainMaps::CreateHeights() for 'field'; it has to stay until Destroy(). The picture has a texel for every
     *  1, 2, 4, ... quads, so that no side is longer than 'maxSize' */
    bool Create( Ogre::SceneManager& sceneManager, const CTerrainHeightField& field, Ogre::TextureGpu* heights, UInt32 maxSize, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /** Tells that the heights or the place of the terrain are others; their number stays */
    void SetGround( const CTerrainHeightField& field );

    /** Makes the picture for the direction in which a directional light shines, between two frames. 'light' gets the shadow, NULL for none */
    bool Update( const Ogre::Light* light, CORE::CString& problem );

    void SetActive( bool isActive );

    /** What SetActive() said, true at first */
    bool IsEnabled( void ) const;

    /** Whether the passes have the shadow: it is enabled, and Update() has made a picture for a light */
    bool IsActive( void ) const;

    /** Red: the share of the light at the ground. Green: the height where the shadow is complete, as a share of the range. Blue: one over the height of the
     *  soft border above that, in 1/1023 */
    Ogre::TextureGpu* GetMap( void ) const;

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum EJob
    {
        JOB_WALK = 0,
        JOB_BLUR_ALONG,
        JOB_BLUR_ACROSS,

        JOB_COUNT
    };

    Ogre::TextureGpu* MakeTexture( const CORE::CString& name, UInt32 width, UInt32 height ) const;

    void MakeJob( EJob job, Ogre::TextureGpu* source, Ogre::TextureGpu* target );

    void SetJobValues( EJob job, const Float32 walk[ 4 ], Int32 directionX, Int32 directionZ );

    void Draw( const Ogre::Vector3& direction );

    COgreNextTerrainShadow( const COgreNextTerrainShadow& src );              /**< not implemented */
    COgreNextTerrainShadow& operator=( const COgreNextTerrainShadow& src );   /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
    const Ogre::Light* m_light;
    Ogre::HlmsComputeJob* m_jobs[ JOB_COUNT ];
    Ogre::TextureGpu* m_map;
    Ogre::TextureGpu* m_blurred;
    const Ogre::HlmsSamplerblock* m_samplerblock;
    Ogre::ResourceTransitionArray m_transitions;
    CORE::CString m_name;
    UInt32 m_id;                    /**< the value of the property, so that passes with another terrain do not take this for theirs */
    UInt32 m_quadsPerTexel;
    Float32 m_place[ 4 ];
    Float32 m_range[ 2 ];
    Float32 m_metresPerTexel;
    Float32 m_direction[ 3 ];
    bool m_hasMap;
    bool m_isActive;
    bool m_isInPass;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINSHADOW_H ? */
