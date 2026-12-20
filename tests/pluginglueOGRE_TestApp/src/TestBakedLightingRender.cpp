/*
 *  pluginglueOGRE_TestApp: Render tests of the baked lighting: the sub render state GucefBakedLighting and CBakedLightingBuilder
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

#include <math.h>
#include <exception>

#include "OgreException.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreMaterialManager.h"
#include "OgrePass.h"
#include "OgreSceneNode.h"
#include "OgreEntity.h"
#include "OgreManualObject.h"
#include "OgreMeshManager.h"
#include "OgreSubEntity.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreShaderGenerator.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H
#include "pluginglueOGRE_CBakedLightingBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CBakedLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#include "pluginglueOGRE_CInstancedCellRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyAmbientSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#include "pluginglueOGRE_CSceneLoaderHooks.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#include "pluginglueOGRE_CWindSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H ? */

#ifndef GUCEF_SFX_CFOLIAGEDEFINITION_H
#include "gucefSFX_CFoliageDefinition.h"
#define GUCEF_SFX_CFOLIAGEDEFINITION_H
#endif /* GUCEF_SFX_CFOLIAGEDEFINITION_H ? */

#include "OgreArchiveManager.h"
#include "OgreResourceGroupManager.h"
#include "CDynamicBuffer.h"
#include "CDynamicBufferAccess.h"
#include "CDStoreCodecRegistry.h"
#include "pluginglueOGRECOMMON_COgreIOAccessArchive.h"

#include "TestSupport.h"
#include "TestRenderScene.h"
#include "TestBakedLightingRender.h"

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

typedef MATERIAL::CBakedLightingDefinition TDefinition;
typedef MATERIAL::CBakedLightingData TData;
typedef PLUGINGLUE::OGRE::CBakedLightingBuilder TBuilder;
typedef PLUGINGLUE::OGRE::CBakedLightingSubRenderState TState;

/** A lit fixed function material with the diffuse colour 1 and nothing else: it shows the baked diffuse light as it is */
void
MakeWhiteMaterial( const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( name.STL_String(), RenderTestGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( true );
    pass->setAmbient( 1.0f, 1.0f, 1.0f );
    pass->setDiffuse( 1.0f, 1.0f, 1.0f, 1.0f );
    pass->setSpecular( 0.0f, 0.0f, 0.0f, 1.0f );
    pass->setSelfIllumination( 0.0f, 0.0f, 0.0f );
    pass->setCullingMode( Ogre::CULL_NONE );
    material->load();
}

/** A 2 x 2 texture of 8 bit texels: the upper row 'top', the lower row 'bottom' */
void
MakePage( const char* name, const UInt8 top[ 4 ], const UInt8 bottom[ 4 ] )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( name, RenderTestGroup, Ogre::TEX_TYPE_2D, 2, 2, 0, Ogre::PF_BYTE_RGBA );
    UInt8 texels[ 16 ];
    for ( UInt32 i=0; i<4; ++i )
        texels[ i ] = texels[ 4 + i ] = top[ i ], texels[ 8 + i ] = texels[ 12 + i ] = bottom[ i ];
    texture->getBuffer()->blitFromMemory( Ogre::PixelBox( 2, 2, 1, Ogre::PF_BYTE_RGBA, texels ) );
}

/** Makes the shader generator follow the lights of a scene manager for as long as it lives */
class CShaderGeneratorScene
{
    public:

    explicit CShaderGeneratorScene( Ogre::SceneManager* sceneManager )
        : m_sceneManager( sceneManager )
    {GUCEF_TRACE;

        Ogre::RTShader::ShaderGenerator::getSingleton().addSceneManager( m_sceneManager );
    }

    ~CShaderGeneratorScene()
    {GUCEF_TRACE;

        Ogre::RTShader::ShaderGenerator::getSingleton().removeSceneManager( m_sceneManager );
    }

    private:

    Ogre::SceneManager* m_sceneManager;
};

/** A square of AddOrientedSquare() moved to a scene node of the given name: bindings name their nodes */
Ogre::SceneNode*
NamedSquare( CLookTestScene& scene, const char* name, const char* material, const Ogre::Vector3& centre, const Ogre::Vector3& right, const Ogre::Vector3& up )
{GUCEF_TRACE;

    const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
    Ogre::SceneNode* square = scene.AddOrientedSquare( material, RenderTestGroup, 1.0f, centre, right, up, white );
    Ogre::SceneNode* named = scene.sceneManager->getRootSceneNode()->createChildSceneNode( name, square->_getDerivedPosition(), square->_getDerivedOrientation() );
    named->setScale( square->_getDerivedScale() );
    // as an entity: the builder binds the SubEntities of entities
    Ogre::ManualObject* manual = static_cast< Ogre::ManualObject* >( square->getAttachedObject( 0 ) );
    square->detachObject( manual );
    const Ogre::String meshName = Ogre::String( name ) + "/Mesh";
    manual->convertToMesh( meshName, RenderTestGroup );
    scene.sceneManager->destroyManualObject( manual );
    named->attachObject( scene.sceneManager->createEntity( name, meshName, RenderTestGroup ) );
    return named;
}

/** The binding of a node with a page, the lightmap coordinate fixed at the centre of the page */
TDefinition::CBinding
CentreBinding( const Ogre::SceneNode* node, Int32 page )
{GUCEF_TRACE;

    TDefinition::CBinding binding;
    binding.node = node->getName();
    binding.uvSet = 0;
    binding.page = page;
    const Float32 scaleBias[ 4 ] = { 0.0f, 0.0f, 0.5f, 0.5f };
    for ( UInt32 i=0; i<4; ++i )
        binding.scaleBias[ i ] = scaleBias[ i ];
    return binding;
}

Float64
CentreByte( const CLookTestScene& scene, UInt32 x, UInt32 channel )
{GUCEF_TRACE;

    return 0.25 * ( scene.Byte( x, 31, channel ) + scene.Byte( x, 32, channel ) + scene.Byte( x + 1, 31, channel ) + scene.Byte( x + 1, 32, channel ) );
}

/*-------------------------------------------------------------------------*/

void
TestLightmaps( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: a linear lightmap texel and an Unreal high quality page with a source basis against the CPU decode, the clone of the material, the custom parameters per SubEntity, the scene ambient left out and Remove" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/Lightmaps" );
            CShaderGeneratorScene registration( scene.sceneManager );
            scene.sceneManager->setAmbientLight( Ogre::ColourValue( 0.5f, 0.5f, 0.5f ) );
            MakeWhiteMaterial( "pluginglueOGRE_TestApp/BakedLighting/White" );
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            Ogre::SceneNode* linearNode = NamedSquare( scene, "Bake/linearNode", "pluginglueOGRE_TestApp/BakedLighting/White", Ogre::Vector3( -1.2f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            Ogre::SceneNode* unrealNode = NamedSquare( scene, "Bake/unrealNode", "pluginglueOGRE_TestApp/BakedLighting/White", Ogre::Vector3( 1.2f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            Ogre::SceneNode* plainNode = NamedSquare( scene, "Bake/plainNode", "pluginglueOGRE_TestApp/BakedLighting/White", Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );

            const UInt8 linear[ 4 ] = { 64, 128, 192, 255 };
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/Linear", linear, linear );
            const UInt8 l0[ 4 ] = { 200, 150, 100, 128 }, l1[ 4 ] = { 180, 90, 60, 40 };
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/UnrealHq", l0, l1 );

            TDefinition definition;
            definition.source = "unreal";
            definition.sourceAxes = "unreal";
            // scene x = source y, scene y = source z, scene z = source x
            const Float32 basis[ 9 ] = { 0, 1, 0, 0, 0, 1, 1, 0, 0 };
            for ( UInt32 i=0; i<9; ++i )
                definition.sourceBasis[ i ] = basis[ i ];
            TDefinition::CPage page;
            page.encoding = TDefinition::LIGHTMAPENCODING_LINEAR;
            page.texture = "pluginglueOGRE_TestApp/BakedLighting/Linear";
            page.width = page.height = 2;
            definition.pages.push_back( page );
            page.encoding = TDefinition::LIGHTMAPENCODING_UNREAL_HQ;
            page.texture = "pluginglueOGRE_TestApp/BakedLighting/UnrealHq";
            definition.pages.push_back( page );
            definition.bindings.push_back( CentreBinding( linearNode, 0 ) );
            TDefinition::CBinding unreal = CentreBinding( unrealNode, 1 );
            const Float32 scale0[ 4 ] = { 1.2f, 1.0f, 0.8f, 8.0f }, add0[ 4 ] = { 0.1f, 0.1f, 0.1f, -4.0f };
            const Float32 scale1[ 4 ] = { 0.5f, 0.5f, 0.5f, 0.0f }, add1[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.6f };
            for ( UInt32 i=0; i<4; ++i )
            {
                unreal.coefficientScale[ 0 ][ i ] = scale0[ i ];
                unreal.coefficientAdd[ 0 ][ i ] = add0[ i ];
                unreal.coefficientScale[ 1 ][ i ] = scale1[ i ];
                unreal.coefficientAdd[ 1 ][ i ] = add1[ i ];
            }
            definition.bindings.push_back( unreal );

            TBuilder builder;
            CORE::CString problem;
            const bool isApplied = builder.Apply( scene.sceneManager, definition, GUCEF_NULL, RenderTestGroup, problem );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: Apply: " << isApplied << " " << problem );
            ASSERT_TRUE( isApplied );
            if ( !isApplied )
                throw std::exception();
            ASSERT_TRUE( 2 == builder.GetCloneNames().size() );
            if ( 2 != builder.GetCloneNames().size() )
                throw std::exception();
            ASSERT_TRUE( builder.GetCloneNames()[ 0 ] == "pluginglueOGRE_TestApp/BakedLighting/White#bake0" );
            ASSERT_TRUE( builder.GetCloneNames()[ 1 ] == "pluginglueOGRE_TestApp/BakedLighting/White#bake1" );
            Ogre::SubEntity* unrealSub = static_cast< Ogre::Entity* >( unrealNode->getAttachedObject( 0 ) )->getSubEntity( 0 );
            ASSERT_TRUE( unrealSub->getMaterialName() == "pluginglueOGRE_TestApp/BakedLighting/White#bake1" );
            const Ogre::Vector4 a0 = unrealSub->getCustomParameter( TState::GetCustomParameterIndex( TState::SLOT_COEFFICIENT_ADD0 ) );
            const Ogre::Vector4 b2 = unrealSub->getCustomParameter( TState::GetCustomParameterIndex( TState::SLOT_SOURCE_BASIS + 2 ) );
            const Ogre::Vector4 sb = unrealSub->getCustomParameter( TState::GetCustomParameterIndex( TState::SLOT_LIGHTMAP_SCALE_BIAS ) );
            ASSERT_TRUE( a0 == Ogre::Vector4( 0.1f, 0.1f, 0.1f, -4.0f ) );
            ASSERT_TRUE( b2 == Ogre::Vector4( 0.0f, 1.0f, 0.0f, 0.0f ) );
            const Ogre::Vector4 b1 = unrealSub->getCustomParameter( TState::GetCustomParameterIndex( TState::SLOT_SOURCE_BASIS + 1 ) );
            ASSERT_TRUE( b1 == Ogre::Vector4( 1.0f, 0.0f, 0.0f, 1.0f ) );
            ASSERT_TRUE( sb == Ogre::Vector4( 0.0f, 0.0f, 0.5f, 0.5f ) );
            Ogre::MaterialPtr clone = Ogre::MaterialManager::getSingleton().getByName( builder.GetCloneNames()[ 0 ].STL_String(), RenderTestGroup );
            ASSERT_TRUE( clone && clone->getTechnique( 0 )->getPass( 0 )->getAmbient() == Ogre::ColourValue::Black );

            scene.Draw( GUCEF_NULL );
            scene.Draw( GUCEF_NULL );

            // the CPU decode: Unreal high quality with the world normal +z in the source axes ( 1, 0, 0 )
            Float64 expected[ 2 ][ 3 ];
            for ( UInt32 c=0; c<3; ++c )
                expected[ 0 ][ c ] = linear[ c ] / 255.0;
            const Float64 sourceNormal[ 3 ] = { 1.0, 0.0, 0.0 };
            Float64 logL = l0[ 3 ] / 255.0 + l1[ 3 ] / 255.0 / 255.0 - 0.5 / 255.0;
            logL = logL * scale0[ 3 ] + add0[ 3 ];
            const Float64 luminance = ::pow( 2.0, logL ) - 0.01858136;
            Float64 sh[ 4 ];
            for ( UInt32 i=0; i<4; ++i )
                sh[ i ] = l1[ i ] / 255.0 * scale1[ i ] + add1[ i ];
            const Float64 directionality = std::max( 0.0, sh[ 0 ] * sourceNormal[ 1 ] + sh[ 1 ] * sourceNormal[ 2 ] + sh[ 2 ] * sourceNormal[ 0 ] + sh[ 3 ] );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float64 t = l0[ c ] / 255.0;
                expected[ 1 ][ c ] = ( t * t * scale0[ c ] + add0[ c ] ) * luminance * directionality;
            }
            const UInt32 columns[ 2 ] = { 17, 44 };
            Float64 largest = 0.0;
            for ( UInt32 s=0; s<2; ++s )
            {
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float64 gpu = CentreByte( scene, columns[ s ], c );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: square " << s << " channel " << c << ": GPU " << gpu << ", CPU " << 255.0 * expected[ s ][ c ] );
                    largest = std::max( largest, ::fabs( gpu - 255.0 * std::min( expected[ s ][ c ], 1.0 ) ) );
                }
            }
            // the plain square shows the scene ambient
            const Float64 plain = CentreByte( scene, 31, 0 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: lightmaps: largest error " << largest << " of 255, plain square " << plain );
            ASSERT_TRUE( largest <= 2.0 );
            ASSERT_TRUE( plain > 40.0 );

            builder.Remove();
            ASSERT_TRUE( unrealSub->getMaterialName() == "pluginglueOGRE_TestApp/BakedLighting/White" );
            ASSERT_FALSE( Ogre::MaterialManager::getSingleton().resourceExists( "pluginglueOGRE_TestApp/BakedLighting/White#bake0", RenderTestGroup ) );
            ASSERT_TRUE( GUCEF_NULL != plainNode );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Baked lighting tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestProbes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: a light probe of known harmonics lights squares of several normals as CSphericalHarmonicsL2::EvaluateIrradiance, a binding without a lightmap and a movable entity" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/Probes" );
            CShaderGeneratorScene registration( scene.sceneManager );
            MakeWhiteMaterial( "pluginglueOGRE_TestApp/BakedLighting/ProbeWhite" );
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Ogre::Vector3 normals[ 3 ] = { Ogre::Vector3( 0.0f, 0.0f, 1.0f ), Ogre::Vector3( 0.6f, 0.0f, 0.8f ), Ogre::Vector3( 0.0f, -0.6f, 0.8f ) };
            Ogre::SceneNode* nodes[ 3 ];
            for ( UInt32 i=0; i<3; ++i )
            {
                const Ogre::Vector3 helper = Ogre::Vector3::UNIT_Y;
                const Ogre::Vector3 n = normals[ i ];
                const Ogre::Vector3 up = ( helper - n * helper.dotProduct( n ) ).normalisedCopy();
                const CORE::CString name = "BakeProbe" + CORE::UInt32ToString( i );
                nodes[ i ] = NamedSquare( scene, name.C_String(), "pluginglueOGRE_TestApp/BakedLighting/ProbeWhite", Ogre::Vector3( -1.2f + 1.2f * i, 0.0f, 0.0f ), up.crossProduct( n ), up );
            }

            TData data;
            TData::CProbeField field;
            field.kind = TData::BLOCKKIND_SAMPLES;
            field.shEncoding = TData::SHENCODING_RADIANCE;
            const Float32 identity[ 9 ] = { 1, 0, 0, 0, 1, 0, 0, 0, 1 };
            for ( UInt32 i=0; i<9; ++i )
                field.basis[ i ] = identity[ i ];
            field.positions.push_back( 0.0f );
            field.positions.push_back( 0.0f );
            field.positions.push_back( 0.0f );
            field.radii.push_back( 100.0f );
            const Float32 red[ 9 ] = { 1.4f, 0.3f, 0.5f, -0.4f, 0.05f, 0.0f, 0.1f, 0.0f, -0.05f };
            for ( UInt32 c=0; c<3; ++c )
                for ( UInt32 i=0; i<9; ++i )
                    field.sh.push_back( red[ i ] * ( 1.0f - 0.25f * c ) );
            data.fields.push_back( field );
            TData::TBlockLocationVector fieldBlocks, biasBlocks;
            data.GetBlockLocations( fieldBlocks, biasBlocks );

            TDefinition definition;
            definition.source = "gucef";
            definition.sourceAxes = "scene";
            TDefinition::CProbeField probeField;
            probeField.kind = TDefinition::PROBEFIELDKIND_SAMPLES;
            probeField.offset = fieldBlocks[ 0 ].offset;
            probeField.length = fieldBlocks[ 0 ].length;
            definition.probesFile = "pluginglueOGRE_TestApp/BakedLighting/Probes.gupprobes";
            definition.probeFields.push_back( probeField );
            for ( UInt32 i=0; i<2; ++i )
            {
                TDefinition::CBinding binding;
                binding.node = nodes[ i ]->getName();
                binding.usesProbes = true;
                definition.bindings.push_back( binding );
            }

            TBuilder builder;
            CORE::CString problem;
            const bool isApplied = builder.Apply( scene.sceneManager, definition, &data, RenderTestGroup, problem );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: Apply: " << isApplied << " " << problem );
            ASSERT_TRUE( isApplied );
            if ( !isApplied )
                throw std::exception();
            ASSERT_TRUE( builder.AddMovable( static_cast< Ogre::Entity* >( nodes[ 2 ]->getAttachedObject( 0 ) ) ) );
            builder.Update();
            scene.Draw( GUCEF_NULL );
            scene.Draw( GUCEF_NULL );

            MATH::CSphericalHarmonicsL2 radiance;
            for ( UInt32 i=0; i<27; ++i )
                radiance.coefficients[ i ] = field.sh[ i ];
            const UInt32 columns[ 3 ] = { 17, 31, 44 };
            Float64 largest = 0.0;
            for ( UInt32 s=0; s<3; ++s )
            {
                const Ogre::Vector3 n = normals[ s ].normalisedCopy();
                Float32 rgb[ 3 ];
                radiance.EvaluateIrradiance( n.x, n.y, n.z, rgb );
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float64 gpu = CentreByte( scene, columns[ s ], c );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: probe, normal " << s << " channel " << c << ": GPU " << gpu << ", CPU " << 255.0 * rgb[ c ] );
                    largest = std::max( largest, ::fabs( gpu - 255.0 * std::min( std::max( (Float64) rgb[ c ], 0.0 ), 1.0 ) ) );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: probes: largest error " << largest << " of 255" );
            ASSERT_TRUE( largest <= 2.0 );
            builder.Remove();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Baked lighting tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/** A texture of 8 bit RGBA texels, rows from the top */
void
MakeImage( const char* name, UInt32 width, UInt32 height, const UInt8* texels )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( name, RenderTestGroup, Ogre::TEX_TYPE_2D, width, height, 0, Ogre::PF_BYTE_RGBA );
    texture->getBuffer()->blitFromMemory( Ogre::PixelBox( width, height, 1, Ogre::PF_BYTE_RGBA, const_cast< UInt8* >( texels ) ) );
}

/** A float cube texture of 16 x 16 texels per face: texels whose direction has x below 0 in 'negative', the others in 'positive' */
void
MakeTwoColourCube( const char* name, const Float32 positive[ 3 ], const Float32 negative[ 3 ] )
{GUCEF_TRACE;

    Ogre::TexturePtr cube = Ogre::TextureManager::getSingleton().createManual( name, RenderTestGroup, Ogre::TEX_TYPE_CUBE_MAP, 16, 16, 0, Ogre::PF_FLOAT32_RGBA );
    for ( UInt32 face=0; face<6; ++face )
    {
        Float32 texels[ 16 * 16 * 4 ];
        for ( UInt32 t=0; t<256; ++t )
        {
            // faces +X, -X, +Y, -Y, +Z, -Z; the column s of +Y, -Y and +Z grows with x, that of -Z against it
            const bool isLeftColumn = ( t % 16 ) < 8;
            bool isNegative = 1 == face;
            if ( 2 == face || 3 == face || 4 == face )
                isNegative = isLeftColumn;
            else if ( 5 == face )
                isNegative = !isLeftColumn;
            const Float32* colour = isNegative ? negative : positive;
            for ( UInt32 c=0; c<3; ++c )
                texels[ t * 4 + c ] = colour[ c ];
            texels[ t * 4 + 3 ] = 1.0f;
        }
        cube->getBuffer( face, 0 )->blitFromMemory( Ogre::PixelBox( 16, 16, 1, Ogre::PF_FLOAT32_RGBA, texels ) );
    }
}

/** A box reflection probe on a new scene node at 'centre' */
TDefinition::CReflectionProbe
BoxProbe( CLookTestScene& scene, const char* node, const Ogre::Vector3& centre, Float32 size, Float32 blend, Int32 priority, const char* cube )
{GUCEF_TRACE;

    scene.sceneManager->getRootSceneNode()->createChildSceneNode( node, centre );
    TDefinition::CReflectionProbe probe;
    probe.node = node;
    probe.shape = TDefinition::REFLECTIONSHAPE_BOX;
    for ( UInt32 a=0; a<3; ++a )
        probe.box[ a ] = size;
    probe.blend = blend;
    probe.priority = priority;
    probe.intensity = 1.0f;
    probe.cube = cube;
    probe.mips = TDefinition::MIPCONVENTION_FILAMENT;
    return probe;
}

/** A metal mirror of the metal roughness lighting: roughness 0 (the shader clamps it to its minimum), metalness 1 */
bool
MakeMirrorMaterial( const char* name )
{GUCEF_TRACE;

    if ( !MakePbrMaterial( name, RenderTestGroup, 1.0f, 0.0f ) )
        return false;
    Ogre::MaterialPtr metal = Ogre::MaterialManager::getSingleton().getByName( name, RenderTestGroup );
    if ( !metal )
        return false;
    metal->getTechnique( 0 )->getPass( 0 )->setSpecular( 0.0f, 1.0f, 0.0f, 1.0f );
    return true;
}

Float64
PixelByte( const CLookTestScene& scene, UInt32 x, UInt32 y, UInt32 channel )
{GUCEF_TRACE;

    return 0.5 * ( scene.Byte( x, y, channel ) + scene.Byte( x, y + 1, channel ) );
}

Float64
PixelHdr( const CLookTestScene& scene, UInt32 x, UInt32 y, UInt32 channel )
{GUCEF_TRACE;

    return 0.25 * ( scene.Hdr( x, y, channel ) + scene.Hdr( x, y + 1, channel ) + scene.Hdr( x + 1, y, channel ) + scene.Hdr( x + 1, y + 1, channel ) );
}

/*-------------------------------------------------------------------------*/

void
TestMixedLights( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: a mixed light on shadow mask channel 1 lights the lit half of a square as Ogre does and not the shadowed half (metal roughness and fixed function), a distance field channel with its penumbra scales it, an object without a shadow map keeps Ogre's light" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/Mixed" );
            CShaderGeneratorScene registration( scene.sceneManager );
            scene.sceneManager->setAmbientLight( Ogre::ColourValue::Black );
            ASSERT_TRUE( MakePbrMaterial( "pluginglueOGRE_TestApp/BakedLighting/MixedPbr", RenderTestGroup, 1.0f, 1.0f ) );
            MakeWhiteMaterial( "pluginglueOGRE_TestApp/BakedLighting/MixedWhite" );
            Ogre::MaterialPtr white = Ogre::MaterialManager::getSingleton().getByName( "pluginglueOGRE_TestApp/BakedLighting/MixedWhite", RenderTestGroup );
            white->getTechnique( 0 )->getPass( 0 )->setAmbient( 0.0f, 0.0f, 0.0f );
            const char* pbr = "pluginglueOGRE_TestApp/BakedLighting/MixedPbr";
            Ogre::SceneNode* maskNode = NamedSquare( scene, "BakeMixed/mask", pbr, Ogre::Vector3( -1.2f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            Ogre::SceneNode* fieldNode = NamedSquare( scene, "BakeMixed/field", pbr, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            NamedSquare( scene, "BakeMixed/plain", pbr, Ogre::Vector3( 1.2f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            Ogre::SceneNode* ffpNode = NamedSquare( scene, "BakeMixed/ffp", "pluginglueOGRE_TestApp/BakedLighting/MixedWhite", Ogre::Vector3( -1.2f, 1.2f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            Ogre::Light* light = scene.AddLight( Ogre::Light::LT_DIRECTIONAL, 0.7f, Ogre::Vector3( 0.0f, 0.0f, 10.0f ) );
            const CORE::CString lightNode = light->getParentSceneNode()->getName();

            // shadow mask: channel 1 lit in the left half, channel 0 the other way around; the distance field 0.6 everywhere
            UInt8 mask[ 8 * 2 * 4 ], field[ 4 * 4 ];
            for ( UInt32 t=0; t<16; ++t )
            {
                const bool isLeft = ( t % 8 ) < 4;
                mask[ t * 4 + 0 ] = isLeft ? 0 : 255;
                mask[ t * 4 + 1 ] = isLeft ? 255 : 0;
                mask[ t * 4 + 2 ] = mask[ t * 4 + 3 ] = 0;
            }
            for ( UInt32 i=0; i<16; ++i )
                field[ i ] = 153;
            MakeImage( "pluginglueOGRE_TestApp/BakedLighting/Mask", 8, 2, mask );
            MakeImage( "pluginglueOGRE_TestApp/BakedLighting/Field", 2, 2, field );

            // Ogre's light on every square
            scene.Draw( GUCEF_NULL );
            scene.Draw( GUCEF_NULL );
            const UInt32 columns[ 2 ] = { 15, 21 };
            Float64 maskBefore[ 2 ], ffpBefore[ 2 ];
            for ( UInt32 i=0; i<2; ++i )
            {
                maskBefore[ i ] = PixelByte( scene, columns[ i ], 31, 0 );
                ffpBefore[ i ] = PixelByte( scene, columns[ i ], 18, 0 );
            }
            const Float64 fieldBefore = PixelByte( scene, 31, 31, 0 ), plainBefore = PixelByte( scene, 45, 31, 0 );

            TDefinition definition;
            definition.source = "unity";
            definition.sourceAxes = "scene";
            TDefinition::CPage page;
            page.encoding = TDefinition::LIGHTMAPENCODING_SHADOWMASK;
            page.texture = "pluginglueOGRE_TestApp/BakedLighting/Mask";
            page.width = 8;
            page.height = 2;
            definition.pages.push_back( page );
            page.encoding = TDefinition::LIGHTMAPENCODING_SHADOW_DISTANCE_FIELD;
            page.texture = "pluginglueOGRE_TestApp/BakedLighting/Field";
            page.width = page.height = 2;
            definition.pages.push_back( page );
            TDefinition::CLight mixed;
            mixed.node = lightNode;
            mixed.bakeMode = TDefinition::BAKEMODE_MIXED;
            mixed.shadowChannel = 1;
            definition.lights.push_back( mixed );
            const Ogre::SceneNode* maskNodes[ 2 ] = { maskNode, ffpNode };
            for ( UInt32 i=0; i<3; ++i )
            {
                TDefinition::CBinding binding;
                binding.uvSet = 0;
                binding.node = i < 2 ? maskNodes[ i ]->getName() : fieldNode->getName();
                binding.shadowPage = i < 2 ? 0 : 1;
                const Float32 scaleBias[ 4 ] = { 1.0f, 1.0f, 0.0f, 0.0f };
                for ( UInt32 c=0; c<4; ++c )
                {
                    binding.shadowScaleBias[ c ] = scaleBias[ c ];
                    binding.invPenumbra[ c ] = 2.0f;
                }
                binding.channelLights[ 1 ] = lightNode;
                definition.bindings.push_back( binding );
            }
            TBuilder builder;
            CORE::CString problem;
            const bool isApplied = builder.Apply( scene.sceneManager, definition, GUCEF_NULL, RenderTestGroup, problem );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: Apply: " << isApplied << " " << problem );
            ASSERT_TRUE( isApplied );
            ASSERT_TRUE( light->getLightMask() == TBuilder::StationaryLightMask );
            scene.Draw( GUCEF_NULL );
            scene.Draw( GUCEF_NULL );

            Float64 maskAfter[ 2 ], ffpAfter[ 2 ];
            for ( UInt32 i=0; i<2; ++i )
            {
                maskAfter[ i ] = PixelByte( scene, columns[ i ], 31, 0 );
                ffpAfter[ i ] = PixelByte( scene, columns[ i ], 18, 0 );
            }
            const Float64 fieldAfter = PixelByte( scene, 31, 31, 0 ), plainAfter = PixelByte( scene, 45, 31, 0 );
            // the distance field: saturate( ( 0.6 - 0.5 ) x 2 + 0.5 ) = 0.7
            // the target holds sRGB encoded colours
            const Float64 fieldExpected = 255.0 * ::pow( 0.7 * ::pow( fieldBefore / 255.0, 2.2 ), 1.0 / 2.2 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: mixed light: metal roughness lit half " << maskAfter[ 0 ] << " (Ogre " << maskBefore[ 0 ]
                << "), shadowed half " << maskAfter[ 1 ] << " (Ogre " << maskBefore[ 1 ] << "); fixed function " << ffpAfter[ 0 ] << " (Ogre " << ffpBefore[ 0 ]
                << "), " << ffpAfter[ 1 ] << "; distance field " << fieldAfter << " (expected " << fieldExpected << "); plain " << plainAfter << " (Ogre " << plainBefore << ")" );
            ASSERT_TRUE( maskBefore[ 0 ] > 30.0 && ffpBefore[ 0 ] > 100.0 );
            ASSERT_TRUE( ::fabs( maskAfter[ 0 ] - maskBefore[ 0 ] ) <= 2.0 );
            ASSERT_TRUE( maskAfter[ 1 ] <= 1.0 );
            ASSERT_TRUE( ::fabs( ffpAfter[ 0 ] - ffpBefore[ 0 ] ) <= 2.0 );
            ASSERT_TRUE( ffpAfter[ 1 ] <= 1.0 );
            ASSERT_TRUE( ::fabs( fieldAfter - fieldExpected ) <= 2.0 );
            ASSERT_TRUE( ::fabs( plainAfter - plainBefore ) <= 1.0 );
            builder.Remove();
            ASSERT_TRUE( light->getLightMask() == 0xFFFFFFFF );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Baked lighting tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestReflections( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: a box projected two colour cube against the CPU box projection per pixel, the same cube without the projection, and the weights of two overlapping probes (Unity priority and blend) in the ratio of their colours" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/Reflections" );
            CShaderGeneratorScene registration( scene.sceneManager );
            scene.sceneManager->setAmbientLight( Ogre::ColourValue::Black );
            const char* mirror = "pluginglueOGRE_TestApp/BakedLighting/Mirror";
            ASSERT_TRUE( MakeMirrorMaterial( mirror ) );
            const Float32 red[ 3 ] = { 1.0f, 0.0f, 0.0f }, green[ 3 ] = { 0.0f, 1.0f, 0.0f };
            MakeTwoColourCube( "pluginglueOGRE_TestApp/BakedLighting/TwoColours", red, green );
            MakeTwoColourCube( "pluginglueOGRE_TestApp/BakedLighting/Red", red, red );
            MakeTwoColourCube( "pluginglueOGRE_TestApp/BakedLighting/Green", green, green );
            const Ogre::Vector3 centres[ 3 ] = { Ogre::Vector3( -1.2f, -0.8f, 0.0f ), Ogre::Vector3( 1.2f, -0.8f, 0.0f ), Ogre::Vector3( 0.0f, 1.2f, 0.0f ) };
            const char* names[ 3 ] = { "BakeReflect/projected", "BakeReflect/plain", "BakeReflect/weights" };
            Ogre::SceneNode* nodes[ 3 ];
            for ( UInt32 i=0; i<3; ++i )
                nodes[ i ] = NamedSquare( scene, names[ i ], mirror, centres[ i ], Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );

            TDefinition definition;
            definition.source = "unity";
            definition.sourceAxes = "scene";
            TDefinition::CReflectionProbe projected = BoxProbe( scene, "BakeReflect/probe0", centres[ 0 ], 1.6f, 0.0f, 0, "pluginglueOGRE_TestApp/BakedLighting/TwoColours" );
            projected.boxProjection = true;
            projected.captureOffset[ 0 ] = -0.2f;
            definition.reflectionProbes.push_back( projected );
            definition.reflectionProbes.push_back( BoxProbe( scene, "BakeReflect/probe1", centres[ 1 ], 1.6f, 0.0f, 0, "pluginglueOGRE_TestApp/BakedLighting/TwoColours" ) );
            // the weights: the first by priority with the influence 1 / 4 of its blend, the second takes ( 1 - 1 / 4 ) x 1
            definition.reflectionProbes.push_back( BoxProbe( scene, "BakeReflect/probe2", centres[ 2 ], 2.0f, 4.0f, 1, "pluginglueOGRE_TestApp/BakedLighting/Red" ) );
            definition.reflectionProbes.push_back( BoxProbe( scene, "BakeReflect/probe3", centres[ 2 ], 2.2f, 0.0f, 0, "pluginglueOGRE_TestApp/BakedLighting/Green" ) );
            for ( UInt32 i=0; i<3; ++i )
            {
                TDefinition::CBinding binding;
                binding.node = names[ i ];
                definition.bindings.push_back( binding );
            }
            TBuilder builder;
            CORE::CString problem;
            const bool isApplied = builder.Apply( scene.sceneManager, definition, GUCEF_NULL, RenderTestGroup, problem );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: Apply: " << isApplied << " " << problem );
            ASSERT_TRUE( isApplied );
            if ( !isApplied )
                throw std::exception();
            scene.Draw( GUCEF_NULL );
            scene.Draw( GUCEF_NULL );

            // per pixel of the two squares: the CPU reflection off the plane z = 0, box projected or not
            const Ogre::Vector3 eye = scene.cameraNode->_getDerivedPosition();
            UInt32 checked = 0, mismatches = 0, projectionMatters = 0, colours[ 2 ] = { 0, 0 };
            for ( UInt32 s=0; s<2; ++s )
            {
                const Ogre::Vector3 boxMin = centres[ s ] - Ogre::Vector3( 0.8f, 0.8f, 0.8f ), boxMax = centres[ s ] + Ogre::Vector3( 0.8f, 0.8f, 0.8f );
                const Ogre::Vector3 capture = centres[ s ] + Ogre::Vector3( 0 == s ? -0.2f : 0.0f, 0.0f, 0.0f );
                for ( UInt32 y=0; y<64; ++y )
                {
                    for ( UInt32 x=0; x<64; ++x )
                    {
                        const Ogre::Vector3 d = scene.PixelRay( x, y );
                        const Ogre::Vector3 p = eye + d * ( -eye.z / d.z );
                        if ( ::fabs( p.x - centres[ s ].x ) > 0.4f || ::fabs( p.y - centres[ s ].y ) > 0.4f )
                            continue;
                        const Ogre::Vector3 r( d.x, d.y, -d.z );
                        Ogre::Vector3 lookup = r;
                        if ( 0 == s )
                        {
                            Float32 t = 1e30f;
                            for ( UInt32 a=0; a<3; ++a )
                            {
                                if ( r[ a ] != 0.0f )
                                    t = std::min( t, ( ( r[ a ] > 0.0f ? boxMax[ a ] : boxMin[ a ] ) - p[ a ] ) / r[ a ] );
                            }
                            lookup = p + r * t - capture;
                            if ( ( lookup.x > 0.0f ) != ( r.x > 0.0f ) && ::fabs( r.x ) > 0.1f * ::fabs( r.z ) )
                                ++projectionMatters;
                        }
                        // away from the edge of the colours that the filtering of the cube blends
                        const Float32 lookupX = lookup.x;
                        if ( ::fabs( lookupX ) < 0.15f * std::max( ::fabs( lookup.y ), ::fabs( lookup.z ) ) )
                            continue;
                        const Float64 gpuRed = scene.Byte( x, y, 0 ), gpuGreen = scene.Byte( x, y, 1 );
                        const bool isRed = gpuRed > 4.0 * gpuGreen && gpuRed > 100.0;
                        const bool isGreen = gpuGreen > 4.0 * gpuRed && gpuGreen > 100.0;
                        ++checked;
                        if ( lookupX > 0.0f ? !isRed : !isGreen )
                        {
                            if ( mismatches < 6 )
                                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: reflection pixel " << x << " " << y << " of square " << s << ": GPU " << gpuRed << " " << gpuGreen << ", CPU lookup x " << lookupX );
                            ++mismatches;
                        }
                        ++colours[ lookupX > 0.0f ? 0 : 1 ];
                    }
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: reflections: " << checked << " pixels checked, " << mismatches << " not of the CPU colour, red "
                << colours[ 0 ] << ", green " << colours[ 1 ] << ", pixels where the projection changes the side " << projectionMatters );
            ASSERT_TRUE( checked > 100 && 0 == mismatches );
            ASSERT_TRUE( colours[ 0 ] > 20 && colours[ 1 ] > 20 && projectionMatters > 5 );

            // the weights
            Ogre::SubEntity* sub = static_cast< Ogre::Entity* >( nodes[ 2 ]->getAttachedObject( 0 ) )->getSubEntity( 0 );
            const Float32 w0 = sub->getCustomParameter( TState::GetCustomParameterIndex( TState::SLOT_REFLECTION ) ).w;
            const Float32 w1 = sub->getCustomParameter( TState::GetCustomParameterIndex( TState::SLOT_REFLECTION + 4 ) ).w;
            // the target holds sRGB encoded colours
            const Float64 r = ::pow( PixelByte( scene, 31, 15, 0 ) / 255.0, 2.2 ), g = ::pow( PixelByte( scene, 31, 15, 1 ) / 255.0, 2.2 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: reflection weights " << w0 << " " << w1 << ", red " << r << ", green " << g );
            ASSERT_TRUE( ::fabs( w0 - 0.25f ) < 1e-4f && ::fabs( w1 - 0.75f ) < 1e-4f );
            ASSERT_TRUE( g > 0.3 && ::fabs( r / g - 1.0 / 3.0 ) < 0.03 );
            builder.Remove();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Baked lighting tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The reflection of the view about a normal and the direction of the specular lobe of Ogre's image based lighting library: mix( r, n, roughness^2 ) */
Ogre::Vector3
DominantReflection( const Ogre::Vector3& view, const Ogre::Vector3& normal, Float64 roughness )
{GUCEF_TRACE;

    const Ogre::Vector3 r = -view + normal * ( 2.0f * normal.dotProduct( view ) );
    return r + ( normal - r ) * (Float32) ( roughness * roughness );
}

/**
 *  The squares of one layer test: four 1 m squares facing +Z, 'material' on the squares at x -1.2 and 1.2 of the row y 'y', each with a
 *  box probe of the two colour cube (red for the lookup x above 0, green below). 'bentNormal' tells whether the lookup follows the
 *  bent normal of an anisotropic surface (tangent +X, so the bitangent +Y) or the normal. Every pixel of the squares away from the
 *  colour edge is compared with the expected colours 'weight' x the colour of the cube side; returns the number of pixels checked
 *  and the number outside 4 / 255 of the expectation, and the count of the pixels per cube colour.
 */
void
CheckLayerSquares( const CLookTestScene& scene, const Ogre::Vector3 centres[ 2 ], bool bentNormal, const CDfgTable& table, bool isCoat,
                   const Float32 base[ 3 ], UInt32& checked, UInt32& mismatches, UInt32 colours[ 2 ] )
{GUCEF_TRACE;

    const Ogre::Vector3 eye = scene.cameraNode->_getDerivedPosition();
    const Float64 minimumRoughness = 0.045;
    for ( UInt32 s=0; s<2; ++s )
    {
        for ( UInt32 y=0; y<RenderTargetSize; ++y )
        {
            for ( UInt32 x=0; x<RenderTargetSize; ++x )
            {
                const Ogre::Vector3 d = scene.PixelRay( x, y );
                const Ogre::Vector3 p = eye + d * ( -eye.z / d.z );
                if ( ::fabs( p.x - centres[ s ].x ) > 0.4f || ::fabs( p.y - centres[ s ].y ) > 0.4f )
                    continue;
                const Ogre::Vector3 v = ( eye - p ).normalisedCopy();
                const Ogre::Vector3 normal = Ogre::Vector3::UNIT_Z;
                Ogre::Vector3 reflectNormal = normal;
                if ( bentNormal )
                {
                    const Ogre::Vector3 bitangent = Ogre::Vector3::UNIT_Y;
                    reflectNormal = ( v - bitangent * bitangent.dotProduct( v ) ).normalisedCopy();
                }
                const Ogre::Vector3 lookup = DominantReflection( v, reflectNormal, minimumRoughness * minimumRoughness );
                // away from the edge of the colours that the filtering of the cube blends
                if ( ::fabs( lookup.x ) < 0.15f * std::max( ::fabs( lookup.y ), ::fabs( lookup.z ) ) )
                    continue;

                // the weight per channel of the cube colour: E for the base layer, E ( 1 - Fcc ) + Fcc under the coat
                const Float64 noV = normal.dotProduct( v );
                Float64 dfg[ 2 ];
                table.Sample( noV, minimumRoughness, dfg );
                const Float64 fcc = isCoat ? ClearCoatFresnel( noV ) : 0.0;
                Float64 weight[ 3 ];
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float64 f0 = isCoat ? F0ClearCoatToSurface( base[ c ] ) : base[ c ];
                    weight[ c ] = ( f0 * dfg[ 1 ] + ( 1.0 - f0 ) * dfg[ 0 ] ) * ( 1.0 - fcc ) + fcc;
                }
                const UInt32 channel = lookup.x > 0.0f ? 0 : 1;
                bool isMatch = true;
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float64 expected = c == channel ? 255.0 * ::pow( std::min( weight[ c ], 1.0 ), 1.0 / 2.2 ) : 0.0;
                    if ( ::fabs( scene.Byte( x, y, c ) - expected ) > 4.0 )
                        isMatch = false;
                }
                ++checked;
                ++colours[ channel ];
                if ( !isMatch )
                {
                    if ( mismatches < 6 )
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: layer pixel " << x << " " << y << " of square " << s << ": GPU " << scene.Byte( x, y, 0 ) << " "
                            << scene.Byte( x, y, 1 ) << " " << scene.Byte( x, y, 2 ) << ", CPU lookup x " << lookup.x << " weights " << weight[ 0 ] << " " << weight[ 1 ] << " " << weight[ 2 ] );
                    ++mismatches;
                }
            }
        }
    }
}

void
TestReflectionLayers( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: a clear coat metal mirror in the box probe of the two colour cube takes the colour of the side of the reflection of the view with the weights E ( 1 - Fcc ) + Fcc, an anisotropic metal mirror the side of the reflection about the bent normal with the weight E" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/ReflectionLayers" );
            CShaderGeneratorScene registration( scene.sceneManager );
            scene.sceneManager->setAmbientLight( Ogre::ColourValue::Black );
            // the base layer of the coat: red, so that the green of the cube is only reflected by f0 0.04 under the coat and by the coat itself
            const Float32 red[ 3 ] = { 1.0f, 0.0f, 0.0f }, white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            const Float32 tangent[ 3 ] = { 1.0f, 0.0f, 0.0f };
            ASSERT_TRUE( MakeGraphPbrMaterial( "pluginglueOGRE_TestApp/BakedLighting/LayerCoat", RenderTestGroup, "clearCoat", red, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, tangent ) );
            ASSERT_TRUE( MakeGraphPbrMaterial( "pluginglueOGRE_TestApp/BakedLighting/LayerAniso", RenderTestGroup, "defaultLit", white, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, tangent ) );
            const Float32 positive[ 3 ] = { 1.0f, 0.0f, 0.0f }, negative[ 3 ] = { 0.0f, 1.0f, 0.0f };
            MakeTwoColourCube( "pluginglueOGRE_TestApp/BakedLighting/LayerCube", positive, negative );
            const Ogre::Vector3 coatCentres[ 2 ] = { Ogre::Vector3( -1.2f, -0.7f, 0.0f ), Ogre::Vector3( 1.2f, -0.7f, 0.0f ) };
            const Ogre::Vector3 anisoCentres[ 2 ] = { Ogre::Vector3( -1.2f, 0.9f, 0.0f ), Ogre::Vector3( 1.2f, 0.9f, 0.0f ) };
            const char* names[ 4 ] = { "BakeLayer/coat0", "BakeLayer/coat1", "BakeLayer/aniso0", "BakeLayer/aniso1" };
            TDefinition definition;
            definition.source = "unity";
            definition.sourceAxes = "scene";
            for ( UInt32 i=0; i<4; ++i )
            {
                const bool isCoat = i < 2;
                const Ogre::Vector3& centre = isCoat ? coatCentres[ i ] : anisoCentres[ i - 2 ];
                NamedSquare( scene, names[ i ], isCoat ? "pluginglueOGRE_TestApp/BakedLighting/LayerCoat" : "pluginglueOGRE_TestApp/BakedLighting/LayerAniso",
                             centre, Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
                definition.reflectionProbes.push_back( BoxProbe( scene, ( CORE::CString( names[ i ] ) + "/probe" ).C_String(), centre, 1.6f, 0.0f, 0, "pluginglueOGRE_TestApp/BakedLighting/LayerCube" ) );
                TDefinition::CBinding binding;
                binding.node = names[ i ];
                definition.bindings.push_back( binding );
            }
            TBuilder builder;
            CORE::CString problem;
            const bool isApplied = builder.Apply( scene.sceneManager, definition, GUCEF_NULL, RenderTestGroup, problem );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: Apply: " << isApplied << " " << problem );
            ASSERT_TRUE( isApplied );
            if ( !isApplied )
                throw std::exception();
            scene.Draw( GUCEF_NULL );
            scene.Draw( GUCEF_NULL );

            CDfgTable table;
            ASSERT_TRUE( table.Load() );
            UInt32 coatChecked = 0, coatMismatches = 0, coatColours[ 2 ] = { 0, 0 };
            CheckLayerSquares( scene, coatCentres, false, table, true, red, coatChecked, coatMismatches, coatColours );
            UInt32 anisoChecked = 0, anisoMismatches = 0, anisoColours[ 2 ] = { 0, 0 };
            CheckLayerSquares( scene, anisoCentres, true, table, false, white, anisoChecked, anisoMismatches, anisoColours );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: layers: clear coat " << coatChecked << " pixels, " << coatMismatches << " off, red " << coatColours[ 0 ] << " green " << coatColours[ 1 ]
                << "; anisotropic " << anisoChecked << " pixels, " << anisoMismatches << " off, red " << anisoColours[ 0 ] << " green " << anisoColours[ 1 ] );
            ASSERT_TRUE( coatChecked > 100 && 0 == coatMismatches && coatColours[ 0 ] > 20 && coatColours[ 1 ] > 20 );
            ASSERT_TRUE( anisoChecked > 100 && 0 == anisoMismatches && anisoColours[ 0 ] > 20 && anisoColours[ 1 ] > 20 );
            builder.Remove();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Baked lighting tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The specular light of evaluateLight() of Ogre's Cook Torrance library for a light of 1 in the direction 'light' on a surface that faces +Z */
Float64
SpecularLight( const Ogre::Vector3& view, const Ogre::Vector3& light, Float64 perceptualRoughness, Float64 f0, Float64 energy )
{GUCEF_TRACE;

    if ( light.z <= 0.0f )
        return 0.0;
    const Ogre::Vector3 h = ( view + light ).normalisedCopy();
    const Float64 a = perceptualRoughness * perceptualRoughness, a2 = a * a, noV = std::max( (Float64) view.z, 1e-4 ), noL = light.z, noH = h.z;
    const Float64 divisor = 1.0 - noH * noH + noH * noH * a2;
    const Float64 visibility = 0.5 / ( noL * ::sqrt( ( noV - a2 * noV ) * noV + a2 ) + noV * ::sqrt( ( noL - a2 * noL ) * noL + a2 ) );
    const Float64 f90 = std::min( f0 * 16.5 * 3.0, 1.0 );
    return a2 / ( divisor * divisor * Ogre::Math::PI ) * visibility * ( f0 + ( f90 - f0 ) * ::pow( 1.0 - light.dotProduct( h ), 5.0 ) ) * noL * energy;
}

/** What of the cone of a reflection is free where 'open' of the light from around is */
Float64
FreeReflection( Float64 noV, Float64 open, Float64 perceptualRoughness )
{GUCEF_TRACE;

    return std::min( std::max( ::pow( noV + open, ::pow( 2.0, -16.0 * perceptualRoughness * perceptualRoughness - 1.0 ) ) - 1.0 + open, 0.0 ), 1.0 );
}

/** The baked lighting of the big square of the tests below with one page */
bool
ApplyToSquare( TBuilder& builder, CLookTestScene& scene, const Ogre::SceneNode& square, const TDefinition::CPage& page, Float32 directionalSpecular, const TDefinition::TReflectionProbeVector& probes, TDefinition& definition )
{GUCEF_TRACE;

    definition.pages.assign( 1, page );
    TDefinition::CBinding binding = definition.bindings.empty() ? TDefinition::CBinding() : definition.bindings[ 0 ];
    const TDefinition::CBinding place = CentreBinding( &square, 0 );
    binding.node = place.node;
    binding.uvSet = place.uvSet;
    binding.page = place.page;
    for ( UInt32 i=0; i<4; ++i )
        binding.scaleBias[ i ] = place.scaleBias[ i ];
    definition.bindings.assign( 1, binding );
    definition.directionalSpecular = directionalSpecular;
    definition.reflectionProbes = probes;
    CORE::CString problem;
    const bool isApplied = builder.Apply( scene.sceneManager, definition, GUCEF_NULL, RenderTestGroup, problem );
    if ( !isApplied )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: Apply: " << problem );
    return isApplied;
}

/*-------------------------------------------------------------------------*/

void
TestDirectionalSpecular( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: the dominant direction of a lightmap gives the specular light of a directional light, wider and weaker when less of the light comes from one side: a direction map with its scale, an Unreal page in the axes of its source, under a clear coat, with a factor" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/Specular" );
            CShaderGeneratorScene registration( scene.sceneManager );
            scene.sceneManager->setAmbientLight( Ogre::ColourValue::Black );
            const Float32 base[ 3 ] = { 0.5f, 0.5f, 0.5f }, tangent[ 3 ] = { 1.0f, 0.0f, 0.0f };
            const Float32 roughness = 0.4f, coatRoughness = 0.2f;
            const char* const metal = "pluginglueOGRE_TestApp/BakedLighting/SpecularMetal";
            const char* const coated = "pluginglueOGRE_TestApp/BakedLighting/SpecularCoat";
            ASSERT_TRUE( MakeGraphPbrMaterial( metal, RenderTestGroup, "defaultLit", base, 1.0f, roughness, 0.0f, 0.0f, 0.0f, tangent ) );
            ASSERT_TRUE( MakeGraphPbrMaterial( coated, RenderTestGroup, "clearCoat", base, 1.0f, roughness, 1.0f, coatRoughness, 0.0f, tangent ) );
            Ogre::SceneNode* square = NamedSquare( scene, "BakeSpecular/square", metal, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            square->setScale( square->getScale() * 3.0f );
            Ogre::Entity* entity = static_cast< Ogre::Entity* >( square->getAttachedObject( 0 ) );

            const UInt8 light[ 4 ] = { 60, 120, 30, 255 }, narrow[ 4 ] = { 153, 166, 242, 204 }, wide[ 4 ] = { 134, 137, 156, 204 };
            const UInt8 l0[ 4 ] = { 100, 120, 80, 130 }, l1[ 4 ] = { 60, 150, 90, 40 };
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/SpecularLight", light, light );
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/SpecularNarrow", narrow, narrow );
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/SpecularWide", wide, wide );
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/SpecularUnreal", l0, l1 );
            const char* const names[ 6 ] = { "from one side", "from all sides more", "the scale 2", "an Unreal page", "under a clear coat", "the factor 0.5" };
            for ( UInt32 variant=0; variant<7; ++variant )
            {
                const bool isUnreal = 3 == variant, isCoat = 4 == variant;
                const Float32 factor = 5 == variant ? 0.5f : ( 6 == variant ? 0.0f : 1.0f );
                TDefinition definition;
                definition.source = "gucef";
                definition.sourceAxes = isUnreal ? "unreal" : "scene";
                TDefinition::CPage page;
                page.width = page.height = 2;
                Float64 flux[ 3 ], dominant[ 3 ];
                if ( isUnreal )
                {
                    // scene x = source y, scene y = source z, scene z = source x
                    const Float32 basis[ 9 ] = { 0, 1, 0, 0, 0, 1, 1, 0, 0 };
                    for ( UInt32 i=0; i<9; ++i )
                        definition.sourceBasis[ i ] = basis[ i ];
                    page.encoding = TDefinition::LIGHTMAPENCODING_UNREAL_HQ;
                    page.texture = "pluginglueOGRE_TestApp/BakedLighting/SpecularUnreal";
                    TDefinition::CBinding binding;
                    const Float32 scale0[ 4 ] = { 1.2f, 1.0f, 0.8f, 8.0f }, add0[ 4 ] = { 0.1f, 0.1f, 0.1f, -4.0f };
                    const Float32 scale1[ 4 ] = { 1.0f, 1.0f, 1.0f, 0.0f }, add1[ 4 ] = { -0.2f, -0.4f, 0.1f, 0.6f };
                    Float64 sh[ 4 ];
                    for ( UInt32 i=0; i<4; ++i )
                    {
                        binding.coefficientScale[ 0 ][ i ] = scale0[ i ];
                        binding.coefficientAdd[ 0 ][ i ] = add0[ i ];
                        binding.coefficientScale[ 1 ][ i ] = scale1[ i ];
                        binding.coefficientAdd[ 1 ][ i ] = add1[ i ];
                        sh[ i ] = l1[ i ] / 255.0 * scale1[ i ] + add1[ i ];
                    }
                    definition.bindings.push_back( binding );
                    const Float64 logL = ( l0[ 3 ] / 255.0 + l1[ 3 ] / 255.0 / 255.0 - 0.5 / 255.0 ) * scale0[ 3 ] + add0[ 3 ];
                    for ( UInt32 c=0; c<3; ++c )
                        flux[ c ] = ( l0[ c ] / 255.0 * l0[ c ] / 255.0 * scale0[ c ] + add0[ c ] ) * ( ::pow( 2.0, logL ) - 0.01858136 ) * 2.0 * sh[ 3 ];
                    // the coefficients are those of the source axes y, z and x: the axes x, y and z of the scene
                    for ( UInt32 c=0; c<3; ++c )
                        dominant[ c ] = sh[ c ] / ( 2.0 * sh[ 3 ] );
                }
                else
                {
                    const UInt8* direction = 1 == variant ? wide : narrow;
                    page.encoding = TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL;
                    page.texture = "pluginglueOGRE_TestApp/BakedLighting/SpecularLight";
                    page.direction = 1 == variant ? "pluginglueOGRE_TestApp/BakedLighting/SpecularWide" : "pluginglueOGRE_TestApp/BakedLighting/SpecularNarrow";
                    page.directionScale = 2 == variant ? 2.0f : 1.0f;
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        flux[ c ] = light[ c ] / 255.0 / ( direction[ 3 ] / 255.0 );
                        dominant[ c ] = ( direction[ c ] / 255.0 - 0.5 ) * page.directionScale;
                    }
                }
                entity->setMaterialName( isCoat ? coated : metal, RenderTestGroup );
                TBuilder builder;
                const bool isApplied = ApplyToSquare( builder, scene, *square, page, factor, TDefinition::TReflectionProbeVector(), definition );
                ASSERT_TRUE( isApplied );
                if ( !isApplied )
                    continue;
                scene.Draw( GUCEF_NULL );
                scene.Draw( GUCEF_NULL );
                const Float64 length = ::sqrt( dominant[ 0 ] * dominant[ 0 ] + dominant[ 1 ] * dominant[ 1 ] + dominant[ 2 ] * dominant[ 2 ] );
                const Ogre::Vector3 toLight( (Float32) ( dominant[ 0 ] / length ), (Float32) ( dominant[ 1 ] / length ), (Float32) ( dominant[ 2 ] / length ) );
                const Float64 focus = ::sqrt( std::min( 2.0 * length, 1.0 ) );
                Float64 largest = 0.0, brightest = 0.0;
                for ( UInt32 y=20; y<44; ++y )
                {
                    for ( UInt32 x=20; x<44; ++x )
                    {
                        const Ogre::Vector3 d = scene.PixelRay( x, y );
                        const Ogre::Vector3 view = -d;
                        const Float64 fcc = isCoat ? ClearCoatFresnel( view.z ) : 0.0, f0 = isCoat ? F0ClearCoatToSurface( base[ 0 ] ) : base[ 0 ];
                        Float64 specular = SpecularLight( view, toLight, 1.0 - ( 1.0 - roughness ) * focus, f0, 1.0 + f0 ) * ( 1.0 - fcc );
                        if ( isCoat )
                            specular += SpecularLight( view, toLight, 1.0 - ( 1.0 - coatRoughness ) * focus, fcc, 1.0 );
                        for ( UInt32 c=0; c<3; ++c )
                        {
                            const Float64 value = 2.0 * Ogre::Math::PI * length * flux[ c ] * specular * factor;
                            const Float64 expected = 255.0 * ::pow( std::min( value, 1.0 ), 1.0 / 2.2 );
                            largest = std::max( largest, ::fabs( scene.Byte( x, y, c ) - expected ) );
                            brightest = std::max( brightest, expected );
                        }
                    }
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: directional specular, " << ( variant < 6 ? names[ variant ] : "none" ) << ": largest error " << largest << " of 255, brightest " << brightest );
                ASSERT_TRUE( largest <= 3.0 );
                ASSERT_TRUE( 6 == variant ? 0.0 == brightest : brightest > 60.0 );
                builder.Remove();
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Baked lighting tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestAmbientOcclusionMask( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: the ambient occlusion mask of a lightmap lowers the reflection of a probe and the specular light of the dominant direction as calculated, and not the baked diffuse light" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/OcclusionMask" );
            CShaderGeneratorScene registration( scene.sceneManager );
            scene.sceneManager->setAmbientLight( Ogre::ColourValue::Black );
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f }, tangent[ 3 ] = { 1.0f, 0.0f, 0.0f }, roughness = 0.4f;
            const char* const metal = "pluginglueOGRE_TestApp/BakedLighting/MaskMetal";
            const char* const matte = "pluginglueOGRE_TestApp/BakedLighting/MaskMatte";
            ASSERT_TRUE( MakeGraphPbrMaterial( metal, RenderTestGroup, "defaultLit", white, 1.0f, roughness, 0.0f, 0.0f, 0.0f, tangent ) );
            ASSERT_TRUE( MakePbrMaterial( matte, RenderTestGroup, 0.5f, 1.0f ) );
            Ogre::SceneNode* square = NamedSquare( scene, "BakeMask/square", metal, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            Ogre::Entity* entity = static_cast< Ogre::Entity* >( square->getAttachedObject( 0 ) );
            const UInt8 black[ 4 ] = { 0, 0, 0, 255 }, light[ 4 ] = { 60, 120, 30, 255 }, direction[ 4 ] = { 128, 128, 255, 204 }, mask[ 4 ] = { 102, 255, 255, 255 };
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/MaskBlack", black, black );
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/MaskLight", light, light );
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/MaskDirection", direction, direction );
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/MaskPage", mask, mask );
            const Float32 grey[ 3 ] = { 0.5f, 0.5f, 0.5f };
            MakeTwoColourCube( "pluginglueOGRE_TestApp/BakedLighting/MaskCube", grey, grey );
            TDefinition::TReflectionProbeVector probe( 1, BoxProbe( scene, "BakeMask/probe", Ogre::Vector3( 0.0f, 0.0f, 0.0f ), 4.0f, 0.0f, 0, "pluginglueOGRE_TestApp/BakedLighting/MaskCube" ) );
            const char* const names[ 3 ] = { "the reflection", "the specular light", "the diffuse light" };
            for ( UInt32 variant=0; variant<3; ++variant )
            {
                Float64 values[ 2 ] = { 0.0, 0.0 };
                for ( UInt32 pass=0; pass<2; ++pass )
                {
                    TDefinition definition;
                    definition.source = "gucef";
                    definition.sourceAxes = "scene";
                    TDefinition::CPage page;
                    page.width = page.height = 2;
                    page.encoding = 1 == variant ? TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL : TDefinition::LIGHTMAPENCODING_LINEAR;
                    page.texture = 0 == variant ? "pluginglueOGRE_TestApp/BakedLighting/MaskBlack" : "pluginglueOGRE_TestApp/BakedLighting/MaskLight";
                    if ( 1 == variant )
                        page.direction = "pluginglueOGRE_TestApp/BakedLighting/MaskDirection";
                    if ( 1 == pass )
                        page.aoMask = "pluginglueOGRE_TestApp/BakedLighting/MaskPage";
                    entity->setMaterialName( 2 == variant ? matte : metal, RenderTestGroup );
                    TBuilder builder;
                    const bool isApplied = ApplyToSquare( builder, scene, *square, page, 0.1f, 0 == variant ? probe : TDefinition::TReflectionProbeVector(), definition );
                    ASSERT_TRUE( isApplied );
                    scene.Draw( GUCEF_NULL );
                    scene.Draw( GUCEF_NULL );
                    values[ pass ] = ::pow( PixelByte( scene, 31, 31, 0 ) / 255.0, 2.2 );
                    builder.Remove();
                }
                const Float64 expected = 2 == variant ? 1.0 : FreeReflection( 1.0, 102.0 / 255.0, roughness );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: ambient occlusion mask, " << names[ variant ] << ": " << values[ 0 ] << " without, " << values[ 1 ] << " with it, expected share " << expected );
                ASSERT_TRUE( values[ 0 ] > 0.05 && values[ 0 ] < 0.95 );
                ASSERT_TRUE( ::fabs( values[ 1 ] / values[ 0 ] - expected ) < 0.02 );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Baked lighting tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestUnderSkyLight( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting under the sky light: a lightmapped square shows the lightmap only, a sky occlusion map adds the sky along its bent normal times its visibility, a reflection probe of weight w leaves 1 - w of the sky reflection; the indirect scale of the look tints and scales the baked diffuse light and the reflection intensity only the reflections" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/Sky" );
            CShaderGeneratorScene registration( scene.sceneManager );
            MakeWhiteMaterial( "pluginglueOGRE_TestApp/BakedLighting/SkyWhite" );
            const char* white = "pluginglueOGRE_TestApp/BakedLighting/SkyWhite";
            const char* mirror = "pluginglueOGRE_TestApp/BakedLighting/SkyMirror";
            ASSERT_TRUE( MakeMirrorMaterial( mirror ) );
            Ogre::SceneNode* lightmapped = NamedSquare( scene, "BakeSky/lightmap", white, Ogre::Vector3( -1.2f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            Ogre::SceneNode* occluded = NamedSquare( scene, "BakeSky/occlusion", white, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            Ogre::SceneNode* reflecting = NamedSquare( scene, "BakeSky/probe", mirror, Ogre::Vector3( 1.2f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            NamedSquare( scene, "BakeSky/sky", mirror, Ogre::Vector3( 1.2f, 1.3f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            const UInt8 linear[ 4 ] = { 64, 128, 192, 255 };
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/SkyLinear", linear, linear );
            const UInt8 occlusion[ 4 ] = { 128, 128, 255, 128 };
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/SkyOcclusion", occlusion, occlusion );
            const Float32 black[ 3 ] = { 0.0f, 0.0f, 0.0f };
            MakeTwoColourCube( "pluginglueOGRE_TestApp/BakedLighting/Black", black, black );

            TDefinition definition;
            definition.source = "unity";
            definition.sourceAxes = "scene";
            TDefinition::CPage page;
            page.encoding = TDefinition::LIGHTMAPENCODING_LINEAR;
            page.texture = "pluginglueOGRE_TestApp/BakedLighting/SkyLinear";
            page.width = page.height = 2;
            definition.pages.push_back( page );
            page.skyOcclusion = "pluginglueOGRE_TestApp/BakedLighting/SkyOcclusion";
            definition.pages.push_back( page );
            definition.bindings.push_back( CentreBinding( lightmapped, 0 ) );
            definition.bindings.push_back( CentreBinding( occluded, 1 ) );
            TDefinition::CBinding probeBinding;
            probeBinding.node = reflecting->getName();
            definition.bindings.push_back( probeBinding );
            // influence 1 / 2 at the centre of the square: half way into the blend distance
            definition.reflectionProbes.push_back( BoxProbe( scene, "BakeSky/probeNode", Ogre::Vector3( 1.2f, 0.0f, 0.0f ), 2.0f, 2.0f, 0, "pluginglueOGRE_TestApp/BakedLighting/Black" ) );
            TBuilder builder;
            CORE::CString problem;
            const bool isApplied = builder.Apply( scene.sceneManager, definition, GUCEF_NULL, RenderTestGroup, problem );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: Apply: " << isApplied << " " << problem );
            ASSERT_TRUE( isApplied );
            if ( !isApplied )
                throw std::exception();

            // a uniform sky of 1 nit lights a white surface to 1
            MATERIAL::CSceneLookDefinition look;
            look.lightingUnits = "relative";
            look.look.overrides = MATERIAL::CLookSettings::OVERRIDE_TONEMAP;
            look.look.tonemapper = MATERIAL::CLookSettings::TONEMAPPER_NONE;
            look.sky.kind = "gradient";
            look.sky.starsBrightness = 0.0f;
            look.sky.sunDiscLuminanceScale = 0.0f;
            for ( UInt32 c=0; c<3; ++c )
                look.sky.zenithColour[ c ] = look.sky.horizonColour[ c ] = look.sky.groundColour[ c ] = look.sky.lowerHemisphereColour[ c ] = 1.0f;
            look.sky.ambientFromSky = true;
            Float64 before[ 4 ][ 3 ], after[ 4 ][ 3 ];
            const UInt32 xs[ 4 ] = { 17, 31, 44, 44 }, ys[ 4 ] = { 31, 31, 31, 17 };
            for ( UInt32 pass=0; pass<2; ++pass )
            {
                if ( 1 == pass )
                {
                    // the indirect scale: colour ( 1, 0.5, 0.25 ) x intensity 0.5, reflections 0.25
                    look.look.overrides |= MATERIAL::CLookSettings::OVERRIDE_INDIRECT;
                    const Float32 tint[ 3 ] = { 1.0f, 0.5f, 0.25f };
                    for ( UInt32 c=0; c<3; ++c )
                        look.look.indirectDiffuseColour[ c ] = tint[ c ];
                    look.look.indirectDiffuseIntensity = 0.5f;
                    look.look.reflectionIntensity = 0.25f;
                }
                PLUGINGLUE::OGRE::CSceneLook sceneLook;
                ASSERT_TRUE( sceneLook.Create( scene.sceneManager, scene.viewport, look, RenderTestGroup, problem ) );
                ASSERT_TRUE( sceneLook.IsSkyLightActive() );
                scene.Draw( &sceneLook );
                scene.Draw( &sceneLook );
                for ( UInt32 i=0; i<4; ++i )
                    for ( UInt32 c=0; c<3; ++c )
                        ( 0 == pass ? before : after )[ i ][ c ] = PixelHdr( scene, xs[ i ], ys[ i ], c );
                sceneLook.Destroy();
            }
            for ( UInt32 i=0; i<4; ++i )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: under the sky, square " << i << ": " << before[ i ][ 0 ] << " " << before[ i ][ 1 ] << " " << before[ i ][ 2 ]
                    << ", with the indirect scale " << after[ i ][ 0 ] << " " << after[ i ][ 1 ] << " " << after[ i ][ 2 ] );
            const Float64 visibility = 128.0 / 255.0, scale[ 3 ] = { 0.5, 0.25, 0.125 };
            Float64 largest = 0.0, largestScaled = 0.0;
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float64 lightmap = linear[ c ] / 255.0;
                largest = std::max( largest, ::fabs( before[ 0 ][ c ] - lightmap ) );
                largest = std::max( largest, ::fabs( before[ 1 ][ c ] - ( lightmap + visibility ) ) );
                largestScaled = std::max( largestScaled, ::fabs( after[ 0 ][ c ] - lightmap * scale[ c ] ) );
                largestScaled = std::max( largestScaled, ::fabs( after[ 1 ][ c ] - ( lightmap + visibility ) * scale[ c ] ) );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: under the sky: largest error of the lightmap and the sky occlusion " << largest << ", with the indirect scale " << largestScaled );
            ASSERT_TRUE( largest < 0.01 );
            ASSERT_TRUE( largestScaled < 0.01 );
            // the reflection: 1 - 1 / 2 of the sky, the black cube adds nothing; the reflection intensity 0.25 on both
            ASSERT_TRUE( before[ 3 ][ 0 ] > 0.3 );
            for ( UInt32 c=0; c<3; ++c )
            {
                ASSERT_TRUE( ::fabs( before[ 2 ][ c ] / before[ 3 ][ c ] - 0.5 ) < 0.01 );
                ASSERT_TRUE( ::fabs( after[ 3 ][ c ] / before[ 3 ][ c ] - 0.25 ) < 0.01 );
                ASSERT_TRUE( ::fabs( after[ 2 ][ c ] / before[ 2 ][ c ] - 0.25 ) < 0.01 );
            }

            // the look settings: the keys are written only when not default and read back
            MATERIAL::CLookSettings settings, parsed;
            CORE::CDataNode node;
            ASSERT_TRUE( settings.Serialize( node ) );
            ASSERT_TRUE( GUCEF_NULL == node.FindChild( "indirectDiffuseColour" ) && node.GetAttributeValueOrChildValueByName( "reflectionIntensity" ).IsNULLOrEmpty() );
            CORE::CDataNode scaled;
            ASSERT_TRUE( look.look.Serialize( scaled ) );
            ASSERT_TRUE( parsed.Deserialize( scaled, problem ) );
            ASSERT_TRUE( parsed.indirectDiffuseColour[ 1 ] == 0.5f && parsed.indirectDiffuseIntensity == 0.5f && parsed.reflectionIntensity == 0.25f );
            ASSERT_TRUE( 0 != ( parsed.overrides & MATERIAL::CLookSettings::OVERRIDE_INDIRECT ) );
            builder.Remove();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Baked lighting tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
TestInstanceBiases( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting: an instance batch binding gives each instance its lightmap texel through its own instance bias, as Unreal adds it to the lightmap coordinate; Remove restores the batch materials and drops the bias attribute" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/InstanceBiases" );
            CShaderGeneratorScene registration( scene.sceneManager );
            MakeWhiteMaterial( "pluginglueOGRE_TestApp/BakedLighting/InstanceWhite" );
            // the mesh of a square: its own entity is hidden, the batch draws the mesh
            Ogre::SceneNode* source = NamedSquare( scene, "Bake/instanceSource", "pluginglueOGRE_TestApp/BakedLighting/InstanceWhite", Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            source->setVisible( false );
            // the batch builder takes a mesh by a resource name ending in .mesh
            Ogre::MeshManager::getSingleton().getByName( "Bake/instanceSource/Mesh", RenderTestGroup )->clone( "Bake/instanceSource.mesh", RenderTestGroup );

            SFX::CInstanceBatchFile::SBatch batch;
            batch.name = "biased";
            batch.mesh = "Bake/instanceSource.mesh";
            const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
            const Float32 scales[ 3 ] = { 1.0f, 1.0f, 1.0f };
            // both in one cell: the positions are relative to the origin
            for ( UInt32 i=0; i<3; ++i )
                batch.origin[ i ] = -10.0;
            const Float32 left[ 3 ] = { 8.8f, 10.0f, 10.0f }, right[ 3 ] = { 11.2f, 10.0f, 10.0f };
            batch.AddInstance( left, rotation, scales );
            batch.AddInstance( right, rotation, scales );
            PLUGINGLUE::OGRE::CInstanceBatchBuilder batches;
            CORE::CString problem;
            const bool isBuilt = batches.Build( *scene.sceneManager, *scene.sceneManager->getRootSceneNode(), batch, RenderTestGroup, problem );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: instance biases: Build: " << isBuilt << " " << problem );
            ASSERT_TRUE( isBuilt );
            problem.Clear();

            const UInt8 top[ 4 ] = { 200, 40, 40, 255 }, bottom[ 4 ] = { 40, 200, 40, 255 };
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/InstancePage", top, bottom );
            TDefinition definition;
            TDefinition::CPage page;
            page.encoding = TDefinition::LIGHTMAPENCODING_LINEAR;
            page.texture = "pluginglueOGRE_TestApp/BakedLighting/InstancePage";
            page.width = page.height = 2;
            definition.pages.push_back( page );
            // the coordinate of the binding is the centre of the upper texels, the second instance moves it down half the page
            TDefinition::CBinding binding;
            binding.batch = "biased";
            binding.uvSet = 0;
            binding.page = 0;
            const Float32 scaleBias[ 4 ] = { 0.0f, 0.0f, 0.5f, 0.25f };
            for ( UInt32 i=0; i<4; ++i )
                binding.scaleBias[ i ] = scaleBias[ i ];
            TData data;
            const Float32 biases[ 8 ] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f };
            data.instanceBiases.push_back( TData::TFloatVector( biases, biases + 8 ) );
            TData::TBlockLocationVector fieldBlocks, biasBlocks;
            data.GetBlockLocations( fieldBlocks, biasBlocks );
            ASSERT_TRUE( 1 == biasBlocks.size() );
            if ( 1 != biasBlocks.size() )
                throw std::exception();
            binding.instanceBiasesOffset = biasBlocks[ 0 ].offset;
            binding.instanceBiasesLength = 32;
            definition.bindings.push_back( binding );

            TBuilder builder;
            builder.SetInstanceBatches( &batches );
            const bool isApplied = builder.Apply( scene.sceneManager, definition, &data, RenderTestGroup, problem );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: instance biases: Apply: " << isApplied << " " << problem );
            ASSERT_TRUE( isApplied );
            ASSERT_TRUE( 1 == batches.GetBuiltObjectCount( 0 ) );
            const PLUGINGLUE::OGRE::CInstanceCellPartition::TIndexVector* instances = GUCEF_NULL;
            PLUGINGLUE::OGRE::CInstancedCellRenderable* object = batches.GetBuiltObject( 0, 0, instances );
            ASSERT_TRUE( GUCEF_NULL != object );
            if ( GUCEF_NULL == object )
                throw std::exception();
            UInt32 texCoord = 0;
            ASSERT_TRUE( object->GetInstanceAttributeTexCoord( TBuilder::GetInstanceBiasAttributeName(), texCoord ) );
            const Ogre::String instanced = object->GetRenderableMaterial( 0 )->getName();
            ASSERT_TRUE( 1 == builder.GetCloneNames().size() && instanced == builder.GetCloneNames()[ 0 ].STL_String() );

            scene.Draw( GUCEF_NULL );
            scene.Draw( GUCEF_NULL );
            const UInt32 columns[ 2 ] = { 17, 44 };
            const UInt8* expected[ 2 ] = { top, bottom };
            Float64 largest = 0.0;
            for ( UInt32 s=0; s<2; ++s )
            {
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float64 gpu = CentreByte( scene, columns[ s ], c );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: instance " << s << " channel " << c << ": GPU " << gpu << ", expected " << (UInt32) expected[ s ][ c ] );
                    largest = std::max( largest, ::fabs( gpu - (Float64) expected[ s ][ c ] ) );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Baked lighting tests: instance biases: largest error " << largest << " of 255" );
            ASSERT_TRUE( largest <= 2.0 );

            builder.Remove();
            ASSERT_TRUE( 0 == object->GetInstanceAttributeCount() );
            ASSERT_TRUE( object->GetRenderableMaterial( 0 )->getName() != instanced );
            ASSERT_FALSE( Ogre::MaterialManager::getSingleton().resourceExists( instanced, RenderTestGroup ) );
            batches.Clear();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Baked lighting tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/

/** A text or binary resource of a memory archive of the resource group */
bool
AddMemoryResource( PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive& archive, const char* name, const CORE::CString& content )
{GUCEF_TRACE;

    CORE::CDynamicBuffer* buffer = GUCEF_NEW CORE::CDynamicBuffer( content.C_String(), content.Length(), true );
    return archive.AddResource( name, CORE::IOAccessPtr( GUCEF_NEW CORE::CDynamicBufferAccess( buffer, true ) ) );
}

/** A document in the data store codec 'codecName' as a resource of a memory archive */
bool
AddMemoryDocument( PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive& archive, const char* name, const CORE::CDataNode& document, const char* codecName )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
        return false;
    CORE::CDynamicBuffer* content = GUCEF_NEW CORE::CDynamicBuffer( true );
    CORE::IOAccessPtr resource( GUCEF_NEW CORE::CDynamicBufferAccess( content, true ) );
    if ( !codec->StoreDataTree( &document, resource.GetPointerAlways() ) )
        return false;
    resource->Setpos( 0 );
    return archive.AddResource( name, resource );
}

/** Makes the memory archive 'location' ready to hold resources; the location joins the test group with AddLocation() */
PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive*
LoadMemoryArchive( const char* location )
{GUCEF_TRACE;

    Ogre::Archive* archive = Ogre::ArchiveManager::getSingleton().load( location, "GucefIOAccess", true );
    return PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive::FromArchive( archive, "GucefIOAccess" );
}

bool
HasHooksProblem( const PLUGINGLUE::OGRE::CSceneLoaderHooks& hooks, const char* text )
{GUCEF_TRACE;

    for ( size_t i=0; i<hooks.GetProblems().size(); ++i )
        if ( hooks.GetProblems()[ i ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/** A scene property of a cooked scene: the user data of the node the scene was decoded below */
void
SetSceneProperty( Ogre::SceneNode& root, const char* name, const CORE::CString& value )
{GUCEF_TRACE;

    root.getUserObjectBindings().setUserAny( name, Ogre::Any( Ogre::String( value.C_String() ) ) );
}

/*-------------------------------------------------------------------------*/

void
TestSceneHooksBaked( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene loader hooks: the scene property sceneBakedLighting applies the .gupbake of the resource group to the nodes it names (the lightmap of the CPU decode), and what the runtime cannot do is listed by name: a node that is not there, a page whose texture is missing, a page of the wrong kind, an instance batch without batches, a probe field that is not in the probes file, a reflection probe without node or cube, a light that is not there; Clear restores the material" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/Hooks" );
            CShaderGeneratorScene registration( scene.sceneManager );
            scene.sceneManager->setAmbientLight( Ogre::ColourValue( 0.5f, 0.5f, 0.5f ) );
            MakeWhiteMaterial( "pluginglueOGRE_TestApp/BakedLighting/HooksWhite" );
            Ogre::SceneNode* linearNode = NamedSquare( scene, "Hooks/linearNode", "pluginglueOGRE_TestApp/BakedLighting/HooksWhite", Ogre::Vector3( -1.2f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            Ogre::SceneNode* plainNode = NamedSquare( scene, "Hooks/plainNode", "pluginglueOGRE_TestApp/BakedLighting/HooksWhite", Ogre::Vector3( 1.2f, 0.0f, 0.0f ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y );
            const UInt8 linear[ 4 ] = { 64, 128, 192, 255 };
            MakePage( "pluginglueOGRE_TestApp/BakedLighting/HooksLinear", linear, linear );

            TDefinition definition;
            definition.source = "gucef";
            definition.sourceAxes = "scene";
            definition.probesFile = "hooks/missing.gupprobes";
            TDefinition::CPage page;
            page.encoding = TDefinition::LIGHTMAPENCODING_LINEAR;
            page.texture = "pluginglueOGRE_TestApp/BakedLighting/HooksLinear";
            page.width = page.height = 2;
            definition.pages.push_back( page );
            page.texture = "pluginglueOGRE_TestApp/BakedLighting/HooksMissingPage";
            definition.pages.push_back( page );
            definition.bindings.push_back( CentreBinding( linearNode, 0 ) );
            TDefinition::CBinding ghost = CentreBinding( linearNode, 0 );
            ghost.node = "Hooks/ghostNode";
            definition.bindings.push_back( ghost );
            definition.bindings.push_back( CentreBinding( plainNode, 1 ) );
            TDefinition::CBinding batch = CentreBinding( plainNode, 0 );
            batch.node.Clear();
            batch.batch = "ghostBatch";
            definition.bindings.push_back( batch );
            TDefinition::CBinding wrongKind = CentreBinding( plainNode, 0 );
            wrongKind.shadowPage = 0;
            wrongKind.shadowScaleBias[ 2 ] = wrongKind.shadowScaleBias[ 3 ] = 0.5f;
            definition.bindings.push_back( wrongKind );
            TDefinition::CBinding probes = CentreBinding( plainNode, -1 );
            probes.usesProbes = true;
            definition.bindings.push_back( probes );
            TDefinition::CProbeField field;
            field.kind = TDefinition::PROBEFIELDKIND_GRID;
            field.offset = 100;
            field.length = 40;
            definition.probeFields.push_back( field );
            TDefinition::CReflectionProbe lost;
            lost.node = "Hooks/ghostProbe";
            lost.cube = "pluginglueOGRE_TestApp/BakedLighting/HooksCube";
            lost.radius = 1.0f;
            definition.reflectionProbes.push_back( lost );
            lost.node = "Hooks/plainNode";
            definition.reflectionProbes.push_back( lost );
            TDefinition::CLight light;
            light.node = "Hooks/ghostLight";
            light.bakeMode = TDefinition::BAKEMODE_BAKED;
            definition.lights.push_back( light );

            CORE::CString problem;
            ASSERT_TRUE( definition.Validate( problem ) );
            CORE::CDataNode tree( "gupbake", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( definition.Serialize( tree, settings ) );
            PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive* archive = LoadMemoryArchive( "hooksbaked" );
            ASSERT_TRUE( GUCEF_NULL != archive );
            if ( GUCEF_NULL == archive )
                throw std::exception();
            ASSERT_TRUE( AddMemoryDocument( *archive, "hooks/level.gupbake.json", tree, "json" ) );
            // a ".gupbake" without a second extension is JSON; a codec that does not exist is refused
            ASSERT_TRUE( AddMemoryDocument( *archive, "hooks/other.gupbake", tree, "json" ) );
            ASSERT_TRUE( AddMemoryDocument( *archive, "hooks/third.gupbake.nosuchcodec", tree, "json" ) );
            Ogre::ResourceGroupManager::getSingleton().addResourceLocation( "hooksbaked", "GucefIOAccess", RenderTestGroup, true );

            Ogre::SceneNode* root = scene.sceneManager->getRootSceneNode()->createChildSceneNode( "Hooks/root" );
            SetSceneProperty( *root, "sceneBakedLighting", "hooks/level.gupbake.json" );
            PLUGINGLUE::OGRE::CSceneLoaderHooks hooks;
            hooks.ApplyScene( *scene.sceneManager, *root, RenderTestGroup, "hooks/level.scene" );

            ASSERT_TRUE( GUCEF_NULL != hooks.GetBakedLighting() && hooks.GetBakedLighting()->IsApplied() );
            ASSERT_TRUE( "hooks/level.gupbake.json" == hooks.GetBakedLightingFile() );
            ASSERT_TRUE( 1 == hooks.GetBakedBindingCount() );
            ASSERT_TRUE( HasHooksProblem( hooks, "the node Hooks/ghostNode" ) && HasHooksProblem( hooks, "the node is not in the scene" ) );
            ASSERT_TRUE( HasHooksProblem( hooks, "the texture pluginglueOGRE_TestApp/BakedLighting/HooksMissingPage is not in the resource group" ) );
            ASSERT_TRUE( HasHooksProblem( hooks, "the instance batch ghostBatch" ) && HasHooksProblem( hooks, "no instance batches" ) );
            ASSERT_TRUE( HasHooksProblem( hooks, "is not a shadow map" ) );
            ASSERT_TRUE( HasHooksProblem( hooks, "it uses the light probes" ) );
            ASSERT_TRUE( HasHooksProblem( hooks, "probe field is left out" ) && HasHooksProblem( hooks, "hooks/missing.gupprobes" ) );
            ASSERT_TRUE( HasHooksProblem( hooks, "the reflection probe of the node Hooks/ghostProbe" ) );
            ASSERT_TRUE( HasHooksProblem( hooks, "the cube pluginglueOGRE_TestApp/BakedLighting/HooksCube is not in the resource group" ) );
            ASSERT_TRUE( HasHooksProblem( hooks, "the light Hooks/ghostLight" ) );

            Ogre::SubEntity* linearSub = static_cast< Ogre::Entity* >( linearNode->getAttachedObject( 0 ) )->getSubEntity( 0 );
            Ogre::SubEntity* plainSub = static_cast< Ogre::Entity* >( plainNode->getAttachedObject( 0 ) )->getSubEntity( 0 );
            ASSERT_TRUE( linearSub->getMaterialName() == "pluginglueOGRE_TestApp/BakedLighting/HooksWhite#bake0" );
            ASSERT_TRUE( plainSub->getMaterialName() == "pluginglueOGRE_TestApp/BakedLighting/HooksWhite" );
            scene.Draw( GUCEF_NULL );
            scene.Draw( GUCEF_NULL );
            Float64 largest = 0.0;
            for ( UInt32 c=0; c<3; ++c )
                largest = std::max( largest, ::fabs( CentreByte( scene, 17, c ) - (Float64) linear[ c ] ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Scene loader hooks tests: baked lighting: largest error " << largest << " of 255, plain square " << CentreByte( scene, 44, 0 ) );
            ASSERT_TRUE( largest <= 2.0 );
            ASSERT_TRUE( CentreByte( scene, 44, 0 ) > 40.0 );

            hooks.Clear();
            ASSERT_TRUE( GUCEF_NULL == hooks.GetBakedLighting() && 0 == hooks.GetBakedBindingCount() );
            ASSERT_TRUE( linearSub->getMaterialName() == "pluginglueOGRE_TestApp/BakedLighting/HooksWhite" );

            // the name of the file decides the codec: ".gupbake" is JSON, an unknown codec is refused, a file that is not there is named
            const char* const files[] = { "hooks/other.gupbake", "hooks/third.gupbake.nosuchcodec", "hooks/nothing.gupbake.json" };
            for ( UInt32 f=0; f<3; ++f )
            {
                SetSceneProperty( *root, "sceneBakedLighting", files[ f ] );
                PLUGINGLUE::OGRE::CSceneLoaderHooks again;
                again.ApplyScene( *scene.sceneManager, *root, RenderTestGroup, "hooks/level.scene" );
                if ( 0 == f )
                    ASSERT_TRUE( GUCEF_NULL != again.GetBakedLighting() );
                else
                    ASSERT_TRUE( GUCEF_NULL == again.GetBakedLighting() && HasHooksProblem( again, files[ f ] ) );
                again.Clear();
            }

            // nothing of it can be applied: the baked lights would be masked from everything
            SetSceneProperty( *root, "sceneBakedLighting", "hooks/level.gupbake.json" );
            PLUGINGLUE::OGRE::CSceneLoaderHooks without;
            ASSERT_TRUE( GUCEF_NULL != scene.sceneManager->getSceneNode( "Hooks/plainNode" ) );
            scene.sceneManager->destroySceneNode( "Hooks/linearNode" );
            without.ApplyScene( *scene.sceneManager, *root, RenderTestGroup, "hooks/level.scene" );
            ASSERT_TRUE( GUCEF_NULL == without.GetBakedLighting() && HasHooksProblem( without, "nothing of it can be applied" ) );
            without.Clear();
            Ogre::ResourceGroupManager::getSingleton().removeResourceLocation( "hooksbaked", RenderTestGroup );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Scene loader hooks tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestSceneHooksLook( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene loader hooks: the scene property sceneLook makes the scene look of the .guplook of the resource group on the viewport of the hooks, Update advances it and Clear gives the viewport its scheme back; a scene without a viewport, a file without a codec or that is no look, and a name prefix are refused by name; the wind of a source sets the gust frequency to its speed" )
        try
        {
            CLookTestScene scene( "pluginglueOGRE_TestApp/BakedLighting/HooksLook" );
            CShaderGeneratorScene registration( scene.sceneManager );
            MATERIAL::CSceneLookDefinition look;
            look.lightingUnits = "relative";
            look.look.overrides = MATERIAL::CLookSettings::OVERRIDE_TONEMAP;
            look.look.tonemapper = MATERIAL::CLookSettings::TONEMAPPER_NONE;
            CORE::CDataNode tree( "guplook", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( look.Serialize( tree, settings ) );
            PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive* archive = LoadMemoryArchive( "hookslook" );
            ASSERT_TRUE( GUCEF_NULL != archive );
            if ( GUCEF_NULL == archive )
                throw std::exception();
            ASSERT_TRUE( AddMemoryDocument( *archive, "hooks/level.guplook.json", tree, "json" ) );
            ASSERT_TRUE( AddMemoryDocument( *archive, "hooks/nocodec.guplook", tree, "json" ) );
            ASSERT_TRUE( AddMemoryResource( *archive, "hooks/broken.guplook.json", "this is no look" ) );
            Ogre::ResourceGroupManager::getSingleton().addResourceLocation( "hookslook", "GucefIOAccess", RenderTestGroup, true );

            Ogre::SceneNode* root = scene.sceneManager->getRootSceneNode()->createChildSceneNode( "HooksLook/root" );
            Ogre::SceneNode* wind = root->createChildSceneNode( "HooksLook/wind" );
            wind->getUserObjectBindings().setUserAny( "wind", Ogre::Any( Ogre::String( "2 3 0.5 1.5 0 0" ) ) );
            SetSceneProperty( *root, "sceneLook", "hooks/level.guplook.json" );
            const Ogre::String before = scene.viewport->getMaterialScheme();

            // no viewport: refused by name, the wind is still applied
            PLUGINGLUE::OGRE::CSceneLoaderHooks hooks;
            hooks.ApplyScene( *scene.sceneManager, *root, RenderTestGroup, "hooks/level.scene" );
            ASSERT_TRUE( GUCEF_NULL == hooks.GetLook() && HasHooksProblem( hooks, "hooks/level.guplook.json" ) && HasHooksProblem( hooks, "no viewport" ) );
            ASSERT_TRUE( hooks.HasWind() );
            const PLUGINGLUE::OGRE::CWindSettings& windSettings = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetWindSettings();
            ASSERT_TRUE( 3.0f == windSettings.GetSpeed() && 3.0f == windSettings.GetGustFrequency() && 0.5f == windSettings.GetMinGust() && 1.5f == windSettings.GetMaxGust() );
            hooks.Clear();
            ASSERT_TRUE( 0.0f == windSettings.GetGustFrequency() );

            // with a viewport
            hooks.SetViewport( scene.viewport );
            hooks.ApplyScene( *scene.sceneManager, *root, RenderTestGroup, "hooks/level.scene" );
            ASSERT_TRUE( GUCEF_NULL != hooks.GetLook() && hooks.GetLook()->IsCreated() && "hooks/level.guplook.json" == hooks.GetLookFile() );
            if ( GUCEF_NULL == hooks.GetLook() )
                throw std::exception();
            ASSERT_TRUE( scene.viewport->getMaterialScheme() == hooks.GetLook()->GetSchemeName().STL_String() );
            hooks.Update( 0.1f );
            scene.Draw( hooks.GetLook() );
            ASSERT_TRUE( hooks.GetLook()->GetCurrentSettings().tonemapper == MATERIAL::CLookSettings::TONEMAPPER_NONE );
            // a second look on the same hooks
            hooks.ApplyScene( *scene.sceneManager, *root, RenderTestGroup, "hooks/level.scene" );
            ASSERT_TRUE( HasHooksProblem( hooks, "is made already" ) );
            hooks.Clear();
            ASSERT_TRUE( GUCEF_NULL == hooks.GetLook() && scene.viewport->getMaterialScheme() == before );

            const char* const files[] = { "hooks/nocodec.guplook", "hooks/broken.guplook.json", "hooks/nothing.guplook.json" };
            for ( UInt32 f=0; f<3; ++f )
            {
                SetSceneProperty( *root, "sceneLook", files[ f ] );
                PLUGINGLUE::OGRE::CSceneLoaderHooks refused;
                refused.SetViewport( scene.viewport );
                refused.ApplyScene( *scene.sceneManager, *root, RenderTestGroup, "hooks/level.scene" );
                ASSERT_TRUE( GUCEF_NULL == refused.GetLook() && HasHooksProblem( refused, files[ f ] ) );
                refused.Clear();
            }
            // the names of a look are those of the scene file: a prefixed scene is refused
            SetSceneProperty( *root, "sceneLook", "hooks/level.guplook.json" );
            PLUGINGLUE::OGRE::CSceneLoaderHooks prefixed;
            prefixed.SetViewport( scene.viewport );
            prefixed.ApplyScene( *scene.sceneManager, *root, RenderTestGroup, "hooks/level.scene", "Prefix/" );
            ASSERT_TRUE( GUCEF_NULL == prefixed.GetLook() && HasHooksProblem( prefixed, "name prefix Prefix/" ) );
            prefixed.Clear();
            ASSERT_TRUE( scene.viewport->getMaterialScheme() == before );
            Ogre::ResourceGroupManager::getSingleton().removeResourceLocation( "hookslook", RenderTestGroup );

            // the codec of a foliage definition is its last extension, never assumed
            typedef SFX::CFoliageDefinition TFoliage;
            ASSERT_TRUE( "json" == TFoliage::GetCodecOfFileName( "level/a.gupfoliage" ) );
            ASSERT_TRUE( "json" == TFoliage::GetCodecOfFileName( "level/a.gupfoliage.json" ) );
            ASSERT_TRUE( "dnc" == TFoliage::GetCodecOfFileName( "level/a.gupfoliage.dnc" ) );
            ASSERT_TRUE( "nosuchcodec" == TFoliage::GetCodecOfFileName( "level/a.gupfoliage.nosuchcodec" ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Scene loader hooks tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBakedLightingRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.BakedLightingRender" );

    TestLightmaps();
    TestProbes();
    TestMixedLights();
    TestReflections();
    TestReflectionLayers();
    TestDirectionalSpecular();
    TestAmbientOcclusionMask();
    TestUnderSkyLight();
    TestInstanceBiases();
    TestSceneHooksBaked();
    TestSceneHooksLook();
}

/*-------------------------------------------------------------------------*/
