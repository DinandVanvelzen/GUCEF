/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#include "TestOgreAnimSupport.h"
#include "TestAttachmentData.h"

using namespace GUCEF;
using namespace GUCEF::ANIMATION;
using namespace GUCEF::ANIMPLUGINOGRE;

typedef CHairStrandsDefinition::SContent TContent;
typedef CHairStrandsDefinition::SGroup TGroup;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The skeleton of the cooked creature as a definition */
GUCEF::ANIMATION::TSkeletonDefinitionPtr
ImportSkeleton( Ogre::Skeleton& skeleton )
{
    CSkeletonDefinition* imported = GUCEF_NEW CSkeletonDefinition();
    TSkeletonDefinitionPtr definition( ShareConst( imported ) );
    if ( !COgreSkeletonImporter::Import( skeleton, *imported ) )
        return TSkeletonDefinitionPtr();
    return definition;
}

/**
 *  A horizontal sheet of 3 by 3 vertices at 0.5 m in the plane y = 1.2, all skinned to the bone "Hip" of the creature. Row 0 is pinned (maximum
 *  distance 0), the other vertices hang from it on tethers. One sphere collider in the frame of the bone, 0.2 m below the hip and below the
 *  middle of the sheet with a radius that reaches 0.05 m above the sheet, so the middle vertex rests on it. Every render vertex is the simulation
 *  vertex of the same index.
 */
GUCEF::ANIMATION::CClothDefinition::SContent
MakeSheet( const char* renderMesh )
{
    CClothDefinition::SContent c;
    c.name = "sheet";
    c.renderMesh = renderMesh;
    c.renderSubMeshes.push_back( 0 );
    c.boneNames.push_back( "Hip" );
    c.influences = 1;
    for ( UInt32 j=0; j<SheetSide; ++j )
        for ( UInt32 i=0; i<SheetSide; ++i )
        {
            c.simPositions.push_back( i * SheetSpacing );
            c.simPositions.push_back( SheetHeight );
            c.simPositions.push_back( j * SheetSpacing );
            c.simNormals.push_back( 0.0f ); c.simNormals.push_back( 1.0f ); c.simNormals.push_back( 0.0f );
            c.simBones.push_back( 0 );
            c.simWeights.push_back( 1.0f );
        }
    for ( UInt32 j=0; j+1<SheetSide; ++j )
        for ( UInt32 i=0; i+1<SheetSide; ++i )
        {
            const UInt32 a = j * SheetSide + i;
            c.simTriangles.push_back( a ); c.simTriangles.push_back( a + SheetSide ); c.simTriangles.push_back( a + 1 );
            c.simTriangles.push_back( a + 1 ); c.simTriangles.push_back( a + SheetSide ); c.simTriangles.push_back( a + SheetSide + 1 );
        }
    CClothDefinition::SWeightMap pin;
    pin.name = "pin";
    for ( UInt32 v=0; v<SheetSide*SheetSide; ++v )
        pin.values.push_back( v < SheetSide ? 0.0f : 1.0f );
    c.weightMaps.push_back( pin );
    CClothDefinition::SParameter maxDistance;
    maxDistance.name = "maxDistance";
    maxDistance.low = 0.0f;
    maxDistance.high = 100.0f;
    maxDistance.weightMap = "pin";
    c.parameters.push_back( maxDistance );
    for ( UInt32 v=0; v<SheetSide*SheetSide; ++v )
    {
        c.tetherStarts.push_back( (UInt32) c.tetherAnchors.size() );
        if ( v >= SheetSide )
        {
            c.tetherAnchors.push_back( v % SheetSide );
            c.tetherLengths.push_back( ( v / SheetSide ) * SheetSpacing );
        }
    }
    c.tetherStarts.push_back( (UInt32) c.tetherAnchors.size() );
    for ( UInt32 v=0; v<SheetSide*SheetSide; ++v )
        c.renderToSim.push_back( v );
    CClothDefinition::SCollider sphere;
    sphere.boneName = "Hip";
    sphere.shape = CClothDefinition::COLLIDERSHAPE_SPHERE;
    sphere.position[ 0 ] = SheetSpacing; sphere.position[ 1 ] = -0.2f; sphere.position[ 2 ] = SheetSpacing;
    sphere.radius = 0.2f + 0.05f + ( SheetHeight - 1.0f );
    c.colliders.push_back( sphere );
    return c;
}

/** The mesh of the sheet with the vertex layout of GUCEF_Skinning (one influence: the handle of Hip with weight 1) on the creature skeleton, readable buffers */
Ogre::MeshPtr
MakeSheetMesh( const char* name, const GUCEF::ANIMATION::CClothDefinition::SContent& sheet, GUCEF::UInt16 hipHandle, bool skinned, bool shared )
{
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, CreatureGroup );
    Ogre::SubMesh* subMesh = mesh->createSubMesh();
    Ogre::HardwareBufferManagerBase& buffers = *mesh->getHardwareBufferManager();
    Ogre::VertexData* data = OGRE_NEW Ogre::VertexData( &buffers );
    if ( shared )
        mesh->sharedVertexData = data;
    else
        subMesh->vertexData = data;
    subMesh->useSharedVertices = shared;
    const UInt32 count = SheetSide * SheetSide;
    data->vertexCount = count;
    Ogre::VertexDeclaration* declaration = data->vertexDeclaration;
    size_t stride = 0;
    declaration->addElement( 0, stride, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    stride += 12;
    declaration->addElement( 0, stride, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
    stride += 12;
    if ( skinned )
    {
        declaration->addElement( 0, stride, Ogre::VET_USHORT4, Ogre::VES_BLEND_INDICES );
        stride += 8;
        declaration->addElement( 0, stride, Ogre::VET_FLOAT4, Ogre::VES_BLEND_WEIGHTS );
        stride += 16;
    }
    GUCEF::vector< UInt8 > bytes( stride * count, 0 );
    for ( UInt32 v=0; v<count; ++v )
    {
        UInt8* at = &bytes[ v * stride ];
        memcpy( at, &sheet.simPositions[ v * 3 ], 12 );
        memcpy( at + 12, &sheet.simNormals[ v * 3 ], 12 );
        if ( skinned )
        {
            const UInt16 handles[ 4 ] = { hipHandle, 0, 0, 0 };
            const Float32 weights[ 4 ] = { 1.0f, 0.0f, 0.0f, 0.0f };
            memcpy( at + 24, handles, 8 );
            memcpy( at + 32, weights, 16 );
        }
    }
    Ogre::HardwareVertexBufferSharedPtr buffer = buffers.createVertexBuffer( stride, count, Ogre::HBU_GPU_ONLY, true );
    buffer->writeData( 0, bytes.size(), &bytes[ 0 ], true );
    data->vertexBufferBinding->setBinding( 0, buffer );
    GUCEF::vector< UInt16 > indices( sheet.simTriangles.begin(), sheet.simTriangles.end() );
    subMesh->indexData->indexStart = 0;
    subMesh->indexData->indexCount = indices.size();
    subMesh->indexData->indexBuffer = buffers.createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, indices.size(), Ogre::HBU_GPU_ONLY, true );
    subMesh->indexData->indexBuffer->writeData( 0, indices.size() * sizeof( UInt16 ), &indices[ 0 ], true );
    mesh->_setBounds( Ogre::AxisAlignedBox( Ogre::Vector3( -1, 0, -1 ), Ogre::Vector3( 2, 3, 2 ) ), false );
    mesh->_setBoundingSphereRadius( 3.0f );
    if ( skinned )
        mesh->setSkeletonName( CreatureSkeletonName );
    return mesh;
}

namespace {

/** A hardware buffer that cannot be read: what a render system gives for a write only buffer without a shadow buffer */
class CUnreadableBuffer : public Ogre::HardwareBuffer
{
    public:

    CUnreadableBuffer( size_t sizeInBytes ) : Ogre::HardwareBuffer( Ogre::HBU_GPU_ONLY, false ) { mSizeInBytes = sizeInBytes; }
    virtual void readData( size_t, size_t, void* ) { OGRE_EXCEPT( Ogre::Exception::ERR_RENDERINGAPI_ERROR, "the buffer is write only", "CUnreadableBuffer::readData" ); }
    virtual void writeData( size_t, size_t, const void*, bool ) {}
    virtual void* lock( size_t, size_t, LockOptions ) { return GUCEF_NULL; }
    virtual void unlock( void ) {}
};

}

Ogre::MeshPtr
MakeOgreLayoutSheetMesh( const char* name, const GUCEF::ANIMATION::CClothDefinition::SContent& sheet, GUCEF::UInt16 hipHandle, bool readable, bool shared, GUCEF::UInt32 subMeshCount )
{
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, CreatureGroup );
    Ogre::HardwareBufferManagerBase& buffers = *mesh->getHardwareBufferManager();
    Ogre::VertexData* data = OGRE_NEW Ogre::VertexData( &buffers );
    const UInt32 count = SheetSide * SheetSide;
    data->vertexCount = count;
    // the layout of Ogre: positions and normals in one buffer, the 4 byte blend indices and the weights in a second buffer of their own;
    // the weights are normalised bytes in the shared vertices and floats otherwise, both of which Ogre compiles
    const UInt32 blendStride = shared ? 8 : 20;
    Ogre::VertexDeclaration* declaration = data->vertexDeclaration;
    declaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    declaration->addElement( 0, 12, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
    declaration->addElement( 1, 0, Ogre::VET_UBYTE4, Ogre::VES_BLEND_INDICES );
    declaration->addElement( 1, 4, shared ? Ogre::VET_UBYTE4_NORM : Ogre::VET_FLOAT4, Ogre::VES_BLEND_WEIGHTS );
    GUCEF::vector< UInt8 > geometry( 24 * count, 0 ), blend( blendStride * count, 0 );
    for ( UInt32 v=0; v<count; ++v )
    {
        memcpy( &geometry[ v * 24 ], &sheet.simPositions[ v * 3 ], 12 );
        memcpy( &geometry[ v * 24 + 12 ], &sheet.simNormals[ v * 3 ], 12 );
        const UInt8 indices[ 4 ] = { 0, 0, 0, 0 };         // the byte indexes the map: entry 0 is Hip
        const Float32 weights[ 4 ] = { 1.0f, 0.0f, 0.0f, 0.0f };
        const UInt8 byteWeights[ 4 ] = { 255, 0, 0, 0 };
        memcpy( &blend[ v * blendStride ], indices, 4 );
        if ( shared )
            memcpy( &blend[ v * blendStride + 4 ], byteWeights, 4 );
        else
            memcpy( &blend[ v * blendStride + 4 ], weights, 16 );
    }
    Ogre::HardwareVertexBufferSharedPtr geometryBuffer;
    if ( readable )
        geometryBuffer = buffers.createVertexBuffer( 24, count, Ogre::HBU_GPU_ONLY, true );
    else
        geometryBuffer = Ogre::HardwareVertexBufferSharedPtr( new Ogre::HardwareVertexBuffer( &buffers, 24, count, new CUnreadableBuffer( 24 * count ) ) );
    geometryBuffer->writeData( 0, geometry.size(), &geometry[ 0 ], true );
    data->vertexBufferBinding->setBinding( 0, geometryBuffer );
    Ogre::HardwareVertexBufferSharedPtr blendBuffer = buffers.createVertexBuffer( blendStride, count, Ogre::HBU_GPU_ONLY, true );
    blendBuffer->writeData( 0, blend.size(), &blend[ 0 ], true );
    data->vertexBufferBinding->setBinding( 1, blendBuffer );
    if ( shared )
    {
        mesh->sharedVertexData = data;
        mesh->sharedBlendIndexToBoneIndexMap.assign( 1, hipHandle );
    }

    // the triangles in 'subMeshCount' runs, one per submesh
    const GUCEF::vector< UInt32 >& triangles = sheet.simTriangles;
    const UInt32 triangleCount = (UInt32) ( triangles.size() / 3 );
    for ( UInt32 s=0; s<subMeshCount; ++s )
    {
        Ogre::SubMesh* subMesh = mesh->createSubMesh();
        subMesh->useSharedVertices = shared;
        if ( !shared )
        {
            if ( 0 == s )
                subMesh->vertexData = data;
            else
                subMesh->vertexData = data->clone( true, &buffers );
            subMesh->blendIndexToBoneIndexMap.assign( 1, hipHandle );
        }
        const UInt32 first = triangleCount * s / subMeshCount, last = triangleCount * ( s + 1 ) / subMeshCount;
        GUCEF::vector< UInt16 > indices( triangles.begin() + first * 3, triangles.begin() + last * 3 );
        subMesh->indexData->indexStart = 0;
        subMesh->indexData->indexCount = indices.size();
        subMesh->indexData->indexBuffer = buffers.createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, indices.size(), Ogre::HBU_GPU_ONLY, true );
        subMesh->indexData->indexBuffer->writeData( 0, indices.size() * sizeof( UInt16 ), &indices[ 0 ], true );
    }
    mesh->_setBounds( Ogre::AxisAlignedBox( Ogre::Vector3( -1, 0, -1 ), Ogre::Vector3( 2, 3, 2 ) ), false );
    mesh->_setBoundingSphereRadius( 3.0f );
    mesh->setSkeletonName( CreatureSkeletonName );
    return mesh;
}

/** A group of 'strands' strands of 'points' points: point i of strand s is at ( 0.1 s, 1 + 0.1 i, z ), 'guide' is the guide strand, -1 for none */
static TGroup
MakeGroup( const char* name, UInt32 strands, UInt32 points, Int32 guide, Float32 z )
{
    TGroup g;
    g.name = name;
    g.material = CORE::CString( name ) + "Material";
    g.width = 0.01f;
    g.widthOverride = false;
    g.rootScale = 1.0f;
    g.tipScale = 0.5f;
    for ( UInt32 s=0; s<strands; ++s )
    {
        g.strandFirstPoint.push_back( s * points );
        g.strandPointCount.push_back( points );
        g.rootUVs.push_back( (Float32) s ); g.rootUVs.push_back( (Float32) s + 0.5f );
        g.guide.push_back( (Int32) s == guide ? 1 : 0 );
        for ( UInt32 i=0; i<points; ++i )
        {
            g.points.push_back( 0.1f * s ); g.points.push_back( 1.0f + 0.1f * i ); g.points.push_back( z );
        }
    }
    return g;
}

/** Binds every strand of the group to the joints 'a' and 'b' with the weights 'weightA' and 1 - weightA */
static void
BindGroup( TGroup& g, UInt32 a, UInt32 b, Float32 weightA )
{
    g.bindInfluences = 2;
    for ( size_t s=0; s<g.strandFirstPoint.size(); ++s )
    {
        g.bindTriangles.push_back( 0 );
        g.bindBarycentrics.push_back( 1.0f ); g.bindBarycentrics.push_back( 0.0f ); g.bindBarycentrics.push_back( 0.0f );
        g.bindJoints.push_back( a ); g.bindJoints.push_back( b );
        g.bindWeights.push_back( weightA ); g.bindWeights.push_back( 1.0f - weightA );
    }
}

static void
AddLod( TContent& c, Float32 screenSize, Float32 curve, Float32 vertex, Float32 thickness, bool visible, UInt32 sourceLod )
{
    CHairStrandsDefinition::SLod lod;
    lod.screenSize = screenSize;
    lod.curveDecimation = curve;
    lod.vertexDecimation = vertex;
    lod.thicknessScale = thickness;
    lod.visible = visible;
    lod.sourceLod = sourceLod;
    c.lods.push_back( lod );
}

/**
 *  A groom bound to the mesh 'mesh' with the joints Head (0) and Tail1 (1). Group "front": 6 strands of 4 points, strand 2 is a guide, all on Head.
 *  Group "back": 2 strands of 3 points, on Head 0.25 and Tail1 0.75. Levels: 0 keeps all, 1 keeps 0.6 of the strands and 0.5 of the points at twice
 *  the thickness, 2 is hidden.
 */
GUCEF::ANIMATION::CHairStrandsDefinition::SContent
MakeBoundGroom( const GUCEF::CORE::CString& mesh )
{
    TContent c;
    c.name = "groom";
    c.bindMesh = mesh;
    c.bindSubMesh = 0;
    c.boneNames.push_back( "Head" );
    c.boneNames.push_back( "Tail1" );
    TGroup front = MakeGroup( "front", 6, 4, 2, 0.0f );
    BindGroup( front, 0, 1, 1.0f );
    TGroup back = MakeGroup( "back", 2, 3, -1, 0.5f );
    BindGroup( back, 0, 1, 0.25f );
    back.guide.clear();
    c.groups.push_back( front );
    c.groups.push_back( back );
    AddLod( c, 1.0f, 1.0f, 1.0f, 1.0f, true, 0 );
    AddLod( c, 0.5f, 0.6f, 0.5f, 2.0f, true, 1 );
    AddLod( c, 0.2f, 1.0f, 1.0f, 1.0f, false, 2 );
    return c;
}

/** A groom that is not bound, 1 strand of 3 points, on the node 'nodeName' */
GUCEF::ANIMATION::CHairStrandsDefinition::SContent
MakeLooseGroom( const char* nodeName )
{
    TContent c;
    c.name = "loose";
    c.nodeName = nodeName;
    c.groups.push_back( MakeGroup( "loose", 1, 3, -1, 0.0f ) );
    return c;
}

