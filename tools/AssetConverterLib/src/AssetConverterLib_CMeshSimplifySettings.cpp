/*
 *  AssetConverterLib: how a mesh is reduced to fewer triangles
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CMeshSimplifySettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CMeshSimplifySettings::DefaultPixelError = 8.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshSimplifySettings::CMeshSimplifySettings( void )
    : m_triangles( 0 )
    , m_ratio( 0.0f )
    , m_maxDeviation( 0.0f )
    , m_levels()
    , m_screenSizes()
    , m_pixelError( DefaultPixelError )
    , m_levelWeights()
    , m_minTriangles( 0 )
    , m_normalWeight( 0.5f )
    , m_uvWeight( 1.0f )
    , m_colourWeight( 0.5f )
    , m_skinWeight( 0.5f )
    , m_morphWeight( 1.0f )
    , m_lockBorders( false )
    , m_removeParts( true )
    , m_crossSeams( true )
    , m_foliage( FOLIAGE_AUTO )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMeshSimplifySettings::~CMeshSimplifySettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifySettings::HasTarget( void ) const
{GUCEF_TRACE;

    return m_triangles > 0 || ( m_ratio > 0.0f && m_ratio < 1.0f ) || m_maxDeviation > 0.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshSimplifySettings::GetTargetTriangles( UInt32 meshTriangles, UInt32 assetTriangles ) const
{GUCEF_TRACE;

    Float64 target = 0.0;
    if ( m_ratio > 0.0f && m_ratio < 1.0f )
        target = (Float64) meshTriangles * m_ratio;
    if ( m_triangles > 0 && assetTriangles > 0 )
    {
        const Float64 share = m_triangles < assetTriangles ? (Float64) m_triangles * meshTriangles / assetTriangles : (Float64) meshTriangles;
        // the first that is met ends the reduction: the one that leaves more
        if ( share > target )
            target = share;
    }
    if ( target <= 0.0 )
        return 0;
    return target < 1.0 ? 1 : (UInt32) ( target + 0.5 );
}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifySettings::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( m_triangles > 0 )
        node.SetAttribute( "triangles", m_triangles );
    if ( m_ratio > 0.0f )
        node.SetAttribute( "ratio", m_ratio );
    if ( m_maxDeviation > 0.0f )
        node.SetAttribute( "maxDeviation", m_maxDeviation );
    if ( !m_levels.empty() )
    {
        CORE::CString::StringVector counts;
        for ( size_t l=0; l<m_levels.size(); ++l )
            counts.push_back( CORE::UInt32ToString( m_levels[ l ] ) );
        node.SetValuesOfChildByName( "levels", counts );
    }
    if ( !m_screenSizes.empty() )
    {
        CORE::CString::StringVector sizes;
        for ( size_t s=0; s<m_screenSizes.size(); ++s )
            sizes.push_back( CORE::FloatToString( m_screenSizes[ s ] ) );
        node.SetValuesOfChildByName( "screenSizes", sizes );
    }
    if ( !m_levelWeights.IsEmpty() )
        m_levelWeights.Serialize( *node.AddChild( "levelWeights", GUCEF_DATATYPE_OBJECT ) );
    node.SetAttribute( "pixelError", m_pixelError );
    node.SetAttribute( "minTriangles", m_minTriangles );
    node.SetAttribute( "normalWeight", m_normalWeight );
    node.SetAttribute( "uvWeight", m_uvWeight );
    node.SetAttribute( "colourWeight", m_colourWeight );
    node.SetAttribute( "skinWeight", m_skinWeight );
    node.SetAttribute( "morphWeight", m_morphWeight );
    node.SetAttribute( "lockBorders", m_lockBorders );
    node.SetAttribute( "removeParts", m_removeParts );
    node.SetAttribute( "crossSeams", m_crossSeams );
    node.SetAttribute( "foliage", FoliageToString( m_foliage ) );
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifySettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    m_triangles = node.GetAttributeValueOrChildValueByName( "triangles" ).AsUInt32( m_triangles, true );
    m_minTriangles = node.GetAttributeValueOrChildValueByName( "minTriangles" ).AsUInt32( m_minTriangles, true );
    m_lockBorders = node.GetAttributeValueOrChildValueByName( "lockBorders" ).AsBool( m_lockBorders, true );
    m_removeParts = node.GetAttributeValueOrChildValueByName( "removeParts" ).AsBool( m_removeParts, true );
    m_crossSeams = node.GetAttributeValueOrChildValueByName( "crossSeams" ).AsBool( m_crossSeams, true );
    bool valid = CMeshSimplifyWeights::ReadNumber( node, "ratio", 0.0f, 1.0f, m_ratio, problem );
    valid = CMeshSimplifyWeights::ReadNumber( node, "maxDeviation", 0.0f, 1.0f, m_maxDeviation, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "normalWeight", 0.0f, 100.0f, m_normalWeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "uvWeight", 0.0f, 100.0f, m_uvWeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "colourWeight", 0.0f, 100.0f, m_colourWeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "skinWeight", 0.0f, 100.0f, m_skinWeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "morphWeight", 0.0f, 100.0f, m_morphWeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "pixelError", 0.1f, 100.0f, m_pixelError, problem ) && valid;
    const CORE::CDataNode* weights = node.FindChild( "levelWeights" );
    if ( GUCEF_NULL != weights )
    {
        CORE::CString weightProblem;
        if ( !m_levelWeights.Deserialize( *weights, weightProblem ) )
        {
            problem = "levelWeights: " + weightProblem;
            valid = false;
        }
    }
    else
    if ( node.GetAttributeValue( "levelWeights" ).IsInitialized() )
    {
        problem = "levelWeights has to be an object with weights";
        valid = false;
    }
    CORE::CString::StringVector counts;
    if ( GUCEF_NULL != node.FindChild( "levels" ) )
    {
        node.GetValuesOfChildByName( "levels", counts );
        m_levels.clear();
    }
    for ( size_t l=0; l<counts.size(); ++l )
    {
        const UInt32 count = CORE::StringToUInt32( counts[ l ], 0 );
        if ( 0 == count || ( !m_levels.empty() && count >= m_levels.back() ) || ( m_levels.empty() && m_triangles > 0 && count >= m_triangles ) )
        {
            problem = "levels has " + counts[ l ] + ", every level needs triangles and fewer of them than the one before it";
            valid = false;
            break;
        }
        m_levels.push_back( count );
    }
    if ( GUCEF_NULL != node.FindChild( "screenSizes" ) )
    {
        CORE::CString::StringVector sizes;
        node.GetValuesOfChildByName( "screenSizes", sizes );
        m_screenSizes.clear();
        for ( size_t s=0; s<sizes.size(); ++s )
            m_screenSizes.push_back( CORE::StringToFloat( sizes[ s ], 0.0f ) );
    }
    for ( size_t s=0; s<m_screenSizes.size(); ++s )
        if ( !( m_screenSizes[ s ] > 0.0f ) || ( s > 0 && m_screenSizes[ s ] >= m_screenSizes[ s-1 ] ) )
        {
            problem = "screenSizes have to be above 0 and fall from level to level";
            valid = false;
            break;
        }
    if ( !m_screenSizes.empty() && m_screenSizes.size() != m_levels.size() )
    {
        problem = "screenSizes has " + CORE::ToString( (UInt32) m_screenSizes.size() ) + " sizes for " + CORE::ToString( (UInt32) m_levels.size() ) + " levels";
        valid = false;
    }
    const CORE::CString mode = node.GetAttributeValueOrChildValueByName( "foliage" ).AsString( FoliageToString( m_foliage ), true );
    if ( !StringToFoliage( mode, m_foliage ) )
    {
        problem = "foliage is " + mode + ", it has to be auto, on or off";
        valid = false;
    }
    return valid;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMeshSimplifySettings::FoliageToString( TFoliage foliage )
{GUCEF_TRACE;

    return FOLIAGE_ON == foliage ? "on" : ( FOLIAGE_OFF == foliage ? "off" : "auto" );
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifySettings::StringToFoliage( const CORE::CString& text, TFoliage& foliage )
{GUCEF_TRACE;

    // a JSON document can have the switch as a boolean
    if ( text.Equals( "auto", false ) )
        foliage = FOLIAGE_AUTO;
    else
    if ( text.Equals( "on", false ) || text.Equals( "true", false ) )
        foliage = FOLIAGE_ON;
    else
    if ( text.Equals( "off", false ) || text.Equals( "false", false ) )
        foliage = FOLIAGE_OFF;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
