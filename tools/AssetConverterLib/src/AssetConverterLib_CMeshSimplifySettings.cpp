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
    : triangles( 0 )
    , ratio( 0.0f )
    , maxDeviation( 0.0f )
    , levels()
    , screenSizes()
    , pixelError( DefaultPixelError )
    , levelWeights()
    , minTriangles( 0 )
    , normalWeight( 0.5f )
    , uvWeight( 1.0f )
    , colourWeight( 0.5f )
    , skinWeight( 0.5f )
    , morphWeight( 1.0f )
    , lockBorders( false )
    , removeParts( true )
    , crossSeams( true )
    , foliage( FOLIAGE_AUTO )
    , maxCardScale( 3.0f )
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

    return triangles > 0 || ( ratio > 0.0f && ratio < 1.0f ) || maxDeviation > 0.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshSimplifySettings::GetTargetTriangles( UInt32 meshTriangles, UInt32 assetTriangles ) const
{GUCEF_TRACE;

    Float64 target = 0.0;
    if ( ratio > 0.0f && ratio < 1.0f )
        target = (Float64) meshTriangles * ratio;
    if ( triangles > 0 && assetTriangles > 0 )
    {
        const Float64 share = triangles < assetTriangles ? (Float64) triangles * meshTriangles / assetTriangles : (Float64) meshTriangles;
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

    if ( triangles > 0 )
        node.SetAttribute( "triangles", triangles );
    if ( ratio > 0.0f )
        node.SetAttribute( "ratio", ratio );
    if ( maxDeviation > 0.0f )
        node.SetAttribute( "maxDeviation", maxDeviation );
    if ( !levels.empty() )
    {
        CORE::CString::StringVector counts;
        for ( size_t l=0; l<levels.size(); ++l )
            counts.push_back( CORE::UInt32ToString( levels[ l ] ) );
        node.SetValuesOfChildByName( "levels", counts );
    }
    if ( !screenSizes.empty() )
    {
        CORE::CString::StringVector sizes;
        for ( size_t s=0; s<screenSizes.size(); ++s )
            sizes.push_back( CORE::FloatToString( screenSizes[ s ] ) );
        node.SetValuesOfChildByName( "screenSizes", sizes );
    }
    if ( !levelWeights.IsEmpty() )
        levelWeights.Serialize( *node.AddChild( "levelWeights", GUCEF_DATATYPE_OBJECT ) );
    node.SetAttribute( "pixelError", pixelError );
    node.SetAttribute( "minTriangles", minTriangles );
    node.SetAttribute( "normalWeight", normalWeight );
    node.SetAttribute( "uvWeight", uvWeight );
    node.SetAttribute( "colourWeight", colourWeight );
    node.SetAttribute( "skinWeight", skinWeight );
    node.SetAttribute( "morphWeight", morphWeight );
    node.SetAttribute( "lockBorders", lockBorders );
    node.SetAttribute( "removeParts", removeParts );
    node.SetAttribute( "crossSeams", crossSeams );
    node.SetAttribute( "foliage", FoliageToString( foliage ) );
    node.SetAttribute( "maxCardScale", maxCardScale );
}

/*-------------------------------------------------------------------------*/

bool
CMeshSimplifySettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    triangles = node.GetAttributeValueOrChildValueByName( "triangles" ).AsUInt32( triangles, true );
    minTriangles = node.GetAttributeValueOrChildValueByName( "minTriangles" ).AsUInt32( minTriangles, true );
    lockBorders = node.GetAttributeValueOrChildValueByName( "lockBorders" ).AsBool( lockBorders, true );
    removeParts = node.GetAttributeValueOrChildValueByName( "removeParts" ).AsBool( removeParts, true );
    crossSeams = node.GetAttributeValueOrChildValueByName( "crossSeams" ).AsBool( crossSeams, true );
    bool valid = CMeshSimplifyWeights::ReadNumber( node, "ratio", 0.0f, 1.0f, ratio, problem );
    valid = CMeshSimplifyWeights::ReadNumber( node, "maxDeviation", 0.0f, 1.0f, maxDeviation, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "normalWeight", 0.0f, 100.0f, normalWeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "uvWeight", 0.0f, 100.0f, uvWeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "colourWeight", 0.0f, 100.0f, colourWeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "skinWeight", 0.0f, 100.0f, skinWeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "morphWeight", 0.0f, 100.0f, morphWeight, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "maxCardScale", 1.0f, 100.0f, maxCardScale, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "pixelError", 0.1f, 100.0f, pixelError, problem ) && valid;
    const CORE::CDataNode* weights = node.FindChild( "levelWeights" );
    if ( GUCEF_NULL != weights )
    {
        CORE::CString weightProblem;
        if ( !levelWeights.Deserialize( *weights, weightProblem ) )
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
        levels.clear();
    }
    for ( size_t l=0; l<counts.size(); ++l )
    {
        const UInt32 count = CORE::StringToUInt32( counts[ l ], 0 );
        if ( 0 == count || ( !levels.empty() && count >= levels.back() ) || ( levels.empty() && triangles > 0 && count >= triangles ) )
        {
            problem = "levels has " + counts[ l ] + ", every level needs triangles and fewer of them than the one before it";
            valid = false;
            break;
        }
        levels.push_back( count );
    }
    if ( GUCEF_NULL != node.FindChild( "screenSizes" ) )
    {
        CORE::CString::StringVector sizes;
        node.GetValuesOfChildByName( "screenSizes", sizes );
        screenSizes.clear();
        for ( size_t s=0; s<sizes.size(); ++s )
            screenSizes.push_back( CORE::StringToFloat( sizes[ s ], 0.0f ) );
    }
    for ( size_t s=0; s<screenSizes.size(); ++s )
        if ( !( screenSizes[ s ] > 0.0f ) || ( s > 0 && screenSizes[ s ] >= screenSizes[ s-1 ] ) )
        {
            problem = "screenSizes have to be above 0 and fall from level to level";
            valid = false;
            break;
        }
    if ( !screenSizes.empty() && screenSizes.size() != levels.size() )
    {
        problem = "screenSizes has " + CORE::ToString( (UInt32) screenSizes.size() ) + " sizes for " + CORE::ToString( (UInt32) levels.size() ) + " levels";
        valid = false;
    }
    const CORE::CString mode = node.GetAttributeValueOrChildValueByName( "foliage" ).AsString( FoliageToString( foliage ), true );
    if ( !StringToFoliage( mode, foliage ) )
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
