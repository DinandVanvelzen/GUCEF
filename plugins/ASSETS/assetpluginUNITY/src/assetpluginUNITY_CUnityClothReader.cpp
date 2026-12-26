/*
 *  the converter of the Unity Cloth component to a simulated garment of the intermediate model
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

#include <algorithm>
#include <functional>
#include <queue>
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#include "assetpluginUNITY_CUnityClothReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CUnityClothReader::UnlimitedDistanceFactor = 1000000.0f;

namespace {

typedef GUCEF::vector< Float32 > TFloatVector;
typedef GUCEF::vector< UInt32 > TUInt32Vector;
typedef MATH::TFloat32Vector3D TVector;

/** A coefficient at or above this value is the 'no limit' value of Unity (the largest float) */
const Float32 UnlimitedThreshold = 1.0e30f;

/** The state of the mesh of the node as the cloth needs it: the vertices of all submeshes in a row */
class CMeshVertices
{
    public:

    CMeshVertices( void ) : m_influences( 0 ), m_count( 0 ) {}

    /** Takes the vertices of all submeshes; the joints and weights of a submesh with fewer influences are padded with joint 0, weight 0 */
    void Gather( const ASSETCONVERTER::CAssetMesh& mesh )
    {GUCEF_TRACE;

        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
            if ( mesh.subMeshes[ s ].m_influencesPerVertex > m_influences && !mesh.subMeshes[ s ].m_joints.empty() )
                m_influences = mesh.subMeshes[ s ].m_influencesPerVertex;
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const ASSETCONVERTER::CAssetSubMesh& sub = mesh.subMeshes[ s ];
            const UInt32 count = (UInt32) ( sub.m_positions.size() / 3 );
            m_submeshStart.push_back( m_count );
            m_positions.insert( m_positions.end(), sub.m_positions.begin(), sub.m_positions.begin() + (size_t) count * 3 );
            if ( sub.m_normals.size() >= (size_t) count * 3 )
                m_normals.insert( m_normals.end(), sub.m_normals.begin(), sub.m_normals.begin() + (size_t) count * 3 );
            else
                m_normals.insert( m_normals.end(), (size_t) count * 3, 0.0f );
            for ( UInt32 v=0; v<count; ++v )
            {
                for ( UInt32 i=0; i<m_influences; ++i )
                {
                    const bool has = i < sub.m_influencesPerVertex && sub.m_joints.size() >= ( (size_t) v + 1 ) * sub.m_influencesPerVertex && sub.m_weights.size() >= ( (size_t) v + 1 ) * sub.m_influencesPerVertex;
                    m_joints.push_back( has ? sub.m_joints[ (size_t) v * sub.m_influencesPerVertex + i ] : 0 );
                    m_weights.push_back( has ? sub.m_weights[ (size_t) v * sub.m_influencesPerVertex + i ] : 0.0f );
                }
            }
            m_count += count;
        }
    }

    UInt32 GetCount( void ) const { return m_count; }
    UInt32 GetInfluences( void ) const { return m_influences; }
    const TFloatVector& GetPositions( void ) const { return m_positions; }
    const TFloatVector& GetNormals( void ) const { return m_normals; }
    const TUInt32Vector& GetJoints( void ) const { return m_joints; }
    const TFloatVector& GetWeights( void ) const { return m_weights; }

    /** The index of the first vertex of the submesh among all vertices */
    UInt32 GetSubmeshStart( size_t submesh ) const { return m_submeshStart[ submesh ]; }

    private:

    TFloatVector m_positions;
    TFloatVector m_normals;
    TUInt32Vector m_submeshStart;
    UInt32 m_influences;
    TUInt32Vector m_joints;
    TFloatVector m_weights;
    UInt32 m_count;
};

UInt32
BitsOf( Float32 value )
{
    if ( 0.0f == value )
        return 0;
    UInt32 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    return bits;
}

/** Orders the vertices by the bits of their position, equal positions by their index */
class CPositionOrder
{
    public:

    explicit CPositionOrder( const TFloatVector& positions ) : m_positions( positions ) {}

    bool operator()( UInt32 a, UInt32 b ) const
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 left = BitsOf( m_positions[ (size_t) a * 3 + c ] );
            const UInt32 right = BitsOf( m_positions[ (size_t) b * 3 + c ] );
            if ( left != right )
                return left < right;
        }
        return a < b;
    }

    private:

    const TFloatVector& m_positions;
};

bool
SamePosition( const TFloatVector& positions, UInt32 a, UInt32 b )
{
    for ( UInt32 c=0; c<3; ++c )
        if ( BitsOf( positions[ (size_t) a * 3 + c ] ) != BitsOf( positions[ (size_t) b * 3 + c ] ) )
            return false;
    return true;
}

/**
 *  The simulation vertex of every vertex: the vertices at one position are one, numbered in the order in which the
 *  positions first occur. 'first' gets the first vertex of every simulation vertex.
 */
UInt32
Weld( const CMeshVertices& vertices, TUInt32Vector& weldedOf, TUInt32Vector& first )
{GUCEF_TRACE;

    TUInt32Vector order( vertices.GetCount() );
    for ( UInt32 v=0; v<vertices.GetCount(); ++v )
        order[ v ] = v;
    std::sort( order.begin(), order.end(), CPositionOrder( vertices.GetPositions() ) );

    // the first vertex (lowest index) of the vertex's position
    TUInt32Vector representative( vertices.GetCount(), 0 );
    for ( UInt32 o=0; o<vertices.GetCount(); ++o )
    {
        const bool sameAsPrevious = o > 0 && SamePosition( vertices.GetPositions(), order[ o ], order[ o - 1 ] );
        representative[ order[ o ] ] = sameAsPrevious ? representative[ order[ o - 1 ] ] : order[ o ];
    }

    weldedOf.assign( vertices.GetCount(), 0 );
    first.clear();
    for ( UInt32 v=0; v<vertices.GetCount(); ++v )
    {
        if ( representative[ v ] == v )
        {
            weldedOf[ v ] = (UInt32) first.size();
            first.push_back( v );
        }
        else
        {
            weldedOf[ v ] = weldedOf[ representative[ v ] ];
        }
    }
    return (UInt32) first.size();
}

void
ReadCoefficients( const CORE::CDataNode& body, TFloatVector& maxDistance, TFloatVector& collisionSphereDistance )
{GUCEF_TRACE;

    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( body.FindChild( "m_Coefficients" ), items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        maxDistance.push_back( CUnityYamlReader::GetFloat( *items[ i ], "maxDistance", 0.0f ) );
        collisionSphereDistance.push_back( CUnityYamlReader::GetFloat( *items[ i ], "collisionSphereDistance", 0.0f ) );
    }
}

/** The coefficient values of the simulation vertices: by the welded count, or by the vertex count of the mesh (the first vertex of each) */
bool
ToSimVertices( const TFloatVector& coefficients, const TUInt32Vector& first, UInt32 vertexCount, TFloatVector& values )
{GUCEF_TRACE;

    values.clear();
    if ( coefficients.size() == first.size() )
    {
        values = coefficients;
        return true;
    }
    if ( coefficients.size() == vertexCount )
    {
        for ( size_t w=0; w<first.size(); ++w )
            values.push_back( coefficients[ first[ w ] ] );
        return true;
    }
    return false;
}

Float32
LargestLimited( const TFloatVector& values )
{
    Float32 largest = 0.0f;
    for ( size_t v=0; v<values.size(); ++v )
        if ( values[ v ] < UnlimitedThreshold && values[ v ] > largest )
            largest = values[ v ];
    return largest;
}

/** The value of one hexadecimal digit; 16 for anything else */
UInt32
HexValue( char digit )
{
    if ( digit >= '0' && digit <= '9' )
        return (UInt32) ( digit - '0' );
    if ( digit >= 'a' && digit <= 'f' )
        return (UInt32) ( digit - 'a' + 10 );
    if ( digit >= 'A' && digit <= 'F' )
        return (UInt32) ( digit - 'A' + 10 );
    return 16;
}

/**
 *  The numbers of the array member 'key' of 32 bit indices: a sequence of numbers, or the hexadecimal text of the
 *  elements little endian (8 digits each) that Unity writes for larger arrays. An empty or missing member is an empty list.
 */
void
ReadIndexList( const CORE::CDataNode& body, const char* key, TUInt32Vector& indices )
{GUCEF_TRACE;

    indices.clear();
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( body.FindChild( key ), items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        Int64 value = 0;
        if ( CUnityYamlReader::ParseInt64( CUnityYamlReader::GetItemText( *items[ i ] ), value ) && value >= 0 )
            indices.push_back( (UInt32) value );
    }
    if ( !items.empty() )
        return;

    const CORE::CString text = CUnityYamlReader::GetString( body, key ).Trim( true ).Trim( false );
    if ( text.Length() < 8 || 0 != text.Length() % 8 )
        return;
    for ( UInt32 d=0; d+8<=text.Length(); d+=8 )
    {
        UInt32 value = 0;
        bool valid = true;
        for ( UInt32 b=0; b<4 && valid; ++b )
        {
            const UInt32 high = HexValue( text.C_String()[ d + b * 2 ] );
            const UInt32 low = HexValue( text.C_String()[ d + b * 2 + 1 ] );
            valid = high < 16 && low < 16;
            value |= ( ( high << 4 ) | low ) << ( 8 * b );
        }
        if ( valid )
            indices.push_back( value );
    }
}

void
AddParameter( ASSETCONVERTER::CAssetCloth& cloth, const char* name, Float32 low, Float32 high, const char* weightMap, bool isDistance )
{
    ASSETCONVERTER::CAssetClothParameter parameter;
    parameter.name = name;
    parameter.low = low;
    parameter.high = high;
    parameter.weightMap = weightMap;
    parameter.isDistance = isDistance;
    cloth.parameters.push_back( parameter );
}

/**
 *  The tethers: every vertex that moves is tied to the nearest vertex that does not, along the edges of the simulation mesh.
 *  Returns whether there are any.
 */
bool
BuildTethers( ASSETCONVERTER::CAssetCloth& cloth, const TFloatVector& maxDistance )
{GUCEF_TRACE;

    const UInt32 count = cloth.GetSimVertexCount();
    typedef std::pair< Float32, UInt32 > TEntry;
    GUCEF::vector< GUCEF::vector< TEntry > > edges( count );
    for ( size_t t=0; t+2<cloth.simTriangles.size(); t+=3 )
    {
        for ( UInt32 e=0; e<3; ++e )
        {
            const UInt32 a = cloth.simTriangles[ t + e ];
            const UInt32 b = cloth.simTriangles[ t + ( e + 1 ) % 3 ];
            const TVector pa( cloth.simPositions[ (size_t) a * 3 ], cloth.simPositions[ (size_t) a * 3 + 1 ], cloth.simPositions[ (size_t) a * 3 + 2 ] );
            const TVector pb( cloth.simPositions[ (size_t) b * 3 ], cloth.simPositions[ (size_t) b * 3 + 1 ], cloth.simPositions[ (size_t) b * 3 + 2 ] );
            const Float32 length = ( pb - pa ).GetLength();
            edges[ a ].push_back( TEntry( length, b ) );
            edges[ b ].push_back( TEntry( length, a ) );
        }
    }

    const UInt32 none = 0xFFFFFFFFu;
    TFloatVector distance( count, UnlimitedThreshold );
    TUInt32Vector anchor( count, none );
    std::priority_queue< TEntry, GUCEF::vector< TEntry >, std::greater< TEntry > > queue;
    UInt32 fixedCount = 0;
    for ( UInt32 v=0; v<count; ++v )
    {
        if ( maxDistance[ v ] <= 0.0f )
        {
            distance[ v ] = 0.0f;
            anchor[ v ] = v;
            queue.push( TEntry( 0.0f, v ) );
            ++fixedCount;
        }
    }
    if ( 0 == fixedCount || fixedCount == count )
        return false;
    while ( !queue.empty() )
    {
        const TEntry top = queue.top();
        queue.pop();
        if ( top.first > distance[ top.second ] )
            continue;
        for ( size_t e=0; e<edges[ top.second ].size(); ++e )
        {
            const UInt32 next = edges[ top.second ][ e ].second;
            const Float32 candidate = top.first + edges[ top.second ][ e ].first;
            if ( candidate < distance[ next ] )
            {
                distance[ next ] = candidate;
                anchor[ next ] = anchor[ top.second ];
                queue.push( TEntry( candidate, next ) );
            }
        }
    }

    cloth.tetherStarts.assign( 1, 0 );
    for ( UInt32 v=0; v<count; ++v )
    {
        if ( maxDistance[ v ] > 0.0f && anchor[ v ] != none )
        {
            cloth.tetherAnchors.push_back( anchor[ v ] );
            cloth.tetherLengths.push_back( distance[ v ] );
        }
        cloth.tetherStarts.push_back( (UInt32) cloth.tetherAnchors.size() );
    }
    if ( cloth.tetherAnchors.empty() )
    {
        cloth.tetherStarts.clear();
        return false;
    }
    return true;
}

void
AddCollider( UInt32 node, ASSETCONVERTER::CAssetCloth& cloth )
{
    for ( size_t c=0; c<cloth.colliderNodes.size(); ++c )
        if ( cloth.colliderNodes[ c ] == node )
            return;
    cloth.colliderNodes.push_back( node );
}

/** The node of the collider component that a reference of the cloth names; -1 with a note when there is none */
Int32
ColliderNode( const CUnityReference& reference, const CUnityClothReader::TObjectNodeMap& objectNodes, const ASSETCONVERTER::CAssetScene& scene,
              const CORE::CString& what, CORE::CString::StringVector& notes )
{
    CUnityClothReader::TObjectNodeMap::const_iterator found = objectNodes.find( reference.fileId );
    if ( found == objectNodes.end() || (*found).second < 0 )
    {
        notes.push_back( what + " &" + CORE::Int64ToString( reference.fileId ) + " is not a component of the file: the cloth does not collide with it" );
        return -1;
    }
    if ( scene.m_nodes[ (*found).second ].colliders.empty() )
    {
        notes.push_back( what + " &" + CORE::Int64ToString( reference.fileId ) + " is not read as a collider: the cloth does not collide with it" );
        return -1;
    }
    return (*found).second;
}

}

/*-------------------------------------------------------------------------*/

Int32
CUnityClothReader::AddCloth( const CORE::CDataNode& body, UInt32 node, const TObjectNodeMap& objectNodes, ASSETCONVERTER::CAssetScene& scene,
                             CORE::CString::StringVector& notes, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    if ( node >= scene.m_nodes.size() || scene.m_nodes[ node ].mesh < 0 || (size_t) scene.m_nodes[ node ].mesh >= scene.m_meshes.size() )
    {
        problem = "the node has no mesh";
        return -1;
    }
    const Int32 meshIndex = scene.m_nodes[ node ].mesh;
    const ASSETCONVERTER::CAssetMesh& mesh = scene.m_meshes[ meshIndex ];

    CMeshVertices vertices;
    vertices.Gather( mesh );
    if ( 0 == vertices.GetCount() )
    {
        problem = "the mesh has no vertices";
        return -1;
    }
    if ( 0 == vertices.GetInfluences() || scene.m_nodes[ node ].skin < 0 )
    {
        problem = "the mesh has no skinning: the cloth has nothing to follow";
        return -1;
    }

    ASSETCONVERTER::CAssetCloth cloth;
    cloth.name = scene.m_nodes[ node ].name;
    cloth.source = ASSETCONVERTER::CLOTHSOURCE_UNITY;
    cloth.mesh = meshIndex;
    cloth.skin = scene.m_nodes[ node ].skin;
    cloth.mapping = ASSETCONVERTER::CLOTHMAPPING_DIRECT;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        cloth.subMeshes.push_back( (UInt32) s );

    // the simulation mesh: welded by position
    TUInt32Vector weldedOf, first;
    const UInt32 simCount = Weld( vertices, weldedOf, first );
    cloth.simPositions.reserve( (size_t) simCount * 3 );
    cloth.simInfluencesPerVertex = vertices.GetInfluences();
    for ( UInt32 w=0; w<simCount; ++w )
    {
        const UInt32 f = first[ w ];
        cloth.simPositions.insert( cloth.simPositions.end(), vertices.GetPositions().begin() + (size_t) f * 3, vertices.GetPositions().begin() + (size_t) f * 3 + 3 );
        cloth.simJoints.insert( cloth.simJoints.end(), vertices.GetJoints().begin() + (size_t) f * vertices.GetInfluences(), vertices.GetJoints().begin() + (size_t) ( f + 1 ) * vertices.GetInfluences() );
        cloth.simWeights.insert( cloth.simWeights.end(), vertices.GetWeights().begin() + (size_t) f * vertices.GetInfluences(), vertices.GetWeights().begin() + (size_t) ( f + 1 ) * vertices.GetInfluences() );
    }
    {
        // the normal of a simulation vertex is the mean of the normals of the vertices welded into it
        GUCEF::vector< TVector > sums( simCount );
        for ( UInt32 v=0; v<vertices.GetCount(); ++v )
            sums[ weldedOf[ v ] ] += TVector( vertices.GetNormals()[ (size_t) v * 3 ], vertices.GetNormals()[ (size_t) v * 3 + 1 ], vertices.GetNormals()[ (size_t) v * 3 + 2 ] );
        for ( UInt32 w=0; w<simCount; ++w )
        {
            TVector normal = sums[ w ];
            sums[ w ].TryNormalize( normal, 1e-12f );
            cloth.simNormals.push_back( normal.x );
            cloth.simNormals.push_back( normal.y );
            cloth.simNormals.push_back( normal.z );
        }
    }
    UInt32 degenerate = 0;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& sub = mesh.subMeshes[ s ];
        for ( size_t i=0; i+2<sub.m_indices.size(); i+=3 )
        {
            if ( sub.m_indices[ i ] >= sub.m_positions.size() / 3 || sub.m_indices[ i + 1 ] >= sub.m_positions.size() / 3 || sub.m_indices[ i + 2 ] >= sub.m_positions.size() / 3 )
                continue;
            const UInt32 a = weldedOf[ vertices.GetSubmeshStart( s ) + sub.m_indices[ i ] ];
            const UInt32 b = weldedOf[ vertices.GetSubmeshStart( s ) + sub.m_indices[ i + 1 ] ];
            const UInt32 c = weldedOf[ vertices.GetSubmeshStart( s ) + sub.m_indices[ i + 2 ] ];
            if ( a == b || b == c || a == c )
            {
                ++degenerate;
                continue;
            }
            cloth.simTriangles.push_back( a );
            cloth.simTriangles.push_back( b );
            cloth.simTriangles.push_back( c );
        }
    }
    cloth.renderToSim = weldedOf;

    // the coefficients
    TFloatVector maxDistanceCoefficients, sphereDistanceCoefficients;
    ReadCoefficients( body, maxDistanceCoefficients, sphereDistanceCoefficients );
    TFloatVector maxDistance, sphereDistance;
    bool haveCoefficients = false;
    if ( !maxDistanceCoefficients.empty() )
    {
        haveCoefficients = ToSimVertices( maxDistanceCoefficients, first, vertices.GetCount(), maxDistance ) &&
                           ToSimVertices( sphereDistanceCoefficients, first, vertices.GetCount(), sphereDistance );
        if ( !haveCoefficients )
            notes.push_back( "the cloth has " + CORE::UInt32ToString( (UInt32) maxDistanceCoefficients.size() ) + " coefficients, the mesh " + CORE::UInt32ToString( simCount ) +
                             " welded vertices and " + CORE::UInt32ToString( vertices.GetCount() ) + " vertices: the weight maps are not converted" );
    }
    if ( haveCoefficients )
    {
        const Float32 high = LargestLimited( maxDistance );
        const Float32 scale = high > 0.0f ? high : 1.0f;
        ASSETCONVERTER::CAssetClothWeightMap map;
        map.name = "maxDistance";
        UInt32 unlimited = 0;
        for ( size_t v=0; v<maxDistance.size(); ++v )
        {
            if ( maxDistance[ v ] >= UnlimitedThreshold )
            {
                map.values.push_back( UnlimitedDistanceFactor );
                ++unlimited;
            }
            else
            {
                map.values.push_back( maxDistance[ v ] / scale );
            }
        }
        cloth.weightMaps.push_back( map );
        AddParameter( cloth, "maxDistance", 0.0f, scale, "maxDistance", true );
        if ( unlimited > 0 )
            notes.push_back( CORE::UInt32ToString( unlimited ) + " cloth vertices have no distance limit: the map \"maxDistance\" gives them a million times the largest limited distance" );

        const Float32 sphereHigh = LargestLimited( sphereDistance );
        ASSETCONVERTER::CAssetClothWeightMap sphereMap;
        sphereMap.name = "collisionSphereDistance";
        for ( size_t v=0; v<sphereDistance.size(); ++v )
            sphereMap.values.push_back( sphereDistance[ v ] >= UnlimitedThreshold || sphereHigh <= 0.0f ? 0.0f : sphereDistance[ v ] / sphereHigh );
        cloth.weightMaps.push_back( sphereMap );
        if ( sphereHigh > 0.0f )
        {
            AddParameter( cloth, "backstopRadius", 0.0f, sphereHigh, "collisionSphereDistance", true );
            AddParameter( cloth, "backstopDistance", 0.0f, sphereHigh, "collisionSphereDistance", true );
            notes.push_back( "the collision sphere distance of the cloth vertices is the backstop (a sphere behind the skinned surface of that radius): Unity's separation sphere is not documented further" );
        }
    }

    // the settings
    AddParameter( cloth, "edgeStiffness", CUnityYamlReader::GetFloat( body, "m_StretchingStiffness", 1.0f ), 0.0f, "", false );
    AddParameter( cloth, "bendingStiffness", CUnityYamlReader::GetFloat( body, "m_BendingStiffness", 0.0f ), 0.0f, "", false );
    AddParameter( cloth, "gravityScale", CUnityYamlReader::GetBool( body, "m_UseGravity", true ) ? 1.0f : 0.0f, 0.0f, "", false );
    AddParameter( cloth, "damping", CUnityYamlReader::GetFloat( body, "m_Damping", 0.0f ), 0.0f, "", false );
    AddParameter( cloth, "friction", CUnityYamlReader::GetFloat( body, "m_Friction", 0.5f ), 0.0f, "", false );
    AddParameter( cloth, "linearVelocityScale", CUnityYamlReader::GetFloat( body, "m_WorldVelocityScale", 0.5f ), 0.0f, "", false );
    AddParameter( cloth, "angularVelocityScale", CUnityYamlReader::GetFloat( body, "m_WorldAccelerationScale", 1.0f ), 0.0f, "", false );
    AddParameter( cloth, "solverFrequency", CUnityYamlReader::GetFloat( body, "m_SolverFrequency", 120.0f ), 0.0f, "", false );
    AddParameter( cloth, "sleepThreshold", CUnityYamlReader::GetFloat( body, "m_SleepThreshold", 0.1f ), 0.0f, "", true );
    const Float32 selfDistance = CUnityYamlReader::GetFloat( body, "m_SelfCollisionDistance", 0.0f );
    if ( selfDistance > 0.0f )
    {
        AddParameter( cloth, "selfCollisionThickness", selfDistance, 0.0f, "", true );
        AddParameter( cloth, "selfCollisionStiffness", CUnityYamlReader::GetFloat( body, "m_SelfCollisionStiffness", 0.2f ), 0.0f, "", false );
    }
    if ( haveCoefficients && CUnityYamlReader::GetBool( body, "m_UseTethers", true ) && BuildTethers( cloth, maxDistance ) )
        AddParameter( cloth, "tetherStiffness", 1.0f, 0.0f, "", false );

    // the colliders
    CORE::CDataNode* facts = cloth.extras.FindOrAddChild( "unity", GUCEF_DATATYPE_OBJECT );
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( body.FindChild( "m_CapsuleColliders" ), items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CUnityReference reference;
        if ( !reference.Read( items[ i ] ) || reference.IsNull() )
            continue;
        const Int32 collider = ColliderNode( reference, objectNodes, scene, "the capsule collider", notes );
        if ( collider >= 0 )
            AddCollider( (UInt32) collider, cloth );
    }
    CUnityYamlReader::GetItems( body.FindChild( "m_SphereColliders" ), items );
    UInt32 pairs = 0;
    for ( size_t i=0; i<items.size(); ++i )
    {
        const CUnityReference firstSphere = CUnityReference::Get( *items[ i ], "first" );
        const CUnityReference secondSphere = CUnityReference::Get( *items[ i ], "second" );
        const Int32 a = firstSphere.IsNull() ? -1 : ColliderNode( firstSphere, objectNodes, scene, "the sphere collider", notes );
        const Int32 b = secondSphere.IsNull() ? -1 : ColliderNode( secondSphere, objectNodes, scene, "the sphere collider", notes );
        if ( a >= 0 )
            AddCollider( (UInt32) a, cloth );
        if ( b >= 0 )
            AddCollider( (UInt32) b, cloth );
        if ( a >= 0 && b >= 0 )
        {
            ++pairs;
            CORE::CDataNode* pair = facts->AddChild( "spherePair", GUCEF_DATATYPE_OBJECT );
            pair->SetAttribute( "first", scene.m_nodes[ a ].name );
            pair->SetAttribute( "second", scene.m_nodes[ b ].name );
        }
    }
    if ( pairs > 0 )
        notes.push_back( CORE::UInt32ToString( pairs ) + " sphere collider pairs of the cloth are tapered capsules in Unity: the two spheres of a pair collide on their own, the volume between them does not" );

    // what the solver has no counterpart for
    Float32 acceleration[ 3 ] = { 0.0f, 0.0f, 0.0f };
    Float32 randomAcceleration[ 3 ] = { 0.0f, 0.0f, 0.0f };
    CUnityYamlReader::GetComponents( body, "m_ExternalAcceleration", "xyz", acceleration );
    CUnityYamlReader::GetComponents( body, "m_RandomAcceleration", "xyz", randomAcceleration );
    const bool hasExternal = 0.0f != acceleration[ 0 ] || 0.0f != acceleration[ 1 ] || 0.0f != acceleration[ 2 ];
    const bool hasRandom = 0.0f != randomAcceleration[ 0 ] || 0.0f != randomAcceleration[ 1 ] || 0.0f != randomAcceleration[ 2 ];
    if ( hasExternal )
    {
        CORE::CDataNode* vector3 = facts->AddChild( "externalAcceleration", GUCEF_DATATYPE_OBJECT );
        vector3->SetAttribute( "x", acceleration[ 0 ] ); vector3->SetAttribute( "y", acceleration[ 1 ] ); vector3->SetAttribute( "z", acceleration[ 2 ] );
        notes.push_back( "the external acceleration of the cloth has no counterpart in the solver (wind is a runtime setting): kept in the extras" );
    }
    if ( hasRandom )
    {
        CORE::CDataNode* vector3 = facts->AddChild( "randomAcceleration", GUCEF_DATATYPE_OBJECT );
        vector3->SetAttribute( "x", randomAcceleration[ 0 ] ); vector3->SetAttribute( "y", randomAcceleration[ 1 ] ); vector3->SetAttribute( "z", randomAcceleration[ 2 ] );
        notes.push_back( "the random acceleration of the cloth has no counterpart in the solver: kept in the extras" );
    }
    const Float32 massScale = CUnityYamlReader::GetFloat( body, "m_CollisionMassScale", 0.0f );
    if ( 0.0f != massScale )
    {
        facts->SetAttribute( "collisionMassScale", massScale );
        notes.push_back( "the collision mass scale of the cloth has no counterpart in the solver: kept in the extras" );
    }
    const Int32 continuous = CUnityYamlReader::GetInt32( body, "m_UseContinuousCollision", 0 );
    if ( 0 != continuous )
    {
        facts->SetAttribute( "useContinuousCollision", continuous );
        notes.push_back( "continuous collision of the cloth is not a setting of the solver (it takes substeps from the solver frequency): kept in the extras" );
    }
    const Float32 virtualParticles = CUnityYamlReader::GetFloat( body, "m_UseVirtualParticles", 0.0f );
    CUnityYamlReader::TNodeList weights;
    CUnityYamlReader::GetItems( body.FindChild( "m_VirtualParticleWeights" ), weights );
    {
        TUInt32Vector particleIndices;
        ReadIndexList( body, "m_VirtualParticleIndices", particleIndices );
        CORE::CString indexText;
        for ( size_t i=0; i<particleIndices.size(); ++i )
            indexText += ( indexText.IsNULLOrEmpty() ? "" : "," ) + CORE::UInt32ToString( particleIndices[ i ] );
        if ( !indexText.IsNULLOrEmpty() )
            facts->SetAttribute( "virtualParticleIndices", indexText );
    }
    if ( 0.0f != virtualParticles || !weights.empty() )
    {
        facts->SetAttribute( "useVirtualParticles", virtualParticles );
        for ( size_t w=0; w<weights.size(); ++w )
        {
            Float32 value[ 3 ] = { 0.0f, 0.0f, 0.0f };
            CUnityYamlReader::GetComponents( weights[ w ], "xyz", value );
            CORE::CDataNode* weight = facts->AddChild( "virtualParticleWeight", GUCEF_DATATYPE_OBJECT );
            weight->SetAttribute( "x", value[ 0 ] ); weight->SetAttribute( "y", value[ 1 ] ); weight->SetAttribute( "z", value[ 2 ] );
        }
        notes.push_back( "the virtual particles of the cloth have no counterpart in the solver: the weights and indices are kept in the extras" );
    }
    TUInt32Vector selfIndices;
    ReadIndexList( body, "m_SelfAndInterCollisionIndices", selfIndices );
    if ( !selfIndices.empty() )
    {
        facts->SetAttribute( "selfAndInterCollisionIndexCount", (UInt32) selfIndices.size() );
        notes.push_back( CORE::UInt32ToString( (UInt32) selfIndices.size() ) + " vertices are selected for self and inter collision in Unity: the solver self collides every vertex" );
    }
    if ( degenerate > 0 )
        facts->SetAttribute( "degenerateTrianglesAfterWelding", degenerate );
    facts->SetAttribute( "vertexCount", vertices.GetCount() );
    facts->SetAttribute( "weldedVertexCount", simCount );
    facts->SetAttribute( "coefficientCount", (UInt32) maxDistanceCoefficients.size() );
    facts->SetAttribute( "enabled", CUnityYamlReader::GetBool( body, "m_Enabled", true ) );

    CORE::CString invalid;
    if ( !cloth.IsValid( invalid ) )
    {
        problem = "the cloth is not consistent: " + invalid;
        return -1;
    }
    scene.m_cloths.push_back( cloth );
    return (Int32) scene.m_cloths.size() - 1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
