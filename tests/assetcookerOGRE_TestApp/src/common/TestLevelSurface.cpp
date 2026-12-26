/*
 *  The surface that the test applications of the asset cookers measure the textures of reduced levels on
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestCookerScenes.h"
#include "TestLevelSurface.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CTestLevelSurface::QuadCount;
const UInt32 CTestLevelSurface::LevelCount;

/*-------------------------------------------------------------------------*/

CTestLevelSurface::CMeasure::CMeasure( void )
    : triangles( 0 )
    , mean( 0.0f )
    , most( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestLevelSurface::CTestLevelSurface( bool isRing, bool isInPieces )
    : m_isRing( isRing )
    , m_isInPieces( isInPieces )
    , m_quadOfCell( QuadCount * QuadCount, 0 )
{GUCEF_TRACE;

    for ( UInt32 q=0; q<QuadCount*QuadCount; ++q )
        m_quadOfCell[ GetCell( q ) ] = q;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestLevelSurface::GetCell( UInt32 quad )
{GUCEF_TRACE;

    return ( quad * 611 + 77 ) % ( QuadCount * QuadCount );
}

/*-------------------------------------------------------------------------*/

bool
CTestLevelSurface::IsMirrored( UInt32 quad )
{GUCEF_TRACE;

    return 0 == quad % 3;
}

/*-------------------------------------------------------------------------*/

UInt32
CTestLevelSurface::GetIndex( Float32 value )
{GUCEF_TRACE;

    const Float32 index = floorf( value * QuadCount );
    const UInt32 last = QuadCount - 1;
    return index <= 0.0f ? 0 : std::min( (UInt32) index, last );
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CTestLevelSurface::GetPlace( Float32 s, Float32 t ) const
{GUCEF_TRACE;

    if ( !m_isRing )
        return Ogre::Vector3( -1.0f + 2.0f * s, 0.25f * sinf( 5.0f * s ) * cosf( 4.0f * t ), -1.0f + 2.0f * t );
    const Float32 angle = 6.283185307f * s;
    const Float32 radius = 0.5f + 0.1f * sinf( 6.0f * t ) + 0.05f * cosf( 3.0f * angle );
    return Ogre::Vector3( radius * cosf( angle ), -1.0f + 2.0f * t, -radius * sinf( angle ) );
}

/*-------------------------------------------------------------------------*/

Float32
CTestLevelSurface::GetWeight( const Ogre::Vector3& place ) const
{GUCEF_TRACE;

    return 0.5f + 0.5f * ( m_isRing ? place.y : place.z );
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CTestLevelSurface::GetAlong( Float32 s, Float32 t ) const
{GUCEF_TRACE;

    return ( GetPlace( s + 0.002f, t ) - GetPlace( s - 0.002f, t ) ).normalisedCopy();
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CTestLevelSurface::GetNormal( Float32 s, Float32 t ) const
{GUCEF_TRACE;

    const Ogre::Vector3 across = GetPlace( s, t + 0.002f ) - GetPlace( s, t - 0.002f );
    return m_isRing ? GetAlong( s, t ).crossProduct( across ).normalisedCopy() : across.crossProduct( GetAlong( s, t ) ).normalisedCopy();
}

/*-------------------------------------------------------------------------*/

void
CTestLevelSurface::GetUv( UInt32 quad, Float32 s, Float32 t, Float32& u, Float32& v ) const
{GUCEF_TRACE;

    u = s;
    v = t;
    if ( !m_isInPieces )
        return;
    const UInt32 cell = GetCell( quad );
    Float32 x = s * QuadCount - (Float32) ( quad % QuadCount );
    const Float32 y = t * QuadCount - (Float32) ( quad / QuadCount );
    x = IsMirrored( quad ) ? 1.0f - x : x;
    u = ( (Float32) ( cell % QuadCount ) + 0.1f + 0.8f * x ) / QuadCount;
    v = ( (Float32) ( cell / QuadCount ) + 0.1f + 0.8f * y ) / QuadCount;
}

/*-------------------------------------------------------------------------*/

bool
CTestLevelSurface::GetShown( Float32 u, Float32 v, Float32& s, Float32& t ) const
{GUCEF_TRACE;

    s = u;
    t = v;
    if ( !m_isInPieces )
        return false;
    const UInt32 column = GetIndex( u ), row = GetIndex( v );
    const UInt32 quad = m_quadOfCell[ row * QuadCount + column ];
    const Float32 x = ( u * QuadCount - (Float32) column - 0.1f ) / 0.8f;
    const Float32 y = ( v * QuadCount - (Float32) row - 0.1f ) / 0.8f;
    s = ( (Float32) ( quad % QuadCount ) + ( IsMirrored( quad ) ? 1.0f - x : x ) ) / QuadCount;
    t = ( (Float32) ( quad / QuadCount ) + y ) / QuadCount;
    return IsMirrored( quad );
}

/*-------------------------------------------------------------------------*/

void
CTestLevelSurface::AddVertex( CAssetSubMesh& subMesh, UInt32 quad, Float32 s, Float32 t ) const
{GUCEF_TRACE;

    // both sides of the place where a ring closes are the same
    const Float32 around = m_isRing && s >= 1.0f ? 0.0f : s;
    const Ogre::Vector3 place = GetPlace( around, t ), normal = GetNormal( around, t );
    const bool isMirrored = m_isInPieces && IsMirrored( quad );
    Ogre::Vector3 tangent = GetAlong( around, t ) * ( isMirrored ? -1.0f : 1.0f );
    tangent = ( tangent - normal * normal.dotProduct( tangent ) ).normalisedCopy();
    Float32 u = 0.0f, v = 0.0f;
    GetUv( quad, s, t, u, v );
    for ( UInt32 i=0; i<3; ++i )
    {
        subMesh.positions.push_back( place[ i ] );
        subMesh.normals.push_back( normal[ i ] );
        subMesh.tangents.push_back( tangent[ i ] );
    }
    subMesh.tangents.push_back( isMirrored ? -1.0f : 1.0f );
    subMesh.uvSets[ 0 ].push_back( u );
    subMesh.uvSets[ 0 ].push_back( v );
    const Float32 weight = GetWeight( place );
    subMesh.influencesPerVertex = 2;
    subMesh.joints.push_back( 0 );
    subMesh.joints.push_back( 1 );
    subMesh.weights.push_back( 1.0f - weight );
    subMesh.weights.push_back( weight );
}

/*-------------------------------------------------------------------------*/

void
CTestLevelSurface::Make( CAssetSubMesh& subMesh ) const
{GUCEF_TRACE;

    for ( UInt32 q=0; q<QuadCount*QuadCount && m_isInPieces; ++q )
        for ( UInt32 c=0; c<4; ++c )
            AddVertex( subMesh, q, (Float32) ( q % QuadCount + ( c & 1 ) ) / QuadCount, (Float32) ( q / QuadCount + ( c >> 1 ) ) / QuadCount );
    for ( UInt32 i=0; i<(QuadCount+1)*(QuadCount+1) && !m_isInPieces; ++i )
        AddVertex( subMesh, 0, (Float32) ( i % ( QuadCount + 1 ) ) / QuadCount, (Float32) ( i / ( QuadCount + 1 ) ) / QuadCount );
    for ( UInt32 q=0; q<QuadCount*QuadCount; ++q )
    {
        const UInt32 first = m_isInPieces ? q * 4 : q + q / QuadCount;
        const UInt32 below = first + ( m_isInPieces ? 2 : QuadCount + 1 );
        const UInt32 sheet[ 6 ] = { first, below, first + 1, first + 1, below, below + 1 };
        const UInt32 ring[ 6 ] = { first, first + 1, below, first + 1, below + 1, below };
        subMesh.indices.insert( subMesh.indices.end(), m_isRing ? ring : sheet, ( m_isRing ? ring : sheet ) + 6 );
    }
}

/*-------------------------------------------------------------------------*/

void
CTestLevelSurface::MakeScene( bool isSkinned, const CORE::CString& normalTexturePath, CAssetScene& scene ) const
{GUCEF_TRACE;

    BuildManyBonesScene( scene, 2 );
    CAssetTexture normalTexture;
    normalTexture.name = "Bumps";
    normalTexture.sources.push_back( normalTexturePath );
    normalTexture.usage = TEXTUREUSAGE_NORMAL;
    scene.textures.push_back( normalTexture );
    CAssetMaterial material;
    material.name = "Bumpy";
    material.normalTexture = CAssetTextureReference( 0 );
    scene.materials.push_back( material );
    CAssetSubMesh subMesh;
    subMesh.materialIndex = 0;
    Make( subMesh );
    if ( !isSkinned )
    {
        subMesh.joints.clear();
        subMesh.weights.clear();
        subMesh.influencesPerVertex = 0;
        CAssetMorphTarget target;
        target.name = "Bend";
        for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
        {
            target.positionDeltas.push_back( 0.0f );
            target.positionDeltas.push_back( 1.0f + subMesh.positions[ (size_t) v * 3 ] );
            target.positionDeltas.push_back( 0.0f );
        }
        subMesh.morphTargets.push_back( target );
    }
    scene.meshes[ 0 ].subMeshes.assign( 1, subMesh );
}

/*-------------------------------------------------------------------------*/

void
CTestLevelSurface::AddLevelRules( CORE::CDataNode& rules )
{GUCEF_TRACE;

    CORE::CDataNode* const levels = rules.AddChild( "levels", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 l=0; l<LevelCount; ++l )
    {
        CORE::CDataNode* const level = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        level->SetAttribute( "screenRelativeHeight", 0 == l ? 0.5f : 0.2f );
        level->SetAttribute( "reduction", 0 == l ? 0.5f : 0.75f );
    }
}

/*-------------------------------------------------------------------------*/

CTestLevelSurface::CMeasure
CTestLevelSurface::Measure( const TUInt32Vector& indices, const TFloatVector& positions, const TFloatVector& uvs ) const
{GUCEF_TRACE;

    static const UInt32 Steps = 6;
    CMeasure measure;
    measure.triangles = (UInt32) indices.size() / 3;
    Float64 sum = 0.0;
    UInt32 count = 0;
    for ( size_t i=0; i+2<indices.size(); i+=3 )
        for ( UInt32 a=0; a<=Steps; ++a )
            for ( UInt32 b=0; a+b<=Steps; ++b )
            {
                const Float32 weights[ 3 ] = { (Float32) a / Steps, (Float32) b / Steps, (Float32) ( Steps - a - b ) / Steps };
                Ogre::Vector3 point( 0.0f, 0.0f, 0.0f );
                Float32 uv[ 2 ] = { 0.0f, 0.0f };
                for ( UInt32 c=0; c<3; ++c )
                {
                    const size_t v = indices[ i + c ];
                    point += Ogre::Vector3( positions[ v * 3 ], positions[ v * 3 + 1 ], positions[ v * 3 + 2 ] ) * weights[ c ];
                    uv[ 0 ] += uvs[ v * 2 ] * weights[ c ];
                    uv[ 1 ] += uvs[ v * 2 + 1 ] * weights[ c ];
                }
                Float32 s = 0.0f, t = 0.0f;
                GetShown( uv[ 0 ], uv[ 1 ], s, t );
                const Float32 distance = ( GetPlace( s, t ) - point ).length();
                sum += distance;
                ++count;
                measure.most = std::max( measure.most, distance );
            }
    measure.mean = count > 0 ? (Float32) ( sum / count ) : 0.0f;
    return measure;
}

/*-------------------------------------------------------------------------*/

bool
CTestLevelSurface::IsVertexOf( const Ogre::Vector3& place, const Ogre::Vector3& normal, const Float32* tangent, const Float32* uv, Float32 weight ) const
{GUCEF_TRACE;

    // a place of the full detail; its coordinates along the surface follow from the second one and a search
    Float32 s = 0.0f, nearest = 1.0e9f;
    const Float32 t = GetWeight( place );
    for ( UInt32 q=0; q<=QuadCount; ++q )
    {
        const Float32 distance = ( GetPlace( (Float32) q / QuadCount, t ) - place ).squaredLength();
        if ( distance < nearest )
        {
            nearest = distance;
            s = (Float32) q / QuadCount;
        }
    }
    Float32 shownS = 0.0f, shownT = 0.0f;
    const bool isMirrored = GetShown( uv[ 0 ], uv[ 1 ], shownS, shownT );
    const Ogre::Vector3 direction( tangent[ 0 ], tangent[ 1 ], tangent[ 2 ] );
    const Ogre::Vector3 along = GetAlong( s, t ) * ( isMirrored ? -1.0f : 1.0f );
    if ( nearest <= 1.0e-6f && normal.dotProduct( GetNormal( s, t ) ) >= 0.999f && fabsf( direction.length() - 1.0f ) <= 1.0e-3f && fabsf( normal.dotProduct( direction ) ) <= 1.0e-3f &&
         direction.dotProduct( along ) >= 0.95f && tangent[ 3 ] == ( isMirrored ? -1.0f : 1.0f ) && fabsf( weight - t ) <= 1.0e-4f )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Level textures: a vertex does not fit the surface: distance " << sqrtf( nearest ) << ", normal " << normal.dotProduct( GetNormal( s, t ) ) << ", tangent " <<
                     direction.dotProduct( along ) << " and " << normal.dotProduct( direction ) << ", side " << tangent[ 3 ] << ", weight " << weight << " for " << t );
    return false;
}

/*-------------------------------------------------------------------------*/
