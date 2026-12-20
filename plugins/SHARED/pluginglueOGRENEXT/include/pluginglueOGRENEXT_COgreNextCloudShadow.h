/*
 *  pluginglueOGRENEXT: the shadow of the clouds of a sky on the materials of a pass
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTCLOUDSHADOW_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTCLOUDSHADOW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#include "pluginglueOGRENEXT_COgreNextQuadTargets.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

class COgreNextSky;

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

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
 *  The shadow of the clouds of a sky (COgreNextSky): a map of the share of the light of the sun that the clouds let through, as that of
 *  CCloudShadowMap of pluginglueOGRE. All materials of the PBS of GUCEF multiply the light of the sun by it, and the fog and the aerial
 *  perspective the light of the sun that they scatter, by the mean along the ray.
 *
 *  The map covers 'extent' metres along both sides around the place where the ray from the camera to the sun meets the clouds, and has the
 *  value of its border beyond. A texel is the bottom of the clouds, so a surface above that gets the shadow of the clouds below it as well.
 *
 *  Register it with COgreNextHlmsPbs::GetListener() and COgreNextHlmsUnlit::GetListener(). It is on in passes that are drawn while SetActive() is true and the last Update() made
 *  a map
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextCloudShadow : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 700;
    static const UInt32 Size = 512;                 /**< texels along each side */
    static const Float32 DefaultExtent;             /**< metres: 16384 */
    static const UInt32 MaxDirectionalLights = 8;   /**< the sun is looked for among the first of a pass */

    COgreNextCloudShadow( void );

    virtual ~COgreNextCloudShadow();

    /** 'sky' has to stay until Destroy() */
    bool Create( Ogre::SceneManager* sceneManager, COgreNextSky& sky, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /** Draws the map between two frames, for the clouds as they are and the direction to the sun. 'sun' is the light that gets the shadow */
    bool Update( const Float32 sunDirection[ 3 ], const Ogre::Light* sun, CORE::CString& problem );

    void SetActive( bool isActive );

    /** Whether the pass that is drawn next has the shadow */
    bool IsActive( void ) const;

    Ogre::TextureGpu* GetMap( void ) const;

    void GetCentre( Float32 centre[ 2 ] ) const;

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextCloudShadow( const COgreNextCloudShadow& src );              /**< not implemented */
    COgreNextCloudShadow& operator=( const COgreNextCloudShadow& src );   /**< not implemented */

    private:

    COgreNextSky* m_sky;
    const Ogre::Light* m_sun;
    CORE::CString m_name;
    Ogre::TextureGpu* m_map;
    Ogre::MaterialPtr m_material;
    COgreNextQuadTargets m_pass;
    const Ogre::HlmsSamplerblock* m_samplerblock;
    Float32 m_centre[ 2 ];
    Float32 m_slope[ 2 ];           /**< how far along x and z a ray to the sun goes per metre that it rises */
    bool m_hasMap;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTCLOUDSHADOW_H ? */
