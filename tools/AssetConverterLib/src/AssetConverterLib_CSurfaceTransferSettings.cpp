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
    : m_method( METHOD_AUTO )
    , m_textureSize( 0 )
    , m_quality( 1.5f )
    , m_samplesPerSide( 4 )
    , m_maxDistance( 0.03f )
    , m_lowestElevation( 15.0f )
    , m_lowestLight( 15.0f )
    , m_removesHidden( true )
    , m_keepsOutlines( true )
    , m_maps( MAP_ALL )
    , m_masks()
    , m_colourOcclusion( 0.35f )
    , m_heightGradient( 0.1f )
    , m_curvature( 0.1f )
    , m_tangentFrame( TANGENTFRAME_AUTO )
    , m_pixelSizeAtNearest( 0.0f )
    , m_compares( true )
    , m_comparison()
{GUCEF_TRACE;

    m_comparison.maxPictureSide = 512;
}

/*-------------------------------------------------------------------------*/

CSurfaceTransferSettings::~CSurfaceTransferSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferSettings::HasMap( EMap map ) const
{GUCEF_TRACE;

    return 0 != ( m_maps & (UInt32) map );
}

/*-------------------------------------------------------------------------*/

Float32
CSurfaceTransferSettings::GetLowestView( void ) const
{GUCEF_TRACE;

    return m_lowestLight < m_lowestElevation ? m_lowestLight : m_lowestElevation;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferSettings::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "method", MethodToString( m_method ) );
    node.SetAttribute( "textureSize", m_textureSize );
    node.SetAttribute( "quality", m_quality );
    node.SetAttribute( "samplesPerSide", m_samplesPerSide );
    node.SetAttribute( "maxDistance", m_maxDistance );
    CORE::CDataNode* const seenFrom = node.AddChild( "seenFrom", GUCEF_DATATYPE_OBJECT );
    seenFrom->SetAttribute( "lowestElevation", m_lowestElevation );
    seenFrom->SetAttribute( "lowestLight", m_lowestLight );
    seenFrom->SetAttribute( "removeHidden", m_removesHidden );
    seenFrom->SetAttribute( "keepOutlines", m_keepsOutlines );
    CORE::CString::StringVector names;
    for ( size_t m=0; m<MapCount; ++m )
        if ( HasMap( Maps[ m ].map ) )
            names.push_back( Maps[ m ].name );
    node.SetValuesOfChildByName( "maps", names );
    node.SetValuesOfChildByName( "masks", m_masks );
    node.SetAttribute( "colourOcclusion", m_colourOcclusion );
    node.SetAttribute( "heightGradient", m_heightGradient );
    node.SetAttribute( "curvature", m_curvature );
    node.SetAttribute( "tangentFrame", TangentFrameToString( m_tangentFrame ) );
    node.SetAttribute( "pixelSizeAtNearest", m_pixelSizeAtNearest );
    CORE::CDataNode* const compare = node.AddChild( "comparison", GUCEF_DATATYPE_OBJECT );
    compare->SetAttribute( "enabled", m_compares );
    WriteNumbers( *compare, "distances", m_comparison.distances );
    WriteNumbers( *compare, "elevations", m_comparison.elevations );
    compare->SetAttribute( "maxDifference", m_comparison.maxDifference );
    compare->SetAttribute( "maxLocalDifference", m_comparison.maxLocalDifference );
    compare->SetAttribute( "maxAddedFlicker", m_comparison.maxAddedFlicker );
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferSettings::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;

    bool valid = true;
    const CORE::CString methodName = node.GetAttributeValueOrChildValueByName( "method" ).AsString( MethodToString( m_method ), true );
    if ( !StringToMethod( methodName, m_method ) )
    {
        problem = "method is " + methodName + ", it has to be auto, leave, keep, rebake, pack or newLayout";
        valid = false;
    }
    const CORE::CString frameName = node.GetAttributeValueOrChildValueByName( "tangentFrame" ).AsString( TangentFrameToString( m_tangentFrame ), true );
    if ( !StringToTangentFrame( frameName, m_tangentFrame ) )
    {
        problem = "tangentFrame is " + frameName + ", it has to be auto, interpolated or normalised";
        valid = false;
    }
    const UInt32 size = node.GetAttributeValueOrChildValueByName( "textureSize" ).AsUInt32( m_textureSize, true );
    if ( 0 != size && ( size < 16 || size > 4096 || 0 != ( size & ( size - 1 ) ) ) )
    {
        problem = "textureSize is " + CORE::UInt32ToString( size ) + ", it has to be 0 or a power of two from 16 to 4096";
        valid = false;
    }
    else
        m_textureSize = size;
    const UInt32 samples = node.GetAttributeValueOrChildValueByName( "samplesPerSide" ).AsUInt32( m_samplesPerSide, true );
    if ( samples < 1 || samples > 16 )
    {
        problem = "samplesPerSide is " + CORE::UInt32ToString( samples ) + ", it has to be from 1 to 16";
        valid = false;
    }
    else
        m_samplesPerSide = samples;
    valid = CMeshSimplifyWeights::ReadNumber( node, "quality", 0.01f, 100.0f, m_quality, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "maxDistance", 0.002f, 1.0f, m_maxDistance, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "colourOcclusion", 0.0f, 1.0f, m_colourOcclusion, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "heightGradient", 0.0f, 1.0f, m_heightGradient, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "curvature", 0.0f, 1.0f, m_curvature, problem ) && valid;
    valid = CMeshSimplifyWeights::ReadNumber( node, "pixelSizeAtNearest", 0.0f, 1.0e6f, m_pixelSizeAtNearest, problem ) && valid;
    const CORE::CDataNode* const seenFrom = node.FindChild( "seenFrom" );
    if ( GUCEF_NULL != seenFrom )
    {
        valid = CMeshSimplifyWeights::ReadNumber( *seenFrom, "lowestElevation", -90.0f, 90.0f, m_lowestElevation, problem ) && valid;
        valid = CMeshSimplifyWeights::ReadNumber( *seenFrom, "lowestLight", -90.0f, 90.0f, m_lowestLight, problem ) && valid;
        m_removesHidden = seenFrom->GetAttributeValueOrChildValueByName( "removeHidden" ).AsBool( m_removesHidden, true );
        m_keepsOutlines = seenFrom->GetAttributeValueOrChildValueByName( "keepOutlines" ).AsBool( m_keepsOutlines, true );
    }
    if ( GUCEF_NULL != node.FindChild( "masks" ) )
    {
        m_masks.clear();
        node.GetValuesOfChildByName( "masks", m_masks );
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
        m_maps = wanted;
    }
    const CORE::CDataNode* const compare = node.FindChild( "comparison" );
    if ( GUCEF_NULL != compare )
    {
        CORE::CString compareProblem;
        m_compares = compare->GetAttributeValueOrChildValueByName( "enabled" ).AsBool( m_compares, true );
        ReadNumbers( *compare, "distances", m_comparison.distances );
        ReadNumbers( *compare, "elevations", m_comparison.elevations );
        bool isAllowed = CMeshSimplifyWeights::ReadNumber( *compare, "maxDifference", 0.0f, 1.0f, m_comparison.maxDifference, compareProblem );
        isAllowed = CMeshSimplifyWeights::ReadNumber( *compare, "maxLocalDifference", 0.0f, 1.0f, m_comparison.maxLocalDifference, compareProblem ) && isAllowed;
        isAllowed = CMeshSimplifyWeights::ReadNumber( *compare, "maxAddedFlicker", 0.0f, 1.0f, m_comparison.maxAddedFlicker, compareProblem ) && isAllowed;
        if ( !isAllowed || !m_comparison.IsValid( compareProblem ) )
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
