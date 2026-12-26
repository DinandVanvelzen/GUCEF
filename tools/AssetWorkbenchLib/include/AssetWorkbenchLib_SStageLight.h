/*
 *  AssetWorkbenchLib: one light of a stage light rig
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

#ifndef ASSETWORKBENCHLIB_SSTAGELIGHT_H
#define ASSETWORKBENCHLIB_SSTAGELIGHT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One light of a CStageLightRig. Angles say where the light comes from, seen from the origin of its rig: the azimuth is 0
 *  towards +Z (in camera space towards the viewer, a light from the camera) and positive towards +X (to the right), the
 *  elevation is positive from above. Distances are in units of the bounds radius of the content, so a rig is valid for a
 *  ring and for a building.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP SStageLight
{
    public:

    enum ELightType
    {
        LIGHTTYPE_DIRECTIONAL = 0   ,
        LIGHTTYPE_POINT             ,
        LIGHTTYPE_SPOT              ,
        LIGHTTYPE_COUNT
    };

    enum ELightSpace
    {
        LIGHTSPACE_CAMERA = 0       ,   /**< turns with the view and sits around the point the view looks at */
        LIGHTSPACE_WORLD            ,   /**< stays where it is around the centre of the content */
        LIGHTSPACE_COUNT
    };

    CORE::CString name;
    ELightType type;
    ELightSpace space;
    bool enabled;
    Float32 azimuthDegrees;         /**< -180 .. 180 */
    Float32 elevationDegrees;       /**< -90 .. 90 */
    Float32 distance;               /**< point and spot: 0.1 .. 100 bounds radii */
    Float32 colour[ 3 ];            /**< 0 .. 1, as picked (display values) */
    Float32 intensity;              /**< multiplier of the colour for the diffuse part, 0 .. 10 */
    Float32 specularFactor;         /**< specular = colour * intensity * specularFactor, 0 .. 2 */
    Float32 range;                  /**< point and spot: attenuation range in bounds radii; 0 = no attenuation */
    Float32 spotInnerDegrees;       /**< 1 .. 179, at most the outer angle */
    Float32 spotOuterDegrees;       /**< 1 .. 179 */
    bool castShadows;

    SStageLight( void );

    /**
     *  A vector from the origin of the rig towards where the light comes from, in the space of the rig: the largest of its
     *  components is 1 or -1 and all are rounded to five decimals. Angles are Float32 degrees, which cannot hold a direction
     *  to the last bit; rounded like this, a light that was made from a direction of up to five decimals with a largest
     *  component of 1 has that direction again exactly, which keeps the pictures of the seeded rigs pixel exact
     */
    void GetFromVector( Float32& x, Float32& y, Float32& z ) const;

    /** The same of unit length */
    void GetFromDirection( Float32& x, Float32& y, Float32& z ) const;

    /** Sets the azimuth and the elevation of a light that travels along (x, y, z); nothing happens for a zero vector */
    void SetTravelDirection( Float64 x, Float64 y, Float64 z );

    /** Puts every value into its range (a value that is no number becomes the default) */
    void Clamp( void );

    bool operator==( const SStageLight& other ) const;
    bool operator!=( const SStageLight& other ) const;
};

typedef GUCEF::vector< SStageLight > TStageLightVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_SSTAGELIGHT_H ? */
