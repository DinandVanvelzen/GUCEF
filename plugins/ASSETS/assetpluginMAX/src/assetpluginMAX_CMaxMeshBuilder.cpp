/*
 *  assetpluginMAX: the mesh of the intermediate model built from the geometry of a 3ds Max file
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

#include <string.h>

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTMATRIX4D_H
#include "gucefMATH_CTMatrix4D.h"
#define GUCEF_MATH_CTMATRIX4D_H
#endif /* GUCEF_MATH_CTMATRIX4D_H ? */

#ifndef GUCEF_MATH_DIRECTIONS_H
#include "gucefMATH_directions.h"
#define GUCEF_MATH_DIRECTIONS_H
#endif /* GUCEF_MATH_DIRECTIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXCORNER_H
#include "assetpluginMAX_CMaxCorner.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXCORNER_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXCORNER_H ? */

#include "assetpluginMAX_CMaxMeshBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "max";

typedef MATH::CTVector3D< Float32 > TVector;

UInt32
FloatBits( Float32 value )
{GUCEF_TRACE;

    UInt32 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    return bits;
}

TVector
PositionOf( const GUCEF::vector< Float32 >& positions, UInt32 vertex )
{GUCEF_TRACE;

    return TVector( positions[ (size_t) vertex * 3 ], positions[ (size_t) vertex * 3 + 1 ], positions[ (size_t) vertex * 3 + 2 ] );
}

/** The ring is cut in two along the diagonal: the corners from a to b and the corners from b to a, both with a and b */
void
CutRing( const GUCEF::vector< UInt32 >& ring, size_t a, size_t b, GUCEF::vector< UInt32 >& first, GUCEF::vector< UInt32 >& second )
{GUCEF_TRACE;

    for ( size_t i=a; ; i=( i + 1 ) % ring.size() )
    {
        first.push_back( ring[ i ] );
        if ( i == b )
            break;
    }
    for ( size_t i=b; ; i=( i + 1 ) % ring.size() )
    {
        second.push_back( ring[ i ] );
        if ( i == a )
            break;
    }
}

}

/*-------------------------------------------------------------------------*/

CMaxMeshBuilder::CMaxMeshBuilder( ASSETCONVERTER::CConversionReport& report )
    : m_report( report )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaxMeshBuilder::Triangulate( const CMaxPolygon& polygon, GUCEF::vector< UInt32 >& triangles )
{GUCEF_TRACE;

    const UInt32 corners = (UInt32) polygon.vertices.size();
    if ( corners < 3 )
        return true;

    GUCEF::vector< GUCEF::vector< UInt32 > > rings( 1 );
    for ( UInt32 c=0; c<corners; ++c )
        rings[ 0 ].push_back( c );

    // every diagonal cuts the ring that holds both of its corners
    for ( size_t d=0; d+1<polygon.diagonals.size(); d+=2 )
    {
        for ( size_t r=0; r<rings.size(); ++r )
        {
            GUCEF::vector< UInt32 >& ring = rings[ r ];
            size_t a = ring.size();
            size_t b = ring.size();
            for ( size_t i=0; i<ring.size(); ++i )
            {
                if ( ring[ i ] == polygon.diagonals[ d ] )
                    a = i;
                if ( ring[ i ] == polygon.diagonals[ d + 1 ] )
                    b = i;
            }
            if ( ring.size() > 3 && a < ring.size() && b < ring.size() && a != b )
            {
                GUCEF::vector< UInt32 > first;
                GUCEF::vector< UInt32 > second;
                CutRing( ring, a, b, first, second );
                rings[ r ] = first;
                rings.push_back( second );
                break;
            }
        }
    }

    bool isExact = true;
    for ( size_t r=0; r<rings.size(); ++r )
    {
        const GUCEF::vector< UInt32 >& ring = rings[ r ];
        if ( ring.size() < 3 )
            continue;
        if ( ring.size() > 3 )
            isExact = false;
        for ( size_t i=1; i+1<ring.size(); ++i )
        {
            triangles.push_back( ring[ 0 ] );
            triangles.push_back( ring[ i ] );
            triangles.push_back( ring[ i + 1 ] );
        }
    }
    return isExact;
}

/*-------------------------------------------------------------------------*/

Int32
CMaxMeshBuilder::FindMaterial( UInt16 materialId, const TInt32Vector& materialIds, const TInt32Vector& materials ) const
{GUCEF_TRACE;

    if ( materials.empty() )
        return -1;
    for ( size_t m=0; m<materialIds.size() && m<materials.size(); ++m )
        if ( materialIds[ m ] == (Int32) materialId )
            return materials[ m ];
    return 1 == materials.size() && materialIds.empty() ? materials[ 0 ] : materials[ materialId % materials.size() ];
}

/*-------------------------------------------------------------------------*/

void
CMaxMeshBuilder::ComputeNormals( const CMaxGeometry& geometry, const GUCEF::vector< Float32 >& positions, GUCEF::vector< GUCEF::vector< Float32 > >& cornerNormals ) const
{GUCEF_TRACE;

    const size_t polygonCount = geometry.polygons.size();

    // the normal of a polygon, as large as its area (Newell)
    GUCEF::vector< TVector > faceNormals( polygonCount );
    GUCEF::vector< GUCEF::vector< UInt32 > > polygonsOfVertex( geometry.GetVertexCount() );
    for ( size_t p=0; p<polygonCount; ++p )
    {
        const CMaxPolygon& polygon = geometry.polygons[ p ];
        TVector sum;
        for ( size_t c=0; c<polygon.vertices.size(); ++c )
        {
            const TVector current = PositionOf( positions, polygon.vertices[ c ] );
            const TVector next = PositionOf( positions, polygon.vertices[ ( c + 1 ) % polygon.vertices.size() ] );
            sum.x += ( current.y - next.y ) * ( current.z + next.z );
            sum.y += ( current.z - next.z ) * ( current.x + next.x );
            sum.z += ( current.x - next.x ) * ( current.y + next.y );
            polygonsOfVertex[ polygon.vertices[ c ] ].push_back( (UInt32) p );
        }
        faceNormals[ p ] = sum;
    }

    cornerNormals.resize( polygonCount );
    for ( size_t p=0; p<polygonCount; ++p )
    {
        const CMaxPolygon& polygon = geometry.polygons[ p ];
        cornerNormals[ p ].resize( polygon.vertices.size() * 3 );
        for ( size_t c=0; c<polygon.vertices.size(); ++c )
        {
            TVector sum = faceNormals[ p ];
            if ( 0 != polygon.smoothingGroups )
            {
                sum = TVector();
                const GUCEF::vector< UInt32 >& neighbours = polygonsOfVertex[ polygon.vertices[ c ] ];
                for ( size_t n=0; n<neighbours.size(); ++n )
                    if ( 0 != ( geometry.polygons[ neighbours[ n ] ].smoothingGroups & polygon.smoothingGroups ) )
                        sum += faceNormals[ neighbours[ n ] ];
            }
            TVector normal( 0.0f, 0.0f, 1.0f );
            sum.TryNormalize( normal, 0.0f );
            cornerNormals[ p ][ c * 3 ] = normal.x;
            cornerNormals[ p ][ c * 3 + 1 ] = normal.y;
            cornerNormals[ p ][ c * 3 + 2 ] = normal.z;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMaxMeshBuilder::SpecifiedNormals( const CMaxGeometry& geometry, const MATH::TFloat32Transform3D* offset, GUCEF::vector< GUCEF::vector< Float32 > >& cornerNormals ) const
{GUCEF_TRACE;

    // a normal follows the inverse transpose of the offset: a mirroring offset keeps it pointing out of the surface
    const CMaxNormalSpec& spec = geometry.normalSpec;
    const UInt32 normalCount = spec.GetNormalCount();
    GUCEF::vector< Float32 > moved( spec.values );
    if ( GUCEF_NULL != offset )
    {
        const MATH::CTMatrix4D< Float32 > matrix = offset->ToMatrix();
        for ( UInt32 n=0; n<normalCount; ++n )
        {
            TVector normal( 0.0f, 0.0f, 1.0f );
            TVector( spec.values[ (size_t) n * 3 ], spec.values[ (size_t) n * 3 + 1 ], spec.values[ (size_t) n * 3 + 2 ] ).TryNormalize( normal, 0.0f );
            MATH::TFloat32DirectionVector3D direction;
            if ( MATH::TFloat32DirectionVector3D::TryCreate( normal, direction ) )
                normal = matrix.TransformNormal( direction ).AsVector();
            moved[ (size_t) n * 3 ] = normal.x;
            moved[ (size_t) n * 3 + 1 ] = normal.y;
            moved[ (size_t) n * 3 + 2 ] = normal.z;
        }
    }
    cornerNormals.resize( geometry.polygons.size() );
    for ( size_t p=0; p<geometry.polygons.size(); ++p )
    {
        cornerNormals[ p ].resize( spec.faces[ p ].size() * 3 );
        for ( size_t c=0; c<spec.faces[ p ].size(); ++c )
            for ( UInt32 n=0; n<3; ++n )
                cornerNormals[ p ][ c * 3 + n ] = moved[ (size_t) spec.faces[ p ][ c ] * 3 + n ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CMaxMeshBuilder::Build( const CMaxGeometry& geometry, const TInt32Vector& materialIds, const TInt32Vector& materials,
                        const MATH::TFloat32Transform3D* offset, const CORE::CString& subject, ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    mesh = ASSETCONVERTER::CAssetMesh();
    mesh.name = subject;

    // the positions in the space of the node
    GUCEF::vector< Float32 > positions = geometry.positions;
    bool isMirrored = false;
    if ( GUCEF_NULL != offset )
    {
        for ( UInt32 v=0; v<geometry.GetVertexCount(); ++v )
        {
            const MATH::TFloat32Transform3D::TPoint moved = offset->TransformPoint( MATH::TFloat32Transform3D::TPoint( positions[ (size_t) v * 3 ], positions[ (size_t) v * 3 + 1 ], positions[ (size_t) v * 3 + 2 ] ) );
            positions[ (size_t) v * 3 ] = moved.x;
            positions[ (size_t) v * 3 + 1 ] = moved.y;
            positions[ (size_t) v * 3 + 2 ] = moved.z;
        }
        isMirrored = offset->scale.x * offset->scale.y * offset->scale.z < 0.0f;
    }

    // the normals the mesh specifies itself, or else those of the smoothing groups
    const bool hasSpecifiedNormals = geometry.normalSpec.IsUsable();
    GUCEF::vector< GUCEF::vector< Float32 > > cornerNormals;
    if ( hasSpecifiedNormals )
        SpecifiedNormals( geometry, offset, cornerNormals );
    else
        ComputeNormals( geometry, positions, cornerNormals );

    // the texture coordinate sets: the channels 1 and up in order; the channel 0 is the vertex colour and the channel -2 the vertex alpha
    GUCEF::vector< const CMaxMapChannel* > uvChannels;
    const CMaxMapChannel* colourChannel = GUCEF_NULL;
    const CMaxMapChannel* alphaChannel = GUCEF_NULL;
    for ( size_t c=0; c<geometry.channels.size(); ++c )
    {
        const CMaxMapChannel& channel = geometry.channels[ c ];
        if ( 0 == channel.channel )
        {
            colourChannel = &channel;
            continue;
        }
        if ( -2 == channel.channel )
        {
            alphaChannel = &channel;
            continue;
        }
        if ( channel.channel < 1 )
        {
            m_report.AddSkipped( SourceName, subject, "the map channel " + CORE::Int32ToString( channel.channel ) + " (vertex illumination) is not converted" );
            continue;
        }
        size_t at = uvChannels.size();
        while ( at > 0 && uvChannels[ at - 1 ]->channel > channel.channel )
            --at;
        uvChannels.insert( uvChannels.begin() + at, &channel );
    }
    while ( uvChannels.size() > ASSETCONVERTER::CAssetSubMesh::MaxUvSets )
    {
        m_report.AddSkipped( SourceName, subject, "the map channel " + CORE::Int32ToString( uvChannels.back()->channel ) + " is not converted: a sub mesh has " + CORE::UInt32ToString( ASSETCONVERTER::CAssetSubMesh::MaxUvSets ) + " texture coordinate sets" );
        uvChannels.pop_back();
    }

    GUCEF::map< Int32, UInt32 > subMeshOfMaterial;
    GUCEF::vector< GUCEF::map< CMaxCorner, UInt32 > > uniqueOfSubMesh;
    UInt32 fanned = 0;
    for ( size_t p=0; p<geometry.polygons.size(); ++p )
    {
        const CMaxPolygon& polygon = geometry.polygons[ p ];
        const Int32 material = FindMaterial( polygon.materialId, materialIds, materials );
        GUCEF::map< Int32, UInt32 >::const_iterator found = subMeshOfMaterial.find( material );
        if ( found == subMeshOfMaterial.end() )
        {
            ASSETCONVERTER::CAssetSubMesh created;
            created.m_materialIndex = material;
            mesh.subMeshes.push_back( created );
            uniqueOfSubMesh.push_back( GUCEF::map< CMaxCorner, UInt32 >() );
            subMeshOfMaterial[ material ] = (UInt32) mesh.subMeshes.size() - 1;
            found = subMeshOfMaterial.find( material );
        }
        ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ (*found).second ];
        GUCEF::map< CMaxCorner, UInt32 >& unique = uniqueOfSubMesh[ (*found).second ];

        GUCEF::vector< UInt32 > triangles;
        if ( !Triangulate( polygon, triangles ) )
            ++fanned;
        for ( size_t t=0; t<triangles.size(); ++t )
        {
            const UInt32 corner = triangles[ t ];
            CMaxCorner key;
            key.SetValue( 0, polygon.vertices[ corner ] );
            for ( UInt32 n=0; n<3; ++n )
                key.SetValue( 1 + n, FloatBits( cornerNormals[ p ][ (size_t) corner * 3 + n ] ) );
            for ( size_t u=0; u<uvChannels.size(); ++u )
                key.SetValue( 4 + (UInt32) u, uvChannels[ u ]->faces[ p ][ corner ] );
            if ( GUCEF_NULL != colourChannel )
                key.SetValue( 8, colourChannel->faces[ p ][ corner ] );
            if ( GUCEF_NULL != alphaChannel )
                key.SetValue( 9, alphaChannel->faces[ p ][ corner ] );

            GUCEF::map< CMaxCorner, UInt32 >::const_iterator known = unique.find( key );
            if ( known != unique.end() )
            {
                subMesh.m_indices.push_back( (*known).second );
                continue;
            }
            const UInt32 vertex = (UInt32) subMesh.m_positions.size() / 3;
            unique[ key ] = vertex;
            subMesh.m_indices.push_back( vertex );
            for ( UInt32 n=0; n<3; ++n )
            {
                subMesh.m_positions.push_back( positions[ (size_t) polygon.vertices[ corner ] * 3 + n ] );
                subMesh.m_normals.push_back( isMirrored && !hasSpecifiedNormals ? -cornerNormals[ p ][ (size_t) corner * 3 + n ] : cornerNormals[ p ][ (size_t) corner * 3 + n ] );
            }
            if ( GUCEF_NULL != colourChannel || GUCEF_NULL != alphaChannel )
            {
                // the vertex colour and alpha are data for the materials (the Vertex Color map), so they go to the masks and not to the colours that are shown
                for ( UInt32 n=0; n<3; ++n )
                    subMesh.m_masks.push_back( GUCEF_NULL != colourChannel ? colourChannel->values[ (size_t) colourChannel->faces[ p ][ corner ] * 3 + n ] : 1.0f );
                subMesh.m_masks.push_back( GUCEF_NULL != alphaChannel ? alphaChannel->values[ (size_t) alphaChannel->faces[ p ][ corner ] * 3 ] : 1.0f );
            }
            for ( size_t u=0; u<uvChannels.size(); ++u )
            {
                const UInt32 mapVertex = uvChannels[ u ]->faces[ p ][ corner ];
                subMesh.m_uvSets[ u ].push_back( uvChannels[ u ]->values[ (size_t) mapVertex * 3 ] );
                subMesh.m_uvSets[ u ].push_back( 1.0f - uvChannels[ u ]->values[ (size_t) mapVertex * 3 + 1 ] );
            }
        }
    }
    if ( fanned > 0 )
        m_report.AddApproximation( SourceName, subject, CORE::UInt32ToString( fanned ) + " polygons have no stored triangulation that covers them: they are cut into a fan" );
    if ( isMirrored )
    {
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
            mesh.subMeshes[ s ].ReverseWinding();
    }
    return mesh.GetTriangleCount() > 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
