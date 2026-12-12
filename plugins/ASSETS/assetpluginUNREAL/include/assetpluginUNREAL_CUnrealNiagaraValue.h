/*
 *  assetpluginUNREAL: A value of a Niagara module input as far as it can be known without running the simulation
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETPARTICLECURVE_H
#include "AssetConverterLib_CAssetParticleCurve.h"
#define ASSETCONVERTERLIB_CASSETPARTICLECURVE_H
#endif /* ASSETCONVERTERLIB_CASSETPARTICLECURVE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPARTICLEGRADIENT_H
#include "AssetConverterLib_CAssetParticleGradient.h"
#define ASSETCONVERTERLIB_CASSETPARTICLEGRADIENT_H
#endif /* ASSETCONVERTERLIB_CASSETPARTICLEGRADIENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A value of 1 to 4 components that a module input takes: the same for every particle, random within a range, or a
 *  function of the normalised age of a particle or of the loop of the emitter. A function of time is kept as samples
 *  over 0..1 (SampleCount of them); randomness as a lower and an upper value per sample. The arithmetic of the dynamic
 *  inputs works on the samples, with interval arithmetic for the ranges. A value that depends on what only the running
 *  simulation knows (another particle attribute, the camera, ...) is not known: it carries the reason.
 *
 *  A curve of a data interface is a value of its own kind: the table of the curve (its ShaderLUT) over its time range,
 *  which a dynamic input samples with another value as the time.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealNiagaraValue
{
    public:

    enum EDomain
    {
        DOMAIN_CONSTANT = 0,        /**< the same at every time */
        DOMAIN_PARTICLE_AGE,        /**< over the normalised age of a particle */
        DOMAIN_EMITTER_AGE          /**< over the normalised age of the loop of the emitter */
    };

    enum EOperation
    {
        OPERATION_ADD = 0,
        OPERATION_SUBTRACT,
        OPERATION_MULTIPLY,
        OPERATION_DIVIDE,
        OPERATION_MINIMUM,
        OPERATION_MAXIMUM
    };

    static const UInt32 SampleCount = 33;

    bool known;
    bool isCurve;                       /**< the table of a curve data interface, not a value */
    UInt32 components;
    EDomain domain;
    GUCEF::vector< Float32 > low;       /**< sample major: [ sample * components + component ] */
    GUCEF::vector< Float32 > high;
    Float32 curveMinTime;               /**< of a curve: the time of the first entry of the table */
    Float32 curveMaxTime;               /**< of a curve: the time of the last entry of the table */
    CORE::CString note;                 /**< why the value is not known, or approximations that were made */

    /** Not known */
    CUnrealNiagaraValue( void );

    static CUnrealNiagaraValue Unknown( const CORE::CString& reason );
    static CUnrealNiagaraValue Scalar( Float32 value );
    static CUnrealNiagaraValue Constant( UInt32 components, const Float32* values );
    static CUnrealNiagaraValue Random( UInt32 components, const Float32* lowValues, const Float32* highValues );
    /** The normalised time itself: 0 to 1 over the domain */
    static CUnrealNiagaraValue Ramp( EDomain domain );
    /** The table of a curve with 'components' values per entry over minTime..maxTime */
    static CUnrealNiagaraValue Curve( UInt32 components, const GUCEF::vector< Float32 >& table, Float32 minTime, Float32 maxTime );

    UInt32 GetSampleCount( void ) const;
    bool IsRandom( void ) const;
    bool IsConstantOverTime( void ) const;

    /** The lower and upper value at the sample; a value of one component gives it for every component */
    Float32 GetLow( UInt32 sample, UInt32 component ) const;
    Float32 GetHigh( UInt32 sample, UInt32 component ) const;

    /** The mean over time and over the range */
    Float32 GetAverage( UInt32 component ) const;

    /** The component 'component' as a value of one component */
    CUnrealNiagaraValue GetComponent( UInt32 component ) const;

    /** The value with 'count' components: the first ones, or the one component repeated */
    CUnrealNiagaraValue Resize( UInt32 count ) const;

    /** A value of the components of the values, one after the other */
    static CUnrealNiagaraValue Join( const GUCEF::vector< CUnrealNiagaraValue >& parts );

    /** Component wise arithmetic, a value of one component applies to every component of the other */
    static CUnrealNiagaraValue Combine( const CUnrealNiagaraValue& a, const CUnrealNiagaraValue& b, EOperation operation );

    /** a + ( b - a ) * alpha */
    static CUnrealNiagaraValue Lerp( const CUnrealNiagaraValue& a, const CUnrealNiagaraValue& b, const CUnrealNiagaraValue& alpha );

    /** Applies a function of one argument to every sample (the range is kept as the function of its ends) */
    CUnrealNiagaraValue Apply( Float32 (*function)( Float32 ) ) const;

    /** Samples the table of a curve at the times of 'time' (its first component) */
    CUnrealNiagaraValue SampleCurve( const CUnrealNiagaraValue& time ) const;

    /** The component as a particle curve: a constant, random between constants, a curve or random between curves */
    ASSETCONVERTER::CAssetParticleCurve ToCurve( UInt32 component ) const;

    /** The value as an RGBA colour (3 components get alpha 1) */
    ASSETCONVERTER::CAssetParticleGradient ToGradient( void ) const;

    /** A short text of the value for the reports */
    CORE::CString ToString( void ) const;

    private:

    /** Evaluates the value of a time domain at the sample of another (a constant at every sample) */
    Float32 LowAt( EDomain sampleDomain, UInt32 sample, UInt32 component ) const;
    Float32 HighAt( EDomain sampleDomain, UInt32 sample, UInt32 component ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H ? */
