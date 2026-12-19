/*
 *  pluginglueOGRE: a light profile (the cooked ".gupies" document): the relative intensity of a light by angle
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILE_H
#include "pluginglueOGRE_CLightProfile.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The numbers of a list child as CAssetValueCodec::WriteFloatList() writes it */
void
ReadFloatList( const CORE::CDataNode& node, const char* name, CLightProfile::TFloatVector& values )
{GUCEF_TRACE;

    values.clear();
    CORE::CDataNode::TVariantVector list;
    if ( !node.GetValuesOfChildByName( name, list ) )
        return;
    values.reserve( list.size() );
    for ( size_t i=0; i<list.size(); ++i )
        values.push_back( list[ i ].AsFloat32( 0.0f ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLightProfile::CLightProfile( void )
    : m_name()
    , m_source()
    , m_verticalAngles()
    , m_horizontalAngles()
    , m_intensities()
    , m_maxCandela( 0.0f )
    , m_lumens( 0.0f )
    , m_multiplier( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLightProfile::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    if ( "gupies" != node.GetAttributeValueOrChildValueByName( "format" ).AsString() )
        return false;
    m_name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    m_source = node.GetAttributeValueOrChildValueByName( "source" ).AsString();
    m_maxCandela = node.GetAttributeValueOrChildValueByName( "maxCandela" ).AsFloat32( 0.0f );
    m_lumens = node.GetAttributeValueOrChildValueByName( "lumens" ).AsFloat32( 0.0f );
    m_multiplier = node.GetAttributeValueOrChildValueByName( "multiplier" ).AsFloat32( 1.0f );
    ReadFloatList( node, "verticalAngles", m_verticalAngles );
    ReadFloatList( node, "horizontalAngles", m_horizontalAngles );
    ReadFloatList( node, "candela", m_intensities );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLightProfile::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( m_verticalAngles.empty() )
    {
        problem = "there are no vertical angles";
        return false;
    }
    for ( size_t i=0; i<m_verticalAngles.size(); ++i )
    {
        if ( m_verticalAngles[ i ] < 0.0f || m_verticalAngles[ i ] > 180.0f )
        {
            problem = "a vertical angle is outside 0 .. 180";
            return false;
        }
        if ( i > 0 && m_verticalAngles[ i ] <= m_verticalAngles[ i - 1 ] )
        {
            problem = "the vertical angles do not ascend";
            return false;
        }
    }
    for ( size_t i=0; i<m_horizontalAngles.size(); ++i )
    {
        if ( m_horizontalAngles[ i ] < 0.0f || m_horizontalAngles[ i ] > 360.0f )
        {
            problem = "a horizontal angle is outside 0 .. 360";
            return false;
        }
        if ( i > 0 && m_horizontalAngles[ i ] <= m_horizontalAngles[ i - 1 ] )
        {
            problem = "the horizontal angles do not ascend";
            return false;
        }
    }
    if ( m_intensities.size() != m_verticalAngles.size() * GetColumnCount() )
    {
        problem = "the number of intensities is not the number of vertical angles times the number of horizontal columns";
        return false;
    }
    for ( size_t i=0; i<m_intensities.size(); ++i )
    {
        if ( m_intensities[ i ] < 0.0f )
        {
            problem = "an intensity is negative";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CLightProfile::GetColumnCount( void ) const
{GUCEF_TRACE;

    return m_horizontalAngles.size() > 1 ? (UInt32) m_horizontalAngles.size() : 1;
}

/*-------------------------------------------------------------------------*/

bool
CLightProfile::IsSymmetric( void ) const
{GUCEF_TRACE;

    return GetColumnCount() <= 1;
}

/*-------------------------------------------------------------------------*/

Float32
CLightProfile::EvaluateColumn( UInt32 column, Float32 vertical ) const
{GUCEF_TRACE;

    const size_t count = m_verticalAngles.size();
    if ( 0 == count || vertical < m_verticalAngles[ 0 ] || vertical > m_verticalAngles[ count - 1 ] )
        return 0.0f;
    const size_t base = (size_t) column * count;
    if ( base + count > m_intensities.size() )
        return 0.0f;
    size_t i = 0;
    while ( i + 1 < count && m_verticalAngles[ i + 1 ] < vertical )
        ++i;
    if ( i + 1 >= count )
        return m_intensities[ base + count - 1 ];
    const Float32 span = m_verticalAngles[ i + 1 ] - m_verticalAngles[ i ];
    const Float32 f = span > 0.0f ? ( vertical - m_verticalAngles[ i ] ) / span : 0.0f;
    return m_intensities[ base + i ] + ( m_intensities[ base + i + 1 ] - m_intensities[ base + i ] ) * f;
}

/*-------------------------------------------------------------------------*/

Float32
CLightProfile::Evaluate( Float32 vertical, Float32 horizontal ) const
{GUCEF_TRACE;

    const size_t columns = m_horizontalAngles.size();
    if ( columns <= 1 )
        return EvaluateColumn( 0, vertical );

    Float32 h = fmodf( horizontal, 360.0f );
    if ( h < 0.0f )
        h += 360.0f;
    if ( h < m_horizontalAngles[ 0 ] )
        h += 360.0f;

    // the columns around h: the last column and the first one a turn later close the circle
    size_t lower = 0;
    while ( lower + 1 < columns && m_horizontalAngles[ lower + 1 ] <= h )
        ++lower;
    const size_t upper = lower + 1 < columns ? lower + 1 : 0;
    const Float32 lowerAngle = m_horizontalAngles[ lower ];
    const Float32 upperAngle = lower + 1 < columns ? m_horizontalAngles[ upper ] : m_horizontalAngles[ 0 ] + 360.0f;
    const Float32 span = upperAngle - lowerAngle;
    const Float32 f = span > 0.0f ? ( h - lowerAngle ) / span : 0.0f;
    const Float32 a = EvaluateColumn( (UInt32) lower, vertical );
    const Float32 b = EvaluateColumn( (UInt32) upper, vertical );
    return a + ( b - a ) * f;
}

/*-------------------------------------------------------------------------*/

void
CLightProfile::SetName( const CORE::CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLightProfile::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CLightProfile::SetVerticalAngles( const TFloatVector& angles )
{GUCEF_TRACE;

    m_verticalAngles = angles;
}

/*-------------------------------------------------------------------------*/

const CLightProfile::TFloatVector&
CLightProfile::GetVerticalAngles( void ) const
{GUCEF_TRACE;

    return m_verticalAngles;
}

/*-------------------------------------------------------------------------*/

void
CLightProfile::SetHorizontalAngles( const TFloatVector& angles )
{GUCEF_TRACE;

    m_horizontalAngles = angles;
}

/*-------------------------------------------------------------------------*/

const CLightProfile::TFloatVector&
CLightProfile::GetHorizontalAngles( void ) const
{GUCEF_TRACE;

    return m_horizontalAngles;
}

/*-------------------------------------------------------------------------*/

void
CLightProfile::SetIntensities( const TFloatVector& intensities )
{GUCEF_TRACE;

    m_intensities = intensities;
}

/*-------------------------------------------------------------------------*/

const CLightProfile::TFloatVector&
CLightProfile::GetIntensities( void ) const
{GUCEF_TRACE;

    return m_intensities;
}

/*-------------------------------------------------------------------------*/

void
CLightProfile::SetMaxCandela( Float32 maxCandela )
{GUCEF_TRACE;

    m_maxCandela = maxCandela;
}

/*-------------------------------------------------------------------------*/

Float32
CLightProfile::GetMaxCandela( void ) const
{GUCEF_TRACE;

    return m_maxCandela;
}

/*-------------------------------------------------------------------------*/

Float32
CLightProfile::GetLumens( void ) const
{GUCEF_TRACE;

    return m_lumens;
}

/*-------------------------------------------------------------------------*/

Float32
CLightProfile::GetMultiplier( void ) const
{GUCEF_TRACE;

    return m_multiplier;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
