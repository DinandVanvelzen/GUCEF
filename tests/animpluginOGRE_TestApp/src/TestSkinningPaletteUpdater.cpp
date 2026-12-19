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

#include <math.h>
#include <string.h>

#include "Ogre.h"
#include "OgreShaderGenerator.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "pluginglueOGRE_CSkinningLayout.h"
#include "pluginglueOGRE_CSkinningPaletteTexture.h"
#include "pluginglueOGRE_CGucefSkinningSubRenderState.h"
#include "animpluginOGRE_COgreSkinningPaletteUpdater.h"

#include "TestOgreAnimSupport.h"
#include "TestSkinningPaletteUpdater.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CSkinningPaletteTexture TPalette;
typedef PLUGINGLUE::OGRE::CGucefSkinningSubRenderState TState;

/** Whether the matrices of the palette block equal those of the skeleton by bone handle */
bool
BlockEqualsSkeleton( const TPalette& palette, UInt32 base, Ogre::Entity& entity, Float32 tolerance )
{
    const size_t bones = entity.getSkeleton()->getNumBones();
    GUCEF::vector< Ogre::Affine3 > matrices( bones );
    entity.getSkeleton()->_getBoneMatrices( &matrices[ 0 ] );
    for ( size_t b=0; b<bones; ++b )
    {
        Float32 rows[ 12 ];
        if ( !palette.GetMatrix( base + (UInt32) b, rows ) )
            return false;
        for ( UInt32 r=0; r<3; ++r )
            for ( UInt32 c=0; c<4; ++c )
                if ( fabsf( rows[ 4 * r + c ] - (Float32) matrices[ b ][ r ][ c ] ) > tolerance )
                    return false;
    }
    return true;
}


const UInt32 GridSide = 9;
const UInt32 ViewSize = 128;

/** The position of vertex ( x, y ) of the grid: 2 by 2 metres in the plane z = 0 around the hip of the test creature */
void
GridPosition( UInt32 x, UInt32 y, Float32 position[ 3 ] )
{
    position[ 0 ] = 2.0f * x / ( GridSide - 1 ) - 1.0f;
    position[ 1 ] = 2.0f * y / ( GridSide - 1 );
    position[ 2 ] = 0.0f;
}

/**
 *  A mesh of the grid. Skinned: the vertex layout of GUCEF_Skinning, two influences per vertex (bone 'handleA' to bone
 *  'handleB' from the left to the right edge), on the skeleton of the creature. Else the positions and normals given.
 */
Ogre::MeshPtr
MakeGrid( const char* name, bool skinned, UInt16 handleA, UInt16 handleB, const GUCEF::vector< Float32 >* positions, const GUCEF::vector< Float32 >* normals )
{
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, CreatureGroup );
    Ogre::SubMesh* subMesh = mesh->createSubMesh();
    subMesh->useSharedVertices = false;
    Ogre::HardwareBufferManagerBase& buffers = *mesh->getHardwareBufferManager();
    Ogre::VertexData* data = OGRE_NEW Ogre::VertexData( &buffers );
    subMesh->vertexData = data;
    data->vertexCount = GridSide * GridSide;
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
    GUCEF::vector< UInt8 > bytes( stride * GridSide * GridSide, 0 );
    for ( UInt32 y=0; y<GridSide; ++y )
    {
        for ( UInt32 x=0; x<GridSide; ++x )
        {
            const UInt32 v = y * GridSide + x;
            UInt8* at = &bytes[ v * stride ];
            Float32 position[ 3 ], normal[ 3 ] = { 0.0f, 0.0f, 1.0f };
            GridPosition( x, y, position );
            memcpy( at, GUCEF_NULL != positions ? &(*positions)[ v * 3 ] : position, 12 );
            memcpy( at + 12, GUCEF_NULL != normals ? &(*normals)[ v * 3 ] : normal, 12 );
            if ( skinned )
            {
                const UInt16 handles[ 4 ] = { handleA, handleB, 0, 0 };
                const Float32 weightB = (Float32) x / ( GridSide - 1 );
                const Float32 weights[ 4 ] = { 1.0f - weightB, weightB, 0.0f, 0.0f };
                memcpy( at + 24, handles, 8 );
                memcpy( at + 32, weights, 16 );
            }
        }
    }
    Ogre::HardwareVertexBufferSharedPtr buffer = buffers.createVertexBuffer( stride, GridSide * GridSide, Ogre::HBU_GPU_ONLY, true );
    buffer->writeData( 0, bytes.size(), &bytes[ 0 ], true );
    data->vertexBufferBinding->setBinding( 0, buffer );
    GUCEF::vector< UInt16 > indices;
    for ( UInt32 y=0; y+1<GridSide; ++y )
        for ( UInt32 x=0; x+1<GridSide; ++x )
        {
            const UInt16 i = (UInt16) ( y * GridSide + x );
            const UInt16 quad[ 6 ] = { i, (UInt16) ( i + 1 ), (UInt16) ( i + GridSide ), (UInt16) ( i + 1 ), (UInt16) ( i + GridSide + 1 ), (UInt16) ( i + GridSide ) };
            indices.insert( indices.end(), quad, quad + 6 );
        }
    subMesh->indexData->indexStart = 0;
    subMesh->indexData->indexCount = indices.size();
    subMesh->indexData->indexBuffer = buffers.createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, indices.size(), Ogre::HBU_GPU_ONLY, true );
    subMesh->indexData->indexBuffer->writeData( 0, indices.size() * sizeof( UInt16 ), &indices[ 0 ], true );
    mesh->_setBounds( Ogre::AxisAlignedBox( Ogre::Vector3( -3, -2, -3 ), Ogre::Vector3( 3, 4, 3 ) ), false );
    mesh->_setBoundingSphereRadius( 6.0f );
    if ( skinned )
        mesh->setSkeletonName( CreatureSkeletonName );
    return mesh;
}

void
ParseMaterial( const Ogre::String& name, const Ogre::String& skinning )
{
    const Ogre::String script = "material " + name + "\n{\n technique\n {\n  pass\n  {\n   lighting on\n   cull_hardware none\n   cull_software none\n"
                                "   ambient 0.2 0.2 0.2 1\n   diffuse 0.8 0.6 0.4 1\n   specular 0 0 0 1 0\n   rtshader_system\n   {\n    lighting_stage per_pixel\n" + skinning + "   }\n  }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, CreatureGroup );
}

/** The CPU reference of GUCEF_Skinning: the weighted matrices of the bones (by handle) move the grid positions and normals */
void
SkinGridOnCpu( Ogre::Entity& entity, UInt16 handleA, UInt16 handleB, GUCEF::vector< Float32 >& positions, GUCEF::vector< Float32 >& normals )
{
    GUCEF::vector< Ogre::Affine3 > matrices( entity.getSkeleton()->getNumBones() );
    entity.getSkeleton()->_getBoneMatrices( &matrices[ 0 ] );
    positions.resize( GridSide * GridSide * 3 );
    normals.resize( GridSide * GridSide * 3 );
    for ( UInt32 y=0; y<GridSide; ++y )
    {
        for ( UInt32 x=0; x<GridSide; ++x )
        {
            const UInt32 v = y * GridSide + x;
            Float32 p[ 3 ];
            GridPosition( x, y, p );
            const Float32 weightB = (Float32) x / ( GridSide - 1 );
            const Float32 weights[ 2 ] = { 1.0f - weightB, weightB };
            const Ogre::Affine3* both[ 2 ] = { &matrices[ handleA ], &matrices[ handleB ] };
            Float32 n[ 3 ] = { 0.0f, 0.0f, 0.0f };
            Float32 q[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 k=0; k<2; ++k )
                for ( UInt32 r=0; r<3; ++r )
                {
                    q[ r ] += weights[ k ] * (Float32) ( (*both[ k ])[ r ][ 0 ] * p[ 0 ] + (*both[ k ])[ r ][ 1 ] * p[ 1 ] + (*both[ k ])[ r ][ 2 ] * p[ 2 ] + (*both[ k ])[ r ][ 3 ] );
                    n[ r ] += weights[ k ] * (Float32) (*both[ k ])[ r ][ 2 ];
                }
            const Float32 length = sqrtf( n[ 0 ] * n[ 0 ] + n[ 1 ] * n[ 1 ] + n[ 2 ] * n[ 2 ] );
            for ( UInt32 r=0; r<3; ++r )
            {
                positions[ v * 3 + r ] = q[ r ];
                normals[ v * 3 + r ] = n[ r ] / length;
            }
        }
    }
}

/** One picture of the scene from the front by a viewport of the material scheme 'scheme' */
void
RenderFront( Ogre::SceneManager& sceneManager, const char* scheme, const char* textureName, GUCEF::vector< UInt8 >& pixels )
{
    sceneManager.setAmbientLight( Ogre::ColourValue( 0.2f, 0.2f, 0.2f, 1 ) );
    Ogre::Camera* camera = sceneManager.createCamera( "renderCamera" );
    camera->setNearClipDistance( 0.5f );
    camera->setFarClipDistance( 100.0f );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Radian( 0.8f ) );
    Ogre::SceneNode* cameraNode = sceneManager.getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, 1, 5 ) );
    cameraNode->attachObject( camera );
    Ogre::Light* light = sceneManager.createLight( Ogre::Light::LT_DIRECTIONAL );
    light->setDiffuseColour( Ogre::ColourValue( 0.9f, 0.9f, 0.9f ) );
    light->setSpecularColour( Ogre::ColourValue::Black );
    Ogre::SceneNode* lightNode = sceneManager.getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( light );
    lightNode->setDirection( Ogre::Vector3( -0.4f, -0.5f, -1.0f ).normalisedCopy(), Ogre::Node::TS_WORLD );
    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( textureName, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewSize, ViewSize, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
    Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    Ogre::Viewport* viewport = target->addViewport( camera );
    viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( scheme );
    for ( UInt32 i=0; i<2; ++i )
    {
        Ogre::Root::getSingleton()._fireFrameStarted();
        target->update();
    }
    pixels.assign( (size_t) ViewSize * ViewSize * 4, 0 );
    target->copyContentsToMemory( Ogre::Box( 0, 0, ViewSize, ViewSize ), Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( texture );
    sceneManager.destroyCamera( camera );
    sceneManager.destroyLight( light );
}

/** The pixels that are not background in either picture, and of those the ones that differ by more than 'tolerance' in a channel */
void
ComparePictures( const GUCEF::vector< UInt8 >& a, const GUCEF::vector< UInt8 >& b, UInt32 tolerance, UInt32& different, UInt32& covered )
{
    different = 0;
    covered = 0;
    for ( size_t p=0; p<(size_t) ViewSize * ViewSize; ++p )
    {
        bool isCovered = false, isDifferent = false;
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 va = a[ p * 4 + c ], vb = b[ p * 4 + c ];
            if ( va > 8 || vb > 8 )
                isCovered = true;
            if ( (UInt32) ( va > vb ? va - vb : vb - va ) > tolerance )
                isDifferent = true;
        }
        covered += isCovered ? 1 : 0;
        different += isDifferent ? 1 : 0;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSkinningPaletteUpdaterTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "SkinningPaletteUpdater: the matrices of the bones by handle are in the palette, follow a posed bone, and blocks are handed out and returned per entity" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* first = sceneManager->createEntity( "creature1", CreatureMeshName, CreatureGroup );
        Ogre::Entity* second = sceneManager->createEntity( "creature2", CreatureMeshName, CreatureGroup );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( first );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( second );
        ASSERT_TRUE( first->hasSkeleton() && second->hasSkeleton() );

        TPalette palette( 64, "SkinningPaletteUpdaterTest" );
        ASSERT_TRUE( palette.CreateTexture( CreatureGroup ) );
        ANIMPLUGINOGRE::COgreSkinningPaletteUpdater updaterA, updaterB;
        ASSERT_FALSE( updaterA.IsBound() );
        ASSERT_TRUE( updaterA.Bind( first, palette ) && updaterB.Bind( second, palette ) );
        ASSERT_TRUE( updaterA.IsBound() && TestBoneCount == updaterA.GetBoneCount() && TestBoneCount == updaterB.GetBoneCount() );
        ASSERT_TRUE( updaterA.GetBase() != updaterB.GetBase() && 2 * TestBoneCount == palette.GetAllocated() );
        ASSERT_TRUE( first->getListener() == &updaterA && second->getListener() == &updaterB );

        // the base of the block is on the renderables
        UInt32 base = 99999;
        ASSERT_TRUE( TState::GetPaletteBase( *first->getSubEntity( 0 ), base ) && base == updaterA.GetBase() );
        ASSERT_TRUE( TState::GetPaletteBase( *second->getSubEntity( 0 ), base ) && base == updaterB.GetBase() );

        // the bind pose: bone matrices are identity
        ASSERT_TRUE( BlockEqualsSkeleton( palette, updaterA.GetBase(), *first, 1.0e-5f ) );
        // a posed bone changes its matrix and the matrices of the bones below it, and only in the block of its entity
        Ogre::Bone* tail = first->getSkeleton()->getBone( "Tail1" );
        tail->setManuallyControlled( true );
        tail->setOrientation( Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_X ) );
        Float32 before[ 12 ], after[ 12 ], other[ 12 ];
        ASSERT_TRUE( palette.GetMatrix( updaterA.GetBase() + tail->getHandle(), before ) );
        ASSERT_TRUE( updaterA.Update() );
        ASSERT_TRUE( palette.GetMatrix( updaterA.GetBase() + tail->getHandle(), after ) );
        ASSERT_TRUE( 0 != memcmp( before, after, sizeof( before ) ) );
        ASSERT_TRUE( BlockEqualsSkeleton( palette, updaterA.GetBase(), *first, 1.0e-5f ) );
        ASSERT_TRUE( palette.GetMatrix( updaterB.GetBase() + tail->getHandle(), other ) && 0 == memcmp( before, other, sizeof( before ) ) );
        ASSERT_TRUE( BlockEqualsSkeleton( palette, updaterB.GetBase(), *second, 1.0e-5f ) );
        ASSERT_TRUE( 0 == palette.GetDirtyRowCount() );     // uploaded

        // Ogre calls the listener when it renders the entity: that updates the block too
        tail->setOrientation( Ogre::Quaternion( Ogre::Degree( 180 ), Ogre::Vector3::UNIT_X ) );
        {
            Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
            const Ogre::String active = materials.getActiveScheme();
            materials.setActiveScheme( Ogre::MSN_SHADERGEN );
            const bool rendered = updaterA.objectRendering( first, GUCEF_NULL );
            materials.setActiveScheme( active );
            ASSERT_TRUE( rendered );
        }
        ASSERT_TRUE( BlockEqualsSkeleton( palette, updaterA.GetBase(), *first, 1.0e-5f ) );

        // a viewport on a material scheme that is not one of the shader generator would draw the entity skinned in software from the
        // vertex layout of GUCEF_Skinning: a bound entity is not drawn there (the scheme is the active one while a viewport renders)
        {
            Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
            const Ogre::String active = materials.getActiveScheme();
            ASSERT_TRUE( GUCEF_NULL != Ogre::RTShader::ShaderGenerator::getSingletonPtr() );
            materials.setActiveScheme( Ogre::MaterialManager::DEFAULT_SCHEME_NAME );
            const bool onDefault = updaterA.objectRendering( first, GUCEF_NULL );
            materials.setActiveScheme( Ogre::MSN_SHADERGEN );
            const bool onShaderGenerator = updaterA.objectRendering( first, GUCEF_NULL );
            materials.setActiveScheme( active );
            ASSERT_FALSE( onDefault );
            ASSERT_TRUE( onShaderGenerator );
        }

        // one listener per entity: a second binder is refused and leaves the first alone
        ANIMPLUGINOGRE::COgreSkinningPaletteUpdater intruder;
        const UInt32 allocated = palette.GetAllocated();
        ASSERT_FALSE( intruder.Bind( first, palette ) );
        ASSERT_FALSE( intruder.IsBound() );
        ASSERT_TRUE( allocated == palette.GetAllocated() && first->getListener() == &updaterA );

        // unbind returns the block and clears the bindings and the listener
        updaterA.Unbind();
        ASSERT_FALSE( updaterA.IsBound() );
        ASSERT_TRUE( GUCEF_NULL == first->getListener() && TestBoneCount == palette.GetAllocated() );
        ASSERT_FALSE( TState::GetPaletteBase( *first->getSubEntity( 0 ), base ) );
        ASSERT_TRUE( intruder.Bind( first, palette ) );     // and the entity can be bound again, to the freed block
        intruder.Unbind();
        tail->setManuallyControlled( false );

        // a palette without room refuses and binds nothing (the entity has no listener of another binder then, so the room is the reason)
        updaterB.Unbind();
        ASSERT_TRUE( GUCEF_NULL == second->getListener() );
        TPalette small( 4, "SkinningPaletteUpdaterSmall" );
        ASSERT_TRUE( small.CreateTexture( CreatureGroup ) );
        ANIMPLUGINOGRE::COgreSkinningPaletteUpdater tooBig;
        ASSERT_FALSE( tooBig.Bind( second, small ) );
        ASSERT_FALSE( tooBig.IsBound() );
        ASSERT_TRUE( 0 == small.GetAllocated() && GUCEF_NULL == second->getListener() );

        // an entity without a skeleton is refused
        Ogre::ManualObject* quad = sceneManager->createManualObject( "quadWithoutSkeleton" );
        quad->begin( "BaseWhiteNoLighting", Ogre::RenderOperation::OT_TRIANGLE_LIST, Ogre::RGN_INTERNAL );
        quad->position( 0, 0, 0 ); quad->position( 1, 0, 0 ); quad->position( 0, 1, 0 );
        quad->triangle( 0, 1, 2 );
        quad->end();
        Ogre::MeshPtr quadMesh = quad->convertToMesh( "SkinningPaletteUpdaterQuad", CreatureGroup );
        Ogre::Entity* quadEntity = sceneManager->createEntity( "quadEntity", quadMesh );
        ASSERT_FALSE( quadEntity->hasSkeleton() );
        ANIMPLUGINOGRE::COgreSkinningPaletteUpdater noSkeleton;
        ASSERT_FALSE( noSkeleton.Bind( quadEntity, palette ) );
        ASSERT_FALSE( noSkeleton.Bind( GUCEF_NULL, palette ) );

        // the largest skeleton, 1024 bones (the limit of Ogre itself: it refuses a 1025th), takes a block of 1024 when the palette has the room
        Ogre::SkeletonPtr big = Ogre::SkeletonManager::getSingleton().create( "SkinningPaletteUpdaterBig", CreatureGroup, true );
        for ( UInt32 b=0; b<(UInt32) PLUGINGLUE::OGRE::CSkinningLayout::MaxBones; ++b )
            big->createBone( b );
        bool refusedByOgre = false;
        try
        {
            big->createBone( 1024 );
        }
        catch ( const Ogre::Exception& )
        {
            refusedByOgre = true;
        }
        ASSERT_TRUE( refusedByOgre );
        ParseMaterial( "SkinningPaletteUpdaterBigMaterial", "" );
        Ogre::ManualObject* triangle = sceneManager->createManualObject( "triangleWithBigSkeleton" );
        triangle->begin( "SkinningPaletteUpdaterBigMaterial", Ogre::RenderOperation::OT_TRIANGLE_LIST, CreatureGroup );
        triangle->position( 0, 0, 0 ); triangle->position( 1, 0, 0 ); triangle->position( 0, 1, 0 );
        triangle->triangle( 0, 1, 2 );
        triangle->end();
        Ogre::MeshPtr bigMesh = triangle->convertToMesh( "SkinningPaletteUpdaterBigMesh", CreatureGroup );
        bigMesh->setSkeletonName( "SkinningPaletteUpdaterBig" );
        Ogre::Entity* bigEntity = sceneManager->createEntity( "bigEntity", bigMesh );
        ASSERT_TRUE( bigEntity->hasSkeleton() && 1024 == bigEntity->getSkeleton()->getNumBones() );
        TPalette small2( 1000, "SkinningPaletteUpdaterSmall2" );
        ANIMPLUGINOGRE::COgreSkinningPaletteUpdater tooMany;
        ASSERT_FALSE( tooMany.Bind( bigEntity, small2 ) );
        ASSERT_TRUE( 0 == small2.GetAllocated() && GUCEF_NULL == bigEntity->getListener() );
        TPalette large( 4096, "SkinningPaletteUpdaterLarge" );
        ASSERT_TRUE( large.CreateTexture( CreatureGroup ) );
        ANIMPLUGINOGRE::COgreSkinningPaletteUpdater largest;
        ASSERT_TRUE( largest.Bind( bigEntity, large ) && 1024 == largest.GetBoneCount() && 1024 == large.GetAllocated() );
        largest.Unbind();
        ASSERT_TRUE( 0 == large.GetAllocated() );
        large.DestroyTexture();

        updaterB.Unbind();
        palette.DestroyTexture();
        small.DestroyTexture();
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        DropOgreGroup( CreatureGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SkinningPaletteUpdater test: " << e.getDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkinningPaletteUpdater: a posed GUCEF_Skinning entity rendered on the shader generator scheme equals the CPU skinned mesh, on the default scheme it is refused loudly" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        // the bones of the creature: Hip and Tail1 carry the grid
        Ogre::SkeletonPtr skeleton = Ogre::static_pointer_cast< Ogre::Skeleton >( Ogre::SkeletonManager::getSingleton().load( CreatureSkeletonName, CreatureGroup ) );
        const UInt16 hip = skeleton->getBone( "Hip" )->getHandle();
        const UInt16 tail = skeleton->getBone( "Tail1" )->getHandle();
        MakeGrid( "SkinningUpdaterGridGpu", true, hip, tail, GUCEF_NULL, GUCEF_NULL );
        ParseMaterial( "SkinningUpdaterMatGpu", "    gucef_skinning influences 2 normals true palette \"SkinningUpdaterRenderPalette\"\n" );
        ParseMaterial( "SkinningUpdaterMatRef", "" );
        Ogre::Entity* entity = sceneManager->createEntity( "gridGpu", "SkinningUpdaterGridGpu", CreatureGroup );
        entity->setMaterialName( "SkinningUpdaterMatGpu", CreatureGroup );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( entity );
        ASSERT_TRUE( entity->hasSkeleton() );

        TPalette palette( 64, "SkinningUpdaterRenderPalette" );
        ASSERT_TRUE( palette.CreateTexture( CreatureGroup ) );
        ANIMPLUGINOGRE::COgreSkinningPaletteUpdater updater;
        // the materials get their technique of the shader generator when the first viewport on its scheme renders them: a first picture does that
        GUCEF::vector< UInt8 > warmUp;
        RenderFront( *sceneManager, Ogre::MSN_SHADERGEN.c_str(), "SkinningUpdaterWarmUp", warmUp );
        ASSERT_TRUE( updater.Bind( entity, palette ) );

        // the pose: the tail turns about x, the hip moves
        Ogre::Bone* tailBone = entity->getSkeleton()->getBone( "Tail1" );
        tailBone->setManuallyControlled( true );
        tailBone->setOrientation( Ogre::Quaternion( Ogre::Degree( 70 ), Ogre::Vector3::UNIT_X ) );
        Ogre::Bone* hipBone = entity->getSkeleton()->getBone( "Hip" );
        hipBone->setManuallyControlled( true );
        hipBone->setPosition( Ogre::Vector3( 0.2f, 1.0f, 0.1f ) );
        ASSERT_TRUE( updater.Update() );
        GUCEF::vector< Float32 > positions, normals;
        SkinGridOnCpu( *entity, hip, tail, positions, normals );
        MakeGrid( "SkinningUpdaterGridRef", false, 0, 0, &positions, &normals );
        Ogre::Entity* reference = sceneManager->createEntity( "gridRef", "SkinningUpdaterGridRef", CreatureGroup );
        reference->setMaterialName( "SkinningUpdaterMatRef", CreatureGroup );
        sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( reference );

        GUCEF::vector< UInt8 > gpu, cpu, refused, unposed;
        reference->setVisible( false );
        RenderFront( *sceneManager, Ogre::MSN_SHADERGEN.c_str(), "SkinningUpdaterGpu", gpu );
        RenderFront( *sceneManager, Ogre::MaterialManager::DEFAULT_SCHEME_NAME.c_str(), "SkinningUpdaterDefault", refused );
        entity->setVisible( false );
        reference->setVisible( true );
        RenderFront( *sceneManager, Ogre::MSN_SHADERGEN.c_str(), "SkinningUpdaterCpu", cpu );

        UInt32 different = 0, covered = 0, refusedDifferent = 0, refusedCovered = 0;
        ComparePictures( gpu, cpu, 6, different, covered );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SkinningPaletteUpdater render: " << covered << " pixels covered, " << different << " differ from the CPU skinned grid" );
        ASSERT_TRUE( covered > 1500 );
        ASSERT_TRUE( different * 200 <= covered );
        // the default scheme draws nothing of the entity, and the updater named the scheme
        ComparePictures( refused, refused, 0, refusedDifferent, refusedCovered );
        ASSERT_TRUE( 0 == refusedCovered );
        ASSERT_TRUE( updater.GetRefusedScheme() == Ogre::MaterialManager::DEFAULT_SCHEME_NAME.c_str() );

        // the pose is in the picture: the bind pose looks different
        tailBone->setOrientation( Ogre::Quaternion::IDENTITY );
        hipBone->setPosition( Ogre::Vector3( 0.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( updater.Update() );
        entity->setVisible( true );
        reference->setVisible( false );
        RenderFront( *sceneManager, Ogre::MSN_SHADERGEN.c_str(), "SkinningUpdaterBind", unposed );
        UInt32 poseDifferent = 0, poseCovered = 0;
        ComparePictures( gpu, unposed, 6, poseDifferent, poseCovered );
        ASSERT_TRUE( poseDifferent * 20 >= poseCovered );

        updater.Unbind();
        palette.DestroyTexture();
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        DropOgreGroup( CreatureGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SkinningPaletteUpdater render test: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
