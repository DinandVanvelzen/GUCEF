/*
 *  AssetConverterLib_TestApp: tests of the reduction of meshes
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

#include <math.h>
#include <algorithm>

#include "gucef_test_framework.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#include "AssetConverterLib_CMeshSimplifier.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFIER_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFIER_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#include "AssetConverterLib_CSurfaceDeviation.h"
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#include "AssetConverterLib_CMeshSimplifyWeights.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H ? */

#include "TestAssetConverterSupport.h"
#include "TestMeshSimplifier.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CAssetSubMesh::TFloatVector TFloatVector;
typedef CAssetSubMesh::TUInt32Vector TUInt32Vector;
typedef MATH::CTVector3D< Float32 > TVector3;

static const Float32 Pi = 3.14159265f;

/*-------------------------------------------------------------------------*/

void
AddVertex( CAssetSubMesh& subMesh, Float32 x, Float32 y, Float32 z, Float32 nx, Float32 ny, Float32 nz, Float32 u, Float32 v )
{GUCEF_TRACE;

    const Float32 position[ 3 ] = { x, y, z }, normal[ 3 ] = { nx, ny, nz };
    subMesh.m_positions.insert( subMesh.m_positions.end(), position, position + 3 );
    subMesh.m_normals.insert( subMesh.m_normals.end(), normal, normal + 3 );
    subMesh.m_uvSets[ 0 ].push_back( u );
    subMesh.m_uvSets[ 0 ].push_back( v );
}

/*-------------------------------------------------------------------------*/

/** The triangles of a grid of ( columns + 1 ) x ( rows + 1 ) vertices from 'first' */
void
AddGridTriangles( CAssetSubMesh& subMesh, UInt32 first, UInt32 columns, UInt32 /* rows */, UInt32 fromRow, UInt32 toRow )
{GUCEF_TRACE;

    for ( UInt32 r=fromRow; r<toRow; ++r )
        for ( UInt32 c=0; c<columns; ++c )
        {
            const UInt32 a = first + r * ( columns + 1 ) + c, b = a + 1, d = a + columns + 1, e = d + 1;
            const UInt32 corners[ 6 ] = { a, b, d, d, b, e };
            subMesh.m_indices.insert( subMesh.m_indices.end(), corners, corners + 6 );
        }
}

/*-------------------------------------------------------------------------*/

/** A bumpy ball: the texture goes around it once, with a seam where the ends meet, whose vertices are there twice */
void
MakeBall( CAssetSubMesh& subMesh, UInt32 columns, UInt32 rows, UInt32 fromRow, UInt32 toRow )
{GUCEF_TRACE;

    for ( UInt32 r=0; r<=rows; ++r )
        for ( UInt32 c=0; c<=columns; ++c )
        {
            const Float32 u = (Float32) c / (Float32) columns, v = (Float32) r / (Float32) rows;
            // the ends of a row and all vertices of a pole are at one place
            const Float32 around = c == columns ? 0.0f : u * 2.0f * Pi;
            const Float32 ring = 0 == r || rows == r ? 0.0f : sinf( v * Pi );
            const Float32 x = ring * cosf( around ), y = ring * sinf( around ), z = 0 == r ? 1.0f : ( rows == r ? -1.0f : cosf( v * Pi ) );
            const Float32 bump = 1.0f + 0.03f * sinf( 5.0f * around ) * ring;
            AddVertex( subMesh, x * bump, y * bump, z * bump, x, y, z, u, v );
        }
    AddGridTriangles( subMesh, 0, columns, rows, fromRow, toRow );
    // the triangles at the poles that have two corners at one place are none
    TUInt32Vector kept;
    for ( size_t i=0; i<subMesh.m_indices.size(); i+=3 )
    {
        bool same = false;
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 a = subMesh.m_indices[ i+c ], b = subMesh.m_indices[ i+(c+1)%3 ];
            same = same || std::equal( subMesh.m_positions.begin() + a*3, subMesh.m_positions.begin() + a*3 + 3, subMesh.m_positions.begin() + b*3 );
        }
        if ( !same )
            kept.insert( kept.end(), subMesh.m_indices.begin() + i, subMesh.m_indices.begin() + i + 3 );
    }
    subMesh.m_indices.swap( kept );
}

/*-------------------------------------------------------------------------*/

/**
 *  A closed container of 2 x 1 x 1 with round corners, grooves around it and a sunk panel in its lid. Every band of every side and corner has hard edges and a
 *  piece of the texture of its own, some with much more texture than others
 */
void
MakeContainer( CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    // from the middle of the bottom to the middle of the lid: the height and the distance from the side, both as parts of 1
    static const Float32 profile[][ 2 ] = { { 0.0f, 1.0f }, { 0.0f, 0.04f }, { 0.04f, 0.0f }, { 0.12f, 0.0f }, { 0.12f, 0.03f }, { 0.16f, 0.03f }, { 0.16f, 0.0f }, { 0.4f, 0.0f }, { 0.64f, 0.0f },
                                            { 0.64f, 0.03f }, { 0.68f, 0.03f }, { 0.68f, 0.0f }, { 0.94f, 0.0f }, { 1.0f, 0.06f }, { 1.0f, 0.25f }, { 0.94f, 0.25f }, { 0.94f, 0.3f }, { 1.0f, 0.3f }, { 1.0f, 1.0f } };
    const UInt32 bands = sizeof( profile ) / sizeof( profile[ 0 ] ) - 1, columns = 6;
    const Float32 radius = 0.15f;
    for ( UInt32 side=0; side<8; ++side )
    {
        // the corners are the odd ones
        const bool isCorner = 1 == side % 2;
        const Float32 turn = (Float32) ( side / 2 ) * 0.5f * Pi, halfX = 0 == side / 2 % 2 ? 1.0f : 0.5f, halfZ = 1.5f - halfX;
        for ( UInt32 band=0; band<bands; ++band )
        {
            const Float32* const low = profile[ band ];
            const Float32* const high = profile[ band+1 ];
            const Float32 slope = atan2f( high[ 1 ] - low[ 1 ], high[ 0 ] - low[ 0 ] ), texture = 0 == ( side + band ) % 3 ? 4.0f : 0.5f;
            const UInt32 first = subMesh.GetVertexCount();
            for ( UInt32 v=0; v<2; ++v )
            {
                for ( UInt32 c=0; c<=columns; ++c )
                {
                    const Float32 part = (Float32) c / (Float32) columns, angle = isCorner ? part * 0.5f * Pi : 0.0f, inwards = 1.0f - profile[ band+v ][ 1 ];
                    const Float32 along = isCorner ? halfX - radius + radius * sinf( angle ) : ( halfX - radius ) * ( 2.0f * part - 1.0f );
                    const Float32 out = halfZ - radius + radius * cosf( angle ), side1 = along * inwards, side2 = out * inwards;
                    const Float32 nx = sinf( angle ) * cosf( slope ), nz = cosf( angle ) * cosf( slope );
                    // whole turns of a quarter, so the ends of the sides are at one place
                    const Float32 toX = roundf( cosf( turn ) ), toZ = roundf( sinf( turn ) );
                    const Float32 grid = 16384.0f;
                    AddVertex( subMesh, roundf( ( side1 * toX + side2 * toZ ) * grid ) / grid, profile[ band+v ][ 0 ], roundf( ( side2 * toX - side1 * toZ ) * grid ) / grid,
                               nx * toX + nz * toZ, sinf( slope ), nz * toX - nx * toZ, part * texture, ( (Float32) v + (Float32) ( side * bands + band ) ) * texture );
                }
            }
            for ( UInt32 c=0; c<columns; ++c )
            {
                const UInt32 a = first + c, b = a + 1, d = a + columns + 1, e = d + 1;
                const UInt32 corners[ 6 ] = { a, b, e, a, e, d };
                // a triangle with two corners in the middle of the bottom or the lid is none
                if ( 0 != band )
                    subMesh.m_indices.insert( subMesh.m_indices.end(), corners, corners + 3 );
                if ( bands - 1 != band )
                    subMesh.m_indices.insert( subMesh.m_indices.end(), corners + 3, corners + 6 );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The part of the surface whose triangles have a corner with a normal that is more than 60 degrees off the triangle */
Float32
GetPartWithWrongNormals( const CAssetSubMesh& subMesh, const TUInt32Vector& indices )
{GUCEF_TRACE;

    Float32 all = 0.0f, wrong = 0.0f;
    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        TVector3 corners[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
            corners[ c ] = TVector3( subMesh.m_positions[ indices[ i+c ]*3 ], subMesh.m_positions[ indices[ i+c ]*3+1 ], subMesh.m_positions[ indices[ i+c ]*3+2 ] );
        const TVector3 across = ( corners[ 1 ] - corners[ 0 ] ).Cross( corners[ 2 ] - corners[ 0 ] );
        const Float32 area = sqrtf( across.Dot( across ) );
        bool isWrong = false;
        for ( UInt32 c=0; c<3; ++c )
        {
            const TVector3 normal( subMesh.m_normals[ indices[ i+c ]*3 ], subMesh.m_normals[ indices[ i+c ]*3+1 ], subMesh.m_normals[ indices[ i+c ]*3+2 ] );
            isWrong = isWrong || across.Dot( normal ) < 0.499f * area * sqrtf( normal.Dot( normal ) );
        }
        all += area;
        wrong += isWrong ? area : 0.0f;
    }
    return all > 0.0f ? wrong / all : 1.0f;
}

/*-------------------------------------------------------------------------*/

/** The open edges of a surface: those that not exactly two triangles have at their places. The submeshes are taken together */
UInt32
CountOpenEdges( const CAssetMesh& mesh, const GUCEF::vector< TUInt32Vector >& indices )
{GUCEF_TRACE;

    TFloatVector positions;
    TUInt32Vector triangles, places;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const UInt32 first = (UInt32) ( positions.size() / 3 );
        positions.insert( positions.end(), mesh.subMeshes[ s ].m_positions.begin(), mesh.subMeshes[ s ].m_positions.end() );
        for ( size_t i=0; i<indices[ s ].size(); ++i )
            triangles.push_back( first + indices[ s ][ i ] );
    }
    CMeshSimplifier::FindPlaces( positions, places );
    GUCEF::map< std::pair< UInt32, UInt32 >, UInt32 > edges;
    for ( size_t i=0; i+2<triangles.size(); i+=3 )
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 a = places[ triangles[ i+c ] ], b = places[ triangles[ i+(c+1)%3 ] ];
            ++edges[ a < b ? std::pair< UInt32, UInt32 >( a, b ) : std::pair< UInt32, UInt32 >( b, a ) ];
        }
    UInt32 open = 0;
    for ( GUCEF::map< std::pair< UInt32, UInt32 >, UInt32 >::const_iterator e = edges.begin(); e != edges.end(); ++e )
        if ( 2 != (*e).second )
            ++open;
    return open;
}

/*-------------------------------------------------------------------------*/

GUCEF::vector< TUInt32Vector >
GetIndices( const CAssetMesh& mesh )
{GUCEF_TRACE;

    GUCEF::vector< TUInt32Vector > indices;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        indices.push_back( mesh.subMeshes[ s ].m_indices );
    return indices;
}

/*-------------------------------------------------------------------------*/

/** The largest distance between two surfaces, from the vertices of both */
Float32
GetDeviation( const TFloatVector& positionsA, const TUInt32Vector& indicesA, const TFloatVector& positionsB, const TUInt32Vector& indicesB )
{GUCEF_TRACE;

    TFloatVector a, b;
    TUInt32Vector ia, ib;
    CSurfaceDeviation::AppendPart( positionsA, indicesA, a, ia );
    CSurfaceDeviation::AppendPart( positionsB, indicesB, b, ib );
    const Float32 there = CSurfaceDeviation::Compute( &a[ 0 ], (UInt32) a.size() / 3, &b[ 0 ], (UInt32) b.size() / 3, &ib[ 0 ], (UInt32) ib.size() );
    const Float32 back = CSurfaceDeviation::Compute( &b[ 0 ], (UInt32) b.size() / 3, &a[ 0 ], (UInt32) a.size() / 3, &ia[ 0 ], (UInt32) ia.size() );
    return there > back ? there : back;
}

/*-------------------------------------------------------------------------*/

/** The largest difference of U between two corners of a triangle */
Float32
GetWidestU( const CAssetSubMesh& subMesh, const TUInt32Vector& indices )
{GUCEF_TRACE;

    Float32 widest = 0.0f;
    for ( size_t i=0; i<indices.size(); ++i )
    {
        const size_t next = i % 3 == 2 ? i - 2 : i + 1;
        const Float32 width = fabsf( subMesh.m_uvSets[ 0 ][ indices[ i ]*2 ] - subMesh.m_uvSets[ 0 ][ indices[ next ]*2 ] );
        widest = width > widest ? width : widest;
    }
    return widest;
}

/*-------------------------------------------------------------------------*/

/** The positions of a skinned tube with its second joint turned by 90 degrees around the X axis at the middle */
void
Bend( const CAssetSubMesh& subMesh, TFloatVector& positions )
{GUCEF_TRACE;

    positions = subMesh.m_positions;
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
    {
        Float32 turned = 0.0f;
        for ( UInt32 i=0; i<subMesh.m_influencesPerVertex; ++i )
            if ( 1 == subMesh.m_joints[ v*subMesh.m_influencesPerVertex+i ] )
                turned += subMesh.m_weights[ v*subMesh.m_influencesPerVertex+i ];
        const Float32 y = subMesh.m_positions[ v*3+1 ], z = subMesh.m_positions[ v*3+2 ];
        positions[ v*3+1 ] = ( 1.0f - turned ) * y - turned * z;
        positions[ v*3+2 ] = ( 1.0f - turned ) * z + turned * y;
    }
}

/*-------------------------------------------------------------------------*/

/** A crown of quads that are not connected, on a ball, and the area of the triangles */
void
MakeCrown( CAssetSubMesh& subMesh, UInt32 leaves )
{GUCEF_TRACE;

    for ( UInt32 l=0; l<leaves; ++l )
    {
        const Float32 z = 1.0f - 2.0f * ( (Float32) l + 0.5f ) / (Float32) leaves, around = 2.399963f * (Float32) l, ring = sqrtf( 1.0f - z * z );
        const Float32 n[ 3 ] = { ring * cosf( around ), ring * sinf( around ), z };
        const Float32 a[ 3 ] = { -sinf( around ), cosf( around ), 0.0f };
        const Float32 b[ 3 ] = { n[ 1 ] * a[ 2 ] - n[ 2 ] * a[ 1 ], n[ 2 ] * a[ 0 ] - n[ 0 ] * a[ 2 ], n[ 0 ] * a[ 1 ] - n[ 1 ] * a[ 0 ] };
        const UInt32 first = subMesh.GetVertexCount();
        for ( UInt32 c=0; c<4; ++c )
        {
            const Float32 s = 0.04f * ( 0 == ( c & 1 ) ? -1.0f : 1.0f ), t = 0.04f * ( 0 == ( c & 2 ) ? -1.0f : 1.0f );
            AddVertex( subMesh, n[ 0 ] + a[ 0 ]*s + b[ 0 ]*t, n[ 1 ] + a[ 1 ]*s + b[ 1 ]*t, n[ 2 ] + a[ 2 ]*s + b[ 2 ]*t, n[ 0 ], n[ 1 ], n[ 2 ], (Float32) ( c & 1 ), (Float32) ( c >> 1 ) );
        }
        const UInt32 corners[ 6 ] = { first, first+1, first+2, first+2, first+1, first+3 };
        subMesh.m_indices.insert( subMesh.m_indices.end(), corners, corners + 6 );
    }
}

/*-------------------------------------------------------------------------*/

/** Bent cards at mixed places in a ball: 16 triangles for the front, as many for the back, and both 'copies' times */
void
MakeCardCloud( CAssetSubMesh& subMesh, UInt32 cards, UInt32 copies )
{GUCEF_TRACE;

    UInt32 seed = 12345;
    Float32 mixed[ 6 ];
    for ( UInt32 card=0; card<cards; )
    {
        for ( UInt32 m=0; m<6; ++m )
        {
            seed = seed * 1664525u + 1013904223u;
            mixed[ m ] = (Float32) ( ( seed >> 8 ) & 0xFFFF ) / 32767.5f - 1.0f;
        }
        if ( mixed[ 0 ]*mixed[ 0 ] + mixed[ 1 ]*mixed[ 1 ] + mixed[ 2 ]*mixed[ 2 ] > 1.0f )
            continue;
        ++card;
        const Float32 turn = Pi * mixed[ 3 ], z = mixed[ 4 ], ring = sqrtf( 1.0f - z*z ), size = 0.09f + 0.02f * mixed[ 5 ];
        const Float32 n[ 3 ] = { ring * cosf( turn ), ring * sinf( turn ), z };
        const Float32 a[ 3 ] = { -sinf( turn ), cosf( turn ), 0.0f };
        const Float32 b[ 3 ] = { n[ 1 ]*a[ 2 ] - n[ 2 ]*a[ 1 ], n[ 2 ]*a[ 0 ] - n[ 0 ]*a[ 2 ], n[ 0 ]*a[ 1 ] - n[ 1 ]*a[ 0 ] };
        for ( UInt32 layer=0; layer<2*copies; ++layer )
        {
            const Float32 side = 0 == layer % 2 ? 1.0f : -1.0f;
            const UInt32 first = subMesh.GetVertexCount();
            for ( UInt32 r=0; r<3; ++r )
                for ( UInt32 c=0; c<5; ++c )
                {
                    const Float32 u = (Float32) c / 4.0f, v = (Float32) r / 2.0f, s = size * ( 2.0f*u - 1.0f ), t = size * ( 2.0f*v - 1.0f ), lift = -1.5f * s * s;
                    AddVertex( subMesh, mixed[ 0 ] + a[ 0 ]*s + b[ 0 ]*t + n[ 0 ]*lift, mixed[ 1 ] + a[ 1 ]*s + b[ 1 ]*t + n[ 1 ]*lift, mixed[ 2 ] + a[ 2 ]*s + b[ 2 ]*t + n[ 2 ]*lift,
                               n[ 0 ]*side, n[ 1 ]*side, n[ 2 ]*side, u, v );
                }
            for ( UInt32 r=0; r<2; ++r )
                for ( UInt32 c=0; c<4; ++c )
                {
                    const UInt32 q = first + r*5 + c;
                    const UInt32 corners[ 6 ] = { q, q+1, q+5, q+5, q+1, q+6 };
                    for ( UInt32 i=0; i<6; ++i )
                        subMesh.m_indices.push_back( corners[ side > 0.0f ? i : 5-i ] );
                }
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The places of a picture along an axis that the triangles cover */
void
GetCover( const CAssetSubMesh& subMesh, const TUInt32Vector& indices, UInt32 axis, GUCEF::vector< bool >& cover )
{GUCEF_TRACE;

    const UInt32 side = 200, across = ( axis+1 ) % 3, up = ( axis+2 ) % 3;
    cover.assign( side*side, false );
    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        Float32 x[ 3 ], y[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            x[ c ] = ( subMesh.m_positions[ indices[ i+c ]*3+across ] / 1.5f + 1.0f ) * 0.5f * (Float32) side - 0.5f;
            y[ c ] = ( subMesh.m_positions[ indices[ i+c ]*3+up ] / 1.5f + 1.0f ) * 0.5f * (Float32) side - 0.5f;
        }
        const Float32 area = ( x[ 1 ]-x[ 0 ] )*( y[ 2 ]-y[ 0 ] ) - ( x[ 2 ]-x[ 0 ] )*( y[ 1 ]-y[ 0 ] );
        if ( 0.0f == area )
            continue;
        const Float32 most = (Float32) side - 1.0f;
        const Float32 lowX = std::max( 0.0f, ceilf( std::min( x[ 0 ], std::min( x[ 1 ], x[ 2 ] ) ) ) ), highX = std::min( most, std::max( x[ 0 ], std::max( x[ 1 ], x[ 2 ] ) ) );
        const Float32 lowY = std::max( 0.0f, ceilf( std::min( y[ 0 ], std::min( y[ 1 ], y[ 2 ] ) ) ) ), highY = std::min( most, std::max( y[ 0 ], std::max( y[ 1 ], y[ 2 ] ) ) );
        for ( Float32 py=lowY; py<=highY; py+=1.0f )
            for ( Float32 px=lowX; px<=highX; px+=1.0f )
            {
                bool isInside = true;
                for ( UInt32 c=0; c<3 && isInside; ++c )
                {
                    const UInt32 d = ( c+1 ) % 3;
                    isInside = ( ( x[ d ]-x[ c ] )*( py-y[ c ] ) - ( px-x[ c ] )*( y[ d ]-y[ c ] ) ) * area >= 0.0f;
                }
                if ( isInside )
                    cover[ (size_t) py * side + (size_t) px ] = true;
            }
    }
}

/*-------------------------------------------------------------------------*/

/** Gives every triangle corners of its own with the normal of the triangle */
void
MakeFlatShaded( CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    CAssetSubMesh flat;
    flat.m_materialIndex = subMesh.m_materialIndex;
    for ( size_t i=0; i+2<subMesh.m_indices.size(); i+=3 )
    {
        TVector3 p[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            const Float32* const at = &subMesh.m_positions[ subMesh.m_indices[ i+c ]*3 ];
            p[ c ] = TVector3( at[ 0 ], at[ 1 ], at[ 2 ] );
        }
        TVector3 n = ( p[ 1 ] - p[ 0 ] ).Cross( p[ 2 ] - p[ 0 ] );
        if ( !n.TryNormalize( n, 1.0e-12f ) )
            continue;
        for ( UInt32 c=0; c<3; ++c )
        {
            flat.m_indices.push_back( flat.GetVertexCount() );
            AddVertex( flat, p[ c ].x, p[ c ].y, p[ c ].z, n.x, n.y, n.z, 0.0f, 0.0f );
        }
    }
    flat.m_uvSets[ 0 ].clear();
    subMesh = flat;
}

/*-------------------------------------------------------------------------*/

/** The smallest cosine between the line of the normal of a vertex and its direction from the origin, for the vertices that triangles use */
Float32
GetLeastOutward( const CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    Float32 least = 1.0f;
    for ( size_t i=0; i<subMesh.m_indices.size(); ++i )
    {
        const Float32* const p = &subMesh.m_positions[ subMesh.m_indices[ i ]*3 ];
        const Float32* const n = &subMesh.m_normals[ subMesh.m_indices[ i ]*3 ];
        least = std::min( least, fabsf( p[ 0 ]*n[ 0 ] + p[ 1 ]*n[ 1 ] + p[ 2 ]*n[ 2 ] ) / sqrtf( p[ 0 ]*p[ 0 ] + p[ 1 ]*p[ 1 ] + p[ 2 ]*p[ 2 ] ) );
    }
    return least;
}

/*-------------------------------------------------------------------------*/

Float64
GetSurfaceArea( const CAssetSubMesh& subMesh, const TUInt32Vector& indices )
{GUCEF_TRACE;

    Float64 area = 0.0;
    for ( size_t i=0; i+2<indices.size(); i+=3 )
    {
        const Float32* p[ 3 ] = { &subMesh.m_positions[ indices[ i ]*3 ], &subMesh.m_positions[ indices[ i+1 ]*3 ], &subMesh.m_positions[ indices[ i+2 ]*3 ] };
        Float64 u[ 3 ], v[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            u[ c ] = p[ 1 ][ c ] - p[ 0 ][ c ];
            v[ c ] = p[ 2 ][ c ] - p[ 0 ][ c ];
        }
        const Float64 x = u[ 1 ]*v[ 2 ] - u[ 2 ]*v[ 1 ], y = u[ 2 ]*v[ 0 ] - u[ 0 ]*v[ 2 ], z = u[ 0 ]*v[ 1 ] - u[ 1 ]*v[ 0 ];
        area += 0.5 * sqrt( x*x + y*y + z*z );
    }
    return area;
}

/*-------------------------------------------------------------------------*/

/** A post-processor that notes the triangles of the source of the large mesh of the test, which one asset has */
class CSourceSpy : public CIAssetPostProcessor
{
    public:

    UInt32 sourceTriangles;

    CSourceSpy( void ) : CIAssetPostProcessor(), sourceTriangles( 0 ) {}

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "SourceSpy"; }

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE { return 1; }

    virtual bool Process( CAssetScene& scene, const CORE::CDataNode& /* settings */, CConversionReport& /* report */ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const CAssetMesh* const source = scene.m_surfaceTransferSource.FindMesh( 0 );
        if ( GUCEF_NULL != source && source->GetTriangleCount() > 1000 )
            sourceTriangles = source->GetTriangleCount();
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** A flat square of n x n quads from 0 to 1 */
void
MakeSquare( CAssetSubMesh& subMesh, UInt32 n )
{GUCEF_TRACE;

    for ( UInt32 r=0; r<=n; ++r )
        for ( UInt32 c=0; c<=n; ++c )
            AddVertex( subMesh, (Float32) c / (Float32) n, (Float32) r / (Float32) n, 0.0f, 0.0f, 0.0f, 1.0f, (Float32) c / (Float32) n, (Float32) r / (Float32) n );
    AddGridTriangles( subMesh, 0, n, n, 0, n );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMeshSimplifierTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.MeshSimplifier" );

    GUCEF_TESTFW_TESTCASE( "Simplifier: a closed mesh with a seam of the texture stays closed, meets the target and shows no triangle across the seam" )
    try
    {
        CAssetScene scene;
        CAssetMesh mesh;
        mesh.subMeshes.resize( 1 );
        MakeBall( mesh.subMeshes[ 0 ], 64, 32, 0, 32 );
        const CAssetMesh source( mesh );
        ASSERT_TRUE( 0 == CountOpenEdges( source, GetIndices( source ) ) );
        const UInt32 triangles = source.GetTriangleCount();

        CMeshSimplifySettings settings;
        CMeshSimplifier simplifier( scene, mesh, settings );
        Float32 before = 0.0f;
        static const UInt32 parts[ 3 ] = { 2, 5, 20 };
        for ( UInt32 p=0; p<3; ++p )
        {
            CMeshSimplifyLevel level;
            const UInt32 target = triangles / parts[ p ];
            ASSERT_TRUE( simplifier.MakeLevel( target, level ) );
            ASSERT_TRUE( level.m_triangles <= target + target / 20 + 2 && level.m_triangles > target / 2 );
            ASSERT_TRUE( triangles == level.m_sourceTriangles && level.m_triangles * 3 == level.m_indices[ 0 ].size() );
            ASSERT_TRUE( 0 == CountOpenEdges( mesh, level.m_indices ) );
            ASSERT_TRUE( GetWidestU( mesh.subMeshes[ 0 ], level.m_indices[ 0 ] ) < 0.6f );
            const Float32 deviation = GetDeviation( source.subMeshes[ 0 ].m_positions, source.subMeshes[ 0 ].m_indices, mesh.subMeshes[ 0 ].m_positions, level.m_indices[ 0 ] );
            ASSERT_TRUE( deviation >= before * 0.5f && deviation < 0.005f * (Float32) ( parts[ p ] * parts[ p ] ) );
            before = deviation;
        }
        // the full detail did not change
        ASSERT_TRUE( source.subMeshes[ 0 ].m_indices == mesh.subMeshes[ 0 ].m_indices );
        ASSERT_TRUE( std::equal( source.subMeshes[ 0 ].m_positions.begin(), source.subMeshes[ 0 ].m_positions.end(), mesh.subMeshes[ 0 ].m_positions.begin() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: a mesh with flat faces that each show a point of a palette meets its target" )
    try
    {
        CAssetScene scene;
        CAssetMesh mesh;
        mesh.subMeshes.resize( 1 );
        CAssetSubMesh ball;
        MakeBall( ball, 32, 16, 0, 16 );
        CAssetSubMesh& flat = mesh.subMeshes[ 0 ];
        for ( size_t i=0; i+2<ball.m_indices.size(); i+=3 )
        {
            const Float32* p[ 3 ];
            Float32 normal[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 c=0; c<3; ++c )
            {
                p[ c ] = &ball.m_positions[ (size_t) ball.m_indices[ i+c ] * 3 ];
                for ( UInt32 a=0; a<3; ++a )
                    normal[ a ] += p[ c ][ a ];
            }
            const Float32 length = sqrtf( normal[ 0 ] * normal[ 0 ] + normal[ 1 ] * normal[ 1 ] + normal[ 2 ] * normal[ 2 ] );
            // the faces take turns with four colours, so that no large reduction can keep the colours apart
            const Float32 u = 0.125f + 0.25f * (Float32) ( ( i / 6 ) % 4 );
            for ( UInt32 c=0; c<3; ++c )
            {
                AddVertex( flat, p[ c ][ 0 ], p[ c ][ 1 ], p[ c ][ 2 ], normal[ 0 ] / length, normal[ 1 ] / length, normal[ 2 ] / length, u + 0.00001f * c, 0.5f + ( 1 == c ? 0.00002f : 0.0f ) );
                flat.m_indices.push_back( (UInt32) flat.m_indices.size() );
            }
        }
        const UInt32 triangles = mesh.GetTriangleCount();
        CMeshSimplifySettings settings;
        CMeshSimplifier simplifier( scene, mesh, settings );
        for ( UInt32 part=2; part<=8; part*=2 )
        {
            CMeshSimplifyLevel level;
            const UInt32 target = triangles / part;
            const bool made = simplifier.MakeLevel( target, level );
            simplifier.MeasureDeviation( level );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Simplifier palette: " << level.ToString() << ", open edges " << CountOpenEdges( mesh, level.m_indices ) );
            ASSERT_TRUE( made && level.m_triangles <= target + target / 20 + 2 );
            ASSERT_TRUE( 0 == CountOpenEdges( mesh, level.m_indices ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: two materials keep their border closed, and the deviation alone can end the reduction" )
    try
    {
        CAssetScene scene;
        CAssetMesh mesh;
        mesh.subMeshes.resize( 2 );
        MakeBall( mesh.subMeshes[ 0 ], 64, 32, 0, 13 );
        MakeBall( mesh.subMeshes[ 1 ], 64, 32, 13, 32 );
        ASSERT_TRUE( 0 == CountOpenEdges( mesh, GetIndices( mesh ) ) );
        CMeshSimplifySettings settings;
        {
            CMeshSimplifier simplifier( scene, mesh, settings );
            CMeshSimplifyLevel level;
            ASSERT_TRUE( simplifier.MakeLevel( mesh.GetTriangleCount() / 8, level ) );
            ASSERT_FALSE( level.m_indices[ 0 ].empty() || level.m_indices[ 1 ].empty() );
            ASSERT_TRUE( 0 == CountOpenEdges( mesh, level.m_indices ) );
        }
        settings.m_maxDeviation = 0.005f;
        CMeshSimplifier limited( scene, mesh, settings );
        CMeshSimplifyLevel level;
        ASSERT_TRUE( limited.MakeLevel( 0, level ) );
        limited.MeasureDeviation( level );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Simplifier deviation: " << level.ToString() );
        ASSERT_TRUE( level.m_triangles < mesh.GetTriangleCount() / 2 && level.m_triangles > 50 && level.m_deviation > 0.0f && level.m_deviation <= 0.005f * 2.1f );
        ASSERT_TRUE( 0 == CountOpenEdges( mesh, level.m_indices ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: a flat square keeps its outline, locked borders keep their vertices, vertices that are apart for no reason are one" )
    try
    {
        CAssetScene scene;
        CMeshSimplifySettings settings;
        CAssetMesh mesh, reduced;
        CMeshSimplifyLevel level;
        mesh.subMeshes.resize( 1 );
        MakeSquare( mesh.subMeshes[ 0 ], 16 );
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, mesh, settings, 2, reduced, level ) );
        ASSERT_TRUE( 2 == reduced.GetTriangleCount() && 4 == reduced.GetVertexCount() );
        ASSERT_TRUE( fabs( GetSurfaceArea( reduced.subMeshes[ 0 ], reduced.subMeshes[ 0 ].m_indices ) - 1.0 ) < 0.00001 );

        settings.m_lockBorders = true;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, mesh, settings, 2, reduced, level ) );
        GUCEF::set< std::pair< Float32, Float32 > > border;
        for ( UInt32 v=0; v<reduced.GetVertexCount(); ++v )
        {
            const Float32 x = reduced.subMeshes[ 0 ].m_positions[ v*3 ], y = reduced.subMeshes[ 0 ].m_positions[ v*3+1 ];
            if ( 0.0f == x || 1.0f == x || 0.0f == y || 1.0f == y )
                border.insert( std::pair< Float32, Float32 >( x, y ) );
        }
        ASSERT_TRUE( 64 == border.size() && fabs( GetSurfaceArea( reduced.subMeshes[ 0 ], reduced.subMeshes[ 0 ].m_indices ) - 1.0 ) < 0.00001 );

        // three vertices per triangle
        settings.m_lockBorders = false;
        CAssetMesh loose;
        loose.subMeshes.resize( 1 );
        const CAssetSubMesh& square = mesh.subMeshes[ 0 ];
        for ( size_t i=0; i<square.m_indices.size(); ++i )
        {
            const UInt32 v = square.m_indices[ i ];
            AddVertex( loose.subMeshes[ 0 ], square.m_positions[ v*3 ], square.m_positions[ v*3+1 ], 0.0f, 0.0f, 0.0f, 1.0f, square.m_uvSets[ 0 ][ v*2 ], square.m_uvSets[ 0 ][ v*2+1 ] );
            loose.subMeshes[ 0 ].m_indices.push_back( (UInt32) i );
        }
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, loose, settings, 2, reduced, level ) && 2 == reduced.GetTriangleCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: a box of many triangles becomes one of twelve with its hard edges" )
    try
    {
        CAssetScene scene;
        CAssetMesh box, reduced;
        box.subMeshes.resize( 1 );
        CAssetSubMesh& subMesh = box.subMeshes[ 0 ];
        for ( UInt32 f=0; f<6; ++f )
        {
            CAssetSubMesh face;
            MakeSquare( face, 8 );
            const UInt32 first = subMesh.GetVertexCount(), axis = f / 2;
            const bool isFar = 1 == f % 2;
            for ( UInt32 v=0; v<face.GetVertexCount(); ++v )
            {
                Float32 p[ 3 ], n[ 3 ] = { 0.0f, 0.0f, 0.0f };
                p[ axis ] = isFar ? 1.0f : 0.0f;
                p[ ( axis+1 )%3 ] = face.m_positions[ v*3 + ( isFar ? 0 : 1 ) ];
                p[ ( axis+2 )%3 ] = face.m_positions[ v*3 + ( isFar ? 1 : 0 ) ];
                n[ axis ] = isFar ? 1.0f : -1.0f;
                AddVertex( subMesh, p[ 0 ], p[ 1 ], p[ 2 ], n[ 0 ], n[ 1 ], n[ 2 ], face.m_uvSets[ 0 ][ v*2 ] + (Float32) f, face.m_uvSets[ 0 ][ v*2+1 ] );
            }
            for ( size_t i=0; i<face.m_indices.size(); ++i )
                subMesh.m_indices.push_back( first + face.m_indices[ i ] );
        }
        ASSERT_TRUE( 0 == CountOpenEdges( box, GetIndices( box ) ) );
        CMeshSimplifySettings settings;
        CMeshSimplifyLevel level;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, box, settings, 12, reduced, level ) );
        ASSERT_TRUE( 12 == reduced.GetTriangleCount() && 0 == CountOpenEdges( reduced, GetIndices( reduced ) ) && level.m_deviation >= 0.0f && level.m_deviation < 0.001f );
        const CAssetSubMesh& out = reduced.subMeshes[ 0 ];
        for ( size_t i=0; i<out.m_indices.size(); i+=3 )
            for ( UInt32 c=1; c<3; ++c )
                for ( UInt32 a=0; a<3; ++a )
                    ASSERT_TRUE( out.m_normals[ out.m_indices[ i ]*3+a ] == out.m_normals[ out.m_indices[ i+c ]*3+a ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: a container with many hard edges and pieces of texture keeps its sides and has the normals of its faces down to its lowest level" )
    try
    {
        CAssetScene scene;
        CAssetMesh container, reduced;
        container.subMeshes.resize( 1 );
        MakeContainer( container.subMeshes[ 0 ] );
        ASSERT_TRUE( 0 == CountOpenEdges( container, GetIndices( container ) ) );
        ASSERT_TRUE( 0.0f == GetPartWithWrongNormals( container.subMeshes[ 0 ], container.subMeshes[ 0 ].m_indices ) );
        const CMeshSimplifySettings settings;
        CMeshSimplifyLevel level;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, container, settings, 500, reduced, level ) );
        // the largest distance between the surfaces: a side that falls in moves farther
        static const UInt32 targets[ 3 ] = { 500, 200, 80 };
        static const Float32 limits[ 3 ] = { 0.03f, 0.05f, 0.1f };
        const GUCEF::vector< TUInt32Vector > first = GetIndices( reduced );
        CMeshSimplifier simplifier( scene, reduced, settings );
        for ( UInt32 l=0; l<3; ++l )
        {
            CMeshSimplifyLevel lower;
            if ( l > 0 )
                ASSERT_TRUE( simplifier.MakeLevel( targets[ l ], lower ) );
            const TUInt32Vector& indices = 0 == l ? first[ 0 ] : lower.m_indices[ 0 ];
            const Float32 moved = GetDeviation( container.subMeshes[ 0 ].m_positions, container.subMeshes[ 0 ].m_indices, reduced.subMeshes[ 0 ].m_positions, indices );
            ASSERT_TRUE( indices.size() / 3 <= targets[ l ] && moved < limits[ l ] && 0 == CountOpenEdges( reduced, 0 == l ? first : lower.m_indices ) );
            ASSERT_TRUE( GetPartWithWrongNormals( reduced.subMeshes[ 0 ], indices ) < 0.01f && ( 0 == l || lower.m_addedVertices > 0 ) );
        }

        // a surface that is turned around has the normals that its maker gave it
        CAssetMesh turned( container );
        CAssetSubMesh& inside = turned.subMeshes[ 0 ];
        for ( size_t i=0; i<inside.m_indices.size(); i+=3 )
            std::swap( inside.m_indices[ i+1 ], inside.m_indices[ i+2 ] );
        CMeshSimplifier ofTurned( scene, turned, settings );
        const size_t sourceNormals = inside.m_normals.size();
        CMeshSimplifyLevel turnedLevel;
        ASSERT_TRUE( ofTurned.MakeLevel( 200, turnedLevel ) );
        const TUInt32Vector& turnedIndices = turnedLevel.m_indices[ 0 ];
        for ( size_t i=0; i<turnedIndices.size(); ++i )
        {
            bool isOfSource = false;
            const Float32* const n = &inside.m_normals[ turnedIndices[ i ]*3 ];
            for ( size_t v=0; v<sourceNormals && !isOfSource; v+=3 )
                isOfSource = n[ 0 ] == inside.m_normals[ v ] && n[ 1 ] == inside.m_normals[ v+1 ] && n[ 2 ] == inside.m_normals[ v+2 ];
            ASSERT_TRUE( isOfSource );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: a reduced skinned tube bends like the source, with the influences of its vertices" )
    try
    {
        CAssetScene scene;
        CAssetMesh mesh, reduced;
        mesh.subMeshes.resize( 1 );
        CAssetSubMesh& tube = mesh.subMeshes[ 0 ];
        tube.m_influencesPerVertex = 2;
        for ( UInt32 r=0; r<=64; ++r )
            for ( UInt32 c=0; c<=24; ++c )
            {
                const Float32 u = (Float32) c / 24.0f, z = (Float32) r / 16.0f - 2.0f, around = 24 == c ? 0.0f : u * 2.0f * Pi;
                AddVertex( tube, 0.3f * cosf( around ), 0.3f * sinf( around ), z, cosf( around ), sinf( around ), 0.0f, u, (Float32) r / 64.0f );
                const Float32 turned = z < -0.3f ? 0.0f : ( z > 0.3f ? 1.0f : ( z + 0.3f ) / 0.6f );
                tube.m_joints.push_back( 0 );
                tube.m_joints.push_back( 1 );
                tube.m_weights.push_back( 1.0f - turned );
                tube.m_weights.push_back( turned );
            }
        AddGridTriangles( tube, 0, 24, 64, 0, 64 );
        CMeshSimplifySettings settings;
        CMeshSimplifyLevel level;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, mesh, settings, tube.GetTriangleCount() / 8, reduced, level ) );
        const CAssetSubMesh& out = reduced.subMeshes[ 0 ];
        ASSERT_TRUE( 2 == out.m_influencesPerVertex && out.m_weights.size() == (size_t) out.GetVertexCount() * 2 && out.m_joints.size() == out.m_weights.size() );
        for ( UInt32 v=0; v<out.GetVertexCount(); ++v )
        {
            const Float32 z = out.m_positions[ v*3+2 ], turned = z < -0.3f ? 0.0f : ( z > 0.3f ? 1.0f : ( z + 0.3f ) / 0.6f );
            ASSERT_TRUE( fabsf( out.m_weights[ v*2 ] + out.m_weights[ v*2+1 ] - 1.0f ) < 0.00001f && fabsf( out.m_weights[ v*2+1 ] - turned ) < 0.00001f );
        }
        TFloatVector bent, reducedBent;
        Bend( tube, bent );
        Bend( out, reducedBent );
        const Float32 withWeights = GetDeviation( bent, tube.m_indices, reducedBent, out.m_indices );
        ASSERT_TRUE( withWeights < 0.04f );

        // the straight tube has no need for the rings in the middle: without the weights in the measure the bend loses its shape
        settings.m_skinWeight = 0.0f;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, mesh, settings, tube.GetTriangleCount() / 8, reduced, level ) );
        Bend( reduced.subMeshes[ 0 ], reducedBent );
        ASSERT_TRUE( GetDeviation( bent, tube.m_indices, reducedBent, reduced.subMeshes[ 0 ].m_indices ) > 2.0f * withWeights );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: the shape of a morph target stays, on a surface that is flat without it" )
    try
    {
        CAssetScene scene;
        CAssetMesh mesh, reduced;
        mesh.subMeshes.resize( 1 );
        CAssetSubMesh& square = mesh.subMeshes[ 0 ];
        MakeSquare( square, 32 );
        CAssetMorphTarget target;
        target.name = "hill";
        for ( UInt32 v=0; v<square.GetVertexCount(); ++v )
        {
            const Float32 x = square.m_positions[ v*3 ] - 0.5f, y = square.m_positions[ v*3+1 ] - 0.5f, d = sqrtf( x*x + y*y );
            target.positionDeltas.push_back( 0.0f );
            target.positionDeltas.push_back( 0.0f );
            target.positionDeltas.push_back( d < 0.3f ? 0.3f * ( 1.0f + cosf( d / 0.3f * Pi ) ) * 0.5f : 0.0f );
        }
        square.m_morphTargets.push_back( target );
        CMeshSimplifySettings settings;
        CMeshSimplifyLevel level;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, mesh, settings, 200, reduced, level ) && reduced.GetTriangleCount() <= 210 );
        const CAssetSubMesh& out = reduced.subMeshes[ 0 ];
        ASSERT_TRUE( 1 == out.m_morphTargets.size() && out.m_morphTargets[ 0 ].positionDeltas.size() == out.m_positions.size() );
        TFloatVector shape( square.m_positions ), reducedShape( out.m_positions );
        for ( size_t i=0; i<shape.size(); ++i )
            shape[ i ] += target.positionDeltas[ i ];
        for ( size_t i=0; i<reducedShape.size(); ++i )
            reducedShape[ i ] += out.m_morphTargets[ 0 ].positionDeltas[ i ];
        ASSERT_TRUE( GetDeviation( shape, square.m_indices, reducedShape, out.m_indices ) < 0.03f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: foliage keeps every leaf at its place and with its size, also when the target is missed" )
    try
    {
        CAssetScene scene;
        scene.m_materials.resize( 2 );
        scene.m_materials[ 0 ].m_alphaMode = ALPHAMODE_MASK;
        CAssetMesh mesh;
        mesh.subMeshes.resize( 2 );
        MakeCrown( mesh.subMeshes[ 0 ], 1000 );
        mesh.subMeshes[ 0 ].m_materialIndex = 0;
        MakeBall( mesh.subMeshes[ 1 ], 32, 16, 0, 16 );
        mesh.subMeshes[ 1 ].m_materialIndex = 1;
        const CAssetMesh source( mesh );
        CMeshSimplifySettings settings;
        CMeshSimplifier simplifier( scene, mesh, settings );
        for ( UInt32 part=2; part<=8; part*=2 )
        {
            CMeshSimplifyLevel level;
            ASSERT_TRUE( simplifier.MakeLevel( source.GetTriangleCount() / part, level ) && 1000 == level.m_cards );
            // a leaf is a quad and has no triangle to spare: they are all there, with their vertices
            TUInt32Vector leaves( level.m_indices[ 0 ] ), all( source.subMeshes[ 0 ].m_indices );
            std::sort( leaves.begin(), leaves.end() );
            std::sort( all.begin(), all.end() );
            ASSERT_TRUE( leaves == all && mesh.subMeshes[ 0 ].m_positions == source.subMeshes[ 0 ].m_positions );
        }

        // the scale of older settings is read and does nothing
        CORE::CDataNode old;
        old.SetAttribute( "ratio", 0.5f );
        old.SetAttribute( "maxCardScale", 3.0f );
        CORE::CString problem;
        ASSERT_TRUE( settings.Deserialize( old, problem ) && 0.5f == settings.m_ratio );
        CORE::CDataNode option;
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify-set", "maxCardScale=2", option, problem ) );

        // an opaque material is not foliage unless the settings say so
        scene.m_materials[ 0 ].m_alphaMode = ALPHAMODE_OPAQUE;
        CAssetMesh opaque( source ), reduced;
        CMeshSimplifyLevel level;
        CMeshSimplifier::Simplify( scene, opaque, settings, source.GetTriangleCount() / 2, reduced, level );
        ASSERT_TRUE( 0 == level.m_cards );
        settings.m_foliage = CMeshSimplifySettings::FOLIAGE_ON;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, opaque, settings, source.GetTriangleCount() / 2, reduced, level ) && 1000 == level.m_cards );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: a cloud of bent cards with a back keeps its cards while their own triangles are enough, and what it covers at every level" )
    try
    {
        // the material is one that the scene has, or one that it does not know
        for ( UInt32 known=0; known<2; ++known )
        {
            CAssetScene scene;
            scene.m_materials.resize( 1 );
            scene.m_materials[ 0 ].m_alphaMode = ALPHAMODE_MASK;
            CAssetMesh mesh;
            mesh.subMeshes.resize( 1 );
            CAssetSubMesh& cloud = mesh.subMeshes[ 0 ];
            MakeCardCloud( cloud, 400, 2 );
            cloud.m_materialIndex = 1 == known ? 0 : 7;
            ASSERT_TRUE( 400 * 64 == cloud.GetTriangleCount() );
            const TUInt32Vector full( cloud.m_indices );
            CMeshSimplifySettings settings;
            CMeshSimplifier simplifier( scene, mesh, settings );

            const UInt32 targets[ 5 ] = { 400 * 32, 400 * 16, 400 * 8, 400 * 3, 400 };
            for ( UInt32 t=0; t<5; ++t )
            {
                CMeshSimplifyLevel level;
                ASSERT_TRUE( simplifier.MakeLevel( targets[ t ], level ) && 400 == level.m_cards );
                // a card has two triangles a side at least: behind the third target there is nothing left to take
                ASSERT_TRUE( t > 2 ? level.m_triangles >= 400 * 4 && level.m_triangles <= targets[ 2 ] : level.m_triangles <= targets[ t ] && level.m_triangles > targets[ t ] / 2 );
                Float64 before = 0.0, after = 0.0, both = 0.0;
                for ( UInt32 axis=0; axis<3; ++axis )
                {
                    GUCEF::vector< bool > source, reduced;
                    GetCover( cloud, full, axis, source );
                    GetCover( cloud, level.m_indices[ 0 ], axis, reduced );
                    for ( size_t p=0; p<source.size(); ++p )
                    {
                        before += source[ p ] ? 1.0 : 0.0;
                        after += reduced[ p ] ? 1.0 : 0.0;
                        both += source[ p ] && reduced[ p ] ? 1.0 : 0.0;
                    }
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MeshSimplifierTests: card cloud: " << level.m_triangles << " triangles, " << level.m_cards << " cards, cover " << after / before << ", at the same places " << both / before );
                ASSERT_TRUE( after > 0.9 * before && after < 1.1 * before );
                // the copies are not to be seen: without them nothing changes
                ASSERT_TRUE( t > 0 || ( after == before && both == before ) );
                ASSERT_TRUE( both > 0.93 * before );
                // each front has its back
                Float64 facing[ 3 ] = { 0.0, 0.0, 0.0 };
                const TUInt32Vector& indices = level.m_indices[ 0 ];
                for ( size_t i=0; i<indices.size(); i+=3 )
                    for ( UInt32 a=0; a<3; ++a )
                    {
                        const Float32* p[ 3 ] = { &cloud.m_positions[ indices[ i ]*3 ], &cloud.m_positions[ indices[ i+1 ]*3 ], &cloud.m_positions[ indices[ i+2 ]*3 ] };
                        const UInt32 b = ( a+1 ) % 3, c = ( a+2 ) % 3;
                        facing[ a ] += ( p[ 1 ][ b ]-p[ 0 ][ b ] )*( p[ 2 ][ c ]-p[ 0 ][ c ] ) - ( p[ 1 ][ c ]-p[ 0 ][ c ] )*( p[ 2 ][ b ]-p[ 0 ][ b ] );
                    }
                ASSERT_TRUE( fabs( facing[ 0 ] ) + fabs( facing[ 1 ] ) + fabs( facing[ 2 ] ) < 0.001 );
            }
        }

        // open twigs of a material that is not known are no cards
        CAssetScene scene;
        CAssetMesh twigs, reduced;
        twigs.subMeshes.resize( 1 );
        CAssetSubMesh& subMesh = twigs.subMeshes[ 0 ];
        subMesh.m_materialIndex = 0;
        for ( UInt32 t=0; t<64; ++t )
        {
            const UInt32 first = subMesh.GetVertexCount();
            for ( UInt32 r=0; r<=2; ++r )
                for ( UInt32 c=0; c<=6; ++c )
                {
                    const Float32 around = 6 == c ? 0.0f : (Float32) c / 3.0f * Pi;
                    AddVertex( subMesh, (Float32) t + 0.1f * cosf( around ), 0.1f * sinf( around ), 0.3f * (Float32) r, cosf( around ), sinf( around ), 0.0f, (Float32) c / 6.0f, (Float32) r );
                }
            AddGridTriangles( subMesh, first, 6, 2, 0, 2 );
        }
        CMeshSimplifySettings settings;
        CMeshSimplifyLevel level;
        CMeshSimplifier::Simplify( scene, twigs, settings, subMesh.GetTriangleCount() / 2, reduced, level );
        ASSERT_TRUE( 0 == level.m_cards );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: degenerate, broken and empty meshes are left alone or reduced without harm" )
    try
    {
        CAssetScene scene;
        CMeshSimplifySettings settings;
        CMeshSimplifyLevel level;
        CAssetMesh mesh, reduced;
        ASSERT_FALSE( CMeshSimplifier::Simplify( scene, mesh, settings, 1, reduced, level ) );
        mesh.subMeshes.resize( 2 );
        MakeSquare( mesh.subMeshes[ 0 ], 4 );
        mesh.subMeshes[ 0 ].m_uvSets[ 0 ].pop_back();
        ASSERT_FALSE( CMeshSimplifier::Simplify( scene, mesh, settings, 1, reduced, level ) );
        ASSERT_TRUE( 32 == level.m_triangles && 32 == reduced.GetTriangleCount() );
        mesh.subMeshes[ 0 ].m_uvSets[ 0 ].push_back( 1.0f );
        mesh.subMeshes[ 0 ].m_positions[ 0 ] = (Float32) sqrt( -1.0 );
        ASSERT_FALSE( CMeshSimplifier::Simplify( scene, mesh, settings, 1, reduced, level ) );
        // all vertices at one place
        mesh.subMeshes[ 0 ].m_positions.assign( mesh.subMeshes[ 0 ].m_positions.size(), 2.0f );
        CMeshSimplifier::Simplify( scene, mesh, settings, 4, reduced, level );
        ASSERT_TRUE( level.m_triangles <= 32 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Normals of a shape: smooth below the crease angle, over the borders of submeshes too, split above it; opposite sides stay apart" )
    try
    {
        // a ball of flat triangles in two submeshes
        CAssetMesh ball;
        ball.subMeshes.resize( 2 );
        MakeBall( ball.subMeshes[ 0 ], 32, 16, 0, 8 );
        MakeBall( ball.subMeshes[ 1 ], 32, 16, 8, 16 );
        MakeFlatShaded( ball.subMeshes[ 0 ] );
        MakeFlatShaded( ball.subMeshes[ 1 ] );
        CMeshPreparation::GenerateNormals( ball, 75.0f, CMeshPreparation::TBoolVector() );
        ASSERT_TRUE( GetLeastOutward( ball.subMeshes[ 0 ] ) > 0.99f && GetLeastOutward( ball.subMeshes[ 1 ] ) > 0.99f );
        // one that keeps its normals has those of its triangles
        MakeFlatShaded( ball.subMeshes[ 0 ] );
        const CAssetSubMesh::TFloatVector before( ball.subMeshes[ 0 ].m_normals );
        CMeshPreparation::GenerateNormals( ball, 75.0f, CMeshPreparation::TBoolVector( 1, true ) );
        ASSERT_TRUE( before == ball.subMeshes[ 0 ].m_normals && GetLeastOutward( ball.subMeshes[ 1 ] ) > 0.99f );

        // a box of 8 points without normals gets three normals per point, and keeps one below an angle that is larger than its own
        for ( UInt32 way=0; way<2; ++way )
        {
            CAssetMesh box;
            box.subMeshes.resize( 1 );
            CAssetSubMesh& shape = box.subMeshes[ 0 ];
            for ( UInt32 p=0; p<8; ++p )
                for ( UInt32 a=0; a<3; ++a )
                    shape.m_positions.push_back( 0 == ( p & ( 1u << a ) ) ? -1.0f : 1.0f );
            const UInt32 sides[ 6 ][ 4 ] = { { 0, 4, 6, 2 }, { 1, 3, 7, 5 }, { 0, 1, 5, 4 }, { 2, 6, 7, 3 }, { 0, 2, 3, 1 }, { 4, 5, 7, 6 } };
            for ( UInt32 q=0; q<6; ++q )
            {
                const UInt32 corners[ 6 ] = { sides[ q ][ 0 ], sides[ q ][ 1 ], sides[ q ][ 2 ], sides[ q ][ 0 ], sides[ q ][ 2 ], sides[ q ][ 3 ] };
                shape.m_indices.insert( shape.m_indices.end(), corners, corners + 6 );
            }
            CMeshPreparation::GenerateNormals( box, 0 == way ? 75.0f : 120.0f, CMeshPreparation::TBoolVector() );
            ASSERT_TRUE( ( 0 == way ? 24u : 8u ) == shape.GetVertexCount() && shape.m_normals.size() == shape.m_positions.size() );
            const Float32 least = GetLeastOutward( shape );
            ASSERT_TRUE( 0 == way ? Near( least, 0.57735f, 0.001f ) : least > 0.9f );
        }

        // a sheet with a back: neither side takes from the other
        CAssetMesh sheet;
        sheet.subMeshes.resize( 1 );
        MakeSquare( sheet.subMeshes[ 0 ], 4 );
        const size_t front = sheet.subMeshes[ 0 ].m_indices.size();
        for ( size_t i=0; i<front; i+=3 )
            for ( UInt32 c=0; c<3; ++c )
                sheet.subMeshes[ 0 ].m_indices.push_back( sheet.subMeshes[ 0 ].m_indices[ i + 2 - c ] );
        sheet.subMeshes[ 0 ].m_normals.clear();
        CMeshPreparation::GenerateNormals( sheet, 180.0f, CMeshPreparation::TBoolVector() );
        for ( size_t i=0; i<2*front; ++i )
            ASSERT_TRUE( Near( fabsf( sheet.subMeshes[ 0 ].m_normals[ sheet.subMeshes[ 0 ].m_indices[ i ]*3+2 ] ), 1.0f, 0.0001f ) );
        ASSERT_TRUE( sheet.subMeshes[ 0 ].m_normals[ sheet.subMeshes[ 0 ].m_indices[ 0 ]*3+2 ] * sheet.subMeshes[ 0 ].m_normals[ sheet.subMeshes[ 0 ].m_indices[ front ]*3+2 ] < 0.0f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: flat triangles of a round shape do not make hard edges of a mesh that is laid out again" )
    try
    {
        CAssetScene scene;
        CAssetMesh ball, reduced;
        ball.subMeshes.resize( 1 );
        MakeBall( ball.subMeshes[ 0 ], 64, 32, 0, 32 );
        MakeFlatShaded( ball.subMeshes[ 0 ] );
        CMeshSimplifySettings settings;
        CMeshSimplifyGuide guide;
        guide.m_isLaidOutAgain = true;
        CMeshSimplifyLevel level;
        ASSERT_TRUE( CMeshSimplifier::Simplify( scene, ball, settings, 600, reduced, level, &guide ) );
        const CAssetSubMesh& out = reduced.subMeshes[ 0 ];
        // a closed smooth shape has half as many vertices as triangles, one of flat triangles three times as many
        ASSERT_TRUE( reduced.GetTriangleCount() <= 630 && out.GetVertexCount() < reduced.GetTriangleCount() * 6 / 10 );
        ASSERT_TRUE( GetLeastOutward( out ) > 0.95f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: the triangles of the settings are those of the first level of an asset; its other levels follow, a collider keeps its shape" )
    try
    {
        CAssetScene scene;
        scene.m_meshes.resize( 4 );
        const UInt32 columns[ 4 ] = { 128, 64, 32, 12 };
        CAssetLodGroup group;
        for ( UInt32 m=0; m<4; ++m )
        {
            scene.m_meshes[ m ].name = "mesh" + CORE::UInt32ToString( m );
            scene.m_meshes[ m ].subMeshes.resize( 1 );
            MakeBall( scene.m_meshes[ m ].subMeshes[ 0 ], columns[ m ], columns[ m ] / 2, 0, columns[ m ] / 2 );
            if ( 3 == m )
                continue;
            const UInt32 node = scene.AddNode( scene.m_meshes[ m ].name );
            scene.m_nodes[ node ].mesh = (Int32) m;
            group.AddLevel( node, 0.5f / (Float32) ( m+1 ) );
        }
        scene.m_lodGroups.push_back( group );
        CAssetCollider collider;
        collider.meshIndex = 3;
        scene.m_nodes[ 0 ].colliders.push_back( collider );
        UInt32 before[ 4 ];
        for ( UInt32 m=0; m<4; ++m )
            before[ m ] = scene.m_meshes[ m ].GetTriangleCount();
        CSimplifyMeshesPostProcessor::TMeshShareVector shares;
        ASSERT_TRUE( before[ 0 ] == CSimplifyMeshesPostProcessor::GetAssetTriangles( scene, shares ) && 4 == shares.size() );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::MESHSHARE_COUNTED == shares[ 0 ] && CSimplifyMeshesPostProcessor::MESHSHARE_LOWERLEVEL == shares[ 1 ] );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::MESHSHARE_LOWERLEVEL == shares[ 2 ] && CSimplifyMeshesPostProcessor::MESHSHARE_COLLISION == shares[ 3 ] );

        CORE::CDataNode settings;
        CConversionReport report;
        CSimplifyMeshesPostProcessor postProcessor;
        settings.SetAttribute( "triangles", before[ 0 ] / 4 );
        ASSERT_TRUE( postProcessor.Process( scene, settings, report ) );
        for ( UInt32 m=0; m<3; ++m )
            ASSERT_TRUE( Near( (Float32) scene.m_meshes[ m ].GetTriangleCount(), (Float32) before[ m ] / 4.0f, (Float32) before[ m ] / 40.0f + 4.0f ) );
        ASSERT_TRUE( before[ 3 ] == scene.m_meshes[ 3 ].GetTriangleCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: the levels of the settings are the triangles of the levels that an asset has itself" )
    try
    {
        CAssetScene asset;
        asset.m_meshes.resize( 4 );
        const UInt32 columns[ 4 ] = { 128, 96, 64, 32 };
        CAssetLodGroup group;
        for ( UInt32 m=0; m<4; ++m )
        {
            asset.m_meshes[ m ].name = "mesh" + CORE::UInt32ToString( m );
            asset.m_meshes[ m ].subMeshes.resize( 1 );
            MakeBall( asset.m_meshes[ m ].subMeshes[ 0 ], columns[ m ], columns[ m ] / 2, 0, columns[ m ] / 2 );
            const UInt32 node = asset.AddNode( asset.m_meshes[ m ].name );
            asset.m_nodes[ node ].mesh = (Int32) m;
            group.AddLevel( node, 0.5f / (Float32) ( m+1 ) );
        }
        asset.m_lodGroups.push_back( group );
        const Float32 first = (Float32) asset.m_meshes[ 0 ].GetTriangleCount(), last = (Float32) asset.m_meshes[ 3 ].GetTriangleCount();

        // a level without a number follows the first one
        static const char* const rules[ 3 ] = { "{\"triangles\":4000,\"levels\":[1000,250]}", "{\"levels\":[1000,250]}", "{\"levels\":[1000,250,100,50]}" };
        const Float32 wanted[ 3 ][ 4 ] = { { 4000.0f, 1000.0f, 250.0f, last * 4000.0f / first }, { first, 1000.0f, 250.0f, last }, { first, 1000.0f, 250.0f, 100.0f } };
        for ( UInt32 r=0; r<3; ++r )
        {
            CAssetScene scene( asset );
            CORE::CDataNode settings;
            CConversionReport report;
            CSimplifyMeshesPostProcessor postProcessor;
            ASSERT_TRUE( CCanonicalJson::Parse( rules[ r ], settings ) );
            ASSERT_TRUE( postProcessor.IsActiveFor( scene, settings ) && postProcessor.Process( scene, settings, report ) );
            ASSERT_TRUE( 1 == scene.m_lodGroups.size() && 4 == scene.m_lodGroups[ 0 ].m_levels.size() && scene.m_lodGroups[ 0 ].m_generated.empty() );
            for ( UInt32 m=0; m<4; ++m )
                ASSERT_TRUE( Near( (Float32) scene.m_meshes[ m ].GetTriangleCount(), wanted[ r ][ m ], wanted[ r ][ m ] * 0.05f + 2.0f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: the levels of the settings are stated for the cooker, with or without a reduction; levels of the asset stay" )
    try
    {
        CAssetScene scene;
        scene.m_name = "ball";
        scene.m_meshes.resize( 1 );
        scene.m_meshes[ 0 ].subMeshes.resize( 1 );
        MakeBall( scene.m_meshes[ 0 ].subMeshes[ 0 ], 64, 32, 0, 32 );
        const UInt32 node = scene.AddNode( "ball" );
        scene.m_nodes[ node ].mesh = 0;
        CAssetScene untouched( scene );

        CORE::CDataNode settings;
        CConversionReport report;
        CSimplifyMeshesPostProcessor postProcessor;
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"triangles\":2000,\"levels\":[1000,250]}", settings ) );
        ASSERT_TRUE( postProcessor.IsActiveFor( scene, settings ) && postProcessor.Process( scene, settings, report ) );
        const Float32 triangles = (Float32) scene.m_meshes[ 0 ].GetTriangleCount();
        ASSERT_TRUE( triangles <= 2100.0f && 1 == scene.m_lodGroups.size() && 0 == scene.m_nodes[ node ].lodGroup );
        ASSERT_TRUE( 1 == scene.m_lodGroups[ 0 ].m_levels.size() && 2 == scene.m_lodGroups[ 0 ].m_generated.size() && scene.m_lodGroups[ 0 ].m_autoScreenSize );
        ASSERT_TRUE( Near( scene.m_lodGroups[ 0 ].m_generated[ 0 ].percentTriangles * triangles, 1000.0f, 1.0f ) );
        ASSERT_TRUE( Near( scene.m_lodGroups[ 0 ].m_generated[ 1 ].percentTriangles * triangles, 250.0f, 1.0f ) && 2 == scene.m_lodGroups[ 0 ].m_generated[ 1 ].lodIndex );

        // levels alone; one that the mesh is under already is not made
        settings = CORE::CDataNode();
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"levels\":[100000,250]}", settings ) );
        scene = untouched;
        ASSERT_TRUE( postProcessor.IsActiveFor( scene, settings ) && postProcessor.Process( scene, settings, report ) );
        ASSERT_TRUE( untouched.m_meshes[ 0 ].GetTriangleCount() == scene.m_meshes[ 0 ].GetTriangleCount() && 1 == scene.m_lodGroups[ 0 ].m_generated.size() );

        // the asset has levels
        scene = untouched;
        scene.m_lodGroups.resize( 1 );
        scene.m_lodGroups[ 0 ].AddLevel( node, 0.5f );
        scene.m_lodGroups[ 0 ].AddLevel( node, 0.1f );
        ASSERT_TRUE( postProcessor.Process( scene, settings, report ) && 2 == scene.m_lodGroups[ 0 ].m_levels.size() && scene.m_lodGroups[ 0 ].m_generated.empty() );

        // the screen heights of the levels
        settings = CORE::CDataNode();
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"levels\":[1000,250],\"screenSizes\":[0.2,0.05]}", settings ) );
        scene = untouched;
        ASSERT_TRUE( postProcessor.Process( scene, settings, report ) && 2 == scene.m_lodGroups[ 0 ].m_generated.size() );
        ASSERT_TRUE( Near( scene.m_lodGroups[ 0 ].m_generated[ 0 ].screenRelativeHeight, 0.2f, 0.0001f ) && Near( scene.m_lodGroups[ 0 ].m_generated[ 1 ].screenRelativeHeight, 0.05f, 0.0001f ) );
        settings = CORE::CDataNode();
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"levels\":[1000,250],\"screenSizes\":[0.05,0.2]}", settings ) );
        scene = untouched;
        ASSERT_FALSE( postProcessor.Process( scene, settings, report ) );

        // levels that do not get smaller are refused
        settings = CORE::CDataNode();
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"levels\":[250,250]}", settings ) );
        scene = untouched;
        ASSERT_FALSE( postProcessor.Process( scene, settings, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Simplifier: the post-processor shares the triangles of an asset, leaves cloths alone and refuses wrong settings" )
    try
    {
        CAssetScene scene;
        scene.m_meshes.resize( 3 );
        for ( UInt32 m=0; m<3; ++m )
        {
            scene.m_meshes[ m ].name = "mesh" + CORE::UInt32ToString( m );
            scene.m_meshes[ m ].subMeshes.resize( 1 );
            MakeBall( scene.m_meshes[ m ].subMeshes[ 0 ], 32, 16, 0, 16 );
        }
        CAssetCloth cloth;
        cloth.mesh = 2;
        scene.m_cloths.push_back( cloth );
        const UInt32 triangles = scene.m_meshes[ 0 ].GetTriangleCount();

        CSimplifyMeshesPostProcessor processor;
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        ASSERT_FALSE( processor.IsActiveFor( scene, settings ) );
        CORE::CString problem;
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify", "600", settings, problem ) && processor.IsActiveFor( scene, settings ) );
        CConversionReport report;
        report.SelectAsset( "asset" );
        ASSERT_TRUE( processor.Process( scene, settings, report ) );
        ASSERT_TRUE( triangles == scene.m_meshes[ 2 ].GetTriangleCount() );
        ASSERT_TRUE( scene.m_meshes[ 0 ].GetTriangleCount() <= 212 && scene.m_meshes[ 0 ].GetTriangleCount() > 100 && scene.m_meshes[ 1 ].GetTriangleCount() <= 212 );

        CORE::CDataNode options( "options", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify", "25%", options, problem ) );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify-error", "0.01", options, problem ) );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify-set", "foliage=off", options, problem ) );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify-set", "lockBorders=true", options, problem ) );
        CMeshSimplifySettings read;
        ASSERT_TRUE( read.Deserialize( options, problem ) && fabsf( read.m_ratio - 0.25f ) < 0.0001f && fabsf( read.m_maxDeviation - 0.01f ) < 0.0001f );
        ASSERT_TRUE( read.m_lockBorders && CMeshSimplifySettings::FOLIAGE_OFF == read.m_foliage && 250 == read.GetTargetTriangles( 1000, 5000 ) );
        static const char* const bad[ 7 ][ 2 ] = { { "simplify", "0" }, { "simplify", "150%" }, { "simplify", "lots" }, { "simplify-error", "2" }, { "simplify-set", "nothing" }, { "simplify-set", "colour=red" }, { "simplify-set", "foliage=maybe" } };
        for ( UInt32 b=0; b<7; ++b )
        {
            CORE::CDataNode refused( "refused", GUCEF_DATATYPE_OBJECT );
            problem.Clear();
            ASSERT_FALSE( CSimplifyMeshesPostProcessor::ReadOption( bad[ b ][ 0 ], bad[ b ][ 1 ], refused, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
        }
        CORE::CDataNode wrong( "wrong", GUCEF_DATATYPE_OBJECT );
        wrong.SetAttribute( "ratio", "7" );
        ASSERT_TRUE( processor.IsActiveFor( scene, wrong ) );
        ASSERT_FALSE( processor.Process( scene, wrong, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: the pixel error and the weights of the levels reach the levels only, and are written only when they are given" )
    try
    {
        CAssetScene source;
        source.m_name = "ball";
        source.m_meshes.resize( 1 );
        source.m_meshes[ 0 ].subMeshes.resize( 1 );
        MakeBall( source.m_meshes[ 0 ].subMeshes[ 0 ], 64, 32, 0, 32 );
        source.m_nodes[ source.AddNode( "ball" ) ].mesh = 0;

        static const char* const texts[ 2 ] = { "{\"triangles\":2000,\"levels\":[1000,250]}",
            "{\"triangles\":2000,\"levels\":[1000,250],\"pixelError\":1.5,\"levelWeights\":{\"normalWeight\":2,\"uvWeight\":0}}" };
        CAssetScene scenes[ 2 ];
        for ( UInt32 r=0; r<2; ++r )
        {
            CORE::CDataNode settings;
            CConversionReport report;
            CSimplifyMeshesPostProcessor postProcessor;
            scenes[ r ] = source;
            ASSERT_TRUE( CCanonicalJson::Parse( texts[ r ], settings ) && postProcessor.Process( scenes[ r ], settings, report ) );
            ASSERT_TRUE( 1 == scenes[ r ].m_lodGroups.size() && 2 == scenes[ r ].m_lodGroups[ 0 ].m_generated.size() );
        }
        // the mesh itself is the same
        const CAssetSubMesh& plain = scenes[ 0 ].m_meshes[ 0 ].subMeshes[ 0 ];
        const CAssetSubMesh& weighed = scenes[ 1 ].m_meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( plain.m_positions == weighed.m_positions && plain.m_normals == weighed.m_normals && plain.m_uvSets[ 0 ] == weighed.m_uvSets[ 0 ] && plain.m_indices == weighed.m_indices );

        for ( UInt32 l=0; l<2; ++l )
        {
            const CAssetLodGroup::SGeneratedLevel& without = scenes[ 0 ].m_lodGroups[ 0 ].m_generated[ l ];
            const CAssetLodGroup::SGeneratedLevel& with = scenes[ 1 ].m_lodGroups[ 0 ].m_generated[ l ];
            ASSERT_TRUE( 8.0f == without.pixelError && without.weights.IsEmpty() );
            ASSERT_TRUE( 1.5f == with.pixelError && 2.0f == with.weights.GetWeight( CMeshSimplifyWeights::WEIGHT_NORMAL ) && 0.0f == with.weights.GetWeight( CMeshSimplifyWeights::WEIGHT_UV ) );
            ASSERT_FALSE( with.weights.IsGiven( CMeshSimplifyWeights::WEIGHT_SKIN ) );
        }
        for ( UInt32 r=0; r<2; ++r )
        {
            CORE::CDataNode written( "group", GUCEF_DATATYPE_OBJECT );
            scenes[ r ].m_lodGroups[ 0 ].SerializeSettings( written );
            const CORE::CString text = CCanonicalJson::ToJson( written );
            ASSERT_TRUE( ( 1 == r ) == ( text.HasSubstr( "weights" ) >= 0 ) );
            CORE::CDataNode parsed;
            ASSERT_TRUE( CCanonicalJson::Parse( text, parsed ) );
            CAssetLodGroup read;
            read.DeserializeSettings( parsed );
            ASSERT_TRUE( 2 == read.m_generated.size() );
            if ( 2 == read.m_generated.size() )
                ASSERT_TRUE( read.m_generated[ 1 ].weights == scenes[ r ].m_lodGroups[ 0 ].m_generated[ 1 ].weights && read.m_generated[ 1 ].pixelError == scenes[ r ].m_lodGroups[ 0 ].m_generated[ 1 ].pixelError );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: the pixel error and the weights of the levels are read over what is there, and wrong ones are refused" )
    try
    {
        CORE::CString problem;
        CMeshSimplifySettings settings;
        ASSERT_TRUE( 8.0f == settings.m_pixelError && settings.m_levelWeights.IsEmpty() );
        CORE::CDataNode first, second;
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"pixelError\":2,\"levelWeights\":{\"normalWeight\":1}}", first ) && settings.Deserialize( first, problem ) );
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"levelWeights\":{\"skinWeight\":3}}", second ) && settings.Deserialize( second, problem ) );
        ASSERT_TRUE( 2.0f == settings.m_pixelError && 1.0f == settings.m_levelWeights.GetWeight( CMeshSimplifyWeights::WEIGHT_NORMAL ) && 3.0f == settings.m_levelWeights.GetWeight( CMeshSimplifyWeights::WEIGHT_SKIN ) );
        CORE::CDataNode written( "settings", GUCEF_DATATYPE_OBJECT );
        settings.Serialize( written );
        CMeshSimplifySettings read;
        ASSERT_TRUE( read.Deserialize( written, problem ) && read.m_pixelError == settings.m_pixelError && read.m_levelWeights == settings.m_levelWeights );

        CMeshSimplifySettings applied;
        settings.m_levelWeights.ApplyTo( applied );
        ASSERT_TRUE( 1.0f == applied.m_normalWeight && 3.0f == applied.m_skinWeight && read.m_uvWeight == applied.m_uvWeight && read.m_colourWeight == applied.m_colourWeight && read.m_morphWeight == applied.m_morphWeight );

        static const char* const wrong[] = { "{\"pixelError\":0}", "{\"pixelError\":101}", "{\"pixelError\":\"small\"}", "{\"levelWeights\":2}",
            "{\"levelWeights\":{\"normalWeight\":-1}}", "{\"levelWeights\":{\"normalWeight\":101}}", "{\"levelWeights\":{\"normal\":1}}" };
        for ( size_t w=0; w<sizeof( wrong ) / sizeof( wrong[ 0 ] ); ++w )
        {
            CORE::CDataNode node;
            CMeshSimplifySettings refused;
            problem.Clear();
            ASSERT_TRUE( CCanonicalJson::Parse( wrong[ w ], node ) );
            ASSERT_FALSE( refused.Deserialize( node, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( 8.0f == refused.m_pixelError && refused.m_levelWeights.IsEmpty() );
        }
        CORE::CDataNode options( "options", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CSimplifyMeshesPostProcessor::ReadOption( "simplify-set", "pixelError=2", options, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: a mesh that is reduced keeps its source for a transfer of its surface, and only for that" )
    try
    {
        CAssetScene source;
        source.m_meshes.resize( 2 );
        source.m_meshes[ 0 ].name = "ball";
        source.m_meshes[ 0 ].subMeshes.resize( 1 );
        MakeBall( source.m_meshes[ 0 ].subMeshes[ 0 ], 32, 16, 0, 16 );
        source.m_meshes[ 1 ].name = "square";
        source.m_meshes[ 1 ].subMeshes.resize( 1 );
        MakeSquare( source.m_meshes[ 1 ].subMeshes[ 0 ], 2 );
        CORE::CDataNode settings;
        ASSERT_TRUE( CCanonicalJson::Parse( "{\"ratio\":0.5,\"minTriangles\":100}", settings ) );

        static const char* const rules[ 4 ] = { "{}", "{\"TransferSurface\":{\"method\":\"leave\"}}", "{\"TransferSurface\":{}}", "{\"TransferSurface\":{\"method\":\"newLayout\"}}" };
        CAssetScene reduced[ 4 ];
        for ( UInt32 r=0; r<4; ++r )
        {
            reduced[ r ] = source;
            CConversionReport report;
            CSimplifyMeshesPostProcessor processor;
            ASSERT_TRUE( CCanonicalJson::Parse( rules[ r ], reduced[ r ].m_settings ) );
            ASSERT_TRUE( processor.Process( reduced[ r ], settings, report ) );
            ASSERT_TRUE( reduced[ r ].m_meshes[ 0 ].GetTriangleCount() < source.m_meshes[ 0 ].GetTriangleCount() );
            // without a transfer the view does not count
            if ( r < 2 )
                ASSERT_TRUE( reduced[ r ].m_meshes[ 0 ].subMeshes[ 0 ].m_positions == reduced[ 0 ].m_meshes[ 0 ].subMeshes[ 0 ].m_positions && reduced[ r ].m_meshes[ 0 ].subMeshes[ 0 ].m_indices == reduced[ 0 ].m_meshes[ 0 ].subMeshes[ 0 ].m_indices );
            ASSERT_TRUE( ( r > 1 ? 1u : 0u ) == reduced[ r ].m_surfaceTransferSource.GetCount() );
        }
        // the ball as it was, also when it is reduced again; the square was not reduced
        CConversionReport report;
        CSimplifyMeshesPostProcessor again;
        const UInt32 once = reduced[ 2 ].m_meshes[ 0 ].GetTriangleCount();
        ASSERT_TRUE( again.Process( reduced[ 2 ], settings, report ) && reduced[ 2 ].m_meshes[ 0 ].GetTriangleCount() < once );
        const CAssetMesh* const kept = reduced[ 2 ].m_surfaceTransferSource.FindMesh( 0 );
        ASSERT_TRUE( GUCEF_NULL != kept && GUCEF_NULL == reduced[ 2 ].m_surfaceTransferSource.FindMesh( 1 ) );
        if ( GUCEF_NULL != kept )
            ASSERT_TRUE( kept->subMeshes[ 0 ].m_positions == source.m_meshes[ 0 ].subMeshes[ 0 ].m_positions && kept->subMeshes[ 0 ].m_indices == source.m_meshes[ 0 ].subMeshes[ 0 ].m_indices );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: in a conversion the source meshes are gone behind the transfer of the surface, a transfer that keeps the textures changes nothing, and one that bakes writes its pictures and the comparison" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        CAssetPluginRegistry& plugins = CAssetConverterGlobal::Instance()->GetPluginRegistry();
        CSourceSpy* const spy = GUCEF_NEW CSourceSpy();
        const TAssetPostProcessorPtr spyPtr( spy );
        ASSERT_TRUE( plugins.RegisterPostProcessor( spyPtr ) );
        static const char* const names[ 3 ] = { "sourcegone", "sourcekept", "sourcebaked" };
        static const char* const transfers[ 3 ] = { "", ", \"TransferSurface\": { \"method\": \"keep\", \"seenFrom\": { \"removeHidden\": false, \"keepOutlines\": false } }", ", \"TransferSurface\": { \"method\": \"newLayout\", \"textureSize\": 64 }" };
        CORE::CString intermediates[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
        {
            const CORE::CString name = names[ r ];
            const CORE::CString manifest = WriteStandardPack( name, "\"rules\": { \"SimplifyMeshes\": { \"ratio\": 0.25 }" + CORE::CString( transfers[ r ] ) +
                " }, \"postProcessors\": { \"stub\": [ \"SourceSpy\" ] }" );
            WriteWorkFile( name + "/src/props/sheet.stub", "{ \"nodes\": [ { \"name\": \"Sheet\", \"mesh\": true, \"grid\": 40, \"material\": 0 } ], \"materials\": [ { \"name\": \"SheetMaterial\", \"baseColor\": \"rock.png\" } ] }" );
            spy->sourceTriangles = 0;
            CConversionReport report;
            CAssetPipeline pipeline;
            CAssetPackManifest pack;
            ASSERT_TRUE( pack.Load( manifest ) && pipeline.RunPack( pack, CAssetPipelineOptions(), report ) );
            ASSERT_TRUE( 0 == spy->sourceTriangles );
            intermediates[ r ] = ReadVfsText( "work/" + name + "/intermediate/props/sheet.gltf" );
        }
        ASSERT_TRUE( !intermediates[ 0 ].IsNULLOrEmpty() && intermediates[ 0 ] == intermediates[ 1 ] );
        ASSERT_TRUE( !intermediates[ 2 ].IsNULLOrEmpty() && intermediates[ 0 ] != intermediates[ 2 ] );
        ASSERT_FALSE( ReadVfsText( "work/sourcebaked/intermediate/embedded/props/sheet/surface0_comparison.json" ).IsNULLOrEmpty() );
        ASSERT_TRUE( ReadVfsText( "work/sourcekept/intermediate/embedded/props/sheet/surface0_comparison.json" ).IsNULLOrEmpty() );
        plugins.UnregisterPostProcessor( "SourceSpy" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
