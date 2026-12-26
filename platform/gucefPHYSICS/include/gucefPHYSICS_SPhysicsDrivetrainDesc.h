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

#ifndef GUCEF_PHYSICS_SPHYSICSDRIVETRAINDESC_H
#define GUCEF_PHYSICS_SPHYSICSDRIVETRAINDESC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#include "gucefPHYSICS_CTPhysicsKindTraits.h"
#define GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H
#endif /* GUCEF_PHYSICS_CTPHYSICSKINDTRAITS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EPhysicsDifferentialType
{
    PHYSICSDIFF_OPEN = 0      ,
    PHYSICSDIFF_LIMITED_SLIP  ,
    PHYSICSDIFF_LOCKED
};
typedef enum EPhysicsDifferentialType TPhysicsDifferentialType;

// GUCEF_STRUCT_JUSTIFIED: value-type engine, gearbox, differential, steering & chassis aero descriptor (design §22.3)
template < typename T >
struct SPhysicsDrivetrainDesc
{
    typedef CTPhysicsKindTraits< T > TKind;

    T m_idleRpm;
    T m_redlineRpm;
    T m_torqueCurve[ 8 ];         /**< engine torque (Nm) sampled evenly from idle to redline */
    T m_finalDriveRatio;
    UInt32 m_forwardGearCount;    /**< up to 8 */
    T m_forwardGearRatios[ 8 ];
    T m_reverseGearRatio;
    T m_shiftUpRpm;
    T m_shiftDownRpm;
    TPhysicsDifferentialType m_differentialType;
    T m_lsdBias;                  /**< limited-slip locking ratio [0..1] */
    T m_wheelbase;
    T m_trackWidth;
    T m_maxSteerAngleRad;
    T m_aeroDragCoeff;
    T m_aeroDownforceCoeff;
    T m_frontalArea;

    SPhysicsDrivetrainDesc( void )
        : m_idleRpm( TKind::FromFloat64( 900.0 ) )
        , m_redlineRpm( TKind::FromFloat64( 6500.0 ) )
        , m_finalDriveRatio( TKind::FromFloat64( 3.7 ) )
        , m_forwardGearCount( 5U )
        , m_reverseGearRatio( TKind::FromFloat64( -3.5 ) )
        , m_shiftUpRpm( TKind::FromFloat64( 5800.0 ) )
        , m_shiftDownRpm( TKind::FromFloat64( 2200.0 ) )
        , m_differentialType( PHYSICSDIFF_LIMITED_SLIP )
        , m_lsdBias( TKind::FromFloat64( 0.5 ) )
        , m_wheelbase( TKind::FromFloat64( 2.6 ) )
        , m_trackWidth( TKind::FromFloat64( 1.6 ) )
        , m_maxSteerAngleRad( TKind::FromFloat64( 0.55 ) )
        , m_aeroDragCoeff( TKind::FromFloat64( 0.32 ) )
        , m_aeroDownforceCoeff( TKind::FromFloat64( 0.25 ) )
        , m_frontalArea( TKind::FromFloat64( 2.2 ) )
    {
        const Float64 tq[ 8 ] = { 180.0, 240.0, 290.0, 320.0, 330.0, 315.0, 290.0, 250.0 };
        const Float64 gr[ 8 ] = { 3.5, 2.2, 1.5, 1.15, 0.9, 0.75, 0.65, 0.55 };
        for ( UInt32 i = 0; i < 8U; ++i )
        {
            m_torqueCurve[ i ] = TKind::FromFloat64( tq[ i ] );
            m_forwardGearRatios[ i ] = TKind::FromFloat64( gr[ i ] );
        }
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_SPHYSICSDRIVETRAINDESC_H ? */
