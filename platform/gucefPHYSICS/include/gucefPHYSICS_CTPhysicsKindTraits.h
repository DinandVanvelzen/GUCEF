/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

#ifndef GUCEF_MATH_CTNUMERICCONVERTER_H
#include "gucefMATH_CTNumericConverter.h"
#define GUCEF_MATH_CTNUMERICCONVERTER_H
#endif /* GUCEF_MATH_CTNUMERICCONVERTER_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Physics-specific numeric kind traits: determinism class, default tolerances in native/raw form,
 *  and exact conversions for settings authored as Float64.
 *
 *  The primary template has no definition so unsupported kinds fail to compile immediately.
 *  Specialisations are provided for Float32, Float64 and MATH::TFixed32_32 (Q32.32).
 */
template < typename T >
class CTPhysicsKindTraits;

/*-------------------------------------------------------------------------*/

template <>
class CTPhysicsKindTraits< Float32 >
{
    public:

    typedef Float32 TValue;
    typedef Float32 TRaw;
    typedef MATH::CTNumericTraits< Float32 > TMathTraits;

    enum { DeterminismClass = PHYSICSDETERMINISM_SAME_BINARY };

    static GUCEF_PHYSICS_FORCE_INLINE TPhysicsDeterminismClass GetDeterminismClass( void ) { return PHYSICSDETERMINISM_SAME_BINARY; }
    static GUCEF_PHYSICS_FORCE_INLINE const char* GetKindName( void ) { return "Float32"; }

    static GUCEF_PHYSICS_FORCE_INLINE TValue FromFloat64( Float64 value ) { return static_cast< Float32 >( value ); }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 ToFloat64( TValue value ) { return static_cast< Float64 >( value ); }
    static GUCEF_PHYSICS_FORCE_INLINE TRaw ToRaw( TValue value ) { return value; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue FromRaw( TRaw raw ) { return raw; }

    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultLinearSlop( void ) { return 0.005f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultSpeculativeDistance( void ) { return 0.020f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultSleepLinearThreshold( void ) { return 0.05f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultSleepAngularThreshold( void ) { return 0.05f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultJointDampingRatio( void ) { return 2.0f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultGravityY( void ) { return -9.81f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultMaxContactPushVelocity( void ) { return 3.0f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultRestitutionThreshold( void ) { return 1.0f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultHitEventThreshold( void ) { return 1.0f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultTimeToSleep( void ) { return 0.5f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultMaxLinearSpeed( void ) { return 400.0f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultContactHertz( void ) { return 30.0f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultContactDampingRatio( void ) { return 10.0f; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultJointHertz( void ) { return 60.0f; }
};

/*-------------------------------------------------------------------------*/

template <>
class CTPhysicsKindTraits< Float64 >
{
    public:

    typedef Float64 TValue;
    typedef Float64 TRaw;
    typedef MATH::CTNumericTraits< Float64 > TMathTraits;

    enum { DeterminismClass = PHYSICSDETERMINISM_SAME_BINARY };

    static GUCEF_PHYSICS_FORCE_INLINE TPhysicsDeterminismClass GetDeterminismClass( void ) { return PHYSICSDETERMINISM_SAME_BINARY; }
    static GUCEF_PHYSICS_FORCE_INLINE const char* GetKindName( void ) { return "Float64"; }

    static GUCEF_PHYSICS_FORCE_INLINE TValue FromFloat64( Float64 value ) { return value; }
    static GUCEF_PHYSICS_FORCE_INLINE Float64 ToFloat64( TValue value ) { return value; }
    static GUCEF_PHYSICS_FORCE_INLINE TRaw ToRaw( TValue value ) { return value; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue FromRaw( TRaw raw ) { return raw; }

    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultLinearSlop( void ) { return 0.005; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultSpeculativeDistance( void ) { return 0.020; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultSleepLinearThreshold( void ) { return 0.05; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultSleepAngularThreshold( void ) { return 0.05; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultJointDampingRatio( void ) { return 2.0; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultGravityY( void ) { return -9.81; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultMaxContactPushVelocity( void ) { return 3.0; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultRestitutionThreshold( void ) { return 1.0; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultHitEventThreshold( void ) { return 1.0; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultTimeToSleep( void ) { return 0.5; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultMaxLinearSpeed( void ) { return 400.0; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultContactHertz( void ) { return 30.0; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultContactDampingRatio( void ) { return 10.0; }
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultJointHertz( void ) { return 60.0; }
};

/*-------------------------------------------------------------------------*/

template <>
class CTPhysicsKindTraits< MATH::TFixed32_32 >
{
    public:

    typedef MATH::TFixed32_32 TValue;
    typedef Int64 TRaw;
    typedef MATH::CTNumericTraits< MATH::TFixed32_32 > TMathTraits;

    enum { DeterminismClass = PHYSICSDETERMINISM_BITEXACT };

    static GUCEF_PHYSICS_FORCE_INLINE TPhysicsDeterminismClass GetDeterminismClass( void ) { return PHYSICSDETERMINISM_BITEXACT; }
    static GUCEF_PHYSICS_FORCE_INLINE const char* GetKindName( void ) { return "TFixed32_32"; }

    /** Converts a Float64 setting value once to Q32.32 using ROUNDINGMODE_HALF_EVEN */
    static GUCEF_PHYSICS_FORCE_INLINE TValue FromFloat64( Float64 value )
    {
        TValue result;
        TValue::FromFloat64( value, CORE::ROUNDINGMODE_HALF_EVEN, result );
        return result;
    }

    static GUCEF_PHYSICS_FORCE_INLINE Float64 ToFloat64( const TValue& value ) { return value.ToFloat64(); }
    static GUCEF_PHYSICS_FORCE_INLINE TRaw ToRaw( const TValue& value ) { return value.GetRaw(); }
    static GUCEF_PHYSICS_FORCE_INLINE TValue FromRaw( TRaw raw ) { return TValue::FromRaw( raw ); }

    /* Precomputed Q32.32 raw constants (value * 2^32, rounded half-to-even) to avoid float ops on fixed paths */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultLinearSlop( void )            { return TValue::FromRaw( 21474836LL ); }       /* 0.005 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultSpeculativeDistance( void )   { return TValue::FromRaw( 85899344LL ); }       /* 4 * DefaultLinearSlop() */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultSleepLinearThreshold( void )  { return TValue::FromRaw( 214748365LL ); }      /* 0.05 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultSleepAngularThreshold( void ) { return TValue::FromRaw( 214748365LL ); }      /* 0.05 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultJointDampingRatio( void )     { return TValue::FromRaw( 5LL << 32 ); }        /* 5 (fixed world default per design §6.1) */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultGravityY( void )              { return TValue::FromRaw( -42133629174LL ); }   /* -9.81 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultMaxContactPushVelocity( void ){ return TValue::FromRaw( 3LL << 32 ); }        /* 3 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultRestitutionThreshold( void )  { return TValue::FromRaw( 1LL << 32 ); }        /* 1 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultHitEventThreshold( void )     { return TValue::FromRaw( 1LL << 32 ); }        /* 1 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultTimeToSleep( void )           { return TValue::FromRaw( 1LL << 31 ); }        /* 0.5 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultMaxLinearSpeed( void )        { return TValue::FromRaw( 400LL << 32 ); }      /* 400 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultContactHertz( void )          { return TValue::FromRaw( 30LL << 32 ); }       /* 30 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultContactDampingRatio( void )   { return TValue::FromRaw( 10LL << 32 ); }       /* 10 */
    static GUCEF_PHYSICS_FORCE_INLINE TValue DefaultJointHertz( void )            { return TValue::FromRaw( 60LL << 32 ); }       /* 60 */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */
