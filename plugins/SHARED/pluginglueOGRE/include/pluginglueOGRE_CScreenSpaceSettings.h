/*
 *  pluginglueOGRE: the parameters of the screen space effects of a scene look: ambient occlusion, reflections, depth of field and motion blur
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCREENSPACESETTINGS_H
#define GUCEF_PLUGINGLUE_OGRE_CSCREENSPACESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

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
 *  The parameters of the screen space effects of CScreenSpaceCompositor. An effect is on when its first value (the intensity, the
 *  focal length, the shutter fraction) is above 0; the other values it needs are then required and Validate() names the one
 *  that is missing. A default is given only where the public source of the formula fixes it, and says which source.
 *
 *  Ambient occlusion: ground truth ambient occlusion (Jimenez, Wu, Pesce and Jarabo 2016, "Practical Realtime Strategies for
 *  Accurate Indirect Occlusion"): per slice through the pixel the two horizons within 'aoRadius' metres are found by stepping
 *  along the slice in the depth buffer, the cosine weighted visibility of the slice is the integral of the paper over the
 *  horizons and the projected normal, and the pixel takes the mean of the slices. The slice set is turned per pixel by the
 *  interleaved gradient noise of the paper's source and the result is blurred over 5 x 5 pixels, depth aware. The visibility
 *  multiplies the colour of the scene with 'aoIntensity': 1 - aoIntensity ( 1 - visibility^aoFinalPower ). It applies to the
 *  lit colour of the pixel as a whole (post process occlusion): the indirect light alone is not separated in a forward target.
 *
 *  Reflections: a linear ray march through the depth buffer along the mirror direction of the view ray about the normal that
 *  is rebuilt from the depth buffer, 'ssrStepCount' steps over at most 'ssrMaxDistance' metres of view space, a hit where
 *  the ray is behind the depth buffer by less than 'ssrThickness' metres, refined by bisection. The reflected colour replaces
 *  the share F of the pixel colour, F the Schlick Fresnel of 'ssrReflectance' at the view angle. On a miss, a ray that
 *  leaves the screen or one that passes behind a surface the colour stays: the reflection of the sky that the material
 *  itself carries (CSkyReflectionSubRenderState) is what shows there.
 *
 *  Depth of field: the diameter of the circle of confusion on the sensor of a thin lens, c = A f |S2 - S1| / ( S2 ( S1 - f ) ), A =
 *  f / N the aperture, f the focal length, S1 the focus distance and S2 the distance of the surface, scaled to pixels by the
 *  width of the picture over the width of the sensor; the colour is gathered over a disk of 'dofTapCount' taps, a tap counts
 *  with the weight of the share of its own circle that covers the pixel.
 *
 *  Motion blur: the per pixel velocity from the position of the pixel in the previous frame (the depth and the inverse of the
 *  current view projection give the world position, the view projection of the previous frame the previous position;
 *  GPU Gems 3, chapter 27), scaled by the shutter fraction, and the colour averaged over 'motionBlurSampleCount' samples along
 *  it. Only the motion of the camera is in the velocity: the objects of the scene that move are not (no velocity buffer).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CScreenSpaceSettings
{
    public:

    Float32 aoIntensity;                /**< 0: off */
    Float32 aoRadius;                   /**< metres, world space radius of the effect; required when on */
    Float32 aoFalloffRange;             /**< share of the radius over which a horizon sample fades out: 0.615 (XeGTAO) */
    UInt32 aoSliceCount;                /**< 3 (XeGTAO, quality High) */
    UInt32 aoStepCount;                 /**< steps per side of a slice: 3 (XeGTAO, quality High) */
    Float32 aoFinalPower;               /**< exponent on the visibility: 1 (the paper) */

    Float32 ssrIntensity;               /**< 0: off; scales the share F that the reflection replaces */
    Float32 ssrReflectance;             /**< F0 of the surface: 0.04, the dielectric of Karis 2013 */
    Float32 ssrMaxDistance;             /**< metres of view space; required when on */
    Float32 ssrThickness;               /**< metres; required when on */
    UInt32 ssrStepCount;                /**< steps of the linear march; required when on */

    Float32 dofFocalLength;             /**< millimetres; 0: off */
    Float32 dofFStop;                   /**< the f number N; required when on */
    Float32 dofFocusDistance;           /**< metres, S1; required when on */
    Float32 dofSensorWidth;             /**< millimetres; 0: the width the field of view of the camera gives for the focal length */
    Float32 dofMaxBlurRadius;           /**< pixels, the largest circle radius that is gathered; required when on */
    UInt32 dofTapCount;                 /**< taps of the disk; required when on */

    Float32 motionBlurShutter;          /**< the share of the frame time the shutter is open (0.5 is a 180 degree shutter); 0: off */
    UInt32 motionBlurSampleCount;       /**< samples along the velocity; required when on */
    Float32 motionBlurMaxPixels;        /**< the longest blur in pixels; 0: no limit */

    CScreenSpaceSettings( void );

    bool IsAmbientOcclusionOn( void ) const;
    bool IsReflectionOn( void ) const;
    bool IsDepthOfFieldOn( void ) const;
    bool IsMotionBlurOn( void ) const;

    /** Whether any effect is on, or any value differs from the default (what Serialize() writes) */
    bool IsEmpty( void ) const;

    /** Finite numbers, and for each effect that is on the values it requires; 'problem' says which is missing */
    bool Validate( CORE::CString& problem ) const;

    bool HasSameValues( const CScreenSpaceSettings& other ) const;

    /** Writes the values that differ from the defaults as attributes of 'node' */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what 'node' holds; false with 'problem' when the result does not validate; 'this' is unchanged then */
    bool Deserialize( const CORE::CDataNode& node, CORE::CString& problem );

    /** c = A f |S2 - S1| / ( S2 ( S1 - f ) ) of the thin lens, in millimetres on the sensor; f, S1 and S2 in millimetres, 'fStop' N; S2 and S1 > f */
    static Float64 CircleOfConfusionDiameter( Float64 focalLength, Float64 fStop, Float64 focusDistance, Float64 surfaceDistance );

    /** The width of the sensor in millimetres that gives a horizontal field of view 'horizontalFov' radians for 'focalLength' millimetres: 2 f tan( fov / 2 ) */
    static Float64 SensorWidthForFov( Float64 focalLength, Float64 horizontalFov );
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CSCREENSPACESETTINGS_H ? */
