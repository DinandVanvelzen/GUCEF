/*
 *  assetpluginBLEND: The space of custom split normals of a mesh corner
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

#include "assetpluginBLEND_CBlendLoopNormalSpace.h"

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 TwoPi = 6.28318530717958647692f;
const Float32 TrigoThreshold = 1.0f - 1.0e-4f;

Float32
SafeAcos( Float32 value )
{
    return value <= -1.0f ? 3.14159265358979323846f : ( value >= 1.0f ? 0.0f : MATH::CTNumericTraits< Float32 >::Acos( value ) );
}

Int16
UnitFloatToShort( Float32 value )
{
    const Float32 scaled = floorf( value * 32767.0f + 0.5f );
    return scaled <= -32767.0f ? (Int16) -32767 : ( scaled >= 32767.0f ? (Int16) 32767 : (Int16) scaled );
}

}

/*-------------------------------------------------------------------------*/

CBlendLoopNormalSpace::CBlendLoopNormalSpace( void )
    : m_normal( 0.0f, 0.0f, 1.0f )
    , m_ref( 1.0f, 0.0f, 0.0f )
    , m_ortho( 0.0f, 1.0f, 0.0f )
    , m_refAlpha( 0.0f )
    , m_refBeta( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBlendLoopNormalSpace::IsValid( void ) const
{GUCEF_TRACE;

    return m_refAlpha != 0.0f && m_refBeta != 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CBlendLoopNormalSpace::Define( const TVector& normal, const TVector& ref, const TVector& other, const GUCEF::vector< TVector >* edgeVectors )
{GUCEF_TRACE;

    m_normal = normal;
    m_refAlpha = m_refBeta = 0.0f;

    const Float32 dotRef = normal.Dot( ref );
    const Float32 dotOther = normal.Dot( other );
    if ( fabsf( dotRef ) >= TrigoThreshold || fabsf( dotOther ) >= TrigoThreshold )
        return;                                                     // edges along the normal: no space

    if ( GUCEF_NULL != edgeVectors && edgeVectors->size() >= 2 )
    {
        Float32 alpha = 0.0f;
        for ( size_t i=0; i<edgeVectors->size(); ++i )
            alpha += SafeAcos( normal.Dot( (*edgeVectors)[ i ] ) );
        m_refAlpha = alpha / (Float32) edgeVectors->size();
    }
    else
        m_refAlpha = ( SafeAcos( dotRef ) + SafeAcos( dotOther ) ) * 0.5f;

    // the directions projected onto the plane of the normal
    TVector refPlane = ref - normal * dotRef;
    TVector otherPlane = other - normal * dotOther;
    if ( !refPlane.TryNormalize( m_ref, 1.0e-12f ) || !otherPlane.TryNormalize( otherPlane, 1.0e-12f ) )
    {
        m_refAlpha = 0.0f;
        return;
    }
    if ( !normal.Cross( m_ref ).TryNormalize( m_ortho, 1.0e-12f ) )
    {
        m_refAlpha = 0.0f;
        return;
    }

    const Float32 dotPlanes = m_ref.Dot( otherPlane );
    if ( dotPlanes < TrigoThreshold )
    {
        const Float32 beta = SafeAcos( dotPlanes );
        m_refBeta = m_ortho.Dot( otherPlane ) < 0.0f ? TwoPi - beta : beta;
    }
    else
        m_refBeta = TwoPi;
}

/*-------------------------------------------------------------------------*/

CBlendLoopNormalSpace::TVector
CBlendLoopNormalSpace::Decode( const Int16* data ) const
{GUCEF_TRACE;

    if ( 0 == data[ 0 ] || !IsValid() )
        return m_normal;

    const Float32 alphaFactor = (Float32) data[ 0 ] / 32767.0f;
    const Float32 alpha = ( alphaFactor > 0.0f ? m_refAlpha : TwoPi - m_refAlpha ) * alphaFactor;
    const Float32 betaFactor = (Float32) data[ 1 ] / 32767.0f;

    TVector result = m_normal * MATH::CTNumericTraits< Float32 >::Cos( alpha );
    if ( 0.0f == betaFactor )
        result += m_ref * MATH::CTNumericTraits< Float32 >::Sin( alpha );
    else
    {
        const Float32 sinAlpha = MATH::CTNumericTraits< Float32 >::Sin( alpha );
        const Float32 beta = ( betaFactor > 0.0f ? m_refBeta : TwoPi - m_refBeta ) * betaFactor;
        result += m_ref * ( sinAlpha * MATH::CTNumericTraits< Float32 >::Cos( beta ) );
        result += m_ortho * ( sinAlpha * MATH::CTNumericTraits< Float32 >::Sin( beta ) );
    }
    TVector unit;
    return result.TryNormalize( unit, 1.0e-12f ) ? unit : m_normal;
}

/*-------------------------------------------------------------------------*/

void
CBlendLoopNormalSpace::Encode( const TVector& customNormal, Int16* data ) const
{GUCEF_TRACE;

    data[ 0 ] = data[ 1 ] = 0;
    if ( !IsValid() )
        return;

    const Float32 cosAlpha = m_normal.Dot( customNormal );
    const Float32 alpha = SafeAcos( cosAlpha );
    if ( alpha > m_refAlpha )
        data[ 0 ] = UnitFloatToShort( -( TwoPi - alpha ) / ( TwoPi - m_refAlpha ) );
    else
        data[ 0 ] = UnitFloatToShort( alpha / m_refAlpha );

    // the custom normal projected onto the plane of the reference edge and the orthogonal direction
    TVector plane;
    if ( !( customNormal - m_normal * cosAlpha ).TryNormalize( plane, 1.0e-12f ) )
    {
        data[ 1 ] = 0;
        return;
    }
    const Float32 cosBeta = m_ref.Dot( plane );
    if ( cosBeta < TrigoThreshold )
    {
        Float32 beta = SafeAcos( cosBeta );
        if ( m_ortho.Dot( plane ) < 0.0f )
            beta = TwoPi - beta;
        if ( beta > m_refBeta )
            data[ 1 ] = UnitFloatToShort( -( TwoPi - beta ) / ( TwoPi - m_refBeta ) );
        else
            data[ 1 ] = UnitFloatToShort( beta / m_refBeta );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
