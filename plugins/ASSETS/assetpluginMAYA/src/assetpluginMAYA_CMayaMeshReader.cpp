/*
 *  assetpluginMAYA: CMayaMeshReader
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

#include <stdlib.h>
#include <math.h>
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginMAYA_CMayaMeshReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const UInt32 NoIndex = 0xFFFFFFFFU;

static bool
ParseInt( const CORE::CString& text, Int32& value )
{
    const char* chars = text.C_String();
    char* end = GUCEF_NULL;
    if ( GUCEF_NULL == chars || '\0' == *chars )
        return false;
    const long parsed = strtol( chars, &end, 10 );
    if ( GUCEF_NULL == end || '\0' != *end )
        return false;
    value = (Int32) parsed;
    return true;
}

static UInt32
FindRoot( GUCEF::vector< UInt32 >& parents, UInt32 index )
{
    while ( parents[ index ] != index )
    {
        parents[ index ] = parents[ parents[ index ] ];
        index = parents[ index ];
    }
    return index;
}

}

/*-------------------------------------------------------------------------*/

CMayaMeshReader::CMayaMeshReader( const CMayaScene& scene, const CMayaConnectionIndex& connections )
    : m_scene( scene )
    , m_connections( connections )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaMeshReader::~CMayaMeshReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMayaMeshReader::HasStoredGeometry( const CMayaNode& node )
{GUCEF_TRACE;

    const CMayaAttribute* points = node.FindAttribute( "vt" );
    const CMayaAttribute* faces = node.FindAttribute( "fc" );
    return GUCEF_NULL != points && points->GetElementCount() > 0 && GUCEF_NULL != faces && !faces->GetTokens().empty();
}

/*-------------------------------------------------------------------------*/

Int32
CMayaMeshReader::FindGeometry( UInt32 shape, Int32& skinCluster, CORE::CString::StringVector& history ) const
{GUCEF_TRACE;

    skinCluster = -1;
    history.clear();
    UInt32 current = shape;
    for ( UInt32 step=0; step<64; ++step )
    {
        if ( HasStoredGeometry( m_scene.GetNode( current ) ) )
            return (Int32) current;
        const Int32 source = m_connections.FindSource( current, "i" );
        if ( source < 0 )
            return -1;
        UInt32 node = (UInt32) source;
        if ( m_scene.GetNode( node ).GetType() == "mesh" )
        {
            current = node;
            continue;
        }
        // a deformer or a history node: its input geometry is the next step
        for ( UInt32 hop=0; hop<64; ++hop )
        {
            const CORE::CString& type = m_scene.GetNode( node ).GetType();
            history.push_back( type );
            if ( type == "skinCluster" && skinCluster < 0 )
                skinCluster = (Int32) node;
            Int32 next = m_connections.FindSource( node, "ip[0].ig" );
            if ( next < 0 )
                next = m_connections.FindSource( node, "ig" );
            if ( next < 0 )
                next = m_connections.FindSource( node, "ip" );
            if ( next < 0 )
                return -1;
            node = (UInt32) next;
            if ( m_scene.GetNode( node ).GetType() == "mesh" )
                break;
        }
        current = node;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CMayaMeshReader::Prepare( const CMayaNode& geometry, ASSETCONVERTER::CPolygonMeshBuilder& builder, UInt32& faceCount, CORE::CString::StringVector& notes, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CMayaAttribute* pointAttribute = geometry.FindAttribute( "vt" );
    const CMayaAttribute* edgeAttribute = geometry.FindAttribute( "ed" );
    const CMayaAttribute* faceAttribute = geometry.FindAttribute( "fc" );
    if ( GUCEF_NULL == pointAttribute || GUCEF_NULL == edgeAttribute || GUCEF_NULL == faceAttribute || pointAttribute->GetComponentCount() < 3 || edgeAttribute->GetComponentCount() < 2 )
    {
        problem = "the points, edges or faces are missing or have the wrong number of values";
        return false;
    }
    const UInt32 pointCount = pointAttribute->GetElementCount();
    const UInt32 edgeCount = edgeAttribute->GetElementCount();

    // the points, with the offsets of the tweaks added
    GUCEF::vector< Float32 > positions( (size_t) pointCount * 3 );
    const CMayaAttribute* tweaks = geometry.FindAttribute( "pt" );
    for ( UInt32 p=0; p<pointCount; ++p )
        for ( UInt32 c=0; c<3; ++c )
        {
            Float64 value = pointAttribute->GetNumber( p, c, 0.0 );
            if ( GUCEF_NULL != tweaks && tweaks->GetComponentCount() >= 3 && p < tweaks->GetElementCount() )
                value += tweaks->GetNumber( p, c, 0.0 );
            positions[ (size_t) p * 3 + c ] = (Float32) value;
        }

    // the faces from their edges
    GUCEF::vector< UInt32 > faceCounts;
    GUCEF::vector< UInt32 > cornerPoints;
    GUCEF::vector< UInt32 > cornerEdges;
    GUCEF::vector< UInt32 > cornerFaces;
    GUCEF::vector< UInt32 > uvCorners[ ASSETCONVERTER::CAssetSubMesh::MaxUvSets ];
    UInt32 uvSetOf[ ASSETCONVERTER::CAssetSubMesh::MaxUvSets ];
    UInt32 uvSetCount = 0;
    UInt32 skippedUvSets = 0;
    UInt32 holes = 0;
    UInt32 badEdges = 0;
    const CORE::CString::StringVector& tokens = faceAttribute->GetTokens();
    size_t t = 0;
    while ( t < tokens.size() )
    {
        const CORE::CString& token = tokens[ t ];
        Int32 count = 0;
        if ( token == "f" && t + 1 < tokens.size() && ParseInt( tokens[ t + 1 ], count ) && count >= 0 && t + 2 + (size_t) count <= tokens.size() )
        {
            const UInt32 face = (UInt32) faceCounts.size();
            faceCounts.push_back( (UInt32) count );
            for ( Int32 e=0; e<count; ++e )
            {
                Int32 edge = 0;
                UInt32 point = NoIndex;
                UInt32 edgeIndex = NoIndex;
                if ( ParseInt( tokens[ t + 2 + (size_t) e ], edge ) )
                {
                    const bool reversed = edge < 0;
                    const UInt32 index = reversed ? (UInt32) ( -(Int64) edge - 1 ) : (UInt32) edge;
                    if ( index < edgeCount )
                    {
                        const Float64 value = edgeAttribute->GetNumber( index, reversed ? 1 : 0, -1.0 );
                        point = value >= 0.0 && value < (Float64) pointCount ? (UInt32) value : NoIndex;
                        edgeIndex = index;
                    }
                }
                if ( NoIndex == point )
                    ++badEdges;
                cornerPoints.push_back( point );
                cornerEdges.push_back( edgeIndex );
                cornerFaces.push_back( face );
            }
            t += 2 + (size_t) count;
        }
        else if ( token == "h" && t + 1 < tokens.size() && ParseInt( tokens[ t + 1 ], count ) && count >= 0 && t + 2 + (size_t) count <= tokens.size() )
        {
            ++holes;
            t += 2 + (size_t) count;
        }
        else if ( token == "mu" && t + 2 < tokens.size() && ParseInt( tokens[ t + 2 ], count ) && count >= 0 && t + 3 + (size_t) count <= tokens.size() && !faceCounts.empty() )
        {
            Int32 set = 0;
            ParseInt( tokens[ t + 1 ], set );
            Int32 slot = -1;
            for ( UInt32 s=0; s<uvSetCount; ++s )
                if ( uvSetOf[ s ] == (UInt32) set )
                    slot = (Int32) s;
            if ( slot < 0 && uvSetCount < ASSETCONVERTER::CAssetSubMesh::MaxUvSets )
            {
                slot = (Int32) uvSetCount;
                uvSetOf[ uvSetCount++ ] = (UInt32) set;
            }
            else if ( slot < 0 )
                ++skippedUvSets;
            if ( slot >= 0 && (UInt32) count == faceCounts.back() )
            {
                const size_t base = cornerPoints.size() - (size_t) count;
                uvCorners[ slot ].resize( cornerPoints.size(), NoIndex );
                for ( Int32 c=0; c<count; ++c )
                {
                    Int32 uv = 0;
                    if ( ParseInt( tokens[ t + 3 + (size_t) c ], uv ) && uv >= 0 )
                        uvCorners[ slot ][ base + (size_t) c ] = (UInt32) uv;
                }
            }
            t += 3 + (size_t) count;
        }
        else if ( ( token == "mc" ) && t + 2 < tokens.size() && ParseInt( tokens[ t + 2 ], count ) && count >= 0 && t + 3 + (size_t) count <= tokens.size() )
        {
            t += 3 + (size_t) count;
        }
        else if ( ( token == "mf" ) && t + 1 < tokens.size() && ParseInt( tokens[ t + 1 ], count ) && count >= 0 && t + 2 + (size_t) count <= tokens.size() )
        {
            t += 2 + (size_t) count;
        }
        else
        {
            ++t;
        }
    }
    if ( faceCounts.empty() )
    {
        problem = "the face data holds no face";
        return false;
    }
    if ( badEdges > 0 )
        notes.push_back( CORE::UInt32ToString( badEdges ) + " face corners name an edge or point that the mesh does not have: they are left out" );
    if ( holes > 0 )
        notes.push_back( CORE::UInt32ToString( holes ) + " holes of faces are not converted: the faces are converted as if they had no hole" );
    if ( skippedUvSets > 0 )
        notes.push_back( "the mesh has more than " + CORE::UInt32ToString( ASSETCONVERTER::CAssetSubMesh::MaxUvSets ) + " texture coordinate sets: the sets after the fourth are not converted" );
    faceCount = (UInt32) faceCounts.size();
    builder.SetPositions( positions );
    builder.SetTopology( faceCounts, cornerPoints );

    // the normals: those that were set on the mesh, else those that its smooth and hard edges give
    const size_t cornerCount = cornerPoints.size();
    const CMayaAttribute* userNormals = geometry.FindAttribute( "n" );
    GUCEF::vector< Float32 > normals;
    if ( GUCEF_NULL != userNormals && userNormals->GetComponentCount() >= 3 && userNormals->GetElementCount() >= cornerCount )
    {
        normals.resize( cornerCount * 3 );
        for ( size_t c=0; c<cornerCount; ++c )
            for ( UInt32 k=0; k<3; ++k )
                normals[ c * 3 + k ] = (Float32) userNormals->GetNumber( (UInt32) c, k, 0.0 );
    }
    else
    {
        // the normal of a face from the points of its corners
        GUCEF::vector< Float64 > faceNormals( faceCounts.size() * 3, 0.0 );
        size_t base = 0;
        for ( size_t f=0; f<faceCounts.size(); ++f )
        {
            const UInt32 count = faceCounts[ f ];
            for ( UInt32 c=0; c<count; ++c )
            {
                const UInt32 a = cornerPoints[ base + c ];
                const UInt32 b = cornerPoints[ base + ( c + 1 ) % count ];
                if ( NoIndex == a || NoIndex == b )
                    continue;
                const Float64 ax = positions[ (size_t) a * 3 ], ay = positions[ (size_t) a * 3 + 1 ], az = positions[ (size_t) a * 3 + 2 ];
                const Float64 bx = positions[ (size_t) b * 3 ], by = positions[ (size_t) b * 3 + 1 ], bz = positions[ (size_t) b * 3 + 2 ];
                faceNormals[ f * 3 ] += ( ay - by ) * ( az + bz );
                faceNormals[ f * 3 + 1 ] += ( az - bz ) * ( ax + bx );
                faceNormals[ f * 3 + 2 ] += ( ax - bx ) * ( ay + by );
            }
            base += count;
        }

        // the faces of an edge, and per corner the group of corners at the same point that are joined across smooth edges
        GUCEF::vector< UInt32 > edgeFaces( (size_t) edgeCount * 2, NoIndex );
        GUCEF::vector< UInt32 > edgeUses( edgeCount, 0 );
        for ( size_t c=0; c<cornerCount; ++c )
        {
            const UInt32 edge = cornerEdges[ c ];
            if ( NoIndex == edge )
                continue;
            if ( edgeUses[ edge ] < 2 )
                edgeFaces[ (size_t) edge * 2 + edgeUses[ edge ] ] = cornerFaces[ c ];
            ++edgeUses[ edge ];
        }
        GUCEF::vector< UInt32 > faceStarts( faceCounts.size() );
        {
            UInt32 start = 0;
            for ( size_t f=0; f<faceCounts.size(); ++f )
            {
                faceStarts[ f ] = start;
                start += faceCounts[ f ];
            }
        }
        GUCEF::vector< UInt32 > parents( cornerCount );
        for ( size_t c=0; c<cornerCount; ++c )
            parents[ c ] = (UInt32) c;
        for ( UInt32 e=0; e<edgeCount; ++e )
        {
            if ( 2 != edgeUses[ e ] || edgeAttribute->GetComponentCount() < 3 || 0.0 == edgeAttribute->GetNumber( e, 2, 0.0 ) )
                continue;
            for ( UInt32 end=0; end<2; ++end )
            {
                const Float64 value = edgeAttribute->GetNumber( e, end, -1.0 );
                if ( value < 0.0 )
                    continue;
                const UInt32 point = (UInt32) value;
                UInt32 joined[ 2 ] = { NoIndex, NoIndex };
                for ( UInt32 side=0; side<2; ++side )
                {
                    const UInt32 face = edgeFaces[ (size_t) e * 2 + side ];
                    for ( UInt32 c=0; c<faceCounts[ face ]; ++c )
                        if ( cornerPoints[ faceStarts[ face ] + c ] == point )
                            joined[ side ] = faceStarts[ face ] + c;
                }
                if ( NoIndex != joined[ 0 ] && NoIndex != joined[ 1 ] )
                    parents[ FindRoot( parents, joined[ 0 ] ) ] = FindRoot( parents, joined[ 1 ] );
            }
        }
        GUCEF::vector< Float64 > sums( cornerCount * 3, 0.0 );
        for ( size_t c=0; c<cornerCount; ++c )
        {
            const UInt32 root = FindRoot( parents, (UInt32) c );
            for ( UInt32 k=0; k<3; ++k )
                sums[ (size_t) root * 3 + k ] += faceNormals[ (size_t) cornerFaces[ c ] * 3 + k ];
        }
        normals.resize( cornerCount * 3 );
        for ( size_t c=0; c<cornerCount; ++c )
        {
            const UInt32 root = FindRoot( parents, (UInt32) c );
            const Float64 x = sums[ (size_t) root * 3 ], y = sums[ (size_t) root * 3 + 1 ], z = sums[ (size_t) root * 3 + 2 ];
            const Float64 length = sqrt( x * x + y * y + z * z );
            normals[ c * 3 ] = length > 0.0 ? (Float32) ( x / length ) : 0.0f;
            normals[ c * 3 + 1 ] = length > 0.0 ? (Float32) ( y / length ) : 1.0f;
            normals[ c * 3 + 2 ] = length > 0.0 ? (Float32) ( z / length ) : 0.0f;
        }
    }
    ASSETCONVERTER::CPolygonMeshBuilder::CAttribute normalAttribute;
    normalAttribute.Set( normals, 3, ASSETCONVERTER::CPolygonMeshBuilder::TUInt32Vector(), ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_CORNER );
    builder.SetNormals( normalAttribute );

    // the texture coordinates; the model has v downwards
    for ( UInt32 s=0; s<uvSetCount; ++s )
    {
        const CORE::CString key = "uvst[" + CORE::UInt32ToString( uvSetOf[ s ] ) + "].uvsp";
        const CMayaAttribute* pool = geometry.FindAttribute( key );
        if ( GUCEF_NULL == pool || pool->GetComponentCount() < 2 || 0 == pool->GetElementCount() )
        {
            notes.push_back( "the texture coordinate set " + CORE::UInt32ToString( uvSetOf[ s ] ) + " has indices for its faces but no coordinates" );
            continue;
        }
        GUCEF::vector< Float32 > values( (size_t) pool->GetElementCount() * 2 );
        for ( UInt32 v=0; v<pool->GetElementCount(); ++v )
        {
            values[ (size_t) v * 2 ] = (Float32) pool->GetNumber( v, 0, 0.0 );
            values[ (size_t) v * 2 + 1 ] = 1.0f - (Float32) pool->GetNumber( v, 1, 0.0 );
        }
        uvCorners[ s ].resize( cornerCount, NoIndex );
        ASSETCONVERTER::CPolygonMeshBuilder::CAttribute uvs;
        uvs.Set( values, 2, uvCorners[ s ], ASSETCONVERTER::CPolygonMeshBuilder::SCOPE_CORNER );
        builder.SetUvSet( s, uvs );
    }

    for ( CMayaNode::TAttributeMap::const_iterator a = geometry.GetAttributes().begin(); a != geometry.GetAttributes().end(); ++a )
    {
        if ( 0 == strncmp( (*a).first.C_String(), "clr", 3 ) )
        {
            notes.push_back( "the colour sets of the mesh are not converted" );
            break;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
