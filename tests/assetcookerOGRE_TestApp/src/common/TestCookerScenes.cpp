/*
 *  The synthetic scenes that the test applications of the asset cookers share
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

#include "TestCookerScenes.h"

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

void
Append( GUCEF::vector< Float32 >& values, Float32 a, Float32 b, Float32 c )
{
    values.push_back( a ); values.push_back( b ); values.push_back( c );
}

void
Append( GUCEF::vector< Float32 >& values, Float32 a, Float32 b, Float32 c, Float32 d )
{
    values.push_back( a ); values.push_back( b ); values.push_back( c ); values.push_back( d );
}

void
SetPosition( CAssetNode& node, Float32 x, Float32 y, Float32 z )
{
    node.transform.position = MATH::TFloat32Transform3D::TPositionVector( x, y, z );
}

MATH::TFloat32Matrix4D
Translation( Float32 x, Float32 y, Float32 z )
{
    MATH::TFloat32Matrix4D matrix;
    matrix.SetTranslation( MATH::TFloat32Matrix4D::TVector3( x, y, z ) );
    return matrix;
}

/** A quad in the XY plane facing +Z: four vertices, normals, 'uvSets' UV sets, two triangles */
void
FillQuad( CAssetSubMesh& subMesh, Float32 size, UInt32 uvSets = 1 )
{
    const Float32 corners[ 4 ][ 2 ] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
    for ( UInt32 v=0; v<4; ++v )
    {
        Append( subMesh.positions, corners[ v ][ 0 ] * size, corners[ v ][ 1 ] * size, 0.0f );
        Append( subMesh.normals, 0.0f, 0.0f, 1.0f );
        for ( UInt32 u=0; u<uvSets; ++u )
        {
            subMesh.uvSets[ u ].push_back( corners[ v ][ 0 ] * 0.5f + 0.5f );
            subMesh.uvSets[ u ].push_back( 0.5f - corners[ v ][ 1 ] * 0.5f );
        }
    }
    const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    subMesh.indices.assign( indices, indices + 6 );
}

/** A grid of n x n quads over [-1, 1] in XZ, facing +Y, with a gentle bump so a reduction has something to keep */
void
FillGrid( CAssetSubMesh& subMesh, UInt32 n )
{
    for ( UInt32 z=0; z<=n; ++z )
    {
        for ( UInt32 x=0; x<=n; ++x )
        {
            const Float32 fx = -1.0f + 2.0f * (Float32) x / (Float32) n;
            const Float32 fz = -1.0f + 2.0f * (Float32) z / (Float32) n;
            Append( subMesh.positions, fx, 0.05f * ( fx * fx - fz * fz ), fz );
            Append( subMesh.normals, 0.0f, 1.0f, 0.0f );
            subMesh.uvSets[ 0 ].push_back( (Float32) x / (Float32) n );
            subMesh.uvSets[ 0 ].push_back( (Float32) z / (Float32) n );
        }
    }
    for ( UInt32 z=0; z<n; ++z )
    {
        for ( UInt32 x=0; x<n; ++x )
        {
            const UInt32 a = z * ( n + 1 ) + x;
            const UInt32 b = a + 1;
            const UInt32 c = a + n + 1;
            const UInt32 d = c + 1;
            subMesh.indices.push_back( a ); subMesh.indices.push_back( c ); subMesh.indices.push_back( b );
            subMesh.indices.push_back( b ); subMesh.indices.push_back( c ); subMesh.indices.push_back( d );
        }
    }
}

UInt32
AddTexture( CAssetScene& scene, const CORE::CString& path, TTextureUsage usage )
{
    CAssetTexture texture;
    texture.name = CVfsPaths::NameOf( path );
    texture.sources.push_back( path );
    texture.usage = usage;
    scene.textures.push_back( texture );
    return (UInt32) scene.textures.size() - 1;
}


/** A square of 'size' metres in the plane z = 0 with two sets of coordinates, as a mesh and a node of its own */
UInt32
AddSquare( CAssetScene& scene, const char* name, Int32 material, Float32 size, Float32 x, Float32 y, Float32 z )
{GUCEF_TRACE;

    CAssetMesh mesh;
    mesh.name = name;
    CAssetSubMesh subMesh;
    const Float32 corners[ 4 ][ 2 ] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
    for ( UInt32 v=0; v<4; ++v )
    {
        subMesh.positions.push_back( ( corners[ v ][ 0 ] - 0.5f ) * size );
        subMesh.positions.push_back( ( corners[ v ][ 1 ] - 0.5f ) * size );
        subMesh.positions.push_back( 0.0f );
        subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 1.0f );
        for ( UInt32 s=0; s<2; ++s )
        {
            subMesh.uvSets[ s ].push_back( corners[ v ][ 0 ] );
            subMesh.uvSets[ s ].push_back( corners[ v ][ 1 ] );
        }
    }
    const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    subMesh.indices.assign( indices, indices + 6 );
    subMesh.materialIndex = material;
    mesh.subMeshes.push_back( subMesh );
    scene.meshes.push_back( mesh );
    const UInt32 node = scene.AddNode( name );
    scene.nodes[ node ].mesh = (Int32) scene.meshes.size() - 1;
    scene.nodes[ node ].transform.position = MATH::TFloat32Vector3D( x, y, z );
    return node;
}

/*-------------------------------------------------------------------------*/

Int32
AddMaterial( CAssetScene& scene, const char* name, Float32 r, Float32 g, Float32 b )
{GUCEF_TRACE;

    CAssetMaterial material;
    material.name = name;
    material.metallicFactor = 0.0f;
    material.roughnessFactor = 0.8f;
    material.baseColorFactor[ 0 ] = r; material.baseColorFactor[ 1 ] = g; material.baseColorFactor[ 2 ] = b;
    scene.materials.push_back( material );
    return (Int32) scene.materials.size() - 1;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      BUILDING                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

void
BuildManyBonesScene( CAssetScene& scene, UInt32 boneCount )
{GUCEF_TRACE;

    const UInt32 root = scene.AddNode( "Root" );
    CAssetSkin skeleton;
    skeleton.name = "Chain";
    Int32 parent = (Int32) root;
    for ( UInt32 j=0; j<boneCount; ++j )
    {
        const UInt32 joint = scene.AddNode( "J" + CORE::UInt32ToString( j ), parent );
        SetPosition( scene.nodes[ joint ], 0.1f, 0.0f, 0.0f );
        skeleton.joints.push_back( joint );
        skeleton.inverseBindMatrices.push_back( Translation( -0.1f * (Float32) ( j + 1 ), 0.0f, 0.0f ) );
        parent = (Int32) joint;
    }
    skeleton.skeletonRoot = skeleton.joints.empty() ? -1 : (Int32) skeleton.joints[ 0 ];
    scene.skins.push_back( skeleton );

    CAssetMesh ribbon;
    ribbon.name = "RibbonMesh";
    CAssetSubMesh subMesh;
    subMesh.materialIndex = -1;
    subMesh.influencesPerVertex = 4;
    const Float32 corners[ 4 ][ 2 ] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
    const Float32 influenceWeights[ 4 ] = { 0.4f, 0.3f, 0.2f, 0.1f };
    for ( UInt32 j=0; j<boneCount; ++j )
    {
        const UInt32 first = (UInt32) subMesh.positions.size() / 3;
        for ( UInt32 c=0; c<4; ++c )
        {
            Append( subMesh.positions, 0.1f * (Float32) j + 0.04f * corners[ c ][ 0 ], 0.04f * corners[ c ][ 1 ], 0.0f );
            Append( subMesh.normals, 0.0f, 0.0f, 1.0f );
            subMesh.uvSets[ 0 ].push_back( corners[ c ][ 0 ] * 0.5f + 0.5f );
            subMesh.uvSets[ 0 ].push_back( 0.5f - corners[ c ][ 1 ] * 0.5f );
            for ( UInt32 i=0; i<4; ++i )
            {
                subMesh.joints.push_back( ( j + i ) % boneCount );
                subMesh.weights.push_back( influenceWeights[ i ] );
            }
        }
        const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
        for ( UInt32 i=0; i<6; ++i )
            subMesh.indices.push_back( first + indices[ i ] );
    }
    ribbon.subMeshes.push_back( subMesh );
    scene.meshes.push_back( ribbon );
    const UInt32 body = scene.AddNode( "Body", (Int32) root );
    scene.nodes[ body ].mesh = 0;
    scene.nodes[ body ].skin = 0;
}

/*-------------------------------------------------------------------------*/

void
BuildCharacterScene( CAssetScene& scene, const CORE::CString& textureFolder )
{GUCEF_TRACE;

    const UInt32 skinTexture = AddTexture( scene, textureFolder + "/skin.png", TEXTUREUSAGE_COLOUR );
    const UInt32 normalTexture = AddTexture( scene, textureFolder + "/normal.png", TEXTUREUSAGE_NORMAL );
    CAssetMaterial skin;
    skin.name = "Skin";
    skin.baseColorTexture = CAssetTextureReference( (Int32) skinTexture );
    scene.materials.push_back( skin );
    CAssetMaterial armour;
    armour.name = "Armour";
    armour.normalTexture = CAssetTextureReference( (Int32) normalTexture );
    scene.materials.push_back( armour );

    // 0 Root, 1 Hip, 2 Spine, 3 Head, 4 ArmL, 5 ArmR, 6 Tail, 7 Body, 8 Prop
    const UInt32 root = scene.AddNode( "Root" );
    const UInt32 hip = scene.AddNode( "Hip", (Int32) root );
    SetPosition( scene.nodes[ hip ], 0.0f, 1.0f, 0.0f );
    const UInt32 spine = scene.AddNode( "Spine", (Int32) hip );
    SetPosition( scene.nodes[ spine ], 0.0f, 0.5f, 0.0f );
    const UInt32 head = scene.AddNode( "Head", (Int32) spine );
    SetPosition( scene.nodes[ head ], 0.0f, 0.5f, 0.0f );
    const UInt32 armL = scene.AddNode( "ArmL", (Int32) spine );
    SetPosition( scene.nodes[ armL ], 0.5f, 0.0f, 0.0f );
    const UInt32 armR = scene.AddNode( "ArmR", (Int32) spine );
    SetPosition( scene.nodes[ armR ], -0.5f, 0.0f, 0.0f );
    const UInt32 tail = scene.AddNode( "Tail", (Int32) hip );
    SetPosition( scene.nodes[ tail ], 0.0f, 0.0f, -0.3f );
    const UInt32 body = scene.AddNode( "Body", (Int32) root );
    const UInt32 prop = scene.AddNode( "Prop", (Int32) root );
    SetPosition( scene.nodes[ prop ], 2.0f, 0.0f, 0.0f );

    CAssetSkin skeleton;
    skeleton.name = "Rig";
    const UInt32 joints[ 6 ] = { hip, spine, head, armL, armR, tail };
    const Float32 rest[ 6 ][ 3 ] = { { 0.0f, 1.0f, 0.0f }, { 0.0f, 1.5f, 0.0f }, { 0.0f, 2.0f, 0.0f }, { 0.5f, 1.5f, 0.0f }, { -0.5f, 1.5f, 0.0f }, { 0.0f, 1.0f, -0.3f } };
    for ( UInt32 j=0; j<6; ++j )
    {
        skeleton.joints.push_back( joints[ j ] );
        skeleton.inverseBindMatrices.push_back( Translation( -rest[ j ][ 0 ], -rest[ j ][ 1 ], -rest[ j ][ 2 ] ) );
    }
    skeleton.skeletonRoot = (Int32) hip;
    scene.skins.push_back( skeleton );

    // the body: two quads of Skin (six entries of influences per vertex, at most four with a weight) and a triangle of Armour
    CAssetMesh bodyMesh;
    bodyMesh.name = "BodyMesh";
    {
        CAssetSubMesh first;
        FillQuad( first, 1.0f );
        first.materialIndex = 0;
        first.influencesPerVertex = 6;
        const Float32 weights[ 4 ][ 6 ] = { { 0.3f, 0.25f, 0.2f, 0.25f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                                            { 0.0f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f }, { 0.25f, 0.25f, 0.25f, 0.25f, 0.0f, 0.0f } };
        for ( UInt32 v=0; v<4; ++v )
        {
            for ( UInt32 i=0; i<6; ++i )
            {
                first.joints.push_back( i );
                first.weights.push_back( weights[ v ][ i ] );
            }
        }
        bodyMesh.subMeshes.push_back( first );

        CAssetSubMesh second;
        FillQuad( second, 0.5f );
        second.materialIndex = 0;
        second.influencesPerVertex = 6;
        for ( UInt32 v=0; v<4; ++v )
        {
            for ( UInt32 i=0; i<6; ++i )
            {
                second.joints.push_back( i );
                second.weights.push_back( 2 == i ? 1.0f : 0.0f );
            }
        }
        bodyMesh.subMeshes.push_back( second );

        CAssetSubMesh third;
        Append( third.positions, 0.0f, 0.0f, 0.0f );
        Append( third.positions, 1.0f, 0.0f, 0.0f );
        Append( third.positions, 0.0f, 1.0f, 0.0f );
        for ( UInt32 v=0; v<3; ++v )
        {
            Append( third.normals, 0.0f, 0.0f, 1.0f );
            for ( UInt32 i=0; i<6; ++i )
            {
                third.joints.push_back( i );
                third.weights.push_back( 0 == i ? 1.0f : 0.0f );
            }
        }
        third.influencesPerVertex = 6;
        third.uvSets[ 0 ].push_back( 0.0f ); third.uvSets[ 0 ].push_back( 1.0f );
        third.uvSets[ 0 ].push_back( 1.0f ); third.uvSets[ 0 ].push_back( 1.0f );
        third.uvSets[ 0 ].push_back( 0.0f ); third.uvSets[ 0 ].push_back( 0.0f );
        third.indices.push_back( 0 ); third.indices.push_back( 1 ); third.indices.push_back( 2 );
        third.materialIndex = 1;
        // masks of the vertices (data of the material, not colours): R 0, 0.5, 1 per vertex, G 0.25, B 0, A 1
        for ( UInt32 v=0; v<3; ++v )
        {
            third.masks.push_back( 0.5f * v ); third.masks.push_back( 0.25f ); third.masks.push_back( 0.0f ); third.masks.push_back( 1.0f );
        }
        bodyMesh.subMeshes.push_back( third );
    }
    scene.meshes.push_back( bodyMesh );
    scene.nodes[ body ].mesh = 0;
    scene.nodes[ body ].skin = 0;

    // the prop with two morph targets
    CAssetMesh propMesh;
    propMesh.name = "PropMesh";
    {
        CAssetSubMesh subMesh;
        FillQuad( subMesh, 0.5f );
        subMesh.materialIndex = 0;
        CAssetMorphTarget smile;
        smile.name = "Smile";
        CAssetMorphTarget blink;
        blink.name = "Blink";
        for ( UInt32 v=0; v<4; ++v )
        {
            Append( smile.positionDeltas, 0.0f, 0.1f * (Float32) v, 0.0f );
            Append( smile.normalDeltas, 0.0f, 0.0f, 0.0f );
            Append( blink.positionDeltas, 0.0f, 0.0f, v < 2 ? 0.2f : 0.0f );
            Append( blink.normalDeltas, 0.0f, 0.0f, 0.0f );
        }
        subMesh.morphTargets.push_back( smile );
        subMesh.morphTargets.push_back( blink );
        propMesh.subMeshes.push_back( subMesh );
    }
    scene.meshes.push_back( propMesh );
    scene.nodes[ prop ].mesh = 1;

    // the clips
    {
        CAssetAnimation walk;
        walk.name = "Walk";
        walk.loop = true;
        CAssetAnimationChannel translation;
        translation.targetNode = hip;
        translation.path = ANIMATIONPATH_TRANSLATION;
        translation.times.push_back( 0.0f ); translation.times.push_back( 0.5f ); translation.times.push_back( 2.0f );
        Append( translation.values, 0.0f, 1.0f, 0.0f ); Append( translation.values, 0.0f, 1.2f, 0.3f ); Append( translation.values, 0.0f, 1.0f, 0.6f );
        walk.channels.push_back( translation );
        CAssetAnimationChannel rotation;
        rotation.targetNode = spine;
        rotation.path = ANIMATIONPATH_ROTATION;
        rotation.times.push_back( 0.0f ); rotation.times.push_back( 1.0f ); rotation.times.push_back( 2.0f );
        Append( rotation.values, 0.0f, 0.0f, 0.0f, 1.0f ); Append( rotation.values, 0.0f, 0.38268343f, 0.0f, 0.92387953f ); Append( rotation.values, 0.0f, 0.0f, 0.0f, 1.0f );
        walk.channels.push_back( rotation );
        CAssetAnimationChannel scale;
        scale.targetNode = head;
        scale.path = ANIMATIONPATH_SCALE;
        scale.times.push_back( 0.0f ); scale.times.push_back( 2.0f );
        Append( scale.values, 1.0f, 1.0f, 1.0f ); Append( scale.values, 2.0f, 2.0f, 2.0f );
        walk.channels.push_back( scale );
        scene.animations.push_back( walk );

        CAssetAnimation wave;
        wave.name = "Wave";
        CAssetAnimationChannel arm;
        arm.targetNode = armL;
        arm.path = ANIMATIONPATH_ROTATION;
        arm.times.push_back( 0.0f ); arm.times.push_back( 1.5f );
        Append( arm.values, 0.0f, 0.0f, 0.0f, 1.0f ); Append( arm.values, 0.0f, 0.0f, 0.70710678f, 0.70710678f );
        wave.channels.push_back( arm );
        scene.animations.push_back( wave );

        CAssetAnimation blink;
        blink.name = "Blink";
        CAssetAnimationChannel weights;
        weights.targetNode = prop;
        weights.path = ANIMATIONPATH_WEIGHTS;
        weights.times.push_back( 0.0f ); weights.times.push_back( 0.5f ); weights.times.push_back( 1.0f );
        weights.values.push_back( 0.0f ); weights.values.push_back( 0.0f );
        weights.values.push_back( 1.0f ); weights.values.push_back( 0.25f );
        weights.values.push_back( 0.0f ); weights.values.push_back( 1.0f );
        blink.channels.push_back( weights );
        scene.animations.push_back( blink );

        CAssetAnimation spin;
        spin.name = "Spin";
        spin.loop = true;
        CAssetAnimationChannel turn;
        turn.targetNode = prop;
        turn.path = ANIMATIONPATH_ROTATION;
        turn.times.push_back( 0.0f ); turn.times.push_back( 4.0f );
        Append( turn.values, 0.0f, 0.0f, 0.0f, 1.0f ); Append( turn.values, 0.0f, 1.0f, 0.0f, 0.0f );
        spin.channels.push_back( turn );
        scene.animations.push_back( spin );
    }
}

/*-------------------------------------------------------------------------*/

void
BuildMaterialScene( CAssetScene& scene, const CORE::CString& textureFolder )
{GUCEF_TRACE;

    const Int32 albedo = (Int32) AddTexture( scene, textureFolder + "/albedo.png", TEXTUREUSAGE_COLOUR );
    const Int32 orm = (Int32) AddTexture( scene, textureFolder + "/orm.png", TEXTUREUSAGE_MASK );
    const Int32 normal = (Int32) AddTexture( scene, textureFolder + "/normal.png", TEXTUREUSAGE_NORMAL );
    const Int32 emissive = (Int32) AddTexture( scene, textureFolder + "/emissive.png", TEXTUREUSAGE_COLOUR );
    const Int32 occlusion = (Int32) AddTexture( scene, textureFolder + "/occlusion.png", TEXTUREUSAGE_MASK );

    CAssetMaterial plain;                   // 0: base colour factor and texture with a transform, factors without texture
    plain.name = "Plain";
    plain.baseColorFactor[ 0 ] = 0.8f; plain.baseColorFactor[ 1 ] = 0.7f; plain.baseColorFactor[ 2 ] = 0.6f; plain.baseColorFactor[ 3 ] = 1.0f;
    plain.baseColorTexture = CAssetTextureReference( albedo, 1 );
    plain.baseColorTexture.hasTransform = true;
    plain.baseColorTexture.tiling[ 0 ] = 2.0f; plain.baseColorTexture.tiling[ 1 ] = 4.0f;
    plain.baseColorTexture.offset[ 0 ] = 0.25f; plain.baseColorTexture.offset[ 1 ] = 0.5f;
    plain.metallicFactor = 0.25f;
    plain.roughnessFactor = 0.75f;
    scene.materials.push_back( plain );

    CAssetMaterial metal;                   // 1: metal-roughness texture with the occlusion in it
    metal.name = "Metal";
    metal.metallicRoughnessTexture = CAssetTextureReference( orm );
    metal.occlusionTexture = CAssetTextureReference( orm );
    scene.materials.push_back( metal );

    CAssetMaterial factored;                // 2: factors and a separate occlusion texture: a derived texture
    factored.name = "Factored";
    factored.metallicRoughnessTexture = CAssetTextureReference( orm );
    factored.metallicFactor = 0.5f;
    factored.roughnessFactor = 0.25f;
    factored.occlusionTexture = CAssetTextureReference( occlusion );
    scene.materials.push_back( factored );

    CAssetMaterial bumpy;                   // 3: normal map
    bumpy.name = "Bumpy";
    bumpy.normalTexture = CAssetTextureReference( normal );
    scene.materials.push_back( bumpy );

    CAssetMaterial glow;                    // 4: emissive texture
    glow.name = "Glow";
    glow.emissiveTexture = CAssetTextureReference( emissive );
    glow.emissiveFactor[ 0 ] = glow.emissiveFactor[ 1 ] = glow.emissiveFactor[ 2 ] = 1.0f;
    scene.materials.push_back( glow );

    CAssetMaterial hot;                     // 5: emissive factor with strength, no texture
    hot.name = "Hot";
    hot.emissiveFactor[ 0 ] = 0.1f; hot.emissiveFactor[ 1 ] = 0.2f; hot.emissiveFactor[ 2 ] = 0.3f;
    hot.emissiveStrength = 4.0f;
    scene.materials.push_back( hot );

    CAssetMaterial leaf;                    // 6: alpha mask, double sided
    leaf.name = "Leaf";
    leaf.alphaMode = ALPHAMODE_MASK;
    leaf.alphaCutoff = 0.35f;
    leaf.doubleSided = true;
    scene.materials.push_back( leaf );

    CAssetMaterial glass;                   // 7: alpha blend
    glass.name = "Glass";
    glass.baseColorFactor[ 3 ] = 0.5f;
    glass.alphaMode = ALPHAMODE_BLEND;
    scene.materials.push_back( glass );

    CAssetMaterial coat;                    // 8: an extension the RTSS has nothing for
    coat.name = "Coat";
    CORE::CDataNode* clearcoat = coat.extensions.AddChild( "KHR_materials_clearcoat", GUCEF_DATATYPE_OBJECT );
    clearcoat->SetAttribute( "clearcoatFactor", 0.5f );
    scene.materials.push_back( coat );

    CAssetMaterial dim;                     // 9: emissive texture with a factor: a derived texture
    dim.name = "Dim";
    dim.emissiveTexture = CAssetTextureReference( emissive );
    dim.emissiveFactor[ 0 ] = dim.emissiveFactor[ 1 ] = dim.emissiveFactor[ 2 ] = 0.5f;
    scene.materials.push_back( dim );

    const UInt32 board = scene.AddNode( "Board" );
    CAssetMesh mesh;
    mesh.name = "BoardMesh";
    for ( UInt32 m=0; m<scene.materials.size(); ++m )
    {
        CAssetSubMesh subMesh;
        FillQuad( subMesh, 0.5f, 2 );
        for ( size_t p=0; p<subMesh.positions.size(); p+=3 )
            subMesh.positions[ p ] += (Float32) m;
        subMesh.materialIndex = (Int32) m;
        mesh.subMeshes.push_back( subMesh );
    }
    scene.meshes.push_back( mesh );
    scene.nodes[ board ].mesh = 0;
}

/*-------------------------------------------------------------------------*/

void
BuildLodScene( CAssetScene& scene )
{GUCEF_TRACE;

    CAssetMaterial material;
    material.name = "Crate";
    scene.materials.push_back( material );

    const UInt32 crate = scene.AddNode( "Crate" );
    const UInt32 level0 = scene.AddNode( "Crate_LOD0", (Int32) crate );
    const UInt32 level1 = scene.AddNode( "Crate_LOD1", (Int32) crate );
    const UInt32 level2 = scene.AddNode( "Crate_LOD2", (Int32) crate );
    const UInt32 grid = scene.AddNode( "Grid" );
    SetPosition( scene.nodes[ grid ], 3.0f, 0.0f, 0.0f );

    const char* const names[ 4 ] = { "CrateHigh", "CrateMid", "CrateLow", "GridMesh" };
    const UInt32 sizes[ 4 ] = { 10, 3, 1, 12 };
    for ( UInt32 m=0; m<4; ++m )
    {
        CAssetMesh mesh;
        mesh.name = names[ m ];
        CAssetSubMesh subMesh;
        FillGrid( subMesh, sizes[ m ] );
        subMesh.materialIndex = 0;
        mesh.subMeshes.push_back( subMesh );
        scene.meshes.push_back( mesh );
    }
    scene.nodes[ level0 ].mesh = 0;
    scene.nodes[ level1 ].mesh = 1;
    scene.nodes[ level2 ].mesh = 2;
    scene.nodes[ grid ].mesh = 3;

    CAssetLodGroup group;
    group.name = "Crate";
    group.AddLevel( level0, 0.6f );
    group.AddLevel( level1, 0.3f );
    group.AddLevel( level2, 0.1f );
    scene.lodGroups.push_back( group );
    scene.nodes[ crate ].lodGroup = 0;
}

/*-------------------------------------------------------------------------*/

void
BuildSheetParticleScene( CAssetScene& scene, const CORE::CString& texture )
{GUCEF_TRACE;

    CAssetMaterial spark;
    spark.name = "Spark";
    spark.baseColorTexture = CAssetTextureReference( (Int32) AddTexture( scene, texture, TEXTUREUSAGE_COLOUR ) );
    scene.materials.push_back( spark );

    static const char* const names[] = { "RandomCell", "FixedCell", "RandomRow", "Backwards", "Passes" };
    for ( UInt32 s=0; s<5; ++s )
    {
        CAssetParticleSystem system;
        system.name = names[ s ];
        system.maxParticles = 40;
        system.rateOverTime = CAssetParticleCurve( 20.0f );
        system.startLifetime = CAssetParticleCurve( 2.0f );
        system.startSpeed = CAssetParticleCurve( 1.0f );
        system.startSize = CAssetParticleCurve( 0.5f );
        system.renderer.material = (Int32) scene.materials.size() - 1;
        system.textureSheet.enabled = true;
        system.textureSheet.tilesX = 4;
        system.textureSheet.tilesY = 2;
        CAssetParticleCurve::TKeyVector keys;
        keys.push_back( CAssetParticleCurve::SKey( 0.0f, 3 == s ? 1.0f : 0.0f, 3 == s ? -1.0f : 1.0f, 3 == s ? -1.0f : 1.0f ) );
        keys.push_back( CAssetParticleCurve::SKey( 1.0f, 3 == s ? 0.0f : 1.0f, 3 == s ? -1.0f : 1.0f, 3 == s ? -1.0f : 1.0f ) );
        system.textureSheet.frameOverTime = CAssetParticleCurve::Curve( keys );
        if ( 0 == s )
            system.textureSheet.frameOverTime = CAssetParticleCurve::RandomBetween( 0.0f, 1.0f );
        if ( 1 == s )
            system.textureSheet.frameOverTime = CAssetParticleCurve( 0.625f );
        if ( 2 == s )
        {
            system.textureSheet.singleRow = true;
            system.textureSheet.rowIndex = -1;
        }
        if ( 4 == s )
            system.textureSheet.cycles = 4.0f;
        scene.particleSystems.push_back( system );
        const UInt32 node = scene.AddNode( names[ s ] );
        scene.nodes[ node ].particleSystem = (Int32) scene.particleSystems.size() - 1;
    }
}

/*-------------------------------------------------------------------------*/

void
BuildBumpyScene( CAssetScene& scene, const CORE::CString& normalTexture, UInt32 n, Float32 uvLeast, Float32 uvMost )
{GUCEF_TRACE;

    CAssetTexture texture;
    texture.name = "bumps";
    texture.usage = TEXTUREUSAGE_NORMAL;
    texture.sources.push_back( normalTexture );
    scene.textures.push_back( texture );
    CAssetMaterial material;
    material.name = "Bumpy";
    material.normalTexture = CAssetTextureReference( 0 );
    scene.materials.push_back( material );

    CAssetMesh mesh;
    mesh.name = "Ball";
    CAssetSubMesh subMesh;
    subMesh.materialIndex = 0;
    for ( UInt32 y=0; y<n; ++y )
        for ( UInt32 x=0; x<n; ++x )
        {
            const UInt32 first = subMesh.GetVertexCount();
            for ( UInt32 c=0; c<4; ++c )
            {
                const Float32 s = (Float32) ( x + ( c & 1 ) ) / (Float32) n;
                const Float32 t = (Float32) ( y + ( c >> 1 ) ) / (Float32) n;
                const Float32 turn = ( s - 0.5f ) * 3.0f;
                const Float32 rise = ( t - 0.5f ) * 2.6f;
                const Float32 normal[ 3 ] = { sinf( turn ) * cosf( rise ), sinf( rise ), cosf( turn ) * cosf( rise ) };
                for ( UInt32 i=0; i<3; ++i )
                {
                    subMesh.positions.push_back( normal[ i ] );
                    subMesh.normals.push_back( normal[ i ] );
                }
                subMesh.uvSets[ 0 ].push_back( uvLeast + ( uvMost - uvLeast ) * fabsf( s * 2.0f - 1.0f ) );
                subMesh.uvSets[ 0 ].push_back( uvLeast + ( uvMost - uvLeast ) * t );
            }
            const UInt32 corners[ 6 ] = { 0, 1, 2, 2, 1, 3 };
            for ( UInt32 i=0; i<6; ++i )
                subMesh.indices.push_back( first + corners[ i ] );
        }
    mesh.subMeshes.push_back( subMesh );
    scene.meshes.push_back( mesh );
    const UInt32 node = scene.AddNode( "Ball" );
    scene.nodes[ node ].mesh = 0;
}

/*-------------------------------------------------------------------------*/

void
BuildHouseScene( CAssetScene& scene, const CORE::CString& sourceTexture, const CORE::CString& intermediateTexture )
{GUCEF_TRACE;

    const Int32 wood = (Int32) AddTexture( scene, sourceTexture, TEXTUREUSAGE_COLOUR );
    const Int32 paint = (Int32) AddTexture( scene, intermediateTexture, TEXTUREUSAGE_COLOUR );
    CAssetMaterial woodMaterial;
    woodMaterial.name = "Wood";
    woodMaterial.baseColorTexture = CAssetTextureReference( wood );
    scene.materials.push_back( woodMaterial );
    CAssetMaterial paintMaterial;
    paintMaterial.name = "Paint";
    paintMaterial.baseColorTexture = CAssetTextureReference( paint );
    scene.materials.push_back( paintMaterial );

    CAssetMesh houseMesh;
    houseMesh.name = "HouseMesh";
    CAssetSubMesh walls;
    FillQuad( walls, 2.0f );
    walls.materialIndex = 0;
    houseMesh.subMeshes.push_back( walls );
    scene.meshes.push_back( houseMesh );
    CAssetMesh doorMesh;
    doorMesh.name = "DoorMesh";
    CAssetSubMesh door;
    FillQuad( door, 0.5f );
    door.materialIndex = 1;
    doorMesh.subMeshes.push_back( door );
    scene.meshes.push_back( doorMesh );
    // a collision mesh only, no node shows it: two submeshes on the same corners (a split as for two materials)
    CAssetMesh doorCollision;
    doorCollision.name = "DoorCollision";
    CAssetSubMesh front;
    FillQuad( front, 0.5f );
    doorCollision.subMeshes.push_back( front );
    doorCollision.subMeshes.push_back( front );
    scene.meshes.push_back( doorCollision );

    // the physical materials of the colliders: the box and the convex shape name one, the trimesh none
    CAssetPhysicalMaterial brick;
    brick.name = "Brick";
    brick.staticFriction = 0.8f;
    brick.dynamicFriction = 0.6f;
    brick.density = 1800.0f;
    scene.physicalMaterials.push_back( brick );
    CAssetPhysicalMaterial woodPhysics;
    woodPhysics.name = "Wood";
    woodPhysics.frictionCombine = "minimum";
    woodPhysics.surfaceType = "SurfaceType1";
    scene.physicalMaterials.push_back( woodPhysics );

    // 0 House, 1 Door, 2 Lamp, 3 Sign, 4 Fan
    const UInt32 house = scene.AddNode( "House" );
    SetPosition( scene.nodes[ house ], 1.0f, 0.0f, 2.0f );
    scene.nodes[ house ].mesh = 0;
    CAssetCollider box;
    box.name = "HouseBox";
    box.shape = COLLIDERSHAPE_BOX;
    box.halfExtents[ 0 ] = 1.0f; box.halfExtents[ 1 ] = 2.0f; box.halfExtents[ 2 ] = 3.0f;
    box.transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 2.0f, 0.0f );
    box.physicalMaterial = 0;
    scene.nodes[ house ].colliders.push_back( box );

    const UInt32 doorNode = scene.AddNode( "Door", (Int32) house );
    SetPosition( scene.nodes[ doorNode ], 0.0f, 0.0f, 1.0f );
    scene.nodes[ doorNode ].mesh = 1;
    CAssetCollider hull;
    hull.name = "DoorHull";
    hull.shape = COLLIDERSHAPE_CONVEX;
    hull.meshIndex = 1;
    hull.trigger = true;
    hull.physicalMaterial = 1;
    scene.nodes[ doorNode ].colliders.push_back( hull );
    CAssetCollider soup;
    soup.name = "DoorSoup";
    soup.shape = COLLIDERSHAPE_TRIMESH;
    soup.meshIndex = 2;
    scene.nodes[ doorNode ].colliders.push_back( soup );

    const UInt32 lamp = scene.AddNode( "Lamp", (Int32) house );
    SetPosition( scene.nodes[ lamp ], 0.0f, 3.0f, 0.0f );
    CAssetLight light;
    light.name = "LampLight";
    light.type = LIGHTTYPE_POINT;
    light.colour[ 0 ] = 1.0f; light.colour[ 1 ] = 0.9f; light.colour[ 2 ] = 0.8f;
    light.intensity = 5.0f;
    light.range = 10.0f;
    scene.lights.push_back( light );
    scene.nodes[ lamp ].light = 0;

    const UInt32 sign = scene.AddNode( "Sign", (Int32) house );
    SetPosition( scene.nodes[ sign ], -1.0f, 1.0f, 0.0f );
    scene.nodes[ sign ].mesh = 0;
    scene.nodes[ sign ].extras.SetAttribute( "tag", "sign" );
    scene.nodes[ sign ].extras.SetAttribute( "weight", 1.5f );

    const UInt32 fan = scene.AddNode( "Fan", (Int32) house );
    SetPosition( scene.nodes[ fan ], 0.0f, 4.0f, 0.0f );
    scene.nodes[ fan ].mesh = 1;
    CAssetAnimation spin;
    spin.name = "Spin";
    spin.loop = true;
    CAssetAnimationChannel turn;
    turn.targetNode = fan;
    turn.path = ANIMATIONPATH_ROTATION;
    turn.times.push_back( 0.0f ); turn.times.push_back( 1.0f ); turn.times.push_back( 2.0f );
    Append( turn.values, 0.0f, 0.0f, 0.0f, 1.0f ); Append( turn.values, 0.0f, 0.70710678f, 0.0f, 0.70710678f ); Append( turn.values, 0.0f, 1.0f, 0.0f, 0.0f );
    spin.channels.push_back( turn );
    scene.animations.push_back( spin );

    CAssetPrefab doorway;
    doorway.name = "Doorway";
    doorway.rootNode = doorNode;
    CAssetPrefabInstance instance;
    instance.node = doorNode;
    instance.sourcePrefab = "Prefabs/Door.prefab";
    instance.overrides = CORE::CDataNode( "overrides", GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringVector materials;
    materials.push_back( "Wood" );
    instance.overrides.SetValuesOfChildByName( "materials", materials );
    doorway.instances.push_back( instance );
    scene.prefabs.push_back( doorway );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
WriteSceneIntermediate( const CAssetScene& source                    ,
                        const CORE::CString& intermediateDir         ,
                        const CORE::CString& sourceDir               ,
                        const CORE::CString& assetPath               ,
                        CCookSettings::SAsset& asset                 )
{GUCEF_TRACE;

    TAssetExporterPtr exporter;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetExporter( "gltf", exporter ) )
        return false;
    CAssetScene scene( source );
    scene.name = CVfsPaths::StemOf( assetPath );
    const CORE::CString exportDir = CVfsPaths::Join( intermediateDir, CVfsPaths::FolderOf( assetPath ) );
    CConversionReport report;
    CConversionReportEntry& entry = report.SelectAsset( assetPath );
    if ( !exporter->Export( scene, exportDir, report ) )
        return false;

    CAssetPackManifest manifest;
    manifest.id = "pack";
    manifest.source = "/" + sourceDir;
    manifest.intermediate = "/" + intermediateDir;
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    CORE::CDataNode sidecar;
    CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, intermediateDir, sidecar );
    asset.assetPath = assetPath;
    asset.sidecarFile = CConversionSidecar::GetPath( intermediateDir, assetPath );
    if ( !CCanonicalJson::Store( asset.sidecarFile, sidecar ) )
        return false;
    asset.files.clear();
    asset.files.push_back( CVfsPaths::Join( exportDir, scene.name + ".gltf" ) );
    asset.files.push_back( CVfsPaths::Join( exportDir, scene.name + ".bin" ) );
    asset.files.push_back( asset.sidecarFile );
    return true;
}

/*-------------------------------------------------------------------------*/

void
BuildWholeScene( CAssetScene& scene, const CORE::CString& textureFolder )
{GUCEF_TRACE;

    const CORE::CString source = textureFolder + "/";
    BuildCharacterScene( scene, textureFolder );
    CAssetTexture sign;
    sign.name = "sign.png";
    sign.sources.push_back( source + "sign.png" );
    sign.usage = TEXTUREUSAGE_COLOUR;
    scene.textures.push_back( sign );
    const Int32 signTexture = (Int32) scene.textures.size() - 1;

    AddSquare( scene, "Wall", AddMaterial( scene, "Wall", 0.5f, 0.5f, 0.5f ), 12.0f, 0.0f, 0.0f, -3.0f );
    AddSquare( scene, "Baked", AddMaterial( scene, "Baked", 0.8f, 0.8f, 0.8f ), 1.0f, 0.0f, 2.6f, -2.5f );

    const Int32 shaped = AddMaterial( scene, "Shaped", 1.0f, 1.0f, 1.0f );
    CAssetMaterialGraph graph;
    graph.name = "Shaped";
    graph.source = "unreal";
    const Float32 blue[ 3 ] = { 0.0f, 0.0f, 0.9f };
    graph.AddParameter( "tint", "float3", blue, 3 );
    graph.outputs[ "baseColor" ] = graph.AddParameterNode( "tint" );
    scene.SetMaterialGraph( (UInt32) shaped, graph );
    AddSquare( scene, "Shaped", shaped, 1.0f, -2.0f, 1.2f, -2.5f );

    const Int32 plain = AddMaterial( scene, "Plain", 0.9f, 0.1f, 0.1f );
    scene.materials[ plain ].unlit = true;
    AddSquare( scene, "Plain", plain, 1.0f, 2.0f, 1.2f, -2.5f );
    const Int32 shine = AddMaterial( scene, "Shine", 0.0f, 0.6f, 0.0f );
    scene.materials[ shine ].unlit = true;
    scene.materials[ shine ].alphaMode = ALPHAMODE_BLEND;
    CAssetMaterialGraph adding;
    adding.name = "Shine";
    adding.source = "unreal";
    adding.shadingModel = "unlit";
    adding.blend = "additive";
    const Float32 green[ 3 ] = { 0.0f, 0.6f, 0.0f };
    adding.AddParameter( "shine", "float3", green, 3 );
    adding.outputs[ "emissive" ] = adding.AddParameterNode( "shine" );
    scene.SetMaterialGraph( (UInt32) shine, adding );
    AddSquare( scene, "Shine", shine, 0.5f, 2.0f, 1.2f, -2.4f );

    const Int32 mark = AddMaterial( scene, "Mark", 1.0f, 1.0f, 1.0f );
    scene.materials[ mark ].domain = CAssetMaterial::DOMAIN_DECAL;
    scene.materials[ mark ].alphaMode = ALPHAMODE_BLEND;
    scene.materials[ mark ].baseColorTexture = CAssetTextureReference( signTexture );
    CAssetDecal decal;
    decal.name = "Mark";
    decal.material = mark;
    decal.size[ 0 ] = 1.0f; decal.size[ 1 ] = 1.0f; decal.size[ 2 ] = 2.0f;
    scene.decals.push_back( decal );
    const UInt32 decalNode = scene.AddNode( "Mark" );
    scene.nodes[ decalNode ].decal = 0;
    scene.nodes[ decalNode ].transform.position = MATH::TFloat32Vector3D( -2.0f, -1.5f, -3.0f );

    const Int32 puff = AddMaterial( scene, "Puff", 1.0f, 1.0f, 1.0f );
    scene.materials[ puff ].unlit = true;
    scene.materials[ puff ].alphaMode = ALPHAMODE_BLEND;
    CAssetParticleSystem dust;
    dust.name = "Dust";
    dust.renderer.material = puff;
    scene.particleSystems.push_back( dust );
    const UInt32 vent = scene.AddNode( "Vent" );
    scene.nodes[ vent ].particleSystem = 0;
    scene.nodes[ vent ].transform.position = MATH::TFloat32Vector3D( 2.0f, -2.0f, -2.0f );

    CAssetPrefab prefab;
    prefab.name = "Statue";
    prefab.rootNode = 0;
    scene.prefabs.push_back( prefab );
    CAssetInstanceBatch batch;
    batch.name = "Statues";
    batch.node = (Int32) scene.AddNode( "Field" );
    batch.prefab = "Statue";
    const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    const Float32 scale[ 3 ] = { 0.5f, 0.5f, 0.5f };
    for ( UInt32 i=0; i<3; ++i )
    {
        const Float32 position[ 3 ] = { -1.0f + (Float32) i, -2.5f, -1.0f };
        batch.AddInstance( position, rotation, scale );
    }
    scene.instanceBatches.push_back( batch );

    CAssetLight sun;
    sun.name = "Sun";
    sun.type = LIGHTTYPE_DIRECTIONAL;
    sun.intensity = 2.0f;
    scene.lights.push_back( sun );
    const UInt32 sunNode = scene.AddNode( "Sun" );
    scene.nodes[ sunNode ].light = 0;
    scene.nodes[ sunNode ].transform.rotation.x = -0.3826834f;     // it shines forward and down
    scene.nodes[ sunNode ].transform.rotation.w = 0.9238795f;
    CAssetLight lamp;
    lamp.name = "Lamp";
    lamp.type = LIGHTTYPE_POINT;
    lamp.range = 10.0f;
    lamp.intensity = 2.0f;
    scene.lights.push_back( lamp );
    const UInt32 lampNode = scene.AddNode( "Lamp" );
    scene.nodes[ lampNode ].light = 1;
    scene.nodes[ lampNode ].transform.position = MATH::TFloat32Vector3D( 0.0f, 2.0f, 2.0f );

    CAssetEnvironment& environment = scene.environment;
    environment.skyKind = "atmosphere";
    environment.sunNode = (Int32) sunNode;
    environment.fogMode = CAssetEnvironment::FOGMODE_EXP;
    environment.fogColour[ 0 ] = environment.fogColour[ 1 ] = environment.fogColour[ 2 ] = 0.3f;
    environment.fogDensity = 0.02f;
    environment.fogHeightFalloff = 0.1f;

    CAssetSequence intro;
    intro.name = "Intro";
    intro.node = 0;
    intro.animation = 3;
    intro.end = 2.0f;
    scene.sequences.push_back( intro );

    CAssetLightmapPage page;
    page.encoding = CAssetLightmapPage::ENCODING_LINEAR;
    page.file = source + "light.png";
    scene.bakedLighting.source = "unity";
    scene.bakedLighting.pages.push_back( page );
    CAssetLightmapBinding binding;
    binding.node = scene.FindNode( "Baked" );
    binding.page = 0;
    binding.uvSet = 1;
    scene.bakedLighting.bindings.push_back( binding );
}

/*-------------------------------------------------------------------------*/
