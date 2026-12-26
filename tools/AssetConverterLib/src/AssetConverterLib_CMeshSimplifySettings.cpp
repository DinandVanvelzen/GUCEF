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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Reads a number that has to be from 'minimum' to 'maximum'; one that is not leaves the value as it is and names the problem */
bool
ReadNumber( const CORE::CDataNode& node, const char* name, Float32 minimum, Float32 maximum, Float32& value, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CVariant given = node.GetAttributeValueOrChildValueByName( name );
    if ( !given.IsInitialized() )
        return true;
    const Float32 number = given.AsFloat32( minimum - 1.0f, true );
    if ( number >= minimum && number <= maximum )
    {
        value = number;
        return true;
    }
    problem = CORE::CString( name ) + " is " + given.AsString() + ", it has to be from " + CORE::FloatToString( minimum ) + " to " + CORE::FloatToString( maximum );
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshSimplifySettings::CMeshSimplifySettings( void )
    : triangles( 0 )
    , ratio( 0.0f )
    , maxDeviation( 0.0f )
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
    bool valid = ReadNumber( node, "ratio", 0.0f, 1.0f, ratio, problem );
    valid = ReadNumber( node, "maxDeviation", 0.0f, 1.0f, maxDeviation, problem ) && valid;
    valid = ReadNumber( node, "normalWeight", 0.0f, 100.0f, normalWeight, problem ) && valid;
    valid = ReadNumber( node, "uvWeight", 0.0f, 100.0f, uvWeight, problem ) && valid;
    valid = ReadNumber( node, "colourWeight", 0.0f, 100.0f, colourWeight, problem ) && valid;
    valid = ReadNumber( node, "skinWeight", 0.0f, 100.0f, skinWeight, problem ) && valid;
    valid = ReadNumber( node, "morphWeight", 0.0f, 100.0f, morphWeight, problem ) && valid;
    valid = ReadNumber( node, "maxCardScale", 1.0f, 100.0f, maxCardScale, problem ) && valid;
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
