/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <string.h>

#include "pluginglueOGRENEXT_COgreNextObjectData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The first four values are in the vector 3, the others from the vector 7 on */
UInt32
GetUserValuePlace( UInt32 index )
{GUCEF_TRACE;

    return index < 4 ? 12 + index : 24 + index;
}

}

/*-------------------------------------------------------------------------*/

COgreNextObjectData::COgreNextObjectData( void )
{GUCEF_TRACE;

    memset( m_values, 0, sizeof( m_values ) );
    m_values[ 0 ] = 1.0f;
    m_values[ 1 ] = 1.0f;
    m_values[ 4 ] = -1.0f;
    m_values[ 11 ] = 1.0f;
    m_values[ 16 ] = 1.0f;
    m_values[ 17 ] = 1.0f;
    m_values[ 20 ] = -1.0f;
    m_values[ 21 ] = -1.0f;
    m_values[ 25 ] = -1.0f;
    m_values[ 26 ] = -1.0f;
    m_values[ 27 ] = 1.0f;
    m_values[ 41 ] = 1.0f;
    m_values[ 43 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetLightmap( Float32 scaleU, Float32 scaleV, Float32 biasU, Float32 biasV, UInt32 slice )
{GUCEF_TRACE;

    m_values[ 0 ] = scaleU;
    m_values[ 1 ] = scaleV;
    m_values[ 2 ] = biasU;
    m_values[ 3 ] = biasV;
    m_values[ 4 ] = (Float32) slice;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetLightmapDirection( Int32 slice )
{GUCEF_TRACE;

    m_values[ 20 ] = (Float32) slice;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetLightmapDirectionScale( Float32 scale )
{GUCEF_TRACE;

    m_values[ 27 ] = scale;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetLightmapOcclusion( Int32 skySlice, Int32 ambientSlice )
{GUCEF_TRACE;

    m_values[ 25 ] = (Float32) skySlice;
    m_values[ 26 ] = (Float32) ambientSlice;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetShadowMask( Float32 scaleU, Float32 scaleV, Float32 biasU, Float32 biasV, UInt32 slice, UInt32 channels )
{GUCEF_TRACE;

    m_values[ 16 ] = scaleU;
    m_values[ 17 ] = scaleV;
    m_values[ 18 ] = biasU;
    m_values[ 19 ] = biasV;
    m_values[ 21 ] = (Float32) slice;
    m_values[ 23 ] = (Float32) ( channels & 15 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetBakedUvSet( UInt32 uvSet )
{GUCEF_TRACE;

    m_values[ 22 ] = (Float32) uvSet;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetProbeRecord( UInt32 record )
{GUCEF_TRACE;

    m_values[ 5 ] = (Float32) record;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetParameterOffset( UInt32 offset )
{GUCEF_TRACE;

    m_values[ 6 ] = (Float32) offset;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextObjectData::GetParameterOffset( void ) const
{GUCEF_TRACE;

    return (UInt32) m_values[ 6 ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetFlags( UInt32 flags )
{GUCEF_TRACE;

    m_values[ 7 ] = (Float32) flags;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextObjectData::GetFlags( void ) const
{GUCEF_TRACE;

    return (UInt32) m_values[ 7 ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetFadeRange( Float32 start, Float32 end )
{GUCEF_TRACE;

    m_values[ 8 ] = start;
    m_values[ 9 ] = end;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetNearDistance( Float32 distance )
{GUCEF_TRACE;

    m_values[ 24 ] = distance;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetLevelWindow( Float32 low, Float32 high, Float32 shadowLow, Float32 shadowHigh )
{GUCEF_TRACE;

    m_values[ 40 ] = low;
    m_values[ 41 ] = high;
    m_values[ 42 ] = shadowLow;
    m_values[ 43 ] = shadowHigh;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetSway( Float32 foot, Float32 height, Float32 way, Float32 phase )
{GUCEF_TRACE;

    m_values[ 44 ] = foot;
    m_values[ 45 ] = height > 0.0f ? 1.0f / height : 0.0f;
    m_values[ 46 ] = height > 0.0f ? way : 0.0f;
    m_values[ 47 ] = phase;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetRandom( Float32 random )
{GUCEF_TRACE;

    m_values[ 10 ] = random;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetFade( Float32 fade )
{GUCEF_TRACE;

    m_values[ 11 ] = fade;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetUserValue( UInt32 index, Float32 value )
{GUCEF_TRACE;

    if ( index < UserValueCount )
        m_values[ GetUserValuePlace( index ) ] = value;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextObjectData::GetUserValue( UInt32 index ) const
{GUCEF_TRACE;

    return index < UserValueCount ? m_values[ GetUserValuePlace( index ) ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

const Float32*
COgreNextObjectData::GetValues( void ) const
{GUCEF_TRACE;

    return m_values;
}

/*-------------------------------------------------------------------------*/

void
COgreNextObjectData::SetValues( const Float32* values )
{GUCEF_TRACE;

    memcpy( m_values, values, sizeof( m_values ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
