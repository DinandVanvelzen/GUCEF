/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#include <math.h>

#include "gucefLIGHTBAKE_CBakeSky.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBakeSky::CBakeSky( void )
    : m_kind( SKYKIND_CONSTANT )
    , m_constant( 0.0f, 0.0f, 0.0f )
    , m_intensity( 1.0f )
    , m_harmonics()
    , m_cubeSize( 0 )
    , m_cube()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CBakeSky::SetConstant( const TVector3& radiance )
{GUCEF_TRACE;

    m_kind = SKYKIND_CONSTANT;
    m_constant = radiance;
}

/*-------------------------------------------------------------------------*/

void
CBakeSky::SetSphericalHarmonics( const MATH::CSphericalHarmonicsL2& harmonics )
{GUCEF_TRACE;

    m_kind = SKYKIND_SH;
    m_harmonics = harmonics;
}

/*-------------------------------------------------------------------------*/

bool
CBakeSky::SetCube( UInt32 size, const Float32* faces )
{GUCEF_TRACE;

    if ( 0 == size || GUCEF_NULL == faces )
        return false;
    m_kind = SKYKIND_CUBE;
    m_cubeSize = size;
    m_cube.assign( faces, faces + (size_t) 6 * size * size * 4 );
    return true;
}

/*-------------------------------------------------------------------------*/

TVector3
CBakeSky::Evaluate( const TVector3& direction ) const
{GUCEF_TRACE;

    switch ( m_kind )
    {
        case SKYKIND_SH:
        {
            Float32 rgb[ 3 ];
            m_harmonics.EvaluateRadiance( direction.x, direction.y, direction.z, rgb );
            return TVector3( rgb[ 0 ], rgb[ 1 ], rgb[ 2 ] ) * m_intensity;
        }
        case SKYKIND_CUBE:
        {
            const Float32 ax = fabsf( direction.x );
            const Float32 ay = fabsf( direction.y );
            const Float32 az = fabsf( direction.z );
            UInt32 face;
            Float32 u, v, major;
            if ( ax >= ay && ax >= az )
            {
                major = ax;
                if ( direction.x >= 0.0f ) { face = 0; u = -direction.z; v = -direction.y; }
                else                       { face = 1; u =  direction.z; v = -direction.y; }
            }
            else if ( ay >= az )
            {
                major = ay;
                if ( direction.y >= 0.0f ) { face = 2; u = direction.x; v =  direction.z; }
                else                       { face = 3; u = direction.x; v = -direction.z; }
            }
            else
            {
                major = az;
                if ( direction.z >= 0.0f ) { face = 4; u =  direction.x; v = -direction.y; }
                else                       { face = 5; u = -direction.x; v = -direction.y; }
            }
            u /= major;
            v /= major;
            Int32 x = (Int32) ( ( u * 0.5f + 0.5f ) * (Float32) m_cubeSize );
            Int32 y = (Int32) ( ( v * 0.5f + 0.5f ) * (Float32) m_cubeSize );
            const Int32 last = (Int32) m_cubeSize - 1;
            if ( x < 0 ) x = 0; else if ( x > last ) x = last;
            if ( y < 0 ) y = 0; else if ( y > last ) y = last;
            const Float32* texel = &m_cube[ ( ( (size_t) face * m_cubeSize + (size_t) y ) * m_cubeSize + (size_t) x ) * 4 ];
            return TVector3( texel[ 0 ], texel[ 1 ], texel[ 2 ] ) * m_intensity;
        }
        default:
            return m_constant * m_intensity;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
