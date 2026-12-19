/*
 *  AssetWorkbenchStageOGRENEXT: the shadow node of the stage of the cook target ogrenext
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

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreLight.h>
#include <OgreRenderSystem.h>
#include <Compositor/OgreCompositorManager2.h>
#include <Compositor/OgreCompositorShadowNode.h>
#include <Compositor/OgreCompositorShadowNodeDef.h>
#include <OgrePixelFormatGpuUtils.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageShadows.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The number that tells the shadow node definitions of a process apart */
UInt32
NextShadowNodeSerial( void )
{GUCEF_TRACE;

    static UInt32 serial = 0;
    return ++serial;
}

/* the settings of the shadow maps of every stage; the serial tells the definitions that were made with others */
Ogre::PixelFormatGpu g_format = Ogre::PFG_D32_FLOAT;
Float32 g_constantBias = -1.0f;
Float32 g_slopeScaleBias = -4.0f;
UInt32 g_settingsSerial = 1;

/* what the default bias stands for: the scale of the constant bias and the normal offset that OgreNext starts a shadow map with */
const Float32 DefaultConstantBias = -1.0f;
const Float32 DefaultSlopeScaleBias = -4.0f;
const Float32 DefaultConstantBiasScale = 1.0f;
const Float32 DefaultNormalOffsetBias = 168.0f;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageShadows::COgreNextStageShadows( void )
    : m_nodeName()
    , m_directionalCount( 0 )
    , m_spotCount( 0 )
    , m_mapSize( 0 )
    , m_settingsSerial( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageShadows::~COgreNextStageShadows()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageShadows::IsShadowCaster( const CStageLightRig& rig, const SStageLight& light )
{GUCEF_TRACE;

    return rig.shadows && light.enabled && light.castShadows && SStageLight::LIGHTTYPE_POINT != light.type;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageShadows::CountShadowCasters( const CStageLightRig& rig )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<rig.lights.size() && i<(size_t) CStageLightRig::MaxLights; ++i )
    {
        if ( IsShadowCaster( rig, rig.lights[ i ] ) )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageShadows::GetShadowMapSize( const CStageLightRig& rig )
{GUCEF_TRACE;

    const UInt32 size = rig.shadowMapSize;
    const UInt32 smallest = MinShadowMapSize;
    const UInt32 largest = MaxShadowMapSize;
    return size < smallest ? smallest : ( size > largest ? largest : size );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextStageShadows::FarDistanceFor( const Float32 cameraPosition[ 3 ], const Float32 centre[ 3 ], Float32 radius )
{GUCEF_TRACE;

    const Float32 dx = centre[ 0 ] - cameraPosition[ 0 ];
    const Float32 dy = centre[ 1 ] - cameraPosition[ 1 ];
    const Float32 dz = centre[ 2 ] - cameraPosition[ 2 ];
    const Float32 reach = sqrtf( dx * dx + dy * dy + dz * dz ) + ( radius > 0.0f ? radius : 0.0f );
    // a camera inside a point-sized content still needs a depth range for the fit
    return reach > 1.0f ? reach : 1.0f;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageShadows::GetLayout( const CStageLightRig& rig, bool allowed, UInt32& directionalCount, UInt32& spotCount, UInt32& mapSize )
{GUCEF_TRACE;

    directionalCount = 0;
    spotCount = 0;
    if ( allowed )
    {
        for ( size_t i=0; i<rig.lights.size() && i<(size_t) CStageLightRig::MaxLights; ++i )
        {
            if ( !IsShadowCaster( rig, rig.lights[ i ] ) )
                continue;
            if ( SStageLight::LIGHTTYPE_DIRECTIONAL == rig.lights[ i ].type )
                ++directionalCount;
            else
                ++spotCount;
        }
    }
    mapSize = directionalCount + spotCount > 0 ? GetShadowMapSize( rig ) : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageShadows::SetTextureFormat( EStageShadowTextureFormat format )
{GUCEF_TRACE;

    const Ogre::PixelFormatGpu depthFormat = STAGESHADOWFORMAT_DEPTH32F == format || STAGESHADOWFORMAT_FLOAT32_R == format ? Ogre::PFG_D32_FLOAT : Ogre::PFG_D16_UNORM;
    if ( depthFormat == g_format )
        return;
    g_format = depthFormat;
    ++g_settingsSerial;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageShadows::GetDepthBits( void )
{GUCEF_TRACE;

    return Ogre::PFG_D16_UNORM == g_format ? 16 : 32;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageShadows::SetDepthBias( Float32 constantBias, Float32 slopeScaleBias )
{GUCEF_TRACE;

    if ( constantBias == g_constantBias && slopeScaleBias == g_slopeScaleBias )
        return;
    g_constantBias = constantBias;
    g_slopeScaleBias = slopeScaleBias;
    ++g_settingsSerial;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageShadows::NeedsUpdate( const CStageLightRig& rig, bool allowed ) const
{GUCEF_TRACE;

    UInt32 directionalCount = 0;
    UInt32 spotCount = 0;
    UInt32 mapSize = 0;
    GetLayout( rig, allowed, directionalCount, spotCount, mapSize );
    return directionalCount != m_directionalCount || spotCount != m_spotCount || mapSize != m_mapSize || ( mapSize > 0 && m_settingsSerial != g_settingsSerial );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageShadows::Update( const CStageLightRig& rig, bool allowed )
{GUCEF_TRACE;

    UInt32 directionalCount = 0;
    UInt32 spotCount = 0;
    UInt32 mapSize = 0;
    GetLayout( rig, allowed, directionalCount, spotCount, mapSize );

    Release();
    if ( 0 == directionalCount + spotCount )
        return;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || GUCEF_NULL == root->getCompositorManager2() )
        return;

    try
    {
        // the directional lights take the first maps and the spot lights the ones after them, which is the order OgreNext hands them out in
        Ogre::ShadowNodeHelper::ShadowParamVec params;
        for ( UInt32 i=0; i<directionalCount + spotCount; ++i )
        {
            Ogre::ShadowNodeHelper::ShadowParam param;
            param.supportedLightTypes = 0;
            param.addLightType( i < directionalCount ? Ogre::Light::LT_DIRECTIONAL : Ogre::Light::LT_SPOTLIGHT );
            param.technique = Ogre::SHADOWMAP_FOCUSED;
            param.numPssmSplits = 0;
            param.atlasId = (Ogre::uint8) i;
            param.atlasStart[ 0 ] = Ogre::ShadowNodeHelper::Resolution( 0, 0 );
            param.resolution[ 0 ] = Ogre::ShadowNodeHelper::Resolution( mapSize, mapSize );
            params.push_back( param );
        }
        const CORE::CString nodeName = "AssetWorkbench/StageShadows/" + CORE::ToString( NextShadowNodeSerial() );
        Ogre::ShadowNodeHelper::createShadowNodeWithSettings( root->getCompositorManager2(), root->getRenderSystem()->getCapabilities(), nodeName.STL_String(), params, false );
        m_nodeName = nodeName;
        // a new definition cannot be looked up before it is validated
        root->getCompositorManager2()->validateAllNodes();
        ApplySettings( *root->getCompositorManager2()->getShadowNodeDefinitionNonConst( nodeName.STL_String() ) );
        m_settingsSerial = g_settingsSerial;
        m_directionalCount = directionalCount;
        m_spotCount = spotCount;
        m_mapSize = mapSize;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageShadows: The shadow node of the rig " << rig.name << " cannot be made, the stage draws without shadows: " << e.getFullDescription() );
        Release();
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageShadows::ApplySettings( Ogre::CompositorShadowNodeDef& definition )
{GUCEF_TRACE;

    Ogre::TextureDefinitionBase::TextureDefinitionVec& textures = definition.getLocalTextureDefinitionsNonConst();
    for ( size_t i=0; i<textures.size(); ++i )
    {
        if ( !Ogre::PixelFormatGpuUtils::isDepth( textures[ i ].format ) )
            continue;
        textures[ i ].format = g_format;
        textures[ i ].depthBufferFormat = g_format;
    }
    for ( size_t i=0; i<definition.getNumShadowTextureDefinitions(); ++i )
    {
        Ogre::ShadowTextureDefinition* texture = definition.getShadowTextureDefinitionNonConst( i );
        // OgreNext pushes the casters away from the light itself: the size of the bias counts, not its sign
        texture->constantBiasScale = DefaultConstantBiasScale * fabsf( g_constantBias / DefaultConstantBias );
        texture->normalOffsetBias = DefaultNormalOffsetBias * fabsf( g_slopeScaleBias / DefaultSlopeScaleBias );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageShadows::Release( void )
{GUCEF_TRACE;

    if ( !m_nodeName.IsNULLOrEmpty() )
    {
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL != root && GUCEF_NULL != root->getCompositorManager2() )
        {
            try
            {
                Ogre::CompositorManager2* manager = root->getCompositorManager2();
                if ( manager->hasShadowNodeDefinition( m_nodeName.STL_String() ) )
                    manager->removeShadowNodeDefinition( m_nodeName.STL_String() );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageShadows: The shadow node " << m_nodeName << " cannot be removed: " << e.getFullDescription() );
            }
        }
    }
    m_nodeName.Clear();
    m_directionalCount = 0;
    m_spotCount = 0;
    m_mapSize = 0;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextStageShadows::GetNodeName( void ) const
{GUCEF_TRACE;

    return m_nodeName;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageShadows::GetShadowMapCount( void ) const
{GUCEF_TRACE;

    return m_directionalCount + m_spotCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
