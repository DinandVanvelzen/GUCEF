/*
 *  pluginglueOGRE_TestApp: Tests of the HDR colour of particles (GucefHdrColour) and the instance record of mesh particles (GucefParticleInstance)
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

#include "OgreMaterialManager.h"
#include "OgreMaterialSerializer.h"
#include "OgrePass.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreRenderTexture.h"
#include "OgreManualObject.h"
#include "OgreSceneNode.h"
#include "OgreScriptCompiler.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreShaderSubRenderState.h"
#include "OgreException.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H
#include "pluginglueOGRE_CHdrColourSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CHdrColourSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H
#include "pluginglueOGRE_CParticleInstanceSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATEFACTORY_H
#include "pluginglueOGRE_CParticleInstanceSubRenderStateFactory.h"
#define GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATEFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATEFACTORY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H
#include "pluginglueOGRE_CHdrRenderPath.h"
#define GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H ? */

#include "TestRenderScene.h"
#include "TestParticleColour.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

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

const char* const SheetTexture = "pluginglueOGRE_TestApp/ParticleColour/Sheet";

/** The material script of the pass that 'rtshaderLines' extend */
void
LoadMaterial( const CORE::CString& name, const CORE::CString& passLines, const CORE::CString& rtshaderLines )
{GUCEF_TRACE;

    const CORE::CString script = "material " + name + "\n{\n technique\n {\n  pass\n  {\n   lighting off\n   cull_hardware none\n   depth_check off\n   depth_write off\n" +
                               passLines + "   rtshader_system\n   {\n" + rtshaderLines + "   }\n  }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.C_String() ), script.ByteSize() - 1, false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, RenderTestGroup );
}

/*-------------------------------------------------------------------------*/

/** A sheet of 2 x 2 texels: red, green on the first row, blue, white on the second */
void
MakeSheet( void )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( SheetTexture, RenderTestGroup, Ogre::TEX_TYPE_2D, 2, 2, 0, Ogre::PF_BYTE_RGBA );
    const UInt8 texels[ 16 ] = { 255, 0, 0, 255,   0, 255, 0, 255,   0, 0, 255, 255,   255, 255, 255, 255 };
    texture->getBuffer()->blitFromMemory( Ogre::PixelBox( 2, 2, 1, Ogre::PF_BYTE_RGBA, const_cast< UInt8* >( texels ) ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  A square of 2 metres in the plane z = 0 with the texture coordinates 0..1 and, when 'instance' is set, the record of a mesh
 *  particle from the texture coordinate set 1: the identity matrix (rows in the sets 1 to 3), the rectangle (4), the colour (5) and
 *  the next frame with the fraction (6). 'colour' goes to the vertex colour when 'instance' is not set.
 */
void
AddQuad( CLookTestScene& scene, const CORE::CString& material, bool instance, const Float32 rect[ 4 ], const Float32 colour[ 4 ], const Float32 next[ 4 ] )
{GUCEF_TRACE;

    Ogre::ManualObject* quad = scene.sceneManager->createManualObject( "quad" + CORE::ToString( rand() ) );
    quad->begin( material.STL_String(), Ogre::RenderOperation::OT_TRIANGLE_LIST, RenderTestGroup );
    const Float32 corners[ 4 ][ 2 ] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad->position( corners[ i ][ 0 ], corners[ i ][ 1 ], 0.0f );
        quad->normal( 0.0f, 0.0f, 1.0f );
        quad->textureCoord( corners[ i ][ 0 ] * 0.5f + 0.5f, 0.5f - corners[ i ][ 1 ] * 0.5f );
        if ( instance )
        {
            quad->textureCoord( 1.0f, 0.0f, 0.0f, 0.0f );
            quad->textureCoord( 0.0f, 1.0f, 0.0f, 0.0f );
            quad->textureCoord( 0.0f, 0.0f, 1.0f, 0.0f );
            quad->textureCoord( rect[ 0 ], rect[ 1 ], rect[ 2 ], rect[ 3 ] );
            quad->textureCoord( colour[ 0 ], colour[ 1 ], colour[ 2 ], colour[ 3 ] );
            if ( GUCEF_NULL != next )
                quad->textureCoord( next[ 0 ], next[ 1 ], next[ 2 ], next[ 3 ] );
        }
        else
        {
            quad->colour( colour[ 0 ], colour[ 1 ], colour[ 2 ], colour[ 3 ] );
        }
    }
    quad->triangle( 0, 1, 2 );
    quad->triangle( 0, 2, 3 );
    quad->end();
    scene.sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( quad );
}

/*-------------------------------------------------------------------------*/

/** The centre pixel of the scene drawn into a render target of 16 bit floats, 4 values */
bool
DrawFloat( CLookTestScene& scene, Float32 centre[ 4 ] )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( "pluginglueOGRE_TestApp/ParticleColour/Float", RenderTestGroup, Ogre::TEX_TYPE_2D,
                                                                                  RenderTargetSize, RenderTargetSize, 0, Ogre::PF_FLOAT16_RGBA, Ogre::TU_RENDERTARGET );
    Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    Ogre::Viewport* viewport = target->addViewport( scene.camera );
    viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 0 ) );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    target->update();
    GUCEF::vector< Float32 > values( (size_t) RenderTargetSize * RenderTargetSize * 4 );
    texture->getBuffer()->blitToMemory( Ogre::PixelBox( RenderTargetSize, RenderTargetSize, 1, Ogre::PF_FLOAT32_RGBA, &values[ 0 ] ) );
    const size_t at = ( (size_t) ( RenderTargetSize / 2 ) * RenderTargetSize + RenderTargetSize / 2 ) * 4;
    for ( UInt32 i=0; i<4; ++i )
        centre[ i ] = values[ at + i ];
    const bool isHdr = PLUGINGLUE::OGRE::CHdrRenderPath::IsHdrTarget( target );
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( texture );
    return isHdr;
}

/*-------------------------------------------------------------------------*/

bool
Near( Float32 expected, Float32 value, Float32 tolerance )
{
    return ::fabs( expected - value ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

void
TestScriptRoundTrip( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HdrColour and ParticleInstance: the script properties are read by their factories, kept in the render state of the material and written back; bad values are refused" )
        try
        {
            LoadMaterial( "pluginglueOGRE_TestApp/ParticleColour/Script", "", "    gucef_hdr_colour 20\n" );
            LoadMaterial( "pluginglueOGRE_TestApp/ParticleColour/ScriptInstance", "", "    transform_stage instanced 1\n    gucef_particle_instance 1 blend hdr 20\n" );
            Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            Ogre::MaterialPtr hdr = Ogre::MaterialManager::getSingleton().getByName( "pluginglueOGRE_TestApp/ParticleColour/Script", RenderTestGroup );
            Ogre::MaterialPtr instance = Ogre::MaterialManager::getSingleton().getByName( "pluginglueOGRE_TestApp/ParticleColour/ScriptInstance", RenderTestGroup );
            ASSERT_TRUE( hdr && instance );
            // the rtshader_system section of the script made the shader based techniques
            ASSERT_TRUE( GUCEF_NULL != generator.getRenderState( Ogre::MSN_SHADERGEN, *hdr, 0 ) && GUCEF_NULL != generator.getRenderState( Ogre::MSN_SHADERGEN, *instance, 0 ) );

            PLUGINGLUE::OGRE::CHdrColourSubRenderState* hdrState = GUCEF_NULL;
            const Ogre::RTShader::SubRenderStateList& hdrList = generator.getRenderState( Ogre::MSN_SHADERGEN, *hdr, 0 )->getSubRenderStates();
            for ( Ogre::RTShader::SubRenderStateList::const_iterator i = hdrList.begin(); i != hdrList.end(); ++i )
                if ( (*i)->getType() == PLUGINGLUE::OGRE::CHdrColourSubRenderState::GetTypeName() )
                    hdrState = static_cast< PLUGINGLUE::OGRE::CHdrColourSubRenderState* >( *i );
            ASSERT_TRUE( GUCEF_NULL != hdrState && Near( 20.0f, hdrState->GetScale(), 1e-4f ) );

            PLUGINGLUE::OGRE::CParticleInstanceSubRenderState* instanceState = GUCEF_NULL;
            const Ogre::RTShader::SubRenderStateList& instanceList = generator.getRenderState( Ogre::MSN_SHADERGEN, *instance, 0 )->getSubRenderStates();
            for ( Ogre::RTShader::SubRenderStateList::const_iterator i = instanceList.begin(); i != instanceList.end(); ++i )
                if ( (*i)->getType() == PLUGINGLUE::OGRE::CParticleInstanceSubRenderState::GetTypeName() )
                    instanceState = static_cast< PLUGINGLUE::OGRE::CParticleInstanceSubRenderState* >( *i );
            ASSERT_TRUE( GUCEF_NULL != instanceState && 1 == instanceState->GetFirstTexCoordSet() && instanceState->IsBlend() && Near( 20.0f, instanceState->GetHdrScale(), 1e-4f ) );

            // written back as the script form
            PLUGINGLUE::OGRE::CHdrColourSubRenderStateFactory hdrFactory;
            PLUGINGLUE::OGRE::CParticleInstanceSubRenderStateFactory instanceFactory;
            Ogre::MaterialSerializer hdrSerializer;
            hdrFactory.writeInstance( &hdrSerializer, hdrState, GUCEF_NULL, GUCEF_NULL );
            ASSERT_TRUE( CORE::CString( hdrSerializer.getQueuedAsString() ).HasSubstr( "gucef_hdr_colour 20" ) >= 0 );
            Ogre::MaterialSerializer instanceSerializer;
            instanceFactory.writeInstance( &instanceSerializer, instanceState, GUCEF_NULL, GUCEF_NULL );
            ASSERT_TRUE( CORE::CString( instanceSerializer.getQueuedAsString() ).HasSubstr( "gucef_particle_instance 1 blend hdr 20" ) >= 0 );

            // the highest texture coordinate set is 7: the record from set 3 with blend needs 8
            ASSERT_TRUE( 6 == PLUGINGLUE::OGRE::CParticleInstanceSubRenderState::GetLastTexCoordSet( 1, true ) && 8 == PLUGINGLUE::OGRE::CParticleInstanceSubRenderState::GetLastTexCoordSet( 3, true ) );
            ASSERT_TRUE( 7 == PLUGINGLUE::OGRE::CParticleInstanceSubRenderState::GetLastTexCoordSet( 3, false ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ParticleColour tests: " << e.getFullDescription() );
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
TestHdrColourTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HdrColour: a colour stored with the scale 4 is folded into the alpha in an 8 bit target and keeps its energy unfolded in a float target" )
        try
        {
            LoadMaterial( "pluginglueOGRE_TestApp/ParticleColour/Hdr", "   diffuse vertexcolour\n   scene_blend src_alpha one\n", "    gucef_hdr_colour 4\n" );
            {
                // (4, 4, 4) with the alpha 1/4 stored as (1, 1, 1, 1/4): the target of 8 bits shows (1, 1, 1), the float target 4 x 1/4
                CLookTestScene scene( "pluginglueOGRE_TestApp/ParticleColour/HdrScene" );
                const Float32 stored[ 4 ] = { 1.0f, 1.0f, 1.0f, 0.25f };
                AddQuad( scene, "pluginglueOGRE_TestApp/ParticleColour/Hdr", false, GUCEF_NULL, stored, GUCEF_NULL );
                scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( scene.Byte( 32, 32, 0 ) >= 250 && scene.Byte( 32, 32, 1 ) >= 250 && scene.Byte( 32, 32, 2 ) >= 250 );
                Float32 centre[ 4 ];
                ASSERT_TRUE( DrawFloat( scene, centre ) );
                ASSERT_TRUE( Near( 1.0f, centre[ 0 ], 0.02f ) && Near( 1.0f, centre[ 1 ], 0.02f ) && Near( 1.0f, centre[ 2 ], 0.02f ) );
            }
            {
                // (2, 1, 1/2) with the alpha 1/2: pow( c / 4, 1 / 2.2 ) stored; 8 bits: the fold gives (1, 1/2, 1/4) with the alpha 1, the float target (1, 1/2, 1/4)
                CLookTestScene scene( "pluginglueOGRE_TestApp/ParticleColour/HdrScene2" );
                const Float32 stored[ 4 ] = { (Float32) ::pow( 0.5, 1.0 / 2.2 ), (Float32) ::pow( 0.25, 1.0 / 2.2 ), (Float32) ::pow( 0.125, 1.0 / 2.2 ), 0.5f };
                AddQuad( scene, "pluginglueOGRE_TestApp/ParticleColour/Hdr", false, GUCEF_NULL, stored, GUCEF_NULL );
                scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( Near( 255.0f, (Float32) scene.Byte( 32, 32, 0 ), 3.0f ) && Near( 128.0f, (Float32) scene.Byte( 32, 32, 1 ), 4.0f ) && Near( 64.0f, (Float32) scene.Byte( 32, 32, 2 ), 4.0f ) );
                Float32 centre[ 4 ];
                ASSERT_TRUE( DrawFloat( scene, centre ) );
                ASSERT_TRUE( Near( 1.0f, centre[ 0 ], 0.03f ) && Near( 0.5f, centre[ 1 ], 0.03f ) && Near( 0.25f, centre[ 2 ], 0.03f ) );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ParticleColour tests: " << e.getFullDescription() );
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
TestInstanceRecord( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ParticleInstance: the rectangle of the frame, the blend with the next frame and the colour of the record of a mesh particle, folded in an 8 bit target and unfolded in a float target" )
        try
        {
            MakeSheet();
            const CORE::CString unit = "   texture_unit\n   {\n    texture pluginglueOGRE_TestApp/ParticleColour/Sheet 2d 0 PF_BYTE_RGBA\n    filtering none\n    tex_address_mode clamp\n   }\n";
            LoadMaterial( "pluginglueOGRE_TestApp/ParticleColour/Frame", "   diffuse 1 1 1 1\n" + unit, "    transform_stage instanced 1\n    gucef_particle_instance 1\n" );
            LoadMaterial( "pluginglueOGRE_TestApp/ParticleColour/Blend", "   diffuse 1 1 1 1\n" + unit, "    transform_stage instanced 1\n    gucef_particle_instance 1 blend\n" );
            LoadMaterial( "pluginglueOGRE_TestApp/ParticleColour/InstanceHdr", "   diffuse 1 1 1 1\n" + unit, "    transform_stage instanced 1\n    gucef_particle_instance 1 hdr 4\n" );
            {
                // the frame in the first row, second column (green) with the colour (1, 1/2, 1/4) of the particle
                CLookTestScene scene( "pluginglueOGRE_TestApp/ParticleColour/FrameScene" );
                const Float32 rect[ 4 ] = { 0.5f, 0.0f, 0.5f, 0.5f };
                const Float32 colour[ 4 ] = { 1.0f, 0.5f, 0.25f, 1.0f };
                AddQuad( scene, "pluginglueOGRE_TestApp/ParticleColour/Frame", true, rect, colour, GUCEF_NULL );
                scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( Near( 0.0f, (Float32) scene.Byte( 32, 32, 0 ), 3.0f ) && Near( 128.0f, (Float32) scene.Byte( 32, 32, 1 ), 3.0f ) && Near( 0.0f, (Float32) scene.Byte( 32, 32, 2 ), 3.0f ) );
            }
            {
                // the frame green blended halfway with the frame blue: (0, 1/2, 1/2)
                CLookTestScene scene( "pluginglueOGRE_TestApp/ParticleColour/BlendScene" );
                const Float32 rect[ 4 ] = { 0.5f, 0.0f, 0.5f, 0.5f };
                const Float32 colour[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
                const Float32 next[ 4 ] = { 0.0f, 0.5f, 0.5f, 0.0f };
                AddQuad( scene, "pluginglueOGRE_TestApp/ParticleColour/Blend", true, rect, colour, next );
                scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( Near( 0.0f, (Float32) scene.Byte( 32, 32, 0 ), 3.0f ) && Near( 128.0f, (Float32) scene.Byte( 32, 32, 1 ), 3.0f ) && Near( 128.0f, (Float32) scene.Byte( 32, 32, 2 ), 3.0f ) );
            }
            {
                // the white frame with the HDR colour (2, 1, 1/2) stored for the scale 4
                CLookTestScene scene( "pluginglueOGRE_TestApp/ParticleColour/HdrScene" );
                const Float32 rect[ 4 ] = { 0.5f, 0.5f, 0.5f, 0.5f };
                const Float32 colour[ 4 ] = { (Float32) ::pow( 0.5, 1.0 / 2.2 ), (Float32) ::pow( 0.25, 1.0 / 2.2 ), (Float32) ::pow( 0.125, 1.0 / 2.2 ), 1.0f };
                AddQuad( scene, "pluginglueOGRE_TestApp/ParticleColour/InstanceHdr", true, rect, colour, GUCEF_NULL );
                scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( Near( 255.0f, (Float32) scene.Byte( 32, 32, 0 ), 3.0f ) && Near( 128.0f, (Float32) scene.Byte( 32, 32, 1 ), 4.0f ) && Near( 64.0f, (Float32) scene.Byte( 32, 32, 2 ), 4.0f ) );
                Float32 centre[ 4 ];
                ASSERT_TRUE( DrawFloat( scene, centre ) );
                ASSERT_TRUE( Near( 2.0f, centre[ 0 ], 0.06f ) && Near( 1.0f, centre[ 1 ], 0.04f ) && Near( 0.5f, centre[ 2 ], 0.03f ) );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ParticleColour tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformParticleColourRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.ParticleColour" );

    TestScriptRoundTrip();
    TestHdrColourTargets();
    TestInstanceRecord();
}

/*-------------------------------------------------------------------------*/
