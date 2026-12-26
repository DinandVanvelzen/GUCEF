/*
 *  AssetConverterLib: the settings of the levels of detail of trees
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

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#include "AssetConverterLib_CMeshSimplifyWeights.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H ? */

#include "AssetConverterLib_CFoliageLevelSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFoliageLevelSettings::CFoliageLevelSettings( void )
    : m_enabled( true )
    , m_minRadius( 2.0f )
    , m_screenRelativeHeight( 0.22f )
    , m_triangles( 400 )
    , m_maxClusters( 40 )
    , m_atlasSize( 1024 )
    , m_texelsPerUnit( 80.0f )
    , m_maxCorners( 8 )
    , m_lowestElevation( 35.0f )
    , m_removesUnseen( true )
    , m_isMatte( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFoliageLevelSettings::~CFoliageLevelSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CFoliageLevelSettings::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "enabled", m_enabled );
    node.SetAttribute( "minRadius", m_minRadius );
    node.SetAttribute( "screenRelativeHeight", m_screenRelativeHeight );
    node.SetAttribute( "triangles", m_triangles );
    node.SetAttribute( "maxClusters", m_maxClusters );
    node.SetAttribute( "atlasSize", m_atlasSize );
    node.SetAttribute( "texelsPerUnit", m_texelsPerUnit );
    node.SetAttribute( "maxCorners", m_maxCorners );
    node.SetAttribute( "lowestElevation", m_lowestElevation );
    node.SetAttribute( "removeUnseen", m_removesUnseen );
    node.SetAttribute( "matte", m_isMatte );
}

/*-------------------------------------------------------------------------*/

bool
CFoliageLevelSettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    m_enabled = node.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( m_enabled, true );
    m_removesUnseen = node.GetAttributeValueOrChildValueByName( "removeUnseen" ).AsBool( m_removesUnseen, true );
    m_isMatte = node.GetAttributeValueOrChildValueByName( "matte" ).AsBool( m_isMatte, true );
    m_triangles = node.GetAttributeValueOrChildValueByName( "triangles" ).AsUInt32( m_triangles, true );
    m_maxClusters = node.GetAttributeValueOrChildValueByName( "maxClusters" ).AsUInt32( m_maxClusters, true );
    m_atlasSize = node.GetAttributeValueOrChildValueByName( "atlasSize" ).AsUInt32( m_atlasSize, true );
    m_maxCorners = node.GetAttributeValueOrChildValueByName( "maxCorners" ).AsUInt32( m_maxCorners, true );
    bool valid = CMeshSimplifyWeights::ReadNumber( node, "minRadius", 0.0f, 100000.0f, m_minRadius, problem );
    valid = CMeshSimplifyWeights::ReadNumber( node, "screenRelativeHeight", 0.001f, 10.0f, m_screenRelativeHeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "texelsPerUnit", 0.001f, 100000.0f, m_texelsPerUnit, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "lowestElevation", 0.0f, 90.0f, m_lowestElevation, problem ) && valid;
    if ( m_atlasSize < 64 || m_atlasSize > 4096 || 0 != ( m_atlasSize & ( m_atlasSize - 1 ) ) )
    {
        problem = "atlasSize is " + CORE::ToString( m_atlasSize ) + ", it has to be a power of two from 64 to 4096";
        valid = false;
    }
    if ( m_maxCorners < 4 || m_maxCorners > 16 )
    {
        problem = "maxCorners is " + CORE::ToString( m_maxCorners ) + ", it has to be from 4 to 16";
        valid = false;
    }
    if ( m_maxClusters < 1 || m_maxClusters > 256 || m_triangles < 32 )
    {
        problem = "maxClusters has to be from 1 to 256 and triangles at least 32";
        valid = false;
    }
    return valid;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
