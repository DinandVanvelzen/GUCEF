/*
 *  a gas simulation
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

#ifndef ASSETCONVERTERLIB_CASSETGASSIMULATION_H
#define ASSETCONVERTERLIB_CASSETGASSIMULATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An Eulerian gas simulation (smoke, fire on a regular grid), attached to a node (CAssetNode::gasSimulation). The
 *  members are those of the runtime definition of the gas (a gas layer of an effect): after the normalisation lengths
 *  are in metres, times in seconds, up is +Y. Axes of a source engine are mapped by ConvertSpace(). A value type.
 *
 *  The buoyancy force along up is temperatureBuoyancy * T - densityBuoyancy * D (the model of the runtime). The values
 *  of an engine are carried unchanged: the convention of their sign is stated in the report of the converter, not changed here.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetGasSimulation
{
    public:

    class ASSETCONVERTERLIB_PUBLIC_CPP STurbulence
    {
        public:

        bool enabled;
        Float32 frequency;              /**< noise cells per metre */
        Float32 speed;                  /**< noise cells per second */
        Float32 densityGain;            /**< metres per second per second */
        Float32 temperatureGain;
        Float32 densityBand[ 2 ];
        Float32 temperatureBand[ 2 ];
        Float32 bias[ 3 ];
        STurbulence( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SSource
    {
        public:

        Int32 sourceParticleSystem;     /**< index into the particle systems of the scene whose particles are the source; -1: a sphere */
        Float32 position[ 3 ];          /**< of the sphere, from the centre of the grid */
        Float32 radius;
        Float32 density;
        Float32 temperature;
        Float32 velocity[ 3 ];
        Float32 velocityMult;
        UInt32 splatCellsDensity;
        UInt32 splatCellsTemperature;
        UInt32 splatCellsVelocity;
        bool falloff;
        bool scaleByDt;
        Float32 noiseFrequency[ 2 ];
        Float32 noiseSpeed[ 2 ];
        Float32 noiseExponent[ 2 ];
        Float32 startTime;
        Float32 duration;
        SSource( void );
    };
    typedef GUCEF::vector< SSource > TSourceVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP SLight
    {
        public:

        bool enabled;
        bool fromScene;
        Float32 direction[ 3 ];         /**< from the volume towards the light */
        Float32 colour[ 3 ];
        Float32 intensity;
        Float32 shadowDensity;          /**< per unit density per metre */
        UInt32 maxSteps;
        SLight( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SRampKey
    {
        public:

        Float32 t;
        Float32 colour[ 3 ];
        SRampKey( void );
        SRampKey( Float32 time, Float32 r, Float32 g, Float32 b );
    };
    typedef GUCEF::vector< SRampKey > TRampKeyVector;
    typedef GUCEF::vector< CAssetGasSimulation > TGasSimulationVector;

    CORE::CString name;
    Float32 extents[ 3 ];
    Float32 pivot[ 3 ];
    UInt32 resolutionMaxAxis;
    Float32 lightingResMult;
    Float32 deltaTimeScale;
    bool overrideDeltaTime;
    Float32 staticDeltaTime;
    Float32 densityBuoyancy;
    Float32 temperatureBuoyancy;
    Float32 gravity[ 3 ];
    Float32 vorticityConfinement;
    Float32 velocityDissipation;
    Float32 densityDissipation;
    Float32 temperatureDissipation;
    CORE::CString dissipationModel;     /**< "exponential", "reciprocal" or "linear"; the model of the runtime */
    UInt32 pressureIterations;
    Float32 pressureRelaxation;
    bool openBoundary[ 6 ];             /**< -x +x -y +y -z +z */
    STurbulence turbulence[ 2 ];
    TSourceVector sources;
    Float32 densityRange[ 2 ];
    Float32 temperatureRange[ 2 ];
    Float32 densityGain;                /**< extinction per unit density per metre */
    Float32 densityAlbedo;
    Float32 temperatureColourGain;
    Float32 temperatureOpacityGain;
    Float32 stepSizeMult;
    TRampKeyVector temperatureRamp;
    Float32 colourTint[ 4 ];
    SLight lights[ 2 ];
    /** the source properties as read: lossless provenance for a later mapping */
    CORE::CDataNode source;

    CAssetGasSimulation( void );

    /**
     *  Converts the axes, the lengths and what has a length in its unit by the signed axis permutation 'p' (3 x 3, column
     *  major) and the unit scale (metres per source unit) of the normalisation. Accelerations scale with the unit, per
     *  length values (frequencies, extinction) with its inverse; the open faces follow the axes.
     */
    void ConvertSpace( const Float32 p[ 9 ], Float32 scale );

    bool Serialize( CORE::CDataNode& node ) const;
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETGASSIMULATION_H ? */
