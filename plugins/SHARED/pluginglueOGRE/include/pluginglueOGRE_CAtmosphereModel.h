/*
 *  pluginglueOGRE: the atmosphere on the CPU: transmittance, the colour of the sun and the position of the sun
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHEREMODEL_H
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHEREMODEL_H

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
 *  The atmosphere model of the sky (Hillaire 2020: a planet with Rayleigh and Mie scattering and an absorbing ozone
 *  layer) on the CPU: the transmittance along a ray, which gives the colour of the sun at the camera, and the position of
 *  the sun for a time of day. The sky shaders use the same model through look up tables; this class is what the tests
 *  and the sun light of CSceneLook use. Altitudes and distances are metres, angles are radians.
 *
 *  The optical depth along a ray is the numeric integral (2048 midpoint steps) of the extinction of the Rayleigh layer
 *  (exponential density), the Mie layer (exponential density, scattering plus absorption) and the ozone layer (a tent
 *  profile with its tip at 'ozoneTipAltitude' and reaching 'ozoneWidth' to either side).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CAtmosphereModel
{
    public:

    typedef CSceneLookDefinition::SSky TSky;

    /**
     *  The transmittance (per colour channel) from a point at 'altitude' metres above the surface along a ray at
     *  'elevation' radians above the horizon (pi / 2: straight up) to the top of the atmosphere; a ray that hits the
     *  planet has a transmittance of zero. Numeric integration of the optical depth.
     */
    static bool Transmittance( const TSky& sky, Float32 altitude, Float32 elevation, Float32 rgb[ 3 ], CORE::CString& problem );

    /** The colour of the sun at the camera: 'sourceColour' times the transmittance towards the sun */
    static bool SunColour( const TSky& sky, Float32 altitude, Float32 sunElevation, const Float32 sourceColour[ 3 ], Float32 rgb[ 3 ], CORE::CString& problem );

    /**
     *  The position of the sun (the NOAA simplified solar position): for the local solar time in hours, the latitude in
     *  degrees and the day of the year (1..366) the elevation above the horizon and the azimuth from north, clockwise,
     *  in radians.
     */
    static bool SolarPosition( Float32 localSolarHours, Float32 latitudeDegrees, UInt32 dayOfYear, Float32& elevation, Float32& azimuth, CORE::CString& problem );

    /**
     *  The luminance of all scattering orders above one at 'altitude' for the sun at 'cosSunZenith' (cosine of its zenith
     *  angle), per unit of sun illuminance above the atmosphere: Hillaire 2020, the second order luminance L2 of an
     *  isotropic medium and its transfer f averaged over 64 directions of equal solid angle, L2 / ( 1 - f ), with the sun
     *  reflected by the ground with its albedo. Times 'multiScattering' of the sky. The value the multiple scattering table
     *  of CAtmosphereLuts holds.
     */
    static bool MultipleScattering( const TSky& sky, Float32 altitude, Float32 cosSunZenith, Float32 rgb[ 3 ], CORE::CString& problem );

    /**
     *  The luminance of the sky (without the sun disc) seen from 'altitude' metres in the unit direction 'view' (up is +Y)
     *  with the sun in the unit direction 'sun', per unit of sun illuminance above the atmosphere: single scattering with
     *  the Rayleigh phase and the Henyey-Greenstein phase of the Mie anisotropy plus the multiple scattering
     *  (MultipleScattering()), integrated to the top of the atmosphere or the ground in 'steps' steps. The reference for
     *  the sky view table and the aerial perspective of CAtmosphereLuts; 'maxDistance' metres (0: none) ends the ray as
     *  the aerial perspective does, 'transmittance' (may be NULL) gets the transmittance along the ray.
     */
    static bool SkyLuminance( const TSky& sky, Float32 altitude, const Float32 view[ 3 ], const Float32 sun[ 3 ], Float32 maxDistance,
                              UInt32 steps, Float32 rgb[ 3 ], Float32* transmittance, CORE::CString& problem );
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHEREMODEL_H ? */
