/*
 *  pluginglueOGRE: the exposure formulas: EV100, the exposure scale, the physical camera, adaptation and metering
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSUREMATH_H
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSUREMATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  The exposure arithmetic of Lagarde and de Rousiers, "Moving Frostbite to PBR", which Unreal and the Unity HDRP use. The
 *  EV100 of an average luminance L (cd/m2) is log2( L x 100 / 12.5 ); the scale that multiplies the scene luminance is
 *  2^compensation / ( 1.2 x 2^EV100 ); the physical camera has EV100 = log2( N^2 / t ) - log2( ISO / 100 ). Pure functions
 *  without state. The adaptation step moves the EV100 towards its target by 1 - exp( -dt x speed ); the speed up is used
 *  when the target EV is lower (a brighter image), the speed down otherwise. IsImplemented() returns true.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CExposureMath
{
    public:

    /**
     *  The powerScale of an Ogre rect light (LT_RECTLIGHT, RTSS Cook Torrance with its LTC area lights) per cd/m2 of
     *  luminance of the source: the light then gives a Lambert surface the radiance albedo x F x L of the form factor F.
     *  Measured on the GPU by TestSceneLookRender (a 1 x 1 m source 1 m above a card).
     */
    static const Float32 RectLightPowerScalePerLuminance;

    /** Whether the functions are filled in */
    static bool IsImplemented( void );

    /** The EV100 of an average luminance in cd/m2: log2( luminance x 100 / 12.5 ) */
    static Float32 Ev100FromLuminance( Float32 luminance );

    /** The average luminance in cd/m2 of an EV100: 12.5 / 100 x 2^ev100 */
    static Float32 LuminanceFromEv100( Float32 ev100 );

    /** The scale of the scene luminance for an exposure: 2^compensationEv / ( 1.2 x 2^ev100 ) */
    static Float32 ExposureScale( Float32 ev100, Float32 compensationEv );

    /** The EV100 of a physical camera: log2( fNumber^2 / shutterSeconds ) - log2( iso / 100 ) */
    static Float32 Ev100FromCamera( Float32 fNumber, Float32 shutterSeconds, Float32 iso );

    /**
     *  One step of the adaptation of the eye: the exposure moves towards the target by 1 - exp( -deltaSeconds x speed ) of
     *  the distance. The speed is 'speedUp' when the image gets brighter (the EV100 goes down) and 'speedDown' when it
     *  gets darker; a speed of 0 gives the target at once.
     */
    static Float32 AdaptEv100( Float32 currentEv100, Float32 targetEv100, Float32 speedUp, Float32 speedDown, Float32 deltaSeconds );

    /** The EV100 that meters an average scene luminance, kept between the limits */
    static Float32 TargetEv100( Float32 averageLuminance, Float32 minEv100, Float32 maxEv100 );

    /** The value before tonemapping of a Lambert surface: albedo / pi x illuminance (lux) x ExposureScale( ev100, compensationEv ) */
    static Float32 ExposedLambert( Float32 albedo, Float32 illuminanceLux, Float32 ev100, Float32 compensationEv );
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSUREMATH_H ? */
