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

#include <math.h>

#include "OgreDepthBuffer.h"
#include "OgreGpuProgramParams.h"
#include "Compositor/OgreCompositorNodeDef.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#include "pluginglueOGRENEXT_COgreNextBloom.h"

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const COgreNextBloom::SceneTextureName = "gucefBloomScene";
const char* const COgreNextBloom::BloomTextureName = "gucefBloomUp0";

namespace {

const UInt32 LevelCount = 6;
const char* const PassNames[ 4 ] = { "Prefilter", "Down", "Up", "Composite" };

CORE::CString
LevelName( const char* direction, UInt32 level )
{GUCEF_TRACE;

    return CORE::CString( "gucefBloom" ) + direction + CORE::ToString( level );
}

void
AddTexture( Ogre::CompositorNodeDef& node, const CORE::CString& name, Float32 scale, bool withDepth )
{GUCEF_TRACE;

    Ogre::TextureDefinitionBase::TextureDefinition* texture = node.addTextureDefinition( name.STL_String() );
    texture->widthFactor = scale;
    texture->heightFactor = scale;
    texture->format = Ogre::PFG_RGBA16_FLOAT;
    texture->depthBufferId = withDepth ? Ogre::DepthBuffer::POOL_DEFAULT : Ogre::DepthBuffer::POOL_NO_DEPTH;
    texture->depthBufferFormat = withDepth ? Ogre::PFG_D32_FLOAT : Ogre::PFG_UNKNOWN;
    node.addRenderTextureView( name.STL_String() )->setForTextureDefinition( name.STL_String(), texture );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextBloom::COgreNextBloom( void )
    : m_prefix()
    , m_exposureTexture()
    , m_exposureEv( 0.0f )
    , m_intensity( 0.675f )
    , m_threshold( 1.0f )
    , m_scatter( 0.7f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextBloom::~COgreNextBloom()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
COgreNextBloom::SetExposureEv( Float32 exposureEv )
{GUCEF_TRACE;

    m_exposureEv = exposureEv;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextBloom::GetExposureEv( void ) const
{GUCEF_TRACE;

    return m_exposureEv;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBloom::SetIntensity( Float32 intensity )
{GUCEF_TRACE;

    m_intensity = intensity;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextBloom::GetIntensity( void ) const
{GUCEF_TRACE;

    return m_intensity;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBloom::SetThreshold( Float32 threshold )
{GUCEF_TRACE;

    m_threshold = threshold;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextBloom::GetThreshold( void ) const
{GUCEF_TRACE;

    return m_threshold;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBloom::SetScatter( Float32 scatter )
{GUCEF_TRACE;

    m_scatter = scatter;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextBloom::GetScatter( void ) const
{GUCEF_TRACE;

    return m_scatter;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBloom::SetExposureTexture( const CORE::CString& name )
{GUCEF_TRACE;

    m_exposureTexture = name;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextBloom::GetMaterialName( Int32 pass ) const
{GUCEF_TRACE;

    return m_prefix + "/" + PassNames[ pass ];
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBloom::Prepare( const CORE::CString& prefix, CORE::CString& problem )
{GUCEF_TRACE;

    Release();
    if ( prefix.IsNULLOrEmpty() )
    {
        problem = "there is no name for the materials";
        return false;
    }
    m_prefix = prefix;
    for ( Int32 p=0; p<(Int32) PASS_COUNT; ++p )
    {
        m_materials[ p ] = COgreNextQuadPass::MakeMaterial( GetMaterialName( p ), "GucefBloom", 3, problem );
        if ( !m_materials[ p ] )
        {
            Release();
            return false;
        }
    }
    Update();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBloom::Update( void )
{GUCEF_TRACE;

    if ( !IsPrepared() )
        return;
    const Float32 exposure = powf( 2.0f, m_exposureEv );
    const Float32 scatter = m_scatter < 0.0f ? 0.0f : ( m_scatter > 1.0f ? 1.0f : m_scatter );
    for ( Int32 p=0; p<(Int32) PASS_COUNT; ++p )
    {
        // x the threshold of the prefilter, the scatter of an upsample or the intensity of the composite, y the exposure, z whether there
        // is a texture with the adapted exposure, w the pass
        const Float32 value = PASS_PREFILTER == p ? m_threshold : ( PASS_UP == p ? scatter : m_intensity );
        COgreNextQuadPass::GetParameters( m_materials[ p ] )->setNamedConstant( "bloomParams", Ogre::Vector4( value, exposure, m_exposureTexture.IsNULLOrEmpty() ? 0.0f : 1.0f, (Ogre::Real) p ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextBloom::IsPrepared( void ) const
{GUCEF_TRACE;

    return !m_prefix.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextBloom::Release( void )
{GUCEF_TRACE;

    for ( Int32 p=0; p<(Int32) PASS_COUNT && IsPrepared(); ++p )
    {
        m_materials[ p ].reset();
        COgreNextQuadPass::RemoveMaterial( GetMaterialName( p ) );
    }
    m_prefix.Clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextBloom::AddTextures( Ogre::CompositorNodeDef& node, bool withLevels ) const
{GUCEF_TRACE;

    AddTexture( node, SceneTextureName, 1.0f, true );
    Float32 scale = 0.5f;
    for ( UInt32 l=0; l<LevelCount && withLevels; ++l, scale*=0.5f )
    {
        AddTexture( node, LevelName( "Down", l ), scale, false );
        if ( l + 1 < LevelCount )
            AddTexture( node, LevelName( "Up", l ), scale, false );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextBloom::GetTargetPassCount( void )
{GUCEF_TRACE;

    // the levels down, those up without the smallest, and the composite
    return LevelCount * 2;
}

/*-------------------------------------------------------------------------*/

void
COgreNextBloom::AddPyramidPasses( Ogre::CompositorNodeDef& node ) const
{GUCEF_TRACE;

    const char* const exposure = m_exposureTexture.IsNULLOrEmpty() ? SceneTextureName : m_exposureTexture.C_String();
    COgreNextQuadPass::Add( node, LevelName( "Down", 0 ), GetMaterialName( PASS_PREFILTER ), SceneTextureName, SceneTextureName, exposure );
    for ( UInt32 l=1; l<LevelCount; ++l )
    {
        const CORE::CString finer = LevelName( "Down", l - 1 );
        COgreNextQuadPass::Add( node, LevelName( "Down", l ), GetMaterialName( PASS_DOWN ), finer.C_String(), finer.C_String(), exposure );
    }
    for ( UInt32 l=LevelCount - 1; l>0; --l )
    {
        const CORE::CString coarser = LevelName( l + 1 < LevelCount ? "Up" : "Down", l );
        COgreNextQuadPass::Add( node, LevelName( "Up", l - 1 ), GetMaterialName( PASS_UP ), LevelName( "Down", l - 1 ).C_String(), coarser.C_String(), exposure );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextBloom::AddPasses( Ogre::CompositorNodeDef& node, const CORE::CString& targetName ) const
{GUCEF_TRACE;

    AddPyramidPasses( node );
    COgreNextQuadPass::Add( node, targetName, GetMaterialName( PASS_COMPOSITE ), SceneTextureName, BloomTextureName, m_exposureTexture.IsNULLOrEmpty() ? SceneTextureName : m_exposureTexture.C_String() );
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
