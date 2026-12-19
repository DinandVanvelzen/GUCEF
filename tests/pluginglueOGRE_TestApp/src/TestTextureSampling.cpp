/*
 *  pluginglueOGRE_TestApp: Test application for the Ogre glue modules (pluginglueOGRE, OgrePlugin_GucefVFS, OgreCodec_GucefIMAGE)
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
#include <algorithm>

#include "OgreCamera.h"
#include "OgreGpuProgramManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgrePass.h"
#include "OgreRectangle2D.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreRenderTexture.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreShaderGenerator.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreTextureUnitState.h"
#include "OgreViewport.h"

#include "gucef_test_framework.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#include "TestRenderScene.h"
#include "TestTextureSampling.h"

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

/** The ramp of the compressed colour textures: one block of 4x4 texels per step */
const UInt32 StepCount = 8;
const UInt32 TextureSide = 4 * StepCount;
const UInt32 TargetSide = 64;

typedef GUCEF::vector< UInt8 > TByteVector;

/*-------------------------------------------------------------------------*/

/** Writes values of a number of bits from the lowest bit of the block upwards */
class CBitWriter
{
    public:

    explicit CBitWriter( UInt8* block ) : m_block( block ), m_position( 0 ) {GUCEF_TRACE; }

    void Write( UInt32 value, UInt32 bits )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<bits; ++i, ++m_position )
            if ( 0 != ( value & ( 1u << i ) ) )
                m_block[ m_position / 8 ] |= (UInt8) ( 1u << ( m_position % 8 ) );
    }

    private:

    UInt8* m_block;
    UInt32 m_position;
};

/*-------------------------------------------------------------------------*/

/** A grey that the 5 bits of a BC1 end point keep exactly and the 6 bits of its green within 2; BC7 keeps it exactly */
UInt8
GetGrey( UInt32 step )
{GUCEF_TRACE;

    const UInt32 five = 3 + 4 * step;
    return (UInt8) ( ( five << 3 ) | ( five >> 2 ) );
}

/*-------------------------------------------------------------------------*/

/** The blocks of the ramp: columns of blocks of one grey */
void
MakeBlocks( Ogre::PixelFormat format, TByteVector& bytes )
{GUCEF_TRACE;

    const UInt32 blockSize = Ogre::PF_DXT1 == format ? 8 : 16;
    bytes.assign( blockSize * StepCount * StepCount, 0 );
    for ( UInt32 b=0; b<StepCount*StepCount; ++b )
    {
        UInt8* block = &bytes[ b * blockSize ];
        const UInt32 grey = GetGrey( b % StepCount );
        if ( Ogre::PF_DXT1 == format )
        {
            // both end points the grey, every index 0
            const UInt16 colour = (UInt16) ( ( ( grey >> 3 ) << 11 ) | ( ( grey >> 2 ) << 5 ) | ( grey >> 3 ) );
            memcpy( block, &colour, 2 );
            memcpy( block + 2, &colour, 2 );
        }
        else
        {
            // BC7 mode 6: end points of 7 bits per channel with a shared lowest bit each, every index 0
            CBitWriter writer( block );
            writer.Write( 1u << 6, 7 );
            for ( UInt32 channel=0; channel<4; ++channel )
                for ( UInt32 end=0; end<2; ++end )
                    writer.Write( 3 == channel ? 127 : grey >> 1, 7 );
            writer.Write( grey & 1, 1 );
            writer.Write( grey & 1, 1 );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** A picture over the whole target through an unlit material that samples the texture without filtering */
void
DrawTexture( const Ogre::TexturePtr& texture, TByteVector& pixels )
{GUCEF_TRACE;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( "TextureSamplingMaterial", RenderTestGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( false );
    pass->setCullingMode( Ogre::CULL_NONE );
    pass->setDepthCheckEnabled( false );
    Ogre::TextureUnitState* unit = pass->createTextureUnitState();
    unit->setTexture( texture );
    unit->setTextureFiltering( Ogre::TFO_NONE );

    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    Ogre::RTShader::ShaderGenerator::getSingleton()._setActiveSceneManager( sceneManager );
    Ogre::Camera* camera = sceneManager->createCamera( "camera" );
    sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( camera );
    Ogre::Rectangle2D* rectangle = OGRE_NEW Ogre::Rectangle2D( true );
    rectangle->setCorners( -1, 1, 1, -1 );
    rectangle->setBoundingBox( Ogre::AxisAlignedBox::BOX_INFINITE );
    rectangle->setMaterial( material );
    sceneManager->getRootSceneNode()->attachObject( rectangle );

    Ogre::TexturePtr view = Ogre::TextureManager::getSingleton().createManual( "TextureSamplingView", Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, TargetSide, TargetSide, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
    Ogre::RenderTarget* target = view->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    Ogre::Viewport* viewport = target->addViewport( camera );
    viewport->setBackgroundColour( Ogre::ColourValue( 1, 0, 1, 1 ) );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    target->update();
    pixels.assign( (size_t) TargetSide * TargetSide * 4, 0 );
    target->copyContentsToMemory( Ogre::Box( 0, 0, TargetSide, TargetSide ), Ogre::PixelBox( TargetSide, TargetSide, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( view );
    OGRE_DELETE rectangle;
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    Ogre::MaterialManager::getSingleton().remove( material );
}

/*-------------------------------------------------------------------------*/

/** The largest difference between the ramp of a compressed texture and the one of an uncompressed texture */
Int32
GetRampError( Ogre::PixelFormat format, bool gamma )
{GUCEF_TRACE;

    TByteVector blocks, texels( TextureSide * TextureSide * 4, 255 ), compressed, reference;
    MakeBlocks( format, blocks );
    for ( UInt32 i=0; i<TextureSide*TextureSide; ++i )
        memset( &texels[ i * 4 ], GetGrey( ( i % TextureSide ) / 4 ), 3 );

    Ogre::TextureManager& textures = Ogre::TextureManager::getSingleton();
    Ogre::TexturePtr plain = textures.createManual( "TextureSamplingPlain", RenderTestGroup, Ogre::TEX_TYPE_2D, TextureSide, TextureSide, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_STATIC, GUCEF_NULL, gamma );
    plain->getBuffer()->blitFromMemory( Ogre::PixelBox( TextureSide, TextureSide, 1, Ogre::PF_BYTE_RGBA, &texels[ 0 ] ) );
    Ogre::TexturePtr packed = textures.createManual( "TextureSamplingPacked", RenderTestGroup, Ogre::TEX_TYPE_2D, TextureSide, TextureSide, 0, format, Ogre::TU_STATIC, GUCEF_NULL, gamma );
    packed->getBuffer()->blitFromMemory( Ogre::PixelBox( TextureSide, TextureSide, 1, format, &blocks[ 0 ] ) );
    DrawTexture( plain, reference );
    DrawTexture( packed, compressed );
    textures.remove( plain );
    textures.remove( packed );

    Int32 worst = 0, darkest = 255, brightest = 0;
    for ( size_t i=0; i<reference.size(); ++i )
    {
        if ( 3 == i % 4 )
            continue;
        worst = std::max( worst, abs( (Int32) reference[ i ] - (Int32) compressed[ i ] ) );
        darkest = std::min( darkest, (Int32) reference[ i ] );
        brightest = std::max( brightest, (Int32) reference[ i ] );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Texture sampling: " << Ogre::PixelUtil::getFormatName( format ) << ( gamma ? " sRGB" : " linear" ) << ": the ramp of the reference is "
        << darkest << " to " << brightest << ", the largest difference " << worst );
    return darkest < brightest ? worst : 255;
}

/*-------------------------------------------------------------------------*/

void
TestCompressed( Ogre::PixelFormat format, Int32 tolerance )
{GUCEF_TRACE;

    ASSERT_TRUE( tolerance >= GetRampError( format, false ) );
    ASSERT_TRUE( tolerance >= GetRampError( format, true ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformTextureSamplingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "TextureSampling" );

    const CORE::CString noRender = GetNoRenderReason();
    if ( !noRender.IsNULLOrEmpty() )
    {
        GUCEF_TESTFW_TESTCASE( "TextureSampling: the drawing tests need a render system" )
            GUCEF_TESTFW_SKIP( noRender.C_String() );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    bool isReady = false;
    GUCEF_TESTFW_TESTCASE( "TextureSampling: Ogre starts with the OpenGL 3+ render system" )
        try
        {
            isReady = SetUpRenderOgre();
            ASSERT_TRUE( isReady );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( isReady )
    {
        GUCEF_TESTFW_TESTCASE( "TextureSampling: a texture without filter settings of its own is sampled trilinear with anisotropy" )
            try
            {
                Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( "TextureSamplingDefault", RenderTestGroup );
                const Ogre::TextureUnitState* unit = material->getTechnique( 0 )->getPass( 0 )->createTextureUnitState();
                ASSERT_TRUE( Ogre::FO_ANISOTROPIC == unit->getTextureFiltering( Ogre::FT_MIN ) );
                ASSERT_TRUE( Ogre::FO_ANISOTROPIC == unit->getTextureFiltering( Ogre::FT_MAG ) );
                ASSERT_TRUE( Ogre::FO_LINEAR == unit->getTextureFiltering( Ogre::FT_MIP ) );
                ASSERT_TRUE( 1 < unit->getTextureAnisotropy() );

                // a unit that only clamps its coordinates keeps the filter, one that sets a filter has that one
                Ogre::TextureUnitState* clamped = material->getTechnique( 0 )->getPass( 0 )->createTextureUnitState();
                clamped->setTextureAddressingMode( Ogre::TAM_CLAMP );
                ASSERT_TRUE( Ogre::TAM_CLAMP == clamped->getTextureAddressingMode().u && Ogre::TAM_WRAP == unit->getTextureAddressingMode().u );
                ASSERT_TRUE( Ogre::FO_ANISOTROPIC == clamped->getTextureFiltering( Ogre::FT_MIN ) && Ogre::FO_LINEAR == clamped->getTextureFiltering( Ogre::FT_MIP ) );
                ASSERT_TRUE( unit->getTextureAnisotropy() == clamped->getTextureAnisotropy() );
                clamped->setTextureFiltering( Ogre::TFO_NONE );
                ASSERT_TRUE( Ogre::FO_POINT == clamped->getTextureFiltering( Ogre::FT_MIN ) && Ogre::FO_ANISOTROPIC == unit->getTextureFiltering( Ogre::FT_MIN ) );
                Ogre::MaterialManager::getSingleton().remove( material );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "TextureSampling: the filter of the configuration is saved, loaded and given to the default sampler; an unknown one is the default" )
            try
            {
                PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
                CORE::CDataNode original, changed, saved;
                ASSERT_TRUE( setup.SaveConfig( original ) );
                ASSERT_TRUE( setup.SaveConfig( changed ) );
                changed.Find( "Ogre" )->SetAttribute( "textureFiltering", "trilinear" );
                changed.Find( "Ogre" )->SetAttribute( "textureAnisotropy", (UInt32) 4 );
                changed.Find( "Ogre" )->SetAttribute( "hardwareSkinning", false );
                changed.Find( "Ogre" )->SetAttribute( "hardwareSkinningBones", (UInt32) 1000 );
                changed.Find( "Ogre" )->SetAttribute( "normalisedBlendWeights", false );
                ASSERT_TRUE( setup.LoadConfig( changed ) );
                const Ogre::SamplerPtr& sampler = Ogre::TextureManager::getSingleton().getDefaultSampler();
                ASSERT_TRUE( PLUGINGLUE::OGRE::COgreRootSetup::TextureFilteringTrilinear == setup.GetTextureFiltering() );
                ASSERT_TRUE( Ogre::FO_LINEAR == sampler->getFiltering( Ogre::FT_MIN ) && Ogre::FO_LINEAR == sampler->getFiltering( Ogre::FT_MIP ) );
                ASSERT_TRUE( 4 == setup.GetTextureAnisotropy() );
                ASSERT_FALSE( setup.GetHardwareSkinningEnabled() );
                ASSERT_TRUE( 256 == setup.GetHardwareSkinningBones() );
                ASSERT_FALSE( setup.GetNormalisedBlendWeights() );
                ASSERT_TRUE( Ogre::VET_FLOAT1 == Ogre::MeshManager::getSingleton().getBlendWeightsBaseElementType() );
                ASSERT_TRUE( setup.SaveConfig( saved ) );
                ASSERT_TRUE( "Trilinear" == saved.Find( "Ogre" )->GetAttributeValue( "textureFiltering" ).AsString( CORE::CString::Empty, true ) );
                changed.Find( "Ogre" )->SetAttribute( "textureFiltering", "sharp" );
                ASSERT_TRUE( setup.LoadConfig( changed ) );
                ASSERT_TRUE( PLUGINGLUE::OGRE::COgreRootSetup::TextureFilteringAnisotropic == setup.GetTextureFiltering() );
                ASSERT_TRUE( Ogre::FO_ANISOTROPIC == sampler->getFiltering( Ogre::FT_MIN ) && 4 == sampler->getAnisotropy() );
                ASSERT_TRUE( setup.LoadConfig( original ) );
                ASSERT_TRUE( setup.GetHardwareSkinningEnabled() && setup.GetNormalisedBlendWeights() );
                ASSERT_TRUE( PLUGINGLUE::OGRE::COgreRootSetup::DefaultTextureAnisotropy == sampler->getAnisotropy() );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "TextureSampling: a BC1 colour texture sampled as sRGB equals the uncompressed one" )
            try
            {
                if ( !Ogre::Root::getSingleton().getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_DXT ) )
                    GUCEF_TESTFW_SKIP( "the hardware has no S3TC" );
                else
                    TestCompressed( Ogre::PF_DXT1, 3 );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "TextureSampling: a BC7 colour texture sampled as sRGB equals the uncompressed one" )
            try
            {
                if ( !Ogre::Root::getSingleton().getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_TEXTURE_COMPRESSION_BC6H_BC7 ) )
                    GUCEF_TESTFW_SKIP( "the hardware has no BC7" );
                else
                    TestCompressed( Ogre::PF_BC7_UNORM, 1 );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
                ERRORHERE;
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END
    }

    GUCEF_TESTFW_TESTCASE( "TextureSampling: Ogre goes down in order" )
        try
        {
            TearDownRenderOgre();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ProgramCache: the second run draws with the compiled programs of the first; a damaged file is deleted and the switch turns it off" )
        try
        {
            const CORE::CString folder = CORE::RelativePath( "$MODULEDIR$/pluginglueOGRE_TestApp_programs" );
            CORE::DeleteDir( folder, true );
            CORE::CString path;
            TByteVector pictures[ 4 ];
            bool isKept = true;
            for ( UInt32 run=0; run<4 && isKept; ++run )
            {
                // 0: nothing to read, 1: the programs of 0, 2: a file with one byte changed, 3: turned off
                if ( 2 == run )
                {
                    CORE::CDynamicBuffer file;
                    ASSERT_TRUE( file.LoadContentFromFile( path ) && 1000 < file.GetDataSize() );
                    file.AsTypePtr< UInt8 >()[ file.GetDataSize() - 100 ] ^= 1;
                    ASSERT_TRUE( file.WriteContentToFile( path, 0, true ) );
                }
                ASSERT_TRUE( SetUpRenderOgre( folder, 3 != run ) );
                const PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
                if ( 0 == run && !Ogre::GpuProgramManager::canGetCompiledShaderBuffer() )
                    isKept = false;
                path = setup.GetProgramCacheFilePath();
                ASSERT_TRUE( ( 1 == run || 3 == run ) == CORE::FileExists( path ) );
                Ogre::TexturePtr grey = Ogre::TextureManager::getSingleton().createManual( "ProgramCacheGrey", RenderTestGroup, Ogre::TEX_TYPE_2D, 4, 4, 0, Ogre::PF_BYTE_RGBA );
                TByteVector texels( 4 * 4 * 4, 100 );
                grey->getBuffer()->blitFromMemory( Ogre::PixelBox( 4, 4, 1, Ogre::PF_BYTE_RGBA, &texels[ 0 ] ) );
                DrawTexture( grey, pictures[ run ] );
                Ogre::TextureManager::getSingleton().remove( grey );
                grey.reset();
                ASSERT_TRUE( !isKept || ( 0 == run || 2 == run ) == Ogre::GpuProgramManager::getSingleton().isCacheDirty() );
                ASSERT_TRUE( ( isKept && 3 != run ) == Ogre::GpuProgramManager::getSingleton().getSaveMicrocodesToCache() );
                ASSERT_TRUE( 100 == pictures[ run ][ 0 ] && pictures[ 0 ] == pictures[ run ] );
                TearDownRenderOgre();
                ASSERT_TRUE( isKept == CORE::FileExists( path ) );
            }
            CORE::DeleteDir( folder, true );
            if ( !isKept )
                GUCEF_TESTFW_SKIP( "the render system gives no compiled programs" );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
