/*
 *  assetpluginUNREAL: The meshes of the engine that a particle mesh renderer names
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <cmath>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H
#include "assetpluginUNREAL_CUnrealEngineMeshes.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const Float32 PI = 3.14159265358979f;

/** The geometry of a mesh being built: one section */
class CBuilder
{
    public:

    CUnrealStaticMesh::SSection section;
    bool inward;

    explicit CBuilder( bool flipped ) : inward( flipped ) {}

    UInt32 AddVertex( Float32 x, Float32 y, Float32 z, Float32 nx, Float32 ny, Float32 nz, Float32 u, Float32 v )
    {
        const Float32 sign = inward ? -1.0f : 1.0f;
        section.positions.push_back( x ); section.positions.push_back( y ); section.positions.push_back( z );
        section.normals.push_back( sign * nx ); section.normals.push_back( sign * ny ); section.normals.push_back( sign * nz );
        section.uvSets[ 0 ].push_back( u ); section.uvSets[ 0 ].push_back( v );
        return (UInt32) ( section.positions.size() / 3 ) - 1;
    }

    /** A triangle, in the order of which the numeric cross product points along the normals of its vertices */
    void AddTriangle( UInt32 a, UInt32 b, UInt32 c )
    {
        const Float32* p = &section.positions[ 0 ];
        const Float32* n = &section.normals[ 0 ];
        const Float32 e1[ 3 ] = { p[ 3 * b ] - p[ 3 * a ], p[ 3 * b + 1 ] - p[ 3 * a + 1 ], p[ 3 * b + 2 ] - p[ 3 * a + 2 ] };
        const Float32 e2[ 3 ] = { p[ 3 * c ] - p[ 3 * a ], p[ 3 * c + 1 ] - p[ 3 * a + 1 ], p[ 3 * c + 2 ] - p[ 3 * a + 2 ] };
        const Float32 cross[ 3 ] = { e1[ 1 ] * e2[ 2 ] - e1[ 2 ] * e2[ 1 ], e1[ 2 ] * e2[ 0 ] - e1[ 0 ] * e2[ 2 ], e1[ 0 ] * e2[ 1 ] - e1[ 1 ] * e2[ 0 ] };
        const Float32 dot = cross[ 0 ] * ( n[ 3 * a ] + n[ 3 * b ] + n[ 3 * c ] ) + cross[ 1 ] * ( n[ 3 * a + 1 ] + n[ 3 * b + 1 ] + n[ 3 * c + 1 ] ) +
                            cross[ 2 ] * ( n[ 3 * a + 2 ] + n[ 3 * b + 2 ] + n[ 3 * c + 2 ] );
        section.indices.push_back( a );
        section.indices.push_back( dot >= 0.0f ? b : c );
        section.indices.push_back( dot >= 0.0f ? c : b );
    }

    void AddQuad( UInt32 a, UInt32 b, UInt32 c, UInt32 d )
    {
        AddTriangle( a, b, c );
        AddTriangle( a, c, d );
    }
};

/*-------------------------------------------------------------------------*/

/** A box with its centre in the origin: the faces have their own vertices */
void
BuildBox( CBuilder& b, Float32 hx, Float32 hy, Float32 hz )
{GUCEF_TRACE;

    static const Float32 axes[ 6 ][ 3 ] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };
    const Float32 half[ 3 ] = { hx, hy, hz };
    for ( UInt32 f=0; f<6; ++f )
    {
        const UInt32 axis = f / 2;
        const UInt32 u = ( axis + 1 ) % 3, v = ( axis + 2 ) % 3;
        UInt32 corner[ 4 ];
        static const Float32 uv[ 4 ][ 2 ] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
        for ( UInt32 k=0; k<4; ++k )
        {
            Float32 p[ 3 ];
            p[ axis ] = axes[ f ][ axis ] * half[ axis ];
            p[ u ] = ( uv[ k ][ 0 ] * 2.0f - 1.0f ) * half[ u ];
            p[ v ] = ( uv[ k ][ 1 ] * 2.0f - 1.0f ) * half[ v ];
            corner[ k ] = b.AddVertex( p[ 0 ], p[ 1 ], p[ 2 ], axes[ f ][ 0 ], axes[ f ][ 1 ], axes[ f ][ 2 ], uv[ k ][ 0 ], uv[ k ][ 1 ] );
        }
        b.AddQuad( corner[ 0 ], corner[ 1 ], corner[ 2 ], corner[ 3 ] );
    }
}

/*-------------------------------------------------------------------------*/

void
BuildSphere( CBuilder& b, Float32 radius )
{GUCEF_TRACE;

    const UInt32 rings = 12, segments = 24;
    for ( UInt32 r=0; r<=rings; ++r )
    {
        const Float32 phi = PI * (Float32) r / (Float32) rings;
        for ( UInt32 s=0; s<=segments; ++s )
        {
            const Float32 theta = 2.0f * PI * (Float32) s / (Float32) segments;
            const Float32 nx = std::sin( phi ) * std::cos( theta ), ny = std::sin( phi ) * std::sin( theta ), nz = std::cos( phi );
            b.AddVertex( radius * nx, radius * ny, radius * nz, nx, ny, nz, (Float32) s / (Float32) segments, (Float32) r / (Float32) rings );
        }
    }
    for ( UInt32 r=0; r<rings; ++r )
        for ( UInt32 s=0; s<segments; ++s )
        {
            const UInt32 a = r * ( segments + 1 ) + s, d = a + segments + 1;
            if ( r > 0 )
                b.AddTriangle( a, a + 1, d );
            if ( r + 1 < rings )
                b.AddTriangle( a + 1, d + 1, d );
        }
}

/*-------------------------------------------------------------------------*/

/** A cylinder along Z with the centre of its height in the origin; a cone when 'topRadius' is 0 */
void
BuildCylinder( CBuilder& b, Float32 radius, Float32 topRadius, Float32 height )
{GUCEF_TRACE;

    const UInt32 segments = 24;
    const Float32 h = height * 0.5f;
    const Float32 slope = ( radius - topRadius ) / height;
    const Float32 length = std::sqrt( 1.0f + slope * slope );
    for ( UInt32 s=0; s<=segments; ++s )
    {
        const Float32 theta = 2.0f * PI * (Float32) s / (Float32) segments;
        const Float32 c = std::cos( theta ), n = std::sin( theta );
        const Float32 u = (Float32) s / (Float32) segments;
        b.AddVertex( radius * c, radius * n, -h, c / length, n / length, slope / length, u, 0.0f );
        b.AddVertex( topRadius * c, topRadius * n, h, c / length, n / length, slope / length, u, 1.0f );
    }
    for ( UInt32 s=0; s<segments; ++s )
    {
        const UInt32 a = 2 * s;
        b.AddTriangle( a, a + 2, a + 1 );
        if ( topRadius > 0.0f )
            b.AddTriangle( a + 1, a + 2, a + 3 );
    }
    for ( UInt32 cap=0; cap<2; ++cap )
    {
        const Float32 r = 0 == cap ? radius : topRadius;
        if ( r <= 0.0f )
            continue;
        const Float32 z = 0 == cap ? -h : h, nz = 0 == cap ? -1.0f : 1.0f;
        const UInt32 centre = b.AddVertex( 0.0f, 0.0f, z, 0.0f, 0.0f, nz, 0.5f, 0.5f );
        UInt32 first = 0;
        for ( UInt32 s=0; s<=segments; ++s )
        {
            const Float32 theta = 2.0f * PI * (Float32) s / (Float32) segments;
            const UInt32 v = b.AddVertex( r * std::cos( theta ), r * std::sin( theta ), z, 0.0f, 0.0f, nz, 0.5f + 0.5f * std::cos( theta ), 0.5f + 0.5f * std::sin( theta ) );
            if ( s > 0 )
                b.AddTriangle( centre, first, v );
            first = v;
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The last element of an object path, without the object name after the dot */
CORE::CString
AssetNameOf( const CORE::CString& objectPath )
{GUCEF_TRACE;

    CORE::CString path = objectPath;
    const Int32 dot = path.HasChar( '.' );
    if ( dot >= 0 )
        path = path.SubstrFromRange( 0, (UInt32) dot );
    const Int32 slash = path.HasChar( '/', false );
    return slash >= 0 ? path.SubstrFromRange( (UInt32) slash + 1, path.Length() ) : path;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CUnrealEngineMeshes::GetSpriteQuadPath( void )
{GUCEF_TRACE;

    return "gucef://SpriteQuad";
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEngineMeshes::IsEngineMesh( const CORE::CString& objectPath )
{GUCEF_TRACE;

    return 0 == objectPath.HasSubstr( "/Engine/" ) || GetSpriteQuadPath() == objectPath;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealEngineMeshes::Make( const CORE::CString& objectPath, CUnrealStaticMesh& mesh, CORE::CString& note, CORE::CString& refusal )
{GUCEF_TRACE;

    // the quad of the sprites that are aligned to a mesh orientation: a quad of 1 cm in the YZ plane facing +X, U along +Y, V down along Z
    if ( GetSpriteQuadPath() == objectPath )
    {
        CBuilder quad( false );
        const UInt32 a = quad.AddVertex( 0.0f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f );
        const UInt32 b = quad.AddVertex( 0.0f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f );
        const UInt32 c = quad.AddVertex( 0.0f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f );
        const UInt32 d = quad.AddVertex( 0.0f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f );
        quad.AddQuad( a, b, c, d );
        mesh = CUnrealStaticMesh();
        mesh.name = "SpriteQuad";
        CUnrealStaticMesh::SLod lod;
        lod.uvSetCount = 1;
        lod.sourceUvSetCount = 1;
        lod.vertexCount = 4;
        lod.triangleCount = 2;
        lod.windingAgreement = 1.0f;
        quad.section.slot = 0;
        lod.sections.push_back( quad.section );
        mesh.lods.push_back( lod );
        CUnrealSkeletalMesh::SMaterialSlot slot;
        slot.slotName = "SpriteQuad";
        slot.uvDensities[ 0 ] = slot.uvDensities[ 1 ] = slot.uvDensities[ 2 ] = slot.uvDensities[ 3 ] = 1.0f;
        mesh.materialSlots.push_back( slot );
        note.Clear();
        return true;
    }

    const CORE::CString name = AssetNameOf( objectPath );
    const bool flippedCube = name.Equals( "s_cube_1cm_flippednormals", false ) && objectPath.HasSubstr( "/Engine/EngineMeshes/" ) == 0;
    const bool basic = 0 == objectPath.HasSubstr( "/Engine/BasicShapes/" );
    CBuilder builder( flippedCube );
    CORE::CString what;
    if ( flippedCube )
    {
        BuildBox( builder, 0.5f, 0.5f, 0.5f );
        what = "a cube of 1 cm with the normals turned inward";
    }
    else
    if ( basic && name.Equals( "Cube", false ) )
    {
        BuildBox( builder, 50.0f, 50.0f, 50.0f );
        what = "a cube of 100 cm";
    }
    else
    if ( basic && name.Equals( "Sphere", false ) )
    {
        BuildSphere( builder, 50.0f );
        what = "a sphere of 100 cm across";
    }
    else
    if ( basic && name.Equals( "Cylinder", false ) )
    {
        BuildCylinder( builder, 50.0f, 50.0f, 100.0f );
        what = "a cylinder of 100 cm across and 100 cm high along Z";
    }
    else
    if ( basic && name.Equals( "Cone", false ) )
    {
        BuildCylinder( builder, 50.0f, 0.0f, 100.0f );
        what = "a cone of 100 cm across and 100 cm high along Z";
    }
    else
    if ( basic && name.Equals( "Plane", false ) )
    {
        const UInt32 a = builder.AddVertex( -50.0f, -50.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f );
        const UInt32 b = builder.AddVertex( 50.0f, -50.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f );
        const UInt32 c = builder.AddVertex( 50.0f, 50.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f );
        const UInt32 d = builder.AddVertex( -50.0f, 50.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f );
        builder.AddQuad( a, b, c, d );
        what = "a plane of 100 cm by 100 cm in XY";
    }
    else
    {
        refusal = "the engine mesh " + objectPath + " has no counterpart: its dimensions are in the engine content, which the pack does not hold and the public documentation does not state";
        return false;
    }
    mesh = CUnrealStaticMesh();
    mesh.name = name;
    CUnrealStaticMesh::SLod lod;
    lod.uvSetCount = 1;
    lod.sourceUvSetCount = 1;
    lod.vertexCount = (UInt32) ( builder.section.positions.size() / 3 );
    lod.triangleCount = (UInt32) ( builder.section.indices.size() / 3 );
    lod.windingAgreement = 1.0f;
    builder.section.slot = 0;
    lod.sections.push_back( builder.section );
    mesh.lods.push_back( lod );
    CUnrealSkeletalMesh::SMaterialSlot slot;
    slot.slotName = name;
    slot.uvDensities[ 0 ] = slot.uvDensities[ 1 ] = slot.uvDensities[ 2 ] = slot.uvDensities[ 3 ] = 1.0f;
    mesh.materialSlots.push_back( slot );
    note = "the engine mesh " + objectPath + " is not in the pack: " + what + " is made in its place";
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
