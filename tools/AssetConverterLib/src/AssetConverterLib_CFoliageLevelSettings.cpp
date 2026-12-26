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
    : enabled( true )
    , minRadius( 2.0f )
    , screenRelativeHeight( 0.22f )
    , triangles( 400 )
    , maxClusters( 40 )
    , atlasSize( 1024 )
    , texelsPerUnit( 80.0f )
    , maxCorners( 8 )
    , lowestElevation( 35.0f )
    , removesUnseen( true )
    , isMatte( true )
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

    node.SetAttribute( "enabled", enabled );
    node.SetAttribute( "minRadius", minRadius );
    node.SetAttribute( "screenRelativeHeight", screenRelativeHeight );
    node.SetAttribute( "triangles", triangles );
    node.SetAttribute( "maxClusters", maxClusters );
    node.SetAttribute( "atlasSize", atlasSize );
    node.SetAttribute( "texelsPerUnit", texelsPerUnit );
    node.SetAttribute( "maxCorners", maxCorners );
    node.SetAttribute( "lowestElevation", lowestElevation );
    node.SetAttribute( "removeUnseen", removesUnseen );
    node.SetAttribute( "matte", isMatte );
}

/*-------------------------------------------------------------------------*/

bool
CFoliageLevelSettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    enabled = node.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( enabled, true );
    removesUnseen = node.GetAttributeValueOrChildValueByName( "removeUnseen" ).AsBool( removesUnseen, true );
    isMatte = node.GetAttributeValueOrChildValueByName( "matte" ).AsBool( isMatte, true );
    triangles = node.GetAttributeValueOrChildValueByName( "triangles" ).AsUInt32( triangles, true );
    maxClusters = node.GetAttributeValueOrChildValueByName( "maxClusters" ).AsUInt32( maxClusters, true );
    atlasSize = node.GetAttributeValueOrChildValueByName( "atlasSize" ).AsUInt32( atlasSize, true );
    maxCorners = node.GetAttributeValueOrChildValueByName( "maxCorners" ).AsUInt32( maxCorners, true );
    bool valid = CMeshSimplifyWeights::ReadNumber( node, "minRadius", 0.0f, 100000.0f, minRadius, problem );
    valid = CMeshSimplifyWeights::ReadNumber( node, "screenRelativeHeight", 0.001f, 10.0f, screenRelativeHeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "texelsPerUnit", 0.001f, 100000.0f, texelsPerUnit, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "lowestElevation", 0.0f, 90.0f, lowestElevation, problem ) && valid;
    if ( atlasSize < 64 || atlasSize > 4096 || 0 != ( atlasSize & ( atlasSize - 1 ) ) )
    {
        problem = "atlasSize is " + CORE::ToString( atlasSize ) + ", it has to be a power of two from 64 to 4096";
        valid = false;
    }
    if ( maxCorners < 4 || maxCorners > 16 )
    {
        problem = "maxCorners is " + CORE::ToString( maxCorners ) + ", it has to be from 4 to 16";
        valid = false;
    }
    if ( maxClusters < 1 || maxClusters > 256 || triangles < 32 )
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
