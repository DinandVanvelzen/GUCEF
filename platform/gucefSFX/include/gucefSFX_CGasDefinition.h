/*
 *  gucefSFX: GUCEF module providing engine independent definitions of special effects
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

#ifndef GUCEF_SFX_CGASDEFINITION_H
#define GUCEF_SFX_CGASDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_SFX_MACROS_H
#include "gucefSFX_macros.h"
#define GUCEF_SFX_MACROS_H
#endif /* GUCEF_SFX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How a quantity fades with time: x' = f( x, rate, dt ) */
enum EGasDissipationModel
{
    GASDISSIPATION_EXPONENTIAL = 0  ,   /**< x * exp( -rate * dt ) */
    GASDISSIPATION_RECIPROCAL       ,   /**< x / ( 1 + rate * dt ) */
    GASDISSIPATION_LINEAR           ,   /**< max( 0, x - rate * dt ) for scalars, the magnitude shrinks by rate * dt for velocity */

    GASDISSIPATION_COUNT
};
typedef enum EGasDissipationModel TGasDissipationModel;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The definition of an Eulerian gas simulation (smoke and fire on a regular grid: Stam stable fluids with the
 *  buoyancy and vorticity confinement of Fedkiw et al. 2001) and of how it is drawn. All values are in metres,
 *  seconds and kilograms-free model units: densities and temperatures are unit-less amounts per cell.
 *
 *  The grid lies in the frame of its layer: it is centred on 'pivot' and spans 'extents'. Up is +Y. Cells are cubic;
 *  the longest axis has resolutionMaxAxis cells.
 *
 *  Model, per step with the time step dt (see GetTimeStep()):
 *    force      u += dt * up * ( temperatureBuoyancy * T - densityBuoyancy * D ) + dt * gravity
 *    confine    u += dt * vorticityConfinement * dx * ( N x curl u ),  N = grad|curl u| / ( |grad|curl u|| + 1e-6 )
 *    turbulence u += dt * ( densityGain * band( D, densityBand ) + temperatureGain * band( T, temperatureBand ) )
 *                      * curlnoise( x * frequency + t * speed + bias ), per turbulence entry that is enabled
 *    project    pressureIterations weighted Jacobi sweeps with pressureRelaxation, u -= grad p
 *    advect     semi-Lagrangian, trilinear, of u, then of D and T by the projected u
 *    dissipate  by the dissipation model of the rate of velocity, density and temperature
 */
class GUCEF_SFX_PUBLIC_CPP CGasDefinition : public CORE::CIDataNodeSerializable
{
    public:

    /** A turbulence band: curl noise whose strength follows the density and the temperature */
    class GUCEF_SFX_PUBLIC_CPP STurbulence
    {
        public:

        bool enabled;
        Float32 frequency;                  /**< noise cells per metre */
        Float32 speed;                      /**< noise cells per second */
        Float32 densityGain;                /**< velocity change in metres per second per second at full density band */
        Float32 temperatureGain;
        Float32 densityBand[ 2 ];           /**< density from which the band starts and at which it is full */
        Float32 temperatureBand[ 2 ];
        Float32 bias[ 3 ];                  /**< offset of the noise coordinates, in noise cells */
        STurbulence( void );
    };

    /**
     *  Adds gas to the grid: a sphere, or the particles of a PARTICLE layer of the same effect (a source particle puts
     *  its amounts into the cells around it).
     */
    class GUCEF_SFX_PUBLIC_CPP SSource
    {
        public:

        CORE::CString particleLayer;        /**< name of a PARTICLE layer of the effect; empty: the sphere */
        Float32 position[ 3 ];              /**< centre of the sphere, in the frame of the grid */
        Float32 radius;                     /**< of the sphere, metres */
        Float32 density;                    /**< amount per second of the sphere or of a source particle */
        Float32 temperature;
        Float32 velocity[ 3 ];              /**< velocity the source adds, metres per second */
        Float32 velocityMult;               /**< factor of the velocity of a source particle that is added to the gas */
        UInt32 splatCellsDensity;           /**< radius of a source particle's splat in cells, per quantity */
        UInt32 splatCellsTemperature;
        UInt32 splatCellsVelocity;
        bool falloff;                       /**< the weight falls as ( 1 - r / R )^2 towards the edge of a sphere or splat */
        bool scaleByDt;                     /**< the amounts are per second: multiplied by the time step */
        Float32 noiseFrequency[ 2 ];        /**< value noise factors of the sphere, cells per metre */
        Float32 noiseSpeed[ 2 ];            /**< noise cells per second */
        Float32 noiseExponent[ 2 ];         /**< factor = noise ^ exponent; 0: no noise */
        Float32 startTime;                  /**< seconds after the layer starts */
        Float32 duration;                   /**< seconds; <= 0: until the layer ends */
        SSource( void );
    };

    class GUCEF_SFX_PUBLIC_CPP SLight
    {
        public:

        bool enabled;
        bool fromScene;                     /**< the direction and colour come from the scene's directional light */
        Float32 direction[ 3 ];             /**< from the volume towards the light */
        Float32 colour[ 3 ];
        Float32 intensity;
        Float32 shadowDensity;              /**< optical depth per unit density per metre: tau = exp( -shadowDensity * sum( D * ds ) ) */
        UInt32 maxSteps;                    /**< of the march toward the light, per cell */
        SLight( void );
    };

    /** A key of the temperature ramp: the colour of the emission at the normalised temperature t */
    class GUCEF_SFX_PUBLIC_CPP SRampKey
    {
        public:

        Float32 t;
        Float32 colour[ 3 ];
        SRampKey( void );
        SRampKey( Float32 t, Float32 r, Float32 g, Float32 b );
    };
    typedef GUCEF::vector< SRampKey > TRampKeyVector;
    typedef GUCEF::vector< SSource > TSourceVector;

    /** The most cells along the longest axis of a grid that a player makes unless it is told otherwise (CEffectPlayer::SetGasMaxCellsPerAxis()) */
    static const UInt32 DefaultMaxCellsPerAxis = 64;

    static const UInt32 LightCount = 2;
    static const UInt32 TurbulenceCount = 2;

    Float32 m_extents[ 3 ];                   /**< metres: the size of the grid */
    Float32 m_pivot[ 3 ];                     /**< metres: the centre of the grid in the frame of the layer */
    UInt32 m_resolutionMaxAxis;               /**< cells along the longest axis */
    Float32 m_lightingResMult;                /**< resolution of the light transmittance grid relative to the grid */
    Float32 m_deltaTimeScale;
    bool m_overrideDeltaTime;                 /**< the time step is staticDeltaTime instead of the time of the frame */
    Float32 m_staticDeltaTime;
    Float32 m_densityBuoyancy;                /**< see the model: a positive value pulls density down */
    Float32 m_temperatureBuoyancy;
    Float32 m_gravity[ 3 ];                   /**< metres per second per second, added to the velocity */
    Float32 m_vorticityConfinement;
    Float32 m_velocityDissipation;
    Float32 m_densityDissipation;
    Float32 m_temperatureDissipation;
    TGasDissipationModel m_dissipationModel;
    UInt32 m_pressureIterations;
    Float32 m_pressureRelaxation;
    bool m_openBoundary[ 6 ];                 /**< -x +x -y +y -z +z: open faces let gas leave (pressure 0); closed ones stop it */
    STurbulence m_turbulence[ 2 ];
    TSourceVector m_sources;

    // drawing
    Float32 m_densityRange[ 2 ];              /**< density that is clear and density that is fully opaque scale, for the display */
    Float32 m_temperatureRange[ 2 ];          /**< temperature mapped to ramp 0 and ramp 1 */
    Float32 m_densityGain;                    /**< extinction per unit density per metre */
    Float32 m_densityAlbedo;                  /**< scattering albedo of the lit smoke */
    Float32 m_temperatureColourGain;          /**< factor of the emission colour */
    Float32 m_temperatureOpacityGain;         /**< extinction per unit of the normalised temperature per metre, added */
    Float32 m_stepSizeMult;                   /**< of the march step, in cells */
    TRampKeyVector m_temperatureRamp;
    Float32 m_colourTint[ 4 ];
    SLight m_lights[ 2 ];

    CGasDefinition( void );
    CGasDefinition( const CGasDefinition& src );
    virtual ~CGasDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CGasDefinition& operator=( const CGasDefinition& src );

    /**
     *  Extents above zero, a resolution of at least 4, finite numbers, a unit enum within range, a ramp of keys with
     *  rising t, lights with a direction. That a source names an existing layer is checked by the effect.
     */
    bool Validate( CORE::CString& problem ) const;

    /** The time step of a frame of 'frameDt' seconds: ( overrideDeltaTime ? staticDeltaTime : frameDt ) * deltaTimeScale */
    Float32 GetTimeStep( Float32 frameDt ) const;

    /** The colour of the temperature ramp at t in 0..1 (clamped); the ramp keys are in rising t */
    void GetRampColour( Float32 t, Float32 rgb[ 3 ] ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* DissipationModelToString( TGasDissipationModel model );
    static bool StringToDissipationModel( const CORE::CString& str, TGasDissipationModel& model );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SFX_CGASDEFINITION_H ? */
