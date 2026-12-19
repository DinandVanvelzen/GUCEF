/*
 *  assetpluginBLEND: One element of a Blender metaball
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

#include "assetpluginBLEND_CBlendMetaElement.h"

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

// MetaElem.flag
static const Int64 FlagNegative = 2;
static const Int64 FlagHidden = 8;

/** The part of a coordinate that lies outside of [ -extent, extent ] */
Float32
Outside( Float32 value, Float32 extent )
{
    if ( value > extent )
        return value - extent;
    if ( value < -extent )
        return value + extent;
    return 0.0f;
}

}

/*-------------------------------------------------------------------------*/

CBlendMetaElement::CBlendMetaElement( void )
    : m_kind( KIND_BALL )
    , m_isNegative( false )
    , m_isHidden( false )
    , m_radius( 1.0f )
    , m_stiffness( 2.0f )
    , m_toLocal()
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
    {
        m_centre[ a ] = 0.0f;
        m_extent[ a ] = 1.0f;
    }
}

/*-------------------------------------------------------------------------*/

bool
CBlendMetaElement::Read( const CBlendStructView& element, const MATH::TFloat32Matrix4D& toBasis )
{GUCEF_TRACE;

    if ( !element.IsValid() || element.GetStructName() != "MetaElem" )
        return false;
    const Int64 kind = element.GetInt( "type" );
    if ( kind < KIND_BALL || kind > KIND_CUBE )
        return false;
    m_kind = (TKind) kind;
    const Int64 flags = element.GetInt( "flag" );
    m_isNegative = 0 != ( flags & FlagNegative );
    m_isHidden = 0 != ( flags & FlagHidden );
    m_stiffness = (Float32) element.GetFloat( "s", 2.0 );

    Float32 position[ 3 ] = { 0, 0, 0 };
    position[ 0 ] = (Float32) element.GetFloat( "x" );
    position[ 1 ] = (Float32) element.GetFloat( "y" );
    position[ 2 ] = (Float32) element.GetFloat( "z" );
    Float32 quat[ 4 ] = { 1, 0, 0, 0 };
    element.GetFloats( "quat", quat, 4 );
    Float32 extent[ 3 ] = { 1, 1, 1 };
    extent[ 0 ] = (Float32) element.GetFloat( "expx", 1.0 );
    extent[ 1 ] = (Float32) element.GetFloat( "expy", 1.0 );
    extent[ 2 ] = (Float32) element.GetFloat( "expz", 1.0 );
    const Float32 radius = (Float32) element.GetFloat( "rad", 2.0 );
    if ( !( radius > 0.0f ) || !( radius < 1.0e9f ) )
        return false;

    // the element in the space of the surface: the rotation and position of the element after the placement of its object
    const MATH::TFloat32Matrix4D own = MATH::TFloat32Matrix4D::FromTRS( MATH::TFloat32Vector3D( position[ 0 ], position[ 1 ], position[ 2 ] ),
                                                                         MATH::TFloat32Quaternion::FromWXYZ( quat[ 0 ], quat[ 1 ], quat[ 2 ], quat[ 3 ] ).Normalized(), MATH::TFloat32Vector3D::One() );
    MATH::TFloat32Vector3D translation, scale;
    MATH::TFloat32Quaternion rotation;
    if ( !( toBasis * own ).Decompose( translation, rotation, scale ) )
        return false;
    m_centre[ 0 ] = translation.x; m_centre[ 1 ] = translation.y; m_centre[ 2 ] = translation.z;
    const Float32 scales[ 3 ] = { fabsf( scale.x ), fabsf( scale.y ), fabsf( scale.z ) };
    for ( UInt32 a=0; a<3; ++a )
        m_extent[ a ] = extent[ a ] * scales[ a ];
    m_radius = radius * powf( scales[ 0 ] * scales[ 1 ] * scales[ 2 ], 1.0f / 3.0f );
    if ( !( m_radius > 0.0f ) )
        return false;
    m_toLocal = MATH::TFloat32Matrix4D::FromTRS( translation, rotation, MATH::TFloat32Vector3D::One() ).InverseRigid();
    return true;
}

/*-------------------------------------------------------------------------*/

CBlendMetaElement::TKind
CBlendMetaElement::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

bool
CBlendMetaElement::IsNegative( void ) const
{GUCEF_TRACE;

    return m_isNegative;
}

/*-------------------------------------------------------------------------*/

bool
CBlendMetaElement::IsHidden( void ) const
{GUCEF_TRACE;

    return m_isHidden;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendMetaElement::GetRadius( void ) const
{GUCEF_TRACE;

    return m_radius;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendMetaElement::GetStiffness( void ) const
{GUCEF_TRACE;

    return m_stiffness;
}

/*-------------------------------------------------------------------------*/

void
CBlendMetaElement::GetCentre( Float32* centre ) const
{GUCEF_TRACE;

    for ( UInt32 a=0; a<3; ++a )
        centre[ a ] = m_centre[ a ];
}

/*-------------------------------------------------------------------------*/

Float32
CBlendMetaElement::GetReach( void ) const
{GUCEF_TRACE;

    // the core of the shape reaches as far as its extent; an ellipsoid stretches the radius along the axes
    Float32 reach = m_radius;
    switch ( m_kind )
    {
        case KIND_TUBE:      reach += m_extent[ 0 ]; break;
        case KIND_PLANE:     reach += m_extent[ 0 ] > m_extent[ 1 ] ? m_extent[ 0 ] : m_extent[ 1 ]; break;
        case KIND_CUBE:      reach += sqrtf( m_extent[ 0 ] * m_extent[ 0 ] + m_extent[ 1 ] * m_extent[ 1 ] + m_extent[ 2 ] * m_extent[ 2 ] ); break;
        case KIND_ELLIPSOID: { const Float32 widest = m_extent[ 0 ] > m_extent[ 1 ] ? m_extent[ 0 ] : m_extent[ 1 ]; reach = m_radius * ( widest > m_extent[ 2 ] ? widest : m_extent[ 2 ] ); break; }
        default: break;
    }
    return reach;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendMetaElement::GetDensity( Float32 x, Float32 y, Float32 z ) const
{GUCEF_TRACE;

    const MATH::TFloat32Matrix4D::TPoint local = m_toLocal.TransformPoint( MATH::TFloat32Matrix4D::TPoint( x, y, z ) );
    Float32 d[ 3 ] = { local.x, local.y, local.z };
    switch ( m_kind )
    {
        case KIND_TUBE:
        {
            d[ 0 ] = Outside( d[ 0 ], m_extent[ 0 ] );
            break;
        }
        case KIND_PLANE:
        {
            d[ 0 ] = Outside( d[ 0 ], m_extent[ 0 ] );
            d[ 1 ] = Outside( d[ 1 ], m_extent[ 1 ] );
            break;
        }
        case KIND_ELLIPSOID:
        {
            for ( UInt32 a=0; a<3; ++a )
                d[ a ] = m_extent[ a ] > 0.0f ? d[ a ] / m_extent[ a ] : d[ a ];
            break;
        }
        case KIND_CUBE:
        {
            for ( UInt32 a=0; a<3; ++a )
                d[ a ] = Outside( d[ a ], m_extent[ a ] );
            break;
        }
        default: break;
    }
    const Float32 fall = 1.0f - ( d[ 0 ] * d[ 0 ] + d[ 1 ] * d[ 1 ] + d[ 2 ] * d[ 2 ] ) / ( m_radius * m_radius );
    if ( fall < 0.0f )
        return 0.0f;
    const Float32 density = m_stiffness * fall * fall * fall;
    return m_isNegative ? -density : density;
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
