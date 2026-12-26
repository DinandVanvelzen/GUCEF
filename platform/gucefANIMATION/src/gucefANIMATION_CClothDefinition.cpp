/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CDATANODEARRAYS_H
#include "gucefANIMATION_CDataNodeArrays.h"
#define GUCEF_ANIMATION_CDATANODEARRAYS_H
#endif /* GUCEF_ANIMATION_CDATANODEARRAYS_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CClothDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CClothDefinition::FileExtension = "gupcloth";
const char* const CClothDefinition::FormatName = "cloth";
const UInt32 CClothDefinition::ProxyDataStride;
const UInt32 CClothDefinition::RenderKinematic;
const UInt32 CClothDefinition::InvalidIndex;
const UInt32 CClothDefinition::FormatVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CClothDefinition::SContent TContent;

/*-------------------------------------------------------------------------*/

bool
Fail( CORE::CString& problem, const char* why )
{GUCEF_TRACE;
    problem = why;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
AllBelow( const CClothDefinition::TUInt32Vector& values, size_t limit )
{GUCEF_TRACE;
    for ( size_t i=0; i<values.size(); ++i )
        if ( values[ i ] >= limit )
            return false;
    return true;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CClothDefinition::SWeightMap::SWeightMap( void )
    : name()
    , values()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CClothDefinition::SParameter::SParameter( void )
    : name()
    , low( 0.0f )
    , high( 0.0f )
    , weightMap()
    , text()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CClothDefinition::SCollider::SCollider( void )
    : boneName()
    , shape( COLLIDERSHAPE_SPHERE )
    , radius( 0.0f )
    , halfHeight( 0.0f )
{GUCEF_TRACE;
    position[ 0 ] = position[ 1 ] = position[ 2 ] = 0.0f;
    rotation[ 0 ] = rotation[ 1 ] = rotation[ 2 ] = 0.0f;
    rotation[ 3 ] = 1.0f;
    halfExtents[ 0 ] = halfExtents[ 1 ] = halfExtents[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CClothDefinition::SContent::SContent( void )
    : name()
    , renderMesh()
    , renderSubMeshes()
    , simPositions()
    , simNormals()
    , simTriangles()
    , simPatternPositions()
    , simPatternTriangles()
    , simPatternToSim()
    , boneNames()
    , influences( 0 )
    , simBones()
    , simWeights()
    , tetherStarts()
    , tetherAnchors()
    , tetherLengths()
    , isProxyMapping( false )
    , renderToSim()
    , proxyInfluences( 0 )
    , proxyTriangles()
    , proxyData()
    , weightMaps()
    , parameters()
    , colliders()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CClothDefinition::CClothDefinition( void )
    : m_content()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CClothDefinition::SContent&
CClothDefinition::GetContent( void ) const
{GUCEF_TRACE;
    return m_content;
}

/*-------------------------------------------------------------------------*/

void
CClothDefinition::SetContent( const SContent& content )
{GUCEF_TRACE;
    m_content = content;
}

/*-------------------------------------------------------------------------*/

UInt32
CClothDefinition::GetSimVertexCount( void ) const
{GUCEF_TRACE;
    return static_cast< UInt32 >( m_content.simPositions.size() / 3 );
}

/*-------------------------------------------------------------------------*/

UInt32
CClothDefinition::GetRenderVertexCount( void ) const
{GUCEF_TRACE;
    if ( !m_content.isProxyMapping )
        return static_cast< UInt32 >( m_content.renderToSim.size() );
    return m_content.proxyInfluences > 0 ? static_cast< UInt32 >( m_content.proxyTriangles.size() / m_content.proxyInfluences ) : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CClothDefinition::FindWeightMap( const CORE::CString& name ) const
{GUCEF_TRACE;
    for ( size_t i=0; i<m_content.weightMaps.size(); ++i )
        if ( m_content.weightMaps[ i ].name == name )
            return static_cast< UInt32 >( i );
    return InvalidIndex;
}

/*-------------------------------------------------------------------------*/

UInt32
CClothDefinition::FindParameter( const CORE::CString& name ) const
{GUCEF_TRACE;
    for ( size_t i=0; i<m_content.parameters.size(); ++i )
        if ( m_content.parameters[ i ].name == name )
            return static_cast< UInt32 >( i );
    return InvalidIndex;
}

/*-------------------------------------------------------------------------*/

bool
CClothDefinition::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;
    const SContent& c = m_content;
    const size_t vertices = c.simPositions.size() / 3;
    if ( 0 != c.simPositions.size() % 3 || vertices == 0 )
        return Fail( problem, "simPositions needs 3 floats per vertex and at least one vertex" );
    if ( !c.simNormals.empty() && c.simNormals.size() != c.simPositions.size() )
        return Fail( problem, "simNormals needs 3 floats per vertex" );
    if ( 0 != c.simTriangles.size() % 3 || !AllBelow( c.simTriangles, vertices ) )
        return Fail( problem, "simTriangles needs 3 vertex indices per triangle" );
    if ( 0 != c.simPatternPositions.size() % 2 || 0 != c.simPatternTriangles.size() % 3 )
        return Fail( problem, "the pattern needs 2 floats per vertex and 3 indices per triangle" );
    const size_t patternVertices = c.simPatternPositions.size() / 2;
    if ( !AllBelow( c.simPatternTriangles, patternVertices ) || c.simPatternToSim.size() != patternVertices || !AllBelow( c.simPatternToSim, vertices ) )
        return Fail( problem, "the pattern refers beyond its vertices or the simulation vertices" );
    if ( c.influences > 0 )
    {
        if ( c.simBones.size() != vertices * c.influences || c.simWeights.size() != vertices * c.influences || !AllBelow( c.simBones, c.boneNames.size() ) )
            return Fail( problem, "the skinning needs 'influences' bones and weights per vertex, bones inside boneNames" );
    }
    else if ( !c.simBones.empty() || !c.simWeights.empty() )
        return Fail( problem, "the skinning lists need influences above 0" );
    if ( !c.tetherStarts.empty() )
    {
        if ( c.tetherStarts.size() != vertices + 1 || c.tetherStarts[ 0 ] != 0 || c.tetherStarts[ vertices ] != c.tetherAnchors.size() || c.tetherAnchors.size() != c.tetherLengths.size() )
            return Fail( problem, "the tether rows are not closed over the anchors and lengths" );
        for ( size_t v=0; v<vertices; ++v )
            if ( c.tetherStarts[ v + 1 ] < c.tetherStarts[ v ] )
                return Fail( problem, "the tether rows decrease" );
        if ( !AllBelow( c.tetherAnchors, vertices ) )
            return Fail( problem, "a tether anchor is beyond the vertices" );
    }
    else if ( !c.tetherAnchors.empty() || !c.tetherLengths.empty() )
        return Fail( problem, "tethers without rows" );
    if ( c.isProxyMapping )
    {
        if ( c.proxyInfluences == 0 || c.proxyData.size() != c.proxyTriangles.size() * ProxyDataStride || 0 != c.proxyTriangles.size() % c.proxyInfluences ||
             !AllBelow( c.proxyTriangles, c.simTriangles.size() / 3 ) )
            return Fail( problem, "the proxy mapping needs triangles inside the simulation mesh and 5 floats per entry" );
    }
    else
    {
        for ( size_t r=0; r<c.renderToSim.size(); ++r )
            if ( c.renderToSim[ r ] != RenderKinematic && c.renderToSim[ r ] >= vertices )
                return Fail( problem, "renderToSim refers beyond the simulation vertices" );
    }
    for ( size_t m=0; m<c.weightMaps.size(); ++m )
        if ( c.weightMaps[ m ].values.size() != vertices )
            return Fail( problem, "a weight map needs one value per simulation vertex" );
    for ( size_t p=0; p<c.parameters.size(); ++p )
        if ( !c.parameters[ p ].weightMap.IsNULLOrEmpty() && InvalidIndex == FindWeightMap( c.parameters[ p ].weightMap ) )
            return Fail( problem, "a parameter names a weight map that does not exist" );
    for ( size_t k=0; k<c.colliders.size(); ++k )
        if ( c.colliders[ k ].shape > COLLIDERSHAPE_BOX )
            return Fail( problem, "a collider has an unknown shape" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClothDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    typedef CDataNodeArrays A;
    const SContent& c = m_content;
    size_t largest = c.simPositions.size();
    largest = largest < c.simTriangles.size() ? c.simTriangles.size() : largest;
    largest = largest < c.simPatternPositions.size() ? c.simPatternPositions.size() : largest;
    largest = largest < c.simBones.size() ? c.simBones.size() : largest;
    largest = largest < c.proxyData.size() ? c.proxyData.size() : largest;
    largest = largest < c.renderToSim.size() ? c.renderToSim.size() : largest;
    largest = largest < c.tetherAnchors.size() ? c.tetherAnchors.size() : largest;
    for ( size_t m=0; m<c.weightMaps.size(); ++m )
        largest = largest < c.weightMaps[ m ].values.size() ? c.weightMaps[ m ].values.size() : largest;
    if ( !A::IsEncodable( largest, 4 ) )
        return false;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "format", CORE::CString( FormatName ) );
    node.SetAttribute( "version", FormatVersion );
    node.SetAttribute( "encoding", CORE::CString( A::Encoding ) );
    node.SetAttribute( "name", c.name );
    node.SetAttribute( "renderMesh", c.renderMesh );
    node.SetAttribute( "influences", c.influences );
    node.SetAttribute( "isProxyMapping", (UInt32) ( c.isProxyMapping ? 1 : 0 ) );
    node.SetAttribute( "proxyInfluences", c.proxyInfluences );

    node.DelChild( "boneNames" );
    A::PutStrings( node, "boneNames", c.boneNames );
    A::PutUInt32s( node, "renderSubMeshes", c.renderSubMeshes );
    A::PutFloats( node, "simPositions", c.simPositions );
    A::PutFloats( node, "simNormals", c.simNormals );
    A::PutUInt32s( node, "simTriangles", c.simTriangles );
    A::PutFloats( node, "simPatternPositions", c.simPatternPositions );
    A::PutUInt32s( node, "simPatternTriangles", c.simPatternTriangles );
    A::PutUInt32s( node, "simPatternToSim", c.simPatternToSim );
    A::PutUInt32s( node, "simBones", c.simBones );
    A::PutFloats( node, "simWeights", c.simWeights );
    A::PutUInt32s( node, "tetherStarts", c.tetherStarts );
    A::PutUInt32s( node, "tetherAnchors", c.tetherAnchors );
    A::PutFloats( node, "tetherLengths", c.tetherLengths );
    A::PutUInt32s( node, "renderToSim", c.renderToSim );
    A::PutUInt32s( node, "proxyTriangles", c.proxyTriangles );
    A::PutFloats( node, "proxyData", c.proxyData );

    node.DelChild( "weightMaps" );
    CORE::CDataNode* maps = node.AddChild( "weightMaps", GUCEF_DATATYPE_ARRAY );
    for ( size_t m=0; m<c.weightMaps.size(); ++m )
    {
        CORE::CDataNode* mapNode = maps->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        mapNode->SetAttribute( "name", c.weightMaps[ m ].name );
        A::PutFloats( *mapNode, "values", c.weightMaps[ m ].values );
    }

    node.DelChild( "parameters" );
    CORE::CDataNode* parameters = node.AddChild( "parameters", GUCEF_DATATYPE_ARRAY );
    for ( size_t p=0; p<c.parameters.size(); ++p )
    {
        const SParameter& parameter = c.parameters[ p ];
        CORE::CDataNode* parameterNode = parameters->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        parameterNode->SetAttribute( "name", parameter.name );
        A::PutFloat( *parameterNode, "low", parameter.low );
        A::PutFloat( *parameterNode, "high", parameter.high );
        parameterNode->SetAttribute( "weightMap", parameter.weightMap );
        parameterNode->SetAttribute( "text", parameter.text );
    }

    node.DelChild( "colliders" );
    CORE::CDataNode* colliders = node.AddChild( "colliders", GUCEF_DATATYPE_ARRAY );
    for ( size_t k=0; k<c.colliders.size(); ++k )
    {
        const SCollider& collider = c.colliders[ k ];
        CORE::CDataNode* colliderNode = colliders->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        colliderNode->SetAttribute( "boneName", collider.boneName );
        colliderNode->SetAttribute( "shape", (UInt32) collider.shape );
        A::PutFloats( *colliderNode, "position", TFloat32Vector( collider.position, collider.position + 3 ) );
        A::PutFloats( *colliderNode, "rotation", TFloat32Vector( collider.rotation, collider.rotation + 4 ) );
        A::PutFloat( *colliderNode, "radius", collider.radius );
        A::PutFloat( *colliderNode, "halfHeight", collider.halfHeight );
        A::PutFloats( *colliderNode, "halfExtents", TFloat32Vector( collider.halfExtents, collider.halfExtents + 3 ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClothDefinition::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;
    typedef CDataNodeArrays A;
    if ( !CheckDocumentFormat( node, FormatName, FormatVersion ) )
        return Fail( problem, "the data is not a cloth document (format \"cloth\")" );
    if ( !A::CheckEncoding( node, problem ) )
        return false;

    SContent c;
    c.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    c.renderMesh = node.GetAttributeValueOrChildValueByName( "renderMesh" ).AsString();
    c.influences = node.GetAttributeValueOrChildValueByName( "influences" ).AsUInt32( 0 );
    c.isProxyMapping = 0 != node.GetAttributeValueOrChildValueByName( "isProxyMapping" ).AsUInt32( 0 );
    c.proxyInfluences = node.GetAttributeValueOrChildValueByName( "proxyInfluences" ).AsUInt32( 0 );
    A::GetStrings( node, "boneNames", c.boneNames );
    if ( !A::GetUInt32s( node, "renderSubMeshes", c.renderSubMeshes, problem ) || !A::GetFloats( node, "simPositions", c.simPositions, problem ) || !A::GetFloats( node, "simNormals", c.simNormals, problem ) ||
         !A::GetUInt32s( node, "simTriangles", c.simTriangles, problem ) || !A::GetFloats( node, "simPatternPositions", c.simPatternPositions, problem ) ||
         !A::GetUInt32s( node, "simPatternTriangles", c.simPatternTriangles, problem ) || !A::GetUInt32s( node, "simPatternToSim", c.simPatternToSim, problem ) ||
         !A::GetUInt32s( node, "simBones", c.simBones, problem ) || !A::GetFloats( node, "simWeights", c.simWeights, problem ) ||
         !A::GetUInt32s( node, "tetherStarts", c.tetherStarts, problem ) || !A::GetUInt32s( node, "tetherAnchors", c.tetherAnchors, problem ) ||
         !A::GetFloats( node, "tetherLengths", c.tetherLengths, problem ) || !A::GetUInt32s( node, "renderToSim", c.renderToSim, problem ) ||
         !A::GetUInt32s( node, "proxyTriangles", c.proxyTriangles, problem ) || !A::GetFloats( node, "proxyData", c.proxyData, problem ) )
        return false;

    const CORE::CDataNode* maps = node.FindChild( "weightMaps" );
    if ( GUCEF_NULL != maps )
    {
        for ( const CORE::CDataNode* mapNode = maps->GetFirstChild(); GUCEF_NULL != mapNode; mapNode = mapNode->GetNext() )
        {
            SWeightMap map;
            map.name = mapNode->GetAttributeValueOrChildValueByName( "name" ).AsString();
            if ( !A::GetFloats( *mapNode, "values", map.values, problem ) )
                return false;
            c.weightMaps.push_back( map );
        }
    }

    const CORE::CDataNode* parameters = node.FindChild( "parameters" );
    if ( GUCEF_NULL != parameters )
    {
        for ( const CORE::CDataNode* parameterNode = parameters->GetFirstChild(); GUCEF_NULL != parameterNode; parameterNode = parameterNode->GetNext() )
        {
            SParameter parameter;
            parameter.name = parameterNode->GetAttributeValueOrChildValueByName( "name" ).AsString();
            parameter.weightMap = parameterNode->GetAttributeValueOrChildValueByName( "weightMap" ).AsString();
            parameter.text = parameterNode->GetAttributeValueOrChildValueByName( "text" ).AsString();
            if ( !A::GetFloat( *parameterNode, "low", parameter.low, problem ) || !A::GetFloat( *parameterNode, "high", parameter.high, problem ) )
                return false;
            c.parameters.push_back( parameter );
        }
    }

    const CORE::CDataNode* colliders = node.FindChild( "colliders" );
    if ( GUCEF_NULL != colliders )
    {
        for ( const CORE::CDataNode* colliderNode = colliders->GetFirstChild(); GUCEF_NULL != colliderNode; colliderNode = colliderNode->GetNext() )
        {
            SCollider collider;
            collider.boneName = colliderNode->GetAttributeValueOrChildValueByName( "boneName" ).AsString();
            const UInt32 shape = colliderNode->GetAttributeValueOrChildValueByName( "shape" ).AsUInt32( 0 );
            if ( shape > COLLIDERSHAPE_BOX )
                return Fail( problem, "a collider has an unknown shape" );
            collider.shape = static_cast< TColliderShape >( shape );
            TFloat32Vector position, rotation, extents;
            if ( !A::GetFloats( *colliderNode, "position", position, problem ) || !A::GetFloats( *colliderNode, "rotation", rotation, problem ) ||
                 !A::GetFloats( *colliderNode, "halfExtents", extents, problem ) || !A::GetFloat( *colliderNode, "radius", collider.radius, problem ) ||
                 !A::GetFloat( *colliderNode, "halfHeight", collider.halfHeight, problem ) )
                return false;
            if ( ( !position.empty() && 3 != position.size() ) || ( !rotation.empty() && 4 != rotation.size() ) || ( !extents.empty() && 3 != extents.size() ) )
                return Fail( problem, "a collider needs 3 floats for position and halfExtents and 4 for rotation" );
            for ( size_t i=0; i<position.size(); ++i )
                collider.position[ i ] = position[ i ];
            for ( size_t i=0; i<rotation.size(); ++i )
                collider.rotation[ i ] = rotation[ i ];
            for ( size_t i=0; i<extents.size(); ++i )
                collider.halfExtents[ i ] = extents[ i ];
            c.colliders.push_back( collider );
        }
    }

    CClothDefinition candidate;
    candidate.SetContent( c );
    if ( !candidate.IsValid( problem ) )
        return false;
    m_content = c;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
