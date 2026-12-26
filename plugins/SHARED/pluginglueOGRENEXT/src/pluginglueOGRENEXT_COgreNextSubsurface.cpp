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

#include "OgreCamera.h"
#include "OgreDepthBuffer.h"
#include "OgreGpuProgramParams.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreItem.h"
#include "OgreEntity.h"
#include "OgrePass.h"
#include "OgreRoot.h"
#include "OgreSubEntity.h"
#include "OgreSubItem.h"
#include "OgreTechnique.h"
#include "Compositor/OgreCompositorNodeDef.h"
#include "Compositor/Pass/PassScene/OgreCompositorPassSceneDef.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H
#include "pluginglueOGRENEXT_COgreNextOutline.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOUTLINE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#include "pluginglueOGRENEXT_COgreNextScreenSpace.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACE_H
#include "pluginglueOGRENEXT_COgreNextSubsurface.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACE_H ? */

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

const char* const ShaderSource = "GucefPostProcess";
const char* const TextureNames[] = { "sceneTex", "depthTex", "auxTex" };
const char* const BlurTextureName = "LookSubsurfaceBlur";
const char* const SplitProperty = "gucef_subsurface_split";
const Int32 ProfileModel = 4;               // of the property gucef_shading_model
const UInt32 NoChangeCount = 0xFFFFFFFF;

/** The object that a renderable is a part of, NULL for another kind of object. 'isV1' is set for one of the namespace v1 */
Ogre::MovableObject*
GetObjectOf( Ogre::Renderable* renderable, bool& isV1 )
{GUCEF_TRACE;

    Ogre::SubItem* item = dynamic_cast< Ogre::SubItem* >( renderable );
    isV1 = GUCEF_NULL == item;
    if ( GUCEF_NULL != item )
        return item->getParent();
    Ogre::v1::SubEntity* entity = dynamic_cast< Ogre::v1::SubEntity* >( renderable );
    return GUCEF_NULL != entity ? entity->getParent() : GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const COgreNextSubsurface::LightTextureName = "LookSubsurfaceLight";

/*-------------------------------------------------------------------------*/

COgreNextSubsurface::COgreNextSubsurface( void )
    : COgreNextHlmsPassFeature( Order )
    , m_name()
    , m_datablocks()
    , m_changeCount( NoChangeCount )
    , m_isActive( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextSubsurface::~COgreNextSubsurface()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSubsurface::Create( const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    Release();
    m_name = name;
    // the passes 11 and 12 of GucefPostProcess.any
    m_materials[ 0 ] = COgreNextQuadPass::MakeMaterial( m_name + "/BlurX", ShaderSource, TextureNames, 3, "GUCEF_POST_PASS=11", "GucefBloom", problem );
    if ( m_materials[ 0 ] )
        m_materials[ 1 ] = COgreNextQuadPass::MakeMaterial( m_name + "/BlurY", ShaderSource, TextureNames, 3, "GUCEF_POST_PASS=12", "GucefBloom", problem );
    if ( !m_materials[ 1 ] )
    {
        Release();
        return false;
    }
    Ogre::HlmsBlendblock blendblock;
    blendblock.setBlendType( Ogre::SBT_ADD );
    m_materials[ 1 ]->getTechnique( 0 )->getPass( 0 )->setBlendblock( blendblock );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSubsurface::Release( void )
{GUCEF_TRACE;

    m_materials[ 0 ].reset();
    m_materials[ 1 ].reset();
    if ( !m_name.IsNULLOrEmpty() )
    {
        COgreNextQuadPass::RemoveMaterial( m_name + "/BlurX" );
        COgreNextQuadPass::RemoveMaterial( m_name + "/BlurY" );
    }
    m_datablocks.clear();
    m_changeCount = NoChangeCount;
    m_isActive = false;
    m_name.Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSubsurface::IsCreated( void ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSubsurface::UpdateObjects( const COgreNextHlmsPbs& hlms )
{GUCEF_TRACE;

    if ( m_changeCount != hlms.GetExtensionChangeCount() )
    {
        hlms.GetDatablocksWithProperty( "gucef_shading_model", ProfileModel, m_datablocks );
        m_changeCount = hlms.GetExtensionChangeCount();
    }
    for ( size_t i=0; i<m_datablocks.size(); ++i )
    {
        const Ogre::HlmsDatablock* datablock = hlms.GetDatablockWithExtension( m_datablocks[ i ] );
        if ( GUCEF_NULL == datablock )
            continue;
        const Ogre::vector< Ogre::Renderable* >::type& renderables = datablock->getLinkedRenderables();
        for ( size_t r=0; r<renderables.size(); ++r )
        {
            bool isV1 = false;
            Ogre::MovableObject* object = GetObjectOf( renderables[ r ], isV1 );
            if ( GUCEF_NULL == object || object->getRenderQueueGroup() >= 200 ||
                 COgreNextOutline::V2Queue == object->getRenderQueueGroup() || COgreNextOutline::V1Queue == object->getRenderQueueGroup() )
                continue;
            const UInt8 queue = isV1 ? V1Queue : V2Queue;
            if ( queue != object->getRenderQueueGroup() )
                object->setRenderQueueGroup( queue );
        }
    }
    return !m_datablocks.empty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSubsurface::AddTextures( Ogre::CompositorNodeDef& node, const char* depth )
{GUCEF_TRACE;

    COgreNextQuadPass::AddTexture( node, LightTextureName, Ogre::PFG_RGBA16_FLOAT );
    node.getRenderTargetViewDefNonConstNoThrow( LightTextureName )->depthAttachment.textureName = depth;
    COgreNextQuadPass::AddTexture( node, BlurTextureName, Ogre::PFG_RGBA16_FLOAT );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSubsurface::AddScenePasses( Ogre::CompositorNodeDef& node, UInt32 identifier, const CORE::CString& shadowNode, const char* occlusion )
{GUCEF_TRACE;

    Ogre::CompositorTargetDef* target = node.addTargetPass( LightTextureName );
    target->setNumPasses( 2 );
    for ( UInt32 i=0; i<2; ++i )
    {
        Ogre::CompositorPassSceneDef* pass = static_cast< Ogre::CompositorPassSceneDef* >( target->addPass( Ogre::PASS_SCENE ) );
        pass->setAllLoadActions( Ogre::LoadAction::Load );
        pass->mLoadActionColour[ 0 ] = 0 == i ? Ogre::LoadAction::Clear : Ogre::LoadAction::Load;
        pass->setAllClearColours( Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ) );
        pass->mFirstRQ = 0 == i ? V2Queue : V1Queue;
        pass->mLastRQ = (Ogre::uint8) ( pass->mFirstRQ + 1 );
        pass->mIncludeOverlays = false;
        pass->mUpdateLodLists = false;
        pass->mIdentifier = identifier;
        if ( GUCEF_NULL != occlusion )
            pass->mExposedTextures.push_back( occlusion );
        if ( !shadowNode.IsNULLOrEmpty() )
            pass->mShadowNode = Ogre::IdString( shadowNode.STL_String() );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSubsurface::AddBlurPasses( Ogre::CompositorNodeDef& node, const char* viewDepth, const char* scene ) const
{GUCEF_TRACE;

    const char* const first[ 3 ] = { LightTextureName, viewDepth, LightTextureName };
    COgreNextQuadPass::Add( node, BlurTextureName, m_name + "/BlurX", first, 3, false );
    const char* const second[ 3 ] = { BlurTextureName, viewDepth, LightTextureName };
    COgreNextQuadPass::Add( node, scene, m_name + "/BlurY", second, 3, true );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSubsurface::Update( const Ogre::Camera& camera, const COgreNextHlmsPbs& hlms, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( !IsCreated() || 0 == width || 0 == height )
        return;
    for ( UInt32 i=0; i<2; ++i )
    {
        Ogre::GpuProgramParametersSharedPtr parameters = COgreNextQuadPass::GetParameters( m_materials[ i ] );
        parameters->setNamedConstant( "texSize", Ogre::Vector4( (Ogre::Real) width, (Ogre::Real) height, 1.0f / (Ogre::Real) width, 1.0f / (Ogre::Real) height ) );
        parameters->setNamedConstant( "projXY", COgreNextScreenSpace::GetProjectionParams( camera ) );
        parameters->setNamedConstant( "effect0", Ogre::Vector4( 0 == i ? 1.0f : 0.0f, 0 == i ? 0.0f : 1.0f, 0.0f, 0.0f ) );
        parameters->setNamedConstant( "profileSamples", hlms.GetSubsurfaceKernels().GetValues(), COgreNextSubsurfaceKernels::MaxProfiles * COgreNextSubsurfaceKernels::SampleCount, 4 );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSubsurface::SetActive( bool isActive )
{GUCEF_TRACE;

    m_isActive = isActive;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSubsurface::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( casterPass || !m_isActive )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( SplitProperty, 1 );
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
