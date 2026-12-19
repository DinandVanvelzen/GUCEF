/*
 *  the simulation of a garment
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

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CAssetCloth.h"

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

namespace {

void
SwapValues( Float32& a, Float32& b ) { const Float32 t = a; a = b; b = t; }

void
SwapValues( UInt32& a, UInt32& b ) { const UInt32 t = a; a = b; b = t; }

bool
IsRange( const GUCEF::vector< UInt32 >& indices, UInt32 count )
{
    for ( size_t i=0; i<indices.size(); ++i )
        if ( indices[ i ] >= count )
            return false;
    return true;
}

}

/*-------------------------------------------------------------------------*/

const UInt32 CAssetCloth::ProxyDataStride;
const UInt32 CAssetCloth::RenderKinematic;

/*-------------------------------------------------------------------------*/

CAssetCloth::CAssetCloth( void )
    : name()
    , source( CLOTHSOURCE_CHAOS )
    , mesh( -1 )
    , subMeshes()
    , skin( -1 )
    , simPositions()
    , simNormals()
    , simPatternPositions()
    , simTriangles()
    , simPatternTriangles()
    , simPatternToSim()
    , simJoints()
    , simWeights()
    , simInfluencesPerVertex( 0 )
    , tetherStarts()
    , tetherAnchors()
    , tetherLengths()
    , mapping( CLOTHMAPPING_DIRECT )
    , renderToSim()
    , proxyInfluences( 0 )
    , proxyTriangles()
    , proxyData()
    , weightMaps()
    , parameters()
    , colliderNodes()
    , extras()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAssetCloth::GetSimVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( simPositions.size() / 3 );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetCloth::GetPatternVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( simPatternPositions.size() / 2 );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetCloth::GetRenderVertexCount( void ) const
{GUCEF_TRACE;

    if ( CLOTHMAPPING_PROXY == mapping )
        return proxyInfluences > 0 ? (UInt32) ( proxyTriangles.size() / proxyInfluences ) : 0;
    return (UInt32) renderToSim.size();
}

/*-------------------------------------------------------------------------*/

Int32
CAssetCloth::FindWeightMap( const CORE::CString& weightMapName ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<weightMaps.size(); ++i )
        if ( weightMaps[ i ].name == weightMapName )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CAssetCloth::FindParameter( const CORE::CString& parameterName ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<parameters.size(); ++i )
        if ( parameters[ i ].name == parameterName )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCloth::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( simPositions.size() % 3 != 0 )
    {
        problem = "simPositions: " + CORE::UInt32ToString( (UInt32) simPositions.size() ) + " values are not a multiple of 3";
        return false;
    }
    const UInt32 simCount = GetSimVertexCount();
    if ( !simNormals.empty() && simNormals.size() != simPositions.size() )
    {
        problem = "simNormals: " + CORE::UInt32ToString( (UInt32) simNormals.size() ) + " values for " + CORE::UInt32ToString( simCount ) + " simulation vertices, 3 each expected";
        return false;
    }
    if ( simPatternPositions.size() % 2 != 0 )
    {
        problem = "simPatternPositions: " + CORE::UInt32ToString( (UInt32) simPatternPositions.size() ) + " values are not a multiple of 2";
        return false;
    }
    const UInt32 patternCount = GetPatternVertexCount();
    if ( simTriangles.size() % 3 != 0 || !IsRange( simTriangles, simCount ) )
    {
        problem = "simTriangles: not a multiple of 3 or an index beyond the " + CORE::UInt32ToString( simCount ) + " simulation vertices";
        return false;
    }
    if ( simPatternTriangles.size() % 3 != 0 || !IsRange( simPatternTriangles, patternCount ) )
    {
        problem = "simPatternTriangles: not a multiple of 3 or an index beyond the " + CORE::UInt32ToString( patternCount ) + " pattern vertices";
        return false;
    }
    if ( simPatternToSim.size() != patternCount || !IsRange( simPatternToSim, simCount ) )
    {
        problem = "simPatternToSim: " + CORE::UInt32ToString( (UInt32) simPatternToSim.size() ) + " entries for " + CORE::UInt32ToString( patternCount ) + " pattern vertices, or a simulation vertex beyond " + CORE::UInt32ToString( simCount );
        return false;
    }
    const size_t skinned = (size_t) simCount * simInfluencesPerVertex;
    if ( simJoints.size() != skinned || simWeights.size() != skinned )
    {
        problem = "simJoints/simWeights: " + CORE::UInt32ToString( (UInt32) simJoints.size() ) + "/" + CORE::UInt32ToString( (UInt32) simWeights.size() ) + " entries, " + CORE::UInt32ToString( (UInt32) skinned ) + " expected (" + CORE::UInt32ToString( simInfluencesPerVertex ) + " per simulation vertex)";
        return false;
    }
    if ( !tetherStarts.empty() )
    {
        bool closed = tetherStarts.size() == (size_t) simCount + 1 && tetherStarts.back() == tetherAnchors.size();
        for ( size_t i=1; closed && i<tetherStarts.size(); ++i )
            closed = tetherStarts[ i - 1 ] <= tetherStarts[ i ];
        if ( !closed )
        {
            problem = "tetherStarts: " + CORE::UInt32ToString( (UInt32) tetherStarts.size() ) + " entries, " + CORE::UInt32ToString( simCount + 1 ) + " ascending rows ending at the " + CORE::UInt32ToString( (UInt32) tetherAnchors.size() ) + " anchors expected";
            return false;
        }
    }
    else if ( !tetherAnchors.empty() )
    {
        problem = "tetherAnchors: anchors without tetherStarts";
        return false;
    }
    if ( tetherLengths.size() != tetherAnchors.size() || !IsRange( tetherAnchors, simCount ) )
    {
        problem = "tetherLengths/tetherAnchors: " + CORE::UInt32ToString( (UInt32) tetherLengths.size() ) + " lengths for " + CORE::UInt32ToString( (UInt32) tetherAnchors.size() ) + " anchors, or an anchor beyond " + CORE::UInt32ToString( simCount ) + " simulation vertices";
        return false;
    }
    if ( CLOTHMAPPING_PROXY == mapping )
    {
        if ( !renderToSim.empty() )
        {
            problem = "renderToSim: a proxy mapping has no direct mapping";
            return false;
        }
        if ( 0 == proxyInfluences )
        {
            if ( !proxyTriangles.empty() || !proxyData.empty() )
            {
                problem = "proxyInfluences: entries without influences per render vertex";
                return false;
            }
        }
        else if ( proxyTriangles.size() % proxyInfluences != 0 || proxyData.size() != proxyTriangles.size() * ProxyDataStride ||
                  !IsRange( proxyTriangles, (UInt32) ( simTriangles.size() / 3 ) ) )
        {
            problem = "proxyTriangles/proxyData: " + CORE::UInt32ToString( (UInt32) proxyTriangles.size() ) + " triangles and " + CORE::UInt32ToString( (UInt32) proxyData.size() ) + " values, " +
                      CORE::UInt32ToString( ProxyDataStride ) + " floats per entry and " + CORE::UInt32ToString( proxyInfluences ) + " entries per render vertex expected, triangles inside the " + CORE::UInt32ToString( (UInt32) ( simTriangles.size() / 3 ) ) + " simulation triangles";
            return false;
        }
    }
    else
    {
        if ( !proxyTriangles.empty() || !proxyData.empty() )
        {
            problem = "proxyTriangles/proxyData: a direct mapping has no proxy entries";
            return false;
        }
        for ( size_t i=0; i<renderToSim.size(); ++i )
            if ( renderToSim[ i ] != RenderKinematic && renderToSim[ i ] >= simCount )
            {
                problem = "renderToSim: render vertex " + CORE::UInt32ToString( (UInt32) i ) + " refers to simulation vertex " + CORE::UInt32ToString( renderToSim[ i ] ) + " of " + CORE::UInt32ToString( simCount );
                return false;
            }
    }
    for ( size_t w=0; w<weightMaps.size(); ++w )
    {
        if ( weightMaps[ w ].name.IsNULLOrEmpty() || weightMaps[ w ].values.size() != simCount )
        {
            problem = "weight map " + CORE::UInt32ToString( (UInt32) w ) + " \"" + weightMaps[ w ].name + "\": " + CORE::UInt32ToString( (UInt32) weightMaps[ w ].values.size() ) + " values for " + CORE::UInt32ToString( simCount ) + " simulation vertices, or no name";
            return false;
        }
        if ( FindWeightMap( weightMaps[ w ].name ) != (Int32) w )
        {
            problem = "weight map \"" + weightMaps[ w ].name + "\": the name is used twice";
            return false;
        }
    }
    for ( size_t q=0; q<parameters.size(); ++q )
    {
        const CAssetClothParameter& parameter = parameters[ q ];
        if ( parameter.name.IsNULLOrEmpty() )
        {
            problem = "parameter " + CORE::UInt32ToString( (UInt32) q ) + " has no name";
            return false;
        }
        if ( !parameter.weightMap.IsNULLOrEmpty() && FindWeightMap( parameter.weightMap ) < 0 )
        {
            problem = "parameter \"" + parameter.name + "\": the weight map \"" + parameter.weightMap + "\" does not exist";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCloth::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    node.SetAttribute( "name", name );
    node.SetAttribute( "source", ToString( source ) );
    node.SetAttribute( "mesh", mesh );
    node.SetAttribute( "skin", skin );
    C::WriteUInt32s( node, "subMeshes", subMeshes );
    node.SetAttribute( "mapping", ToString( mapping ) );
    C::WriteUInt32( node, "simInfluencesPerVertex", simInfluencesPerVertex, 0 );
    C::WriteUInt32( node, "proxyInfluences", proxyInfluences, 0 );
    C::WriteUInt32s( node, "colliderNodes", colliderNodes );
    node.SetAttribute( "simVertexCount", GetSimVertexCount() );
    node.SetAttribute( "renderVertexCount", GetRenderVertexCount() );

    if ( !weightMaps.empty() )
    {
        CORE::CDataNode* list = node.AddChild( "weightMaps", GUCEF_DATATYPE_ARRAY );
        for ( size_t w=0; w<weightMaps.size(); ++w )
            weightMaps[ w ].Serialize( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }
    if ( !parameters.empty() )
    {
        CORE::CDataNode* list = node.AddChild( "parameters", GUCEF_DATATYPE_ARRAY );
        for ( size_t q=0; q<parameters.size(); ++q )
            parameters[ q ].Serialize( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
    }
    if ( !C::IsEmptyNode( extras ) )
    {
        CORE::CDataNode* extrasNode = node.AddChild( extras );
        if ( GUCEF_NULL == extrasNode )
            return false;
        extrasNode->SetName( "extras" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCloth::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    typedef CAssetValueCodec C;
    name = C::ReadString( node, "name", CORE::CString::Empty );
    source = CLOTHSOURCE_CHAOS;
    FromString( C::ReadString( node, "source", CORE::CString::Empty ), source );
    mesh = C::ReadInt32( node, "mesh", -1 );
    skin = C::ReadInt32( node, "skin", -1 );
    C::ReadUInt32s( node, "subMeshes", subMeshes );
    mapping = CLOTHMAPPING_DIRECT;
    FromString( C::ReadString( node, "mapping", CORE::CString::Empty ), mapping );
    simInfluencesPerVertex = C::ReadUInt32( node, "simInfluencesPerVertex", 0 );
    proxyInfluences = C::ReadUInt32( node, "proxyInfluences", 0 );
    C::ReadUInt32s( node, "colliderNodes", colliderNodes );

    weightMaps.clear();
    const CORE::CDataNode* list = node.FindChild( "weightMaps" );
    if ( GUCEF_NULL != list )
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CAssetClothWeightMap weightMap;
            weightMap.Deserialize( *entry );
            weightMaps.push_back( weightMap );
        }
    parameters.clear();
    list = node.FindChild( "parameters" );
    if ( GUCEF_NULL != list )
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CAssetClothParameter parameter;
            parameter.Deserialize( *entry );
            parameters.push_back( parameter );
        }
    extras = CORE::CDataNode();
    const CORE::CDataNode* extrasNode = node.FindChild( "extras" );
    if ( GUCEF_NULL != extrasNode )
    {
        extras = *extrasNode;
        extras.SetName( "extras" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetCloth::ConvertSpace( const Float32 p[ 9 ], Float32 scale, Float32 determinant )
{GUCEF_TRACE;

    for ( size_t i=0; i+2<simPositions.size(); i+=3 )
    {
        const Float32 x = simPositions[ i ], y = simPositions[ i + 1 ], z = simPositions[ i + 2 ];
        for ( UInt32 r=0; r<3; ++r )
            simPositions[ i + r ] = scale * ( p[ r ] * x + p[ 3 + r ] * y + p[ 6 + r ] * z );
    }
    for ( size_t i=0; i+2<simNormals.size(); i+=3 )
    {
        const Float32 x = simNormals[ i ], y = simNormals[ i + 1 ], z = simNormals[ i + 2 ];
        for ( UInt32 r=0; r<3; ++r )
            simNormals[ i + r ] = p[ r ] * x + p[ 3 + r ] * y + p[ 6 + r ] * z;
    }
    for ( size_t i=0; i<simPatternPositions.size(); ++i )
        simPatternPositions[ i ] *= scale;
    for ( size_t i=0; i<tetherLengths.size(); ++i )
        tetherLengths[ i ] *= scale;
    for ( size_t q=0; q<parameters.size(); ++q )
        if ( parameters[ q ].isDistance )
        {
            parameters[ q ].low *= scale;
            parameters[ q ].high *= scale;
        }

    for ( size_t i=0; i<proxyData.size(); i+=ProxyDataStride )
    {
        proxyData[ i + 3 ] *= scale;
        if ( determinant < 0.0f )
            SwapValues( proxyData[ i + 1 ], proxyData[ i + 2 ] );
    }
    if ( determinant < 0.0f )
    {
        for ( size_t t=0; t+2<simTriangles.size(); t+=3 )
            SwapValues( simTriangles[ t + 1 ], simTriangles[ t + 2 ] );
        for ( size_t t=0; t+2<simPatternTriangles.size(); t+=3 )
            SwapValues( simPatternTriangles[ t + 1 ], simPatternTriangles[ t + 2 ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetCloth::RemapJoints( const GUCEF::vector< Int32 >& jointMap )
{GUCEF_TRACE;

    const UInt32 influences = simInfluencesPerVertex;
    if ( 0 == influences || simJoints.size() != simWeights.size() )
        return;
    const size_t vertexCount = simJoints.size() / influences;
    for ( size_t v=0; v<vertexCount; ++v )
    {
        bool lost = false;
        Float32 sum = 0.0f;
        for ( UInt32 k=0; k<influences; ++k )
        {
            const size_t at = v * influences + k;
            const Int32 joint = simJoints[ at ] < jointMap.size() ? jointMap[ simJoints[ at ] ] : -1;
            if ( joint < 0 )
            {
                if ( simWeights[ at ] > 0.0f )
                    lost = true;
                simJoints[ at ] = 0;
                simWeights[ at ] = 0.0f;
            }
            else
            {
                simJoints[ at ] = (UInt32) joint;
            }
            sum += simWeights[ at ];
        }
        if ( lost && sum > 0.0f )
            for ( UInt32 k=0; k<influences; ++k )
                simWeights[ v * influences + k ] /= sum;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetCloth::TakeArrays( const CAssetCloth& source )
{GUCEF_TRACE;

    if ( source.weightMaps.size() != weightMaps.size() )
        return false;
    simPositions = source.simPositions;
    simNormals = source.simNormals;
    simPatternPositions = source.simPatternPositions;
    simTriangles = source.simTriangles;
    simPatternTriangles = source.simPatternTriangles;
    simPatternToSim = source.simPatternToSim;
    simJoints = source.simJoints;
    simWeights = source.simWeights;
    tetherStarts = source.tetherStarts;
    tetherAnchors = source.tetherAnchors;
    tetherLengths = source.tetherLengths;
    renderToSim = source.renderToSim;
    proxyTriangles = source.proxyTriangles;
    proxyData = source.proxyData;
    for ( size_t m=0; m<weightMaps.size(); ++m )
        weightMaps[ m ].values = source.weightMaps[ m ].values;
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
