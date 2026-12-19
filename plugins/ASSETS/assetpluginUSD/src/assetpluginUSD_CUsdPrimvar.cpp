/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include "assetpluginUSD_CUsdPrimvar.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdPrimvar::CUsdPrimvar( void )
    : m_interpolation( INTERPOLATION_CONSTANT )
    , m_tupleSize( 1 )
    , m_values()
    , m_indices()
    , m_hasIndices( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUsdPrimvar::ParseInterpolation( const CORE::CString& text, EInterpolation& out )
{GUCEF_TRACE;

    if ( text == "constant" )
        out = INTERPOLATION_CONSTANT;
    else if ( text == "uniform" )
        out = INTERPOLATION_UNIFORM;
    else if ( text == "varying" )
        out = INTERPOLATION_VARYING;
    else if ( text == "vertex" )
        out = INTERPOLATION_VERTEX;
    else if ( text == "faceVarying" )
        out = INTERPOLATION_FACEVARYING;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrimvar::Read( const CUsdPrim& prim, const CORE::CString& property, UInt32 tupleSize, EInterpolation defaultInterpolation )
{GUCEF_TRACE;

    m_values.clear();
    m_indices.clear();
    m_hasIndices = false;
    m_tupleSize = tupleSize > 0 ? tupleSize : 1;
    m_interpolation = defaultInterpolation;
    if ( !CUsdAttributeReader::GetNumbers( prim, property, m_values ) || m_values.size() < m_tupleSize )
    {
        m_values.clear();
        return false;
    }
    CUsdValue interpolation;
    if ( prim.GetPropertyMetadata( property, "interpolation", interpolation ) )
        ParseInterpolation( interpolation.GetString(), m_interpolation );
    m_hasIndices = CUsdAttributeReader::GetIntegers( prim, property + ":indices", m_indices );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPrimvar::IsValid( void ) const
{GUCEF_TRACE;

    return !m_values.empty();
}

/*-------------------------------------------------------------------------*/

CUsdPrimvar::EInterpolation
CUsdPrimvar::GetInterpolation( void ) const
{GUCEF_TRACE;

    return m_interpolation;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdPrimvar::GetElementCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_values.size() / m_tupleSize );
}

/*-------------------------------------------------------------------------*/

Int64
CUsdPrimvar::FindElement( UInt32 corner, UInt32 point, UInt32 face ) const
{GUCEF_TRACE;

    Int64 slot = 0;
    switch ( m_interpolation )
    {
        case INTERPOLATION_CONSTANT:    slot = 0; break;
        case INTERPOLATION_UNIFORM:     slot = face; break;
        case INTERPOLATION_FACEVARYING: slot = corner; break;
        default:                        slot = point; break;
    }
    if ( m_hasIndices )
    {
        if ( slot < 0 || slot >= (Int64) m_indices.size() )
            return -1;
        slot = m_indices[ (size_t) slot ];
    }
    if ( slot < 0 || slot >= (Int64) GetElementCount() )
        return -1;
    return slot;
}

/*-------------------------------------------------------------------------*/

Float64
CUsdPrimvar::GetNumber( UInt32 element, UInt32 component ) const
{GUCEF_TRACE;

    const size_t index = (size_t) element * m_tupleSize + component;
    return index < m_values.size() ? m_values[ index ] : 0.0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
