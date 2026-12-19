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
#include "OgreMaterial.h"

#ifndef GUCEF_MATH_CSPHERICALHARMONICSL2_H
#include "gucefMATH_CSphericalHarmonicsL2.h"
#define GUCEF_MATH_CSPHERICALHARMONICSL2_H
#endif /* GUCEF_MATH_CSPHERICALHARMONICSL2_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H
#include "pluginglueOGRE_CFullscreenTriangle.h"
#define GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#include "pluginglueOGRE_CSceneLookDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKDEFINITION_H ? */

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
 *  The light of the sky as the shaders use it. The sky pass of a CSkyRenderable (without its sun disc: the sun reaches
 *  the scene through its directional light) is drawn into a source cube of 128 x 128 per face in RGBA16F; the levels of
 *  the result cube (128 down to 1) are the GGX prefilter of the source (64 importance samples, GucefSkyPrefilter_ps.glsl)
 *  for the perceptual roughness 1 - sqrt( 1 - level / 7 ), the inverse of the level mapping of the run time shader
 *  system sub render state "image_based_lighting" (lod = 7 r ( 2 - r ) for 7 levels below the first). Both cubes are in
 *  the texel space of that state: the texel in direction ( x, y, z ) holds the radiance arriving from the world direction
 *  ( x, y, -z ). The faces are the faces of OpenGL cube maps +X, -X, +Y, -Y, +Z, -Z with their texel orientation.
 *  The level 2 spherical harmonics of the radiance (world frame, gucefMATH CSphericalHarmonicsL2) are computed on the CPU
 *  from a read back of the source cube. The lower hemisphere colour of the sky (SSky::lowerHemisphereBlack,
 *  lowerHemisphereColour) replaces the radiance below the horizon in both. A new capture is needed when the sun moved
 *  more than the recapture angle (1 degree unless set) from the capture, when the sky revision changed, and when the
 *  recapture interval (none unless set) passed since the capture (AdvanceTime()), for skies that change by themselves
 *  such as clouds in the wind.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSkyLightCapture
{
    public:

    static const UInt32 CubeSize = 128;             /**< texels per cube face side */
    static const UInt32 CubeLevels = 8;             /**< mip levels of the prefiltered cube, 128 down to 1 */
    static const UInt32 PrefilterSamples = 64;      /**< GGX samples per texel */
    static const UInt32 ShCoefficientCount = 9;     /**< level 2 harmonics, three colour channels each */

    CSkyLightCapture( void );

    ~CSkyLightCapture();

    /** Makes the cube textures and the prefilter pass in 'resourceGroup' */
    bool Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, CORE::CString& problem );

    /**
     *  Draws 'sky' into the source cube, prefilters it and computes the harmonics; 'sunDirection' and 'skyRevision' are
     *  kept to tell NeedsCapture() what the capture was made for. The sky has no parallax, so 'position' does not change
     *  the capture.
     */
    bool Capture( CSkyRenderable& sky, const Float32 position[ 3 ], const Float32 sunDirection[ 3 ], UInt32 skyRevision, CORE::CString& problem );

    /**
     *  Whether nothing was captured yet, the sun moved more than the recapture angle from the capture, the sky revision
     *  changed or the recapture interval passed
     */
    bool NeedsCapture( const Float32 sunDirection[ 3 ], UInt32 skyRevision ) const;

    /**
     *  The thresholds of NeedsCapture(): the angle in radians the sun may move (at least 0; 0: every move) and the seconds
     *  after which a capture is made again whatever changed (0: never by time)
     */
    void SetRecaptureThresholds( Float32 sunAngle, Float32 intervalSeconds );

    Float32 GetRecaptureAngle( void ) const;

    Float32 GetRecaptureInterval( void ) const;

    /** Adds 'seconds' to the time since the last capture, for the recapture interval */
    void AdvanceTime( Float32 seconds );

    /** Removes the textures and the pass */
    void Destroy( void );

    bool IsCreated( void ) const;

    /** Whether a capture was made */
    bool HasCapture( void ) const;

    /** The number of captures made since Create() */
    UInt32 GetCaptureCount( void ) const;

    /** The prefiltered cube; empty before Create() */
    const Ogre::TexturePtr& GetCubeTexture( void ) const;

    /** The cube as drawn, without prefiltering; empty before Create() */
    const Ogre::TexturePtr& GetSourceCubeTexture( void ) const;

    /** The harmonics of the radiance of the sky, in the world frame: [ coefficient ][ red, green, blue ] in ACN order; false before a capture */
    bool GetAmbientSh( Float32 coefficients[ 9 ][ 3 ] ) const;

    /** The harmonics of the radiance of the sky in the world frame; false before a capture */
    bool GetRadianceHarmonics( MATH::CSphericalHarmonicsL2& harmonics ) const;

    /** The mean radiance of the sky over all directions (the first harmonic times 1 / sqrt( 4 pi )); false before a capture */
    bool GetMeanRadiance( Float32 rgb[ 3 ] ) const;

    /**
     *  The world direction of the texel centre ( column, row ) of a face of the source cube as read back (row 0 is the
     *  first row of the read back), for a face size of 'size'
     */
    static void GetTexelDirection( UInt32 face, UInt32 column, UInt32 row, UInt32 size, Float32 direction[ 3 ] );

    private:

    CSkyLightCapture( const CSkyLightCapture& src );                /**< not implemented */
    CSkyLightCapture& operator=( const CSkyLightCapture& src );     /**< not implemented */

    bool ComputeHarmonics( const CSceneLookDefinition::SSky& sky, CORE::CString& problem );

    Ogre::SceneManager* m_sceneManager;
    CORE::CString m_resourceGroup;
    Ogre::TexturePtr m_source;
    Ogre::TexturePtr m_cube;
    Ogre::MaterialPtr m_prefilter;
    CFullscreenTriangle m_triangle;
    Float32 m_sh[ 9 ][ 3 ];
    Float32 m_sunDirection[ 3 ];
    Float32 m_recaptureAngle;
    Float32 m_recaptureCosine;
    Float32 m_recaptureInterval;
    Float32 m_secondsSinceCapture;
    UInt32 m_skyRevision;
    UInt32 m_captureCount;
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
