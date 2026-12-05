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

#include "gucefANIMATION_CVectorTrack.h"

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
CVectorTrack::AreFiniteVectors( const MATH::TFloat32Vector3D* values, UInt32 count )
{GUCEF_TRACE;

    if ( GUCEF_NULL == values || 0 == count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        // x - x is 0 for every finite value only
        if ( !( 0.0f == values[ i ].x - values[ i ].x && 0.0f == values[ i ].y - values[ i ].y && 0.0f == values[ i ].z - values[ i ].z ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVectorTrack::SetConstant( const MATH::TFloat32Vector3D& value )
{GUCEF_TRACE;

    if ( !AreFiniteVectors( &value, 1 ) )
        return false;
    AssignConstant( value );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVectorTrack::SetUniform( Float32 frameRate, const MATH::TFloat32Vector3D* values, UInt32 count )
{GUCEF_TRACE;

    return AreFiniteVectors( values, count ) && AssignUniform( frameRate, values, count );
}

/*-------------------------------------------------------------------------*/

bool
CVectorTrack::SetKeyedLinear( const Float32* times, const MATH::TFloat32Vector3D* values, UInt32 count )
{GUCEF_TRACE;

    return AreFiniteVectors( values, count ) && AssignKeyed( ANIMATIONTRACKENCODING_KEYED_LINEAR, times, values, count );
}

/*-------------------------------------------------------------------------*/

bool
CVectorTrack::SetKeyedStep( const Float32* times, const MATH::TFloat32Vector3D* values, UInt32 count )
{GUCEF_TRACE;

    return AreFiniteVectors( values, count ) && AssignKeyed( ANIMATIONTRACKENCODING_KEYED_STEP, times, values, count );
}

/*-------------------------------------------------------------------------*/

bool
CVectorTrack::SetKeyedCubic( const Float32* times                      ,
                             const MATH::TFloat32Vector3D* inTangents  ,
                             const MATH::TFloat32Vector3D* values      ,
                             const MATH::TFloat32Vector3D* outTangents ,
                             UInt32 count                              )
{GUCEF_TRACE;

    return AreFiniteVectors( values, count ) && AreFiniteVectors( inTangents, count ) && AreFiniteVectors( outTangents, count ) &&
           AssignCubic( times, inTangents, values, outTangents, count );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
