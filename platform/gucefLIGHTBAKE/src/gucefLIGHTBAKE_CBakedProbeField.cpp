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

#include "gucefLIGHTBAKE_CBakedProbeField.h"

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

CBakedProbeField::CBakedProbeField( void )
    : m_origin( 0.0f, 0.0f, 0.0f )
    , m_spacing( 1.0f )
    , m_countX( 0 )
    , m_countY( 0 )
    , m_countZ( 0 )
    , m_isValid()
    , m_harmonics()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CBakedProbeField::Initialize( const TVector3& origin, Float32 spacing, UInt32 countX, UInt32 countY, UInt32 countZ )
{GUCEF_TRACE;

    m_origin = origin;
    m_spacing = spacing;
    m_countX = countX;
    m_countY = countY;
    m_countZ = countZ;
    const size_t cells = (size_t) countX * countY * countZ;
    m_isValid.assign( cells, 0 );
    m_harmonics.assign( cells, MATH::CSphericalHarmonicsL2() );
}

/*-------------------------------------------------------------------------*/

void
CBakedProbeField::SetCell( UInt32 cell, bool isValid, const MATH::CSphericalHarmonicsL2& harmonics )
{GUCEF_TRACE;

    m_isValid[ cell ] = isValid ? 1 : 0;
    m_harmonics[ cell ] = harmonics;
}

/*-------------------------------------------------------------------------*/

UInt32
CBakedProbeField::GetValidCellCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_isValid.size(); ++i )
    {
        if ( 0 != m_isValid[ i ] )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

TVector3
CBakedProbeField::GetCellPosition( UInt32 cell ) const
{GUCEF_TRACE;

    const UInt32 x = cell % m_countX;
    const UInt32 y = ( cell / m_countX ) % m_countY;
    const UInt32 z = cell / ( m_countX * m_countY );
    return m_origin + TVector3( (Float32) x, (Float32) y, (Float32) z ) * m_spacing;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
