/*
 *  pluginglueOGRE: captures the sky into a cube texture, prefilters it for reflections and computes the spherical harmonics ambient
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H
#define GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

class CSkyRenderable;

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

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
 *  The light of the sky as the shaders use it: the sky pass (no geometry) is drawn into a cube texture of 128 x 128 per
 *  face in RGBA16F, the mip levels are prefiltered with GGX importance sampling (64 samples, the roughness per level as
 *  the run time shader system sub render state "image_based_lighting" expects), and the level 2 spherical harmonics of the
 *  diffuse ambient are computed on the CPU from a read back of 16 x 16 texels per face. The cube goes to the
 *  "image_based_lighting" state of the look scheme, the harmonics replace the ambient light of the scene manager. A new
 *  capture is needed when the sun moved more than a degree or the sky changed. The shader is "GucefSkyPrefilter_ps.glsl" in the
 *  data of the module.
 *
 *  STUB: filled in by the sub work package WS21e3. Until then Create() and Capture() fail with a problem text.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSkyLightCapture
{
    public:

    static const UInt32 CubeSize = 128;             /**< texels per cube face side */
    static const UInt32 ShCoefficientCount = 9;     /**< level 2 harmonics, three colour channels each */

    CSkyLightCapture( void );

    ~CSkyLightCapture();

    /** Makes the cube texture and passes in 'resourceGroup' */
    bool Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, CORE::CString& problem );

    /**
     *  Draws 'sky' as seen from 'position' into the cube, prefilters it and computes the harmonics; 'sunDirection' and
     *  'skyRevision' are kept to tell NeedsCapture() what the capture was made for.
     */
    bool Capture( CSkyRenderable& sky, const Float32 position[ 3 ], const Float32 sunDirection[ 3 ], UInt32 skyRevision, CORE::CString& problem );

    /** Whether the sun moved more than a degree from the capture or the sky revision changed */
    bool NeedsCapture( const Float32 sunDirection[ 3 ], UInt32 skyRevision ) const;

    /** Removes the textures and passes */
    void Destroy( void );

    bool IsCreated( void ) const;

    /** The prefiltered cube; empty before the first capture */
    const Ogre::TexturePtr& GetCubeTexture( void ) const;

    /** The harmonics of the diffuse ambient, luminance in the colour space of the scene: [ coefficient ][ red, green, blue ] */
    bool GetAmbientSh( Float32 coefficients[ 9 ][ 3 ] ) const;

    private:

    CSkyLightCapture( const CSkyLightCapture& src );                /**< not implemented */
    CSkyLightCapture& operator=( const CSkyLightCapture& src );     /**< not implemented */

    Ogre::SceneManager* m_sceneManager;
    CORE::CString m_resourceGroup;
    Ogre::TexturePtr m_cube;
    Float32 m_sh[ 9 ][ 3 ];
    Float32 m_sunDirection[ 3 ];
    UInt32 m_skyRevision;
    bool m_captured;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYLIGHTCAPTURE_H ? */
