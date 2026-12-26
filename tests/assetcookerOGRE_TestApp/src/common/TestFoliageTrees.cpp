/*
 *  assetcooker TestApps: the trees of cards of the tests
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

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#include "TestFoliageTrees.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::TFloat32Vector3D TVec;

static const Float32 Pi = 3.14159265f;

}

/*-------------------------------------------------------------------------*/

void
AddTestQuad( CAssetSubMesh& subMesh, const TVec& centre, const TVec& x, const TVec& y, const TVec& normal )
{GUCEF_TRACE;

    const UInt32 first = subMesh.GetVertexCount();
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 s = 0 == ( c & 1 ) ? -1.0f : 1.0f, t = 0 == ( c & 2 ) ? -1.0f : 1.0f;
        const TVec p = centre + x * s + y * t;
        const Float32 position[ 3 ] = { p.x, p.y, p.z }, n[ 3 ] = { normal.x, normal.y, normal.z };
        subMesh.m_positions.insert( subMesh.m_positions.end(), position, position + 3 );
        subMesh.m_normals.insert( subMesh.m_normals.end(), n, n + 3 );
        subMesh.m_uvSets[ 0 ].push_back( 0.5f + 0.5f * s );
        subMesh.m_uvSets[ 0 ].push_back( 0.5f - 0.5f * t );
    }
    const UInt32 corners[ 6 ] = { first, first+1, first+2, first+2, first+1, first+3 };
    subMesh.m_indices.insert( subMesh.m_indices.end(), corners, corners + 6 );
}


/*-------------------------------------------------------------------------*/

bool
SaveTestLeaves( const CORE::CString& path )
{GUCEF_TRACE;

    static const UInt32 side = 128;
    GUCEF::vector< UInt8 > pixels( side * side * 4, 0 );
    for ( UInt32 leaf=0; leaf<14; ++leaf )
    {
        const Float32 turn = 2.399963f * (Float32) leaf, away = 0.42f * sqrtf( ( (Float32) leaf + 0.5f ) / 14.0f );
        const Float32 cx = 0.5f + away * cosf( turn ), cy = 0.5f + away * sinf( turn );
        for ( UInt32 y=0; y<side; ++y )
            for ( UInt32 x=0; x<side; ++x )
            {
                const Float32 dx = ( (Float32) x + 0.5f ) / side - cx, dy = ( (Float32) y + 0.5f ) / side - cy;
                const Float32 a = ( dx * cosf( turn ) + dy * sinf( turn ) ) / 0.12f, b = ( dy * cosf( turn ) - dx * sinf( turn ) ) / 0.05f;
                if ( a*a + b*b > 1.0f )
                    continue;
                UInt8* const p = &pixels[ ( y * side + x ) * 4 ];
                p[ 0 ] = (UInt8) ( 60 + 4 * leaf );
                p[ 1 ] = (UInt8) ( 110 + 3 * leaf );
                p[ 2 ] = 40;
                p[ 3 ] = 255;
            }
    }
    return CTextureBaker::SavePng( path, IMAGE::CPixelMap( &pixels[ 0 ], side, side, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
}

/*-------------------------------------------------------------------------*/

void
MakeTestTree( CAssetScene& scene, const CORE::CString& leaves, UInt32 cards, bool isConifer )
{GUCEF_TRACE;

    CAssetTexture picture;
    picture.m_name = "leaves";
    picture.m_sources.push_back( leaves );
    picture.m_usage = TEXTUREUSAGE_COLOUR;
    scene.m_textures.push_back( picture );
    CAssetMaterial bark, leaf;
    bark.m_name = "bark";
    bark.m_baseColorFactor[ 0 ] = 0.2f;
    bark.m_baseColorFactor[ 1 ] = 0.13f;
    bark.m_baseColorFactor[ 2 ] = 0.08f;
    bark.m_metallicFactor = 0.0f;
    leaf.m_name = "leaf";
    leaf.m_baseColorTexture = CAssetTextureReference( 0, 0 );
    leaf.m_metallicFactor = 0.0f;
    leaf.m_roughnessFactor = 0.7f;
    leaf.m_alphaMode = ALPHAMODE_MASK;
    leaf.m_alphaCutoff = 0.5f;
    leaf.m_doubleSided = true;
    scene.m_materials.push_back( bark );
    scene.m_materials.push_back( leaf );

    CAssetMesh tree;
    tree.name = isConifer ? "conifer" : "broadleaf";
    tree.subMeshes.resize( 2 );
    CAssetSubMesh& trunk = tree.subMeshes[ 0 ];
    trunk.m_materialIndex = 0;
    for ( UInt32 r=0; r<=10; ++r )
        for ( UInt32 c=0; c<=16; ++c )
        {
            const Float32 turn = 2.0f * Pi * (Float32) c / 16.0f, up = (Float32) r / 10.0f, thick = 0.22f - 0.17f * up;
            const Float32 position[ 3 ] = { thick * cosf( turn ), 6.0f * up, thick * sinf( turn ) }, normal[ 3 ] = { cosf( turn ), 0.0f, sinf( turn ) };
            trunk.m_positions.insert( trunk.m_positions.end(), position, position + 3 );
            trunk.m_normals.insert( trunk.m_normals.end(), normal, normal + 3 );
            trunk.m_uvSets[ 0 ].push_back( (Float32) c / 16.0f );
            trunk.m_uvSets[ 0 ].push_back( up );
            if ( r < 10 && c < 16 )
            {
                const UInt32 a = r * 17 + c, corners[ 6 ] = { a, a+17, a+1, a+1, a+17, a+18 };
                trunk.m_indices.insert( trunk.m_indices.end(), corners, corners + 6 );
            }
        }
    CAssetSubMesh& crown = tree.subMeshes[ 1 ];
    crown.m_materialIndex = 1;
    UInt32 seed = 777;
    for ( UInt32 card=0; card<cards; ++card )
    {
        Float32 mixed[ 4 ];
        for ( UInt32 m=0; m<4; ++m )
        {
            seed = seed * 1664525u + 1013904223u;
            mixed[ m ] = (Float32) ( ( seed >> 8 ) & 0xFFFF ) / 65535.0f;
        }
        const Float32 turn = 2.399963f * (Float32) card;
        const TVec out( cosf( turn ), 0.0f, sinf( turn ) );
        if ( isConifer )
        {
            const Float32 up = ( (Float32) ( card / 12 ) + 0.5f ) / (Float32) ( cards / 12 + 1 ), reach = 2.0f * ( 1.0f - up ) + 0.2f;
            const TVec x = ( out * 0.85f + TVec( 0.0f, -0.5f, 0.0f ) ).Normalized(), y = TVec( 0.0f, 1.0f, 0.0f ).Cross( x ).Normalized();
            AddTestQuad( crown, TVec( 0.0f, 1.0f + 6.0f * up, 0.0f ) + out * ( reach * ( 0.35f + 0.5f * mixed[ 0 ] ) ), y * 0.4f, x * 0.55f, x.Cross( y ).y > 0.0f ? x.Cross( y ) : y.Cross( x ) );
        }
        else
        {
            const Float32 z = 1.0f - 2.0f * ( (Float32) card + 0.5f ) / (Float32) cards, ring = sqrtf( 1.0f - z * z );
            const TVec from( ring * out.x, z, ring * out.z );
            const TVec facing = ( from + TVec( 2.4f * mixed[ 0 ] - 1.2f, 2.4f * mixed[ 1 ] - 1.2f, 2.4f * mixed[ 2 ] - 1.2f ) ).Normalized();
            const TVec x = ( fabsf( facing.y ) < 0.9f ? TVec( 0.0f, 1.0f, 0.0f ) : TVec( 1.0f, 0.0f, 0.0f ) ).Cross( facing ).Normalized();
            AddTestQuad( crown, TVec( 0.0f, 4.6f, 0.0f ) + from * ( 2.1f * powf( 0.2f + 0.8f * mixed[ 3 ], 1.0f / 3.0f ) ), x * 0.45f, facing.Cross( x ) * 0.45f, from );
        }
    }
    scene.m_meshes.push_back( tree );
    CAssetNode node;
    node.name = "Tree";
    node.mesh = 0;
    scene.m_nodes.push_back( node );
    scene.m_rootNodes.push_back( 0 );
}

/*-------------------------------------------------------------------------*/
