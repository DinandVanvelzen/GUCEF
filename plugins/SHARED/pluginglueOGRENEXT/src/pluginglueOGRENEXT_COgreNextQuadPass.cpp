/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreMaterialManager.h"
#include "OgreDepthBuffer.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureUnitState.h"
#include "OgreHlmsDatablock.h"
#include "OgreHlmsSamplerblock.h"
#include "Compositor/OgreCompositorNode.h"
#include "Compositor/OgreCompositorNodeDef.h"
#include "Compositor/Pass/PassQuad/OgreCompositorPassQuadDef.h"

#include "pluginglueOGRENEXT_COgreNextLowLevelProgram.h"
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const VertexSource = "GucefBloom";
const char* const TextureNames[ COgreNextQuadPass::MaxTextures ] = { "firstTexture", "secondTexture", "thirdTexture", "fourthTexture", "fifthTexture" };

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Ogre::MaterialPtr
COgreNextQuadPass::MakeMaterial( const CORE::CString& name, const char* source, UInt32 textureCount, CORE::CString& problem )
{GUCEF_TRACE;

    return MakeMaterial( name, source, TextureNames, textureCount, CORE::CString::Empty, VertexSource, problem );
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
COgreNextQuadPass::MakeMaterial( const CORE::CString& name, const char* source, const char* const* textureNames, UInt32 textureCount, const CORE::CString& defines,
                                 const char* vertexSource, CORE::CString& problem )
{GUCEF_TRACE;

    // on Vulkan the standard layout has the places of four textures; both programs of a pass need the same one
    const bool hasManyTextures = textureCount > 4;
    const Ogre::PrefabRootLayout::PrefabRootLayout layout = hasManyTextures ? Ogre::PrefabRootLayout::High : Ogre::PrefabRootLayout::Standard;
    const CORE::CString vertexProgram = CORE::CString( "GucefQuadNext/" ) + vertexSource + ( hasManyTextures ? "ManyTexturesVP" : "VP" );
    const CORE::CString fragmentProgram = CORE::CString( "GucefQuadNext/" ) + source + "FP" + defines;
    try
    {
        if ( GUCEF_NULL == Ogre::MaterialManager::getSingletonPtr() )
        {
            problem = "there is no material manager";
            return Ogre::MaterialPtr();
        }
        if ( !COgreNextLowLevelProgram::Make( vertexProgram.C_String(), Ogre::GPT_VERTEX_PROGRAM, vertexSource, vertexSource, layout, problem ) ||
             !COgreNextLowLevelProgram::Make( fragmentProgram.C_String(), Ogre::GPT_FRAGMENT_PROGRAM, source, source, layout, problem, defines, vertexProgram.C_String() ) )
            return Ogre::MaterialPtr();

        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( name.STL_String(), Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME ).staticCast< Ogre::Material >();
        material->removeAllTechniques();
        Ogre::Pass* pass = material->createTechnique()->createPass();
        Ogre::HlmsMacroblock macroblock;
        macroblock.mDepthCheck = false;
        macroblock.mDepthWrite = false;
        macroblock.mCullMode = Ogre::CULL_NONE;
        pass->setMacroblock( macroblock );
        Ogre::HlmsSamplerblock samplerblock;
        samplerblock.setFiltering( Ogre::TFO_BILINEAR );
        samplerblock.setAddressingMode( Ogre::TAM_CLAMP );
        for ( UInt32 i=0; i<textureCount; ++i )
            pass->createTextureUnitState()->setSamplerblock( samplerblock );
        pass->setVertexProgram( vertexProgram.STL_String() );
        pass->setFragmentProgram( fragmentProgram.STL_String() );
        Ogre::GpuProgramParametersSharedPtr vertexParameters = pass->getVertexProgramParameters();
        vertexParameters->setIgnoreMissingParams( true );
        vertexParameters->setNamedAutoConstant( "worldViewProj", Ogre::GpuProgramParameters::ACT_WORLDVIEWPROJ_MATRIX );
        Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
        parameters->setIgnoreMissingParams( true );
        // OpenGL sets the units of the samplers as constants, the other languages bind them in the source
        for ( UInt32 i=0; i<textureCount && i<MaxTextures; ++i )
            parameters->setNamedConstant( textureNames[ i ], (Ogre::int32) i );
        material->load();
        return material;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    RemoveMaterial( name );
    return Ogre::MaterialPtr();
}

/*-------------------------------------------------------------------------*/

void
COgreNextQuadPass::RemoveMaterial( const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::MaterialManager* materials = Ogre::MaterialManager::getSingletonPtr();
    Ogre::ResourcePtr material;
    if ( GUCEF_NULL != materials )
        material = materials->getResourceByName( name.STL_String(), Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
    if ( material )
        materials->remove( material );
}

/*-------------------------------------------------------------------------*/

Ogre::GpuProgramParametersSharedPtr
COgreNextQuadPass::GetParameters( const Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    return material->getTechnique( 0 )->getPass( 0 )->getFragmentProgramParameters();
}

/*-------------------------------------------------------------------------*/

void
COgreNextQuadPass::Add( Ogre::CompositorNodeDef& node, const CORE::CString& target, const CORE::CString& material, const char* first, const char* second, const char* third )
{GUCEF_TRACE;

    const char* const sources[ 3 ] = { first, second, third };
    Add( node, target, material, sources, 3, false );
}

/*-------------------------------------------------------------------------*/

void
COgreNextQuadPass::Add( Ogre::CompositorNodeDef& node, const CORE::CString& target, const CORE::CString& material, const char* const* sources, UInt32 sourceCount, bool isBlended )
{GUCEF_TRACE;

    Ogre::CompositorTargetDef* targetPass = node.addTargetPass( target.STL_String() );
    targetPass->setNumPasses( 1 );
    Ogre::CompositorPassQuadDef* quad = static_cast< Ogre::CompositorPassQuadDef* >( targetPass->addPass( Ogre::PASS_QUAD ) );
    quad->setAllLoadActions( isBlended ? Ogre::LoadAction::Load : Ogre::LoadAction::DontCare );
    quad->mMaterialName = material.STL_String();
    for ( UInt32 i=0; i<sourceCount; ++i )
        if ( GUCEF_NULL != sources[ i ] )
            quad->addQuadTextureSource( i, sources[ i ] );
}

/*-------------------------------------------------------------------------*/

void
COgreNextQuadPass::AddTexture( Ogre::CompositorNodeDef& node, const CORE::CString& name, Ogre::PixelFormatGpu format, UInt32 width, UInt32 height, bool isKept )
{GUCEF_TRACE;

    Ogre::TextureDefinitionBase::TextureDefinition* texture = node.addTextureDefinition( name.STL_String() );
    texture->width = width;
    texture->height = height;
    texture->format = format;
    texture->depthBufferId = Ogre::DepthBuffer::POOL_NO_DEPTH;
    texture->depthBufferFormat = Ogre::PFG_UNKNOWN;
    if ( isKept )
        texture->textureFlags &= ~(Ogre::uint32) Ogre::TextureFlags::DiscardableContent;
    node.addRenderTextureView( name.STL_String() )->setForTextureDefinition( name.STL_String(), texture );
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextQuadPass::FindTexture( const Ogre::CompositorNode* node, const char* name )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node )
        return GUCEF_NULL;
    const Ogre::IdString id( name );
    const Ogre::TextureDefinitionBase::TextureDefinitionVec& textures = node->getDefinition()->getLocalTextureDefinitions();
    for ( size_t i=0; i<textures.size(); ++i )
        if ( id == textures[ i ].getName() )
            return node->getDefinedTexture( id );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
