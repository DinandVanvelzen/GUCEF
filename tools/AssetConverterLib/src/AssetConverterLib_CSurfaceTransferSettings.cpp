/*
 *  AssetConverterLib: how the surface of a source mesh goes onto a reduced one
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#include "AssetConverterLib_CMeshSimplifyWeights.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H ? */

#include "AssetConverterLib_CSurfaceTransferSettings.h"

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

/** A texture with its name in the settings; a table set up with aggregate initialisation */
struct SMapName
{
    CSurfaceTransferSettings::EMap map;
    const char* name;
};

const SMapName Maps[] = { { CSurfaceTransferSettings::MAP_COLOUR, "colour" }, { CSurfaceTransferSettings::MAP_NORMAL, "normal" }, { CSurfaceTransferSettings::MAP_ROUGHNESS, "roughness" },
                          { CSurfaceTransferSettings::MAP_METALNESS, "metalness" }, { CSurfaceTransferSettings::MAP_OCCLUSION, "occlusion" }, { CSurfaceTransferSettings::MAP_EMISSION, "emission" } };
const size_t MapCount = sizeof( Maps ) / sizeof( Maps[ 0 ] );

void
WriteNumbers( CORE::CDataNode& node, const CORE::CString& name, const CSurfaceComparison::TFloatVector& numbers )
{GUCEF_TRACE;

    CORE::CString::StringVector texts;
    for ( size_t n=0; n<numbers.size(); ++n )
        texts.push_back( CORE::FloatToString( numbers[ n ] ) );
    node.SetValuesOfChildByName( name, texts );
}

/** Leaves the numbers as they are when the node has none of that name */
void
ReadNumbers( const CORE::CDataNode& node, const CORE::CString& name, CSurfaceComparison::TFloatVector& numbers )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node.FindChild( name ) )
        return;
    CORE::CString::StringVector texts;
    node.GetValuesOfChildByName( name, texts );
    numbers.clear();
    for ( size_t n=0; n<texts.size(); ++n )
        numbers.push_back( CORE::StringToFloat( texts[ n ], -1000.0f ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSurfaceTransferSettings::CSurfaceTransferSettings( void )
    : method( METHOD_AUTO )
    , textureSize( 0 )
    , quality( 1.5f )
    , samplesPerSide( 4 )
    , maxDistance( 0.03f )
    , lowestElevation( 15.0f )
    , lowestLight( 15.0f )
    , removesHidden( true )
    , keepsOutlines( true )
    , maps( MAP_ALL )
    , masks()
    , colourOcclusion( 0.35f )
    , heightGradient( 0.1f )
    , curvature( 0.1f )
    , tangentFrame( TANGENTFRAME_AUTO )
    , pixelSizeAtNearest( 0.0f )
    , compares( true )
    , comparison()
{GUCEF_TRACE;

    comparison.maxPictureSide = 512;
}

/*-------------------------------------------------------------------------*/

CSurfaceTransferSettings::~CSurfaceTransferSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferSettings::HasMap( EMap map ) const
{GUCEF_TRACE;

    return 0 != ( maps & (UInt32) map );
}

/*-------------------------------------------------------------------------*/

Float32
CSurfaceTransferSettings::GetLowestView( void ) const
{GUCEF_TRACE;

    return lowestLight < lowestElevation ? lowestLight : lowestElevation;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferSettings::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "method", MethodToString( method ) );
    node.SetAttribute( "textureSize", textureSize );
    node.SetAttribute( "quality", quality );
    node.SetAttribute( "samplesPerSide", samplesPerSide );
    node.SetAttribute( "maxDistance", maxDistance );
    CORE::CDataNode* const seenFrom = node.AddChild( "seenFrom", GUCEF_DATATYPE_OBJECT );
    seenFrom->SetAttribute( "lowestElevation", lowestElevation );
    seenFrom->SetAttribute( "lowestLight", lowestLight );
    seenFrom->SetAttribute( "removeHidden", removesHidden );
    seenFrom->SetAttribute( "keepOutlines", keepsOutlines );
    CORE::CString::StringVector names;
    for ( size_t m=0; m<MapCount; ++m )
        if ( HasMap( Maps[ m ].map ) )
            names.push_back( Maps[ m ].name );
    node.SetValuesOfChildByName( "maps", names );
    node.SetValuesOfChildByName( "masks", masks );
    node.SetAttribute( "colourOcclusion", colourOcclusion );
    node.SetAttribute( "heightGradient", heightGradient );
    node.SetAttribute( "curvature", curvature );
    node.SetAttribute( "tangentFrame", TangentFrameToString( tangentFrame ) );
    node.SetAttribute( "pixelSizeAtNearest", pixelSizeAtNearest );
    CORE::CDataNode* const compare = node.AddChild( "comparison", GUCEF_DATATYPE_OBJECT );
    compare->SetAttribute( "enabled", compares );
    WriteNumbers( *compare, "distances", comparison.distances );
    WriteNumbers( *compare, "elevations", comparison.elevations );
    compare->SetAttribute( "maxDifference", comparison.maxDifference );
    compare->SetAttribute( "maxLocalDifference", comparison.maxLocalDifference );
    compare->SetAttribute( "maxAddedFlicker", comparison.maxAddedFlicker );
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferSettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    bool valid = true;
    const CORE::CString methodName = node.GetAttributeValueOrChildValueByName( "method" ).AsString( MethodToString( method ), true );
    if ( !StringToMethod( methodName, method ) )
    {
        problem = "method is " + methodName + ", it has to be auto, leave, keep, rebake, pack or newLayout";
        valid = false;
    }
    const CORE::CString frameName = node.GetAttributeValueOrChildValueByName( "tangentFrame" ).AsString( TangentFrameToString( tangentFrame ), true );
    if ( !StringToTangentFrame( frameName, tangentFrame ) )
    {
        problem = "tangentFrame is " + frameName + ", it has to be auto, interpolated or normalised";
        valid = false;
    }
    const UInt32 size = node.GetAttributeValueOrChildValueByName( "textureSize" ).AsUInt32( textureSize, true );
    if ( 0 != size && ( size < 16 || size > 4096 || 0 != ( size & ( size - 1 ) ) ) )
    {
        problem = "textureSize is " + CORE::UInt32ToString( size ) + ", it has to be 0 or a power of two from 16 to 4096";
        valid = false;
    }
    else
        textureSize = size;
    const UInt32 samples = node.GetAttributeValueOrChildValueByName( "samplesPerSide" ).AsUInt32( samplesPerSide, true );
    if ( samples < 1 || samples > 16 )
    {
        problem = "samplesPerSide is " + CORE::UInt32ToString( samples ) + ", it has to be from 1 to 16";
        valid = false;
    }
    else
        samplesPerSide = samples;
    valid = CMeshSimplifyWeights::ReadNumber( node, "quality", 0.01f, 100.0f, quality, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "maxDistance", 0.002f, 1.0f, maxDistance, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "colourOcclusion", 0.0f, 1.0f, colourOcclusion, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "heightGradient", 0.0f, 1.0f, heightGradient, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "curvature", 0.0f, 1.0f, curvature, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "pixelSizeAtNearest", 0.0f, 1.0e6f, pixelSizeAtNearest, problem ) && valid;
    const CORE::CDataNode* const seenFrom = node.FindChild( "seenFrom" );
    if ( GUCEF_NULL != seenFrom )
    {
        valid = CMeshSimplifyWeights::ReadNumber( *seenFrom, "lowestElevation", -90.0f, 90.0f, lowestElevation, problem ) && valid;
        valid = CMeshSimplifyWeights::ReadNumber( *seenFrom, "lowestLight", -90.0f, 90.0f, lowestLight, problem ) && valid;
        removesHidden = seenFrom->GetAttributeValueOrChildValueByName( "removeHidden" ).AsBool( removesHidden, true );
        keepsOutlines = seenFrom->GetAttributeValueOrChildValueByName( "keepOutlines" ).AsBool( keepsOutlines, true );
    }
    if ( GUCEF_NULL != node.FindChild( "masks" ) )
    {
        masks.clear();
        node.GetValuesOfChildByName( "masks", masks );
    }
    if ( GUCEF_NULL != node.FindChild( "maps" ) )
    {
        CORE::CString::StringVector names;
        node.GetValuesOfChildByName( "maps", names );
        UInt32 wanted = 0;
        for ( size_t n=0; n<names.size(); ++n )
        {
            size_t m = 0;
            while ( m < MapCount && !names[ n ].Equals( Maps[ m ].name, false ) )
                ++m;
            if ( MapCount == m )
            {
                problem = "maps has " + names[ n ] + ", there are colour, normal, roughness, metalness, occlusion and emission";
                valid = false;
            }
            else
                wanted |= (UInt32) Maps[ m ].map;
        }
        maps = wanted;
    }
    const CORE::CDataNode* const compare = node.FindChild( "comparison" );
    if ( GUCEF_NULL != compare )
    {
        CORE::CString compareProblem;
        compares = compare->GetAttributeValueOrChildValueByName( "enabled" ).AsBool( compares, true );
        ReadNumbers( *compare, "distances", comparison.distances );
        ReadNumbers( *compare, "elevations", comparison.elevations );
        bool isAllowed = CMeshSimplifyWeights::ReadNumber( *compare, "maxDifference", 0.0f, 1.0f, comparison.maxDifference, compareProblem );
        isAllowed = CMeshSimplifyWeights::ReadNumber( *compare, "maxLocalDifference", 0.0f, 1.0f, comparison.maxLocalDifference, compareProblem ) && isAllowed;
        isAllowed = CMeshSimplifyWeights::ReadNumber( *compare, "maxAddedFlicker", 0.0f, 1.0f, comparison.maxAddedFlicker, compareProblem ) && isAllowed;
        if ( !isAllowed || !comparison.IsValid( compareProblem ) )
        {
            problem = "comparison: " + compareProblem;
            valid = false;
        }
    }
    return valid;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfaceTransferSettings::TangentFrameToString( TTangentFrame frame )
{GUCEF_TRACE;

    return TANGENTFRAME_NORMALISED == frame ? "normalised" : ( TANGENTFRAME_INTERPOLATED == frame ? "interpolated" : "auto" );
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferSettings::StringToTangentFrame( const CORE::CString& text, TTangentFrame& frame )
{GUCEF_TRACE;

    if ( text.Equals( "normalised", false ) )
        frame = TANGENTFRAME_NORMALISED;
    else
    if ( text.Equals( "interpolated", false ) )
        frame = TANGENTFRAME_INTERPOLATED;
    else
    if ( text.Equals( "auto", false ) )
        frame = TANGENTFRAME_AUTO;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSurfaceTransferSettings::MethodToString( TMethod method )
{GUCEF_TRACE;

    switch ( method )
    {
        case METHOD_LEAVE : return "leave";
        case METHOD_KEEP : return "keep";
        case METHOD_REBAKE : return "rebake";
        case METHOD_PACK : return "pack";
        case METHOD_NEWLAYOUT : return "newLayout";
        case METHOD_AUTO :
        default : return "auto";
    }
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferSettings::StringToMethod( const CORE::CString& text, TMethod& method )
{GUCEF_TRACE;

    static const TMethod methods[] = { METHOD_AUTO, METHOD_LEAVE, METHOD_KEEP, METHOD_REBAKE, METHOD_PACK, METHOD_NEWLAYOUT };
    for ( size_t m=0; m<sizeof( methods ) / sizeof( methods[ 0 ] ); ++m )
    {
        if ( text.Equals( MethodToString( methods[ m ] ), false ) )
        {
            method = methods[ m ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
