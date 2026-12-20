/*
 *  pluginglueOGRENEXT: the aerial perspective of the atmosphere of a sky on the materials of a pass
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTAERIALPERSPECTIVE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTAERIALPERSPECTIVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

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

class COgreNextSkyAtmosphere;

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
 *  The aerial perspective of an atmosphere (COgreNextSkyAtmosphere) for all materials of the PBS of GUCEF: what the air between the camera and
 *  a surface takes from its light and scatters towards the camera. It is applied before the fog (COgreNextHeightFog).
 *
 *  Register it with COgreNextHlmsPbs::GetListener() and COgreNextHlmsUnlit::GetListener(). It is on in passes that are drawn while SetActive() is true and there is an atmosphere.
 *  The sun is that of COgreNextGraphPassData::SetSun()
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextAerialPerspective : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 900;

    COgreNextAerialPerspective( void );

    virtual ~COgreNextAerialPerspective();

    /** NULL for none. It has to stay until this is called again */
    void SetAtmosphere( const COgreNextSkyAtmosphere* atmosphere );

    /** Sets the sampler free */
    void Release( void );

    /** The illuminance of the sun above the atmosphere, and the share of it that the clouds let through to the camera */
    void SetSunIlluminance( const Float32 illuminance[ 3 ], Float32 transmittance );

    void SetActive( bool isActive );

    bool IsActive( void ) const;

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextAerialPerspective( const COgreNextAerialPerspective& src );              /**< not implemented */
    COgreNextAerialPerspective& operator=( const COgreNextAerialPerspective& src );   /**< not implemented */

    private:

    const COgreNextSkyAtmosphere* m_atmosphere;
    const Ogre::HlmsSamplerblock* m_samplerblock;
    Float32 m_illuminance[ 4 ];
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTAERIALPERSPECTIVE_H ? */
