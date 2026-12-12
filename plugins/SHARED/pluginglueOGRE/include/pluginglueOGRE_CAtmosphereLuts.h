/*
 *  pluginglueOGRE: the look up textures of the atmosphere: transmittance, multiple scattering, sky view and aerial perspective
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#include "pluginglueOGRE_CSceneLookDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H ? */

#include "OgreTexture.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {
class SceneManager;
}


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
 *  The look up textures of the atmosphere model of Hillaire 2020 ("A Scalable and Production Ready Sky and Atmosphere
 *  Rendering Technique"), made with full screen passes into render textures: the transmittance (256 x 64, RGBA16F), the
 *  multiple scattering (32 x 32), the sky view (192 x 108, every frame) and the aerial perspective (32 x 32 x 32, kept as
 *  an atlas of 1024 x 32 with the 32 slices next to each other, so no 3D render target is needed). The transmittance and the
 *  multiple scattering are made again only when the atmosphere parameters change. The materials and shaders are
 *  "GucefSky.material" and "GucefAtmosphere*.glsl" in the data of the module.
 *
 *  STUB: filled in by the sub work package WS21e1. Until then Create() and Update() fail with a problem text.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CAtmosphereLuts
{
    public:

    CAtmosphereLuts( void );

    ~CAtmosphereLuts();

    /** Makes the textures and passes in 'resourceGroup'; 'sceneManager' draws the passes */
    bool Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, CORE::CString& problem );

    /** Sets the atmosphere; the transmittance and multiple scattering are made again on the next Update() */
    bool SetAtmosphere( const CSceneLookDefinition::SSky& sky, CORE::CString& problem );

    /**
     *  Makes the textures that are out of date: the sky view for the sun direction (unit vector towards the sun, up is +Y)
     *  and the camera altitude in metres, the aerial perspective for the view distances up to 'maxDistance' metres.
     */
    bool Update( const Float32 sunDirection[ 3 ], Float32 cameraAltitude, Float32 maxDistance, CORE::CString& problem );

    /** Removes the textures and passes */
    void Destroy( void );

    bool IsCreated( void ) const;

    /** Counts up whenever SetAtmosphere() changed the parameters: lets users of the textures see that they changed */
    UInt32 GetRevision( void ) const;

    const Ogre::TexturePtr& GetTransmittanceLut( void ) const;
    const Ogre::TexturePtr& GetMultiScatteringLut( void ) const;
    const Ogre::TexturePtr& GetSkyViewLut( void ) const;
    const Ogre::TexturePtr& GetAerialPerspectiveAtlas( void ) const;

    private:

    CAtmosphereLuts( const CAtmosphereLuts& src );              /**< not implemented */
    CAtmosphereLuts& operator=( const CAtmosphereLuts& src );   /**< not implemented */

    Ogre::SceneManager* m_sceneManager;
    CORE::CString m_resourceGroup;
    CSceneLookDefinition::SSky m_sky;
    Ogre::TexturePtr m_transmittance;
    Ogre::TexturePtr m_multiScattering;
    Ogre::TexturePtr m_skyView;
    Ogre::TexturePtr m_aerialPerspective;
    UInt32 m_revision;
    bool m_created;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H ? */
