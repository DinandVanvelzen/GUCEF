/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CBLENDSPACEINPUTFILTER_H
#define GUCEF_ANIMATION_CBLENDSPACEINPUTFILTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Smooths one input of a blend space over time.
 *
 *  Window types (average, linear, cubic, easeInOut) keep the updates younger than the filter time: an update ages with
 *  the time that passed since, alpha = 1 - age / time, and the output is the sum of c * value over the sum of c, with
 *  c = 1 (average), alpha (linear), alpha^3 (cubic) or alpha^2 * ( 3 - 2 * alpha ) (easeInOut). An update older than
 *  the time, or older than 1e-6 s short of it (so that equal steps do not depend on the rounding of the clock), leaves
 *  the window. The window holds at most 'maxSamples' updates; the oldest is dropped when it is full.
 *
 *  Exponential: value += ( input - value ) * ( 1 - exp( -dt / time ) ).
 *
 *  SpringDamper: a spring with undamped angular frequency omega = 2 * pi / time and damping ratio zeta pulls the value
 *  towards the input; the update integrates the spring in closed form for an input that is constant over the step
 *  (under, critically and over damped), then limits the speed of the value to maxSpeed when that is above 0.
 *
 *  A filter with time 0 or type TYPE_NONE returns its input. Setup() allocates; Update() does not.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CBlendSpaceInputFilter
{
    public:

    enum EType
    {
        TYPE_NONE = 0   ,
        TYPE_AVERAGE    ,
        TYPE_LINEAR     ,
        TYPE_CUBIC      ,
        TYPE_EASEINOUT  ,
        TYPE_EXPONENTIAL,
        TYPE_SPRINGDAMPER
    };

    CBlendSpaceInputFilter( void );

    /** maxSamples: history capacity of the window types (the oldest are dropped when full) */
    void Setup( EType type, Float32 time, Float32 dampingRatio, Float32 maxSpeed, UInt32 maxSamples = 64 );

    /** The history becomes one sample of 'value', the rate of the spring 0 */
    void Reset( Float32 value );

    /** The first update after Setup() or Reset() returns the input and makes it the history */
    Float32 Update( Float32 input, Float32 deltaTime ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    EType GetType( void ) const;

    bool IsActive( void ) const;

    /** "none", "average", "linear", "cubic", "easeInOut", "exponential" and "springDamper", without regard to case */
    static bool FromString( const CORE::CString& name, EType& type );

    private:

    void IntegrateSpring( Float32 input, Float64 deltaTime ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< Float64 > TFloat64Vector;

    EType m_type;
    Float64 m_time;
    Float64 m_dampingRatio;
    Float64 m_maxSpeed;
    TFloat64Vector m_ageClock;          /**< ring: the clock value of every update held */
    TFloat64Vector m_values;            /**< ring: the value of every update held */
    UInt32 m_first;                     /**< index of the oldest update in the ring */
    UInt32 m_count;
    Float64 m_now;
    Float64 m_value;                    /**< exponential and spring */
    Float64 m_rate;                     /**< spring */
    bool m_primed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CBLENDSPACEINPUTFILTER_H ? */
