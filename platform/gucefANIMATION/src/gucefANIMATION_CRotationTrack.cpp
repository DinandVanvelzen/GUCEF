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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefANIMATION_CRotationTrack.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CRotationTrack::AreValidRotations( const MATH::TFloat32Quaternion* values, UInt32 count )
{GUCEF_TRACE;

    if ( GUCEF_NULL == values || 0 == count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        // false for NaN and infinity as well as for the zero quaternion
        const Float32 squaredLength = values[ i ].Dot( values[ i ] );
        if ( !( squaredLength > 1.0e-12f && squaredLength <= 1.0e12f ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRotationTrack::NormalizeValues( bool makeContinuous )
{GUCEF_TRACE;

    TValueVector& values = GetMutableValues();
    for ( size_t i=0; i<values.size(); ++i )
    {
        // a value that is already of unit length stays bit for bit as it is, so data survives round trips
        const Float32 squaredLength = values[ i ].Dot( values[ i ] );
        if ( squaredLength < 0.99999f || squaredLength > 1.00001f )
            values[ i ] = values[ i ].Normalized();
        if ( makeContinuous && i > 0 && values[ i-1 ].Dot( values[ i ] ) < 0.0f )
            values[ i ] = -values[ i ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CRotationTrack::SetConstant( const MATH::TFloat32Quaternion& value )
{GUCEF_TRACE;

    if ( !AreValidRotations( &value, 1 ) )
        return false;
    AssignConstant( value );
    NormalizeValues( false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRotationTrack::SetUniform( Float32 frameRate, const MATH::TFloat32Quaternion* values, UInt32 count )
{GUCEF_TRACE;

    if ( !AreValidRotations( values, count ) || !AssignUniform( frameRate, values, count ) )
        return false;
    NormalizeValues( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRotationTrack::SetKeyedLinear( const Float32* times, const MATH::TFloat32Quaternion* values, UInt32 count )
{GUCEF_TRACE;

    if ( !AreValidRotations( values, count ) || !AssignKeyed( ANIMATIONTRACKENCODING_KEYED_LINEAR, times, values, count ) )
        return false;
    NormalizeValues( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRotationTrack::SetKeyedStep( const Float32* times, const MATH::TFloat32Quaternion* values, UInt32 count )
{GUCEF_TRACE;

    if ( !AreValidRotations( values, count ) || !AssignKeyed( ANIMATIONTRACKENCODING_KEYED_STEP, times, values, count ) )
        return false;
    NormalizeValues( false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRotationTrack::SetKeyedCubic( const Float32* times                        ,
                               const MATH::TFloat32Quaternion* inTangents  ,
                               const MATH::TFloat32Quaternion* values      ,
                               const MATH::TFloat32Quaternion* outTangents ,
                               UInt32 count                                )
{GUCEF_TRACE;

    if ( !AreValidRotations( values, count ) || GUCEF_NULL == inTangents || GUCEF_NULL == outTangents )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32 inLength = inTangents[ i ].Dot( inTangents[ i ] );
        const Float32 outLength = outTangents[ i ].Dot( outTangents[ i ] );
        if ( !( inLength >= 0.0f && inLength <= 1.0e24f ) || !( outLength >= 0.0f && outLength <= 1.0e24f ) )
            return false;
    }
    return AssignCubic( times, inTangents, values, outTangents, count );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
