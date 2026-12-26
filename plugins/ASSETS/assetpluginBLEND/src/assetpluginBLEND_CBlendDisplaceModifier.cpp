/*
 *  assetpluginBLEND: The Blender displace modifier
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTURESAMPLER_H
#include "assetpluginBLEND_CBlendTextureSampler.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTURESAMPLER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDTEXTURESAMPLER_H ? */

#include "assetpluginBLEND_CBlendDisplaceModifier.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

}

/** DisplaceModifierData.direction */
static const Int64 DisplaceNormal = 3;
static const Int64 DisplaceRgbToXyz = 4;
static const Int64 DisplaceCustomNormal = 5;

/** DisplaceModifierData.texmapping */
static const Int64 MapLocal = 0;
static const Int64 MapGlobal = 1;
static const Int64 MapObject = 2;
static const Int64 MapUv = 3;

/** DisplaceModifierData.flag: the vertex group is inverted */
static const Int64 DisplaceInvertGroup = 1 << 0;

/*-------------------------------------------------------------------------*/

bool
CBlendDisplaceModifier::Apply( const CBlendStructView& modifier, ASSETCONVERTER::CAssetMesh& mesh, CBlendModifierContext& context )
{GUCEF_TRACE;

    ASSETCONVERTER::CConversionReport& report = context.GetReport();
    const CORE::CString& name = context.GetName();
    CBlendMeshEditor::TFaceMaps& faces = context.GetFaces();
    CBlendModifierEnvironment* environment = context.GetEnvironment();

    const Int64 direction = modifier.GetInt( "direction" );
    if ( direction < 0 || direction > DisplaceRgbToXyz )
    {
        report.AddSkipped( SourceName, name, "the displace modifier displaces along the custom normals: not evaluated" );
        return false;
    }

    // the texture: an image is sampled, the other kinds are procedural and are named
    CBlendTextureSampler sampler;
    bool hasTexture = false;
    if ( 0 != modifier.GetPointer( "texture" ) )
    {
        const CBlendStructView texture = GUCEF_NULL == environment ? CBlendStructView() : environment->ResolveObject( modifier.Deref( "texture" ) );
        CORE::CString problem;
        if ( !texture.IsValid() )
        {
            report.AddSkipped( SourceName, name, "the displace modifier has a texture that cannot be read: not evaluated" );
            return false;
        }
        if ( !CBlendTextureSampler::IsImageTexture( texture ) )
        {
            report.AddSkipped( SourceName, name, "the displace modifier has a " + CBlendTextureSampler::GetTypeName( texture.GetInt( "type" ) ) + " texture, which is procedural and is not evaluated: not evaluated" );
            return false;
        }
        if ( !sampler.Load( *environment, texture, problem ) )
        {
            report.AddSkipped( SourceName, name, "the displace modifier has an image texture that cannot be sampled (" + problem + "): not evaluated" );
            return false;
        }
        if ( !sampler.GetNotes().IsNULLOrEmpty() )
            report.AddApproximation( SourceName, name, "the texture of the displace modifier has settings that are not applied: " + sampler.GetNotes() );
        hasTexture = true;
    }
    else
    if ( DisplaceRgbToXyz == direction )
    {
        report.AddSkipped( SourceName, name, "the displace modifier displaces by the colour of a texture and has none: not evaluated" );
        return false;
    }

    // the matrices of the texture mapping and of the global displacement
    MATH::TFloat32Matrix4D world, toTextureSpace, fromWorld;
    const Int64 mapping = modifier.GetInt( "texmapping" );
    const bool isGlobalDirection = 0 != modifier.GetInt( "space" );
    if ( ( hasTexture && ( MapGlobal == mapping || MapObject == mapping ) ) || isGlobalDirection )
    {
        if ( !context.GetObjectMatrix( world ) )
        {
            report.AddSkipped( SourceName, name, "the displace modifier needs the matrix of its object, which is not known: not evaluated" );
            return false;
        }
        fromWorld = world.InverseAffine();
        toTextureSpace = world;
        if ( MapObject == mapping && 0 != modifier.GetPointer( "map_object" ) )
        {
            MATH::TFloat32Matrix4D other;
            if ( !context.GetPointedMatrix( modifier.Deref( "map_object" ), other ) )
            {
                report.AddSkipped( SourceName, name, "the displace modifier maps its texture by an object whose matrix is not known: not evaluated" );
                return false;
            }
            toTextureSpace = other.InverseAffine() * world;
        }
        else
        if ( MapObject == mapping )
            toTextureSpace = MATH::TFloat32Matrix4D();
    }
    if ( hasTexture && MapUv == mapping )
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
            if ( mesh.subMeshes[ s ].GetVertexCount() > 0 && mesh.subMeshes[ s ].m_uvSets[ 0 ].size() != (size_t) mesh.subMeshes[ s ].GetVertexCount() * 2 )
            {
                report.AddSkipped( SourceName, name, "the displace modifier maps its texture by UV and the mesh has no UV set: not evaluated" );
                return false;
            }
    if ( hasTexture && MapUv == mapping && !modifier.GetString( "uvlayer_name" ).IsNULLOrEmpty() )
        report.AddApproximation( SourceName, name, "the displace modifier maps its texture by the UV layer " + modifier.GetString( "uvlayer_name" ) + ": the first UV set of the mesh is used" );

    // the vertex group
    const CORE::CString group = modifier.GetString( "defgrp_name" );
    const bool isGroupInverted = 0 != ( modifier.GetInt( "flag" ) & DisplaceInvertGroup );
    bool hasGroup = false;
    if ( !group.IsNULLOrEmpty() )
    {
        Float32 probe = 0.0f;
        for ( size_t s=0; s<mesh.subMeshes.size() && !hasGroup; ++s )
            hasGroup = mesh.subMeshes[ s ].GetVertexCount() > 0 && context.GetGroupWeight( (UInt32) s, 0, group, probe );
        if ( !hasGroup && !context.HasOrigins() )
        {
            report.AddSkipped( SourceName, name, "the displace modifier has a vertex group, which is not known after a modifier that changes the vertices: not evaluated" );
            return false;
        }
    }

    const Float32 midlevel = (Float32) modifier.GetFloat( "midlevel", 0.5 );
    const Float32 strength = (Float32) modifier.GetFloat( "strength", 1.0 );
    CBlendMeshEditor::FitFaceMaps( mesh, faces );
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh& sub = mesh.subMeshes[ s ];
        const UInt32 vertexCount = sub.GetVertexCount();
        CBlendMeshEditor::TFloatVector normals;
        if ( DisplaceNormal == direction )
            CBlendMeshEditor::ComputeSurfaceNormals( sub, normals );
        CBlendMeshEditor::TFloatVector moved( sub.m_positions );
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            Float32 delta = ( 1.0f - midlevel );
            Float32 rgb[ 3 ] = { 1.0f, 1.0f, 1.0f };
            if ( hasTexture )
            {
                Float32 coordinate[ 3 ] = { sub.m_positions[ (size_t) v * 3 ], sub.m_positions[ (size_t) v * 3 + 1 ], sub.m_positions[ (size_t) v * 3 + 2 ] };
                if ( MapUv == mapping )
                {
                    coordinate[ 0 ] = sub.m_uvSets[ 0 ][ (size_t) v * 2 ] * 2.0f - 1.0f;
                    coordinate[ 1 ] = sub.m_uvSets[ 0 ][ (size_t) v * 2 + 1 ] * 2.0f - 1.0f;
                    coordinate[ 2 ] = 0.0f;
                }
                else
                if ( MapLocal != mapping )
                {
                    const MATH::TFloat32Vector3D p( coordinate[ 0 ], coordinate[ 1 ], coordinate[ 2 ] );
                    for ( UInt32 c=0; c<3; ++c )
                        coordinate[ c ] = toTextureSpace( c, 0 ) * p.x + toTextureSpace( c, 1 ) * p.y + toTextureSpace( c, 2 ) * p.z + toTextureSpace( c, 3 );
                }
                sampler.Sample( coordinate[ 0 ], coordinate[ 1 ], rgb, delta );
                delta -= midlevel;
            }
            Float32 factor = 1.0f;
            if ( hasGroup )
            {
                Float32 weight = 0.0f;
                if ( context.GetGroupWeight( (UInt32) s, v, group, weight ) )
                    factor = isGroupInverted ? 1.0f - weight : weight;
            }
            delta *= factor;
            delta *= strength;
            delta = delta < -10000.0f ? -10000.0f : ( delta > 10000.0f ? 10000.0f : delta );

            Float32 move[ 3 ] = { 0.0f, 0.0f, 0.0f };
            if ( DisplaceNormal == direction )
                for ( UInt32 c=0; c<3; ++c )
                    move[ c ] = normals[ (size_t) v * 3 + c ] * delta;
            else
            if ( DisplaceRgbToXyz == direction )
            {
                for ( UInt32 c=0; c<3; ++c )
                    move[ c ] = ( rgb[ c ] - midlevel ) * strength * factor;
                if ( isGlobalDirection )
                {
                    const Float32 in[ 3 ] = { move[ 0 ], move[ 1 ], move[ 2 ] };
                    for ( UInt32 c=0; c<3; ++c )
                        move[ c ] = fromWorld( c, 0 ) * in[ 0 ] + fromWorld( c, 1 ) * in[ 1 ] + fromWorld( c, 2 ) * in[ 2 ];
                }
            }
            else
            if ( isGlobalDirection )
                for ( UInt32 c=0; c<3; ++c )
                    move[ c ] = fromWorld( c, (UInt32) direction ) * delta;
            else
                move[ direction ] = delta;
            for ( UInt32 c=0; c<3; ++c )
                moved[ (size_t) v * 3 + c ] += move[ c ];
        }
        sub.m_positions = moved;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
