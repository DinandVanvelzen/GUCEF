/*
 *  gucefMATERIAL: the clouds of a sky on the CPU: their density and the share of the sun light that they let through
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

#ifndef GUCEF_MATERIAL_CCLOUDFIELD_H
#define GUCEF_MATERIAL_CCLOUDFIELD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CCLOUDNOISE_H
#include "gucefMATERIAL_CCloudNoise.h"
#define GUCEF_MATERIAL_CCLOUDNOISE_H
#endif /* GUCEF_MATERIAL_CCLOUDNOISE_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_MACROS_H
#include "gucefMATERIAL_macros.h"
#define GUCEF_MATERIAL_MACROS_H
#endif /* GUCEF_MATERIAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The clouds of a sky (CSceneLookDefinition::SCloudLayer) at a time, seen from a camera: what the shaders of the sky and of the cloud
 *  shadow compute, on the CPU, and the constants that they compute it from.
 *
 *  The density comes from the shape volume of CCloudNoise with the seed CloudSeed. The wind moves the clouds by windDirection x windSpeed
 *  x time. The layer follows the curve of the ground sphere, whose centre is below the camera. Lengths are metres, up is +Y; the shape volume
 *  repeats every ShapeTile metres / shapeScale, the detail volume every DetailTile metres / shapeScale, and a cloud of density 1 has the
 *  extinction Extinction per metre times SCloudLayer::density.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CCloudField
{
    public:

    typedef CSceneLookDefinition::SCloudLayer TCloudLayer;

    static const UInt32 CloudSeed = 0x5EED;         /**< the seed of the volumes */
    static const Float32 ShapeTile;                 /**< metres: 16000 */
    static const Float32 DetailTile;                /**< metres: 1500 */
    static const Float32 Extinction;                /**< per metre: 0.04 */
    static const Float32 MaxDistance;               /**< metres along a view ray through the volumetric layer: 60000 */
    static const Float32 ForwardAnisotropy;         /**< of the forward lobe of the phase function: 0.8 */

    static const UInt32 SkyConstantCount = 5;       /**< cloudLayer, cloudShape, cloudWind, cloudAlbedo and cloudCamera */
    static const UInt32 ShadowConstantCount = 6;    /**< shadowLayer, shadowShape, shadowCamera, shadowSun, shadowMap and shadowWind */

    CCloudField( void );

    ~CCloudField();

    /** Sets the clouds over a ground sphere of 'groundSphereRadius' metres. The volumes of the first clouds in the process take seconds of CPU time */
    bool SetClouds( const TCloudLayer& clouds, Float32 groundSphereRadius, CORE::CString& problem );

    const TCloudLayer& GetClouds( void ) const;

    /** Whether there are clouds of a kind other than CLOUDS_NONE */
    bool HasClouds( void ) const;

    /** The time in seconds that the wind has moved the clouds */
    void SetTime( Float32 seconds );

    void SetCameraPosition( const Float32 position[ 3 ] );
    void GetCameraPosition( Float32 position[ 3 ] ) const;

    /** What the wind has moved the clouds by, along x and z */
    void GetWindOffset( Float32 offset[ 2 ] ) const;

    /** The density (0..1) at a place in the world without the erosion of the detail volume */
    Float32 GetDensity( const Float32 position[ 3 ] ) const;

    /**
     *  The share of the sun light that reaches a place through the clouds: e^( -optical depth ) of the density along the ray through the
     *  layer. 1 without clouds or with the sun at or below the horizon
     */
    Float32 GetTransmittance( const Float32 position[ 3 ], const Float32 sunDirection[ 3 ] ) const;

    /** The constants of GucefCloud.glsl in kilometres */
    void GetSkyConstants( Float32 constants[ SkyConstantCount ][ 4 ] ) const;

    static const char* GetSkyConstantName( UInt32 index );

    /** The constants of GucefCloudShadow_ps.glsl for a map of 'size' texels and 'extent' metres around 'centre' */
    void GetShadowConstants( const Float32 sunDirection[ 3 ], const Float32 centre[ 2 ], Float32 extent, UInt32 size, Float32 constants[ ShadowConstantCount ][ 4 ] ) const;

    static const char* GetShadowConstantName( UInt32 index );

    /** Where the ray from the camera to the sun, which has to be above the horizon, meets the bottom of the layer: the centre of the shadow map */
    void GetShadowCentre( const Float32 sunDirection[ 3 ], Float32 centre[ 2 ] ) const;

    /** The texels of the volumes in RGBA8, with CCloudNoise::DefaultShapeSize and DefaultDetailSize texels along a side. They are made once in a process */
    static bool GetVolumeTexels( const CCloudNoise::TByteVector*& shape, const CCloudNoise::TByteVector*& detail, CORE::CString& problem );

    private:

    /** The shape volume between its texels, as the filter of the GPU gives it */
    void SampleShape( Float32 u, Float32 v, Float32 w, Float32 rgba[ 4 ] ) const;

    CCloudField( const CCloudField& src );              /**< not implemented */
    CCloudField& operator=( const CCloudField& src );   /**< not implemented */

    private:

    TCloudLayer m_clouds;
    Float32 m_groundSphereRadius;
    Float32 m_time;
    Float32 m_cameraPosition[ 3 ];
    const CCloudNoise::TByteVector* m_shapeTexels;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CCLOUDFIELD_H ? */
