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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENWARP_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENWARP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgreColourValue.h"
#include "OgreGpuProgramParams.h"
#include "OgreVector2.h"
#include "OgreVector3.h"
#include "OgreVector4.h"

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
 *  Places of the finished picture that are distorted, a shift of the colours towards the edges and a graded colour filter, as a part of the last pass of a look
 *  (COgreNextSceneLook::GetScreenWarp()). The pass shows at each place of the picture what is at another place of it.
 *
 *  A source is a place in the world with a radius in metres. It distorts the picture around it whatever is in front of it. What is drawn after the tone mapping,
 *  in the queues from COgreNextSceneLook::GetUnexposedQueue() on, is neither distorted nor filtered.
 *
 *  With a strength of 0 the part is not there, and the look has no pass for it.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextScreenWarp
{
    public:

    static const UInt32 MaxSources = 16;

    COgreNextScreenWarp( void );

    ~COgreNextScreenWarp();

    /** The factor of all sources and of the fringe, 0 to 1; 1 at first */
    void SetStrength( Float32 strength );
    Float32 GetStrength( void ) const;

    /**
     *  Sets or moves the source 'index', which is below MaxSources. False for another index
     *      radius  metres in the world; the distortion fades to nothing there
     *      pull    -1 to 1: above 0 the surroundings are drawn together to the source, below 0 the middle is enlarged
     *      swirl   -1 to 1: half a turn of the middle, counterclockwise above 0
     *      ripple  0 to 1: rings that run outwards
     */
    bool SetSource( UInt32 index, const Ogre::Vector3& position, Float32 radius, Float32 pull, Float32 swirl = 0.0f, Float32 ripple = 0.0f );

    void RemoveSource( UInt32 index );

    void RemoveAllSources( void );

    bool HasSource( UInt32 index ) const;

    /** The rings of a ripple between the middle and the radius, and how many leave it in a second; 3 and 1 at first */
    void SetRippleRings( Float32 count, Float32 perSecond );

    /** How far red and blue part towards the edges of the picture, 0 to 1; 0 at first */
    void SetFringe( Float32 fringe );
    Float32 GetFringe( void ) const;

    /** How much of the filter there is, 0 to 1; 0 at first */
    void SetFilterStrength( Float32 strength );
    Float32 GetFilterStrength( void ) const;

    /**
     *  The filter works on the colours of the display, encoded in sRGB
     *      dark, bright  the factors on black and on white; what is between them has a mixture by its brightness
     *      saturation    0 for grey, 1 for the colours of the picture
     *      contrast      the factor on the distance to the middle grey
     *      edge          0 to 1: 1 leaves the middle of the picture as it is
     */
    void SetFilter( const Ogre::ColourValue& dark, const Ogre::ColourValue& bright, Float32 saturation = 1.0f, Float32 contrast = 1.0f, Float32 edge = 0.0f );

    /** Whether there is a distortion or a fringe */
    bool IsWarpOn( void ) const;

    bool IsFilterOn( void ) const;

    /** Before a frame: the places of the sources in the picture of 'camera', whose width is 'aspect' times its height */
    void Update( const Ogre::Camera& camera, Float32 aspect, Float32 deltaSeconds );

    /** Sets the parameters of the shader GucefFinish. A part that is not to be drawn has the values of none */
    void SetParameters( Ogre::GpuProgramParameters& parameters, bool withWarp, bool withFilter ) const;

    /**
     *  What the picture of the last Update() shows at 'place', as a place of the picture without the distortion; 0,0 is the first pixel and 1,1 the last one. For the ray
     *  below a pointer
     */
    Ogre::Vector2 GetUndistortedPlace( const Ogre::Vector2& place ) const;

    private:

    /** A source as it was set */
    class CSource
    {
        public:

        CSource( void );

        bool isUsed;
        Ogre::Vector3 position;
        Float32 radius;
        Float32 pull;
        Float32 swirl;
        Float32 ripple;
    };

    CSource m_sources[ MaxSources ];
    UInt32 m_sourceCount;
    Float32 m_strength;
    Float32 m_fringe;
    Float32 m_ringCount;
    Float32 m_ringsPerSecond;
    Float32 m_phase;                                /**< of the rings, 0 to 1 */
    Float32 m_filterStrength;
    Ogre::Vector4 m_dark;
    Ogre::Vector4 m_bright;
    Ogre::Vector4 m_grade;                          /**< saturation, contrast */
    Float32 m_edge;
    Float32 m_aspect;
    UInt32 m_visibleCount;                          /**< the sources that the last Update() found in the picture */
    Ogre::Vector4 m_places[ MaxSources ];           /**< the middle in the picture, the radius in heights of the picture, the pull */
    Ogre::Vector4 m_effects[ MaxSources ];          /**< the turn in radians, the ripple in heights of the picture */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENWARP_H ? */
