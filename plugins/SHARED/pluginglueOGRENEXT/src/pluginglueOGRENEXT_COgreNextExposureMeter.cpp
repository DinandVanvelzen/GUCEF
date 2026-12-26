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

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreTextureGpuManager.h"
#include "OgreAsyncTextureTicket.h"
#include "OgreDepthBuffer.h"
#include "OgreGpuProgramParams.h"
#include "Compositor/OgreCompositorNodeDef.h"

#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#include "pluginglueOGRENEXT_COgreNextExposureMeter.h"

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

const char* const COgreNextExposureMeter::ExposureTextureName = "gucefExposure";

namespace {

const char* const LuminanceTextureName = "gucefLuminance";
const UInt32 LuminanceSize = 64;            // that of the loops in GucefExposureMeter
const char* const PassNames[ 3 ] = { "Luminance", "Adapt", "Keep" };

void
AddTexture( Ogre::CompositorNodeDef& node, const char* name, UInt32 size, Ogre::PixelFormatGpu format )
{GUCEF_TRACE;

    Ogre::TextureDefinitionBase::TextureDefinition* texture = node.addTextureDefinition( name );
    texture->width = size;
    texture->height = size;
    texture->format = format;
    texture->depthBufferId = Ogre::DepthBuffer::POOL_NO_DEPTH;
    texture->depthBufferFormat = Ogre::PFG_UNKNOWN;
    node.addRenderTextureView( name )->setForTextureDefinition( name, texture );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextExposureMeter::COgreNextExposureMeter( void )
    : m_prefix()
    , m_history( GUCEF_NULL )
    , m_ticket( GUCEF_NULL )
    , m_isTicketPending( false )
    , m_isReset( true )
    , m_ev100( 0.0f )
    , m_log2Luminance( 0.0f )
    , m_hasEv100( false )
    , m_hasLuminance( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextExposureMeter::~COgreNextExposureMeter()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextExposureMeter::GetMaterialName( Int32 pass ) const
{GUCEF_TRACE;

    return m_prefix + "/" + PassNames[ pass ];
}

/*-------------------------------------------------------------------------*/

bool
COgreNextExposureMeter::Create( const CORE::CString& prefix, CORE::CString& problem )
{GUCEF_TRACE;

    Release();
    if ( prefix.IsNULLOrEmpty() )
    {
        problem = "there is no name for the materials";
        return false;
    }
    m_prefix = prefix;
    try
    {
        for ( Int32 p=0; p<(Int32) PASS_COUNT; ++p )
        {
            m_materials[ p ] = COgreNextQuadPass::MakeMaterial( GetMaterialName( p ), "GucefExposureMeter", 2, problem );
            if ( !m_materials[ p ] )
            {
                Release();
                return false;
            }
        }
        Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
        m_history = textures->createTexture( ( m_prefix + "/Exposure" ).STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::RenderToTexture, Ogre::TextureTypes::Type2D );
        m_history->setResolution( 1, 1 );
        m_history->setPixelFormat( Ogre::PFG_RGBA32_FLOAT );
        m_history->_setDepthBufferDefaults( Ogre::DepthBuffer::POOL_NO_DEPTH, false, Ogre::PFG_UNKNOWN );
        m_history->scheduleTransitionTo( Ogre::GpuResidency::Resident );
        m_ticket = textures->createAsyncTextureTicket( 1, 1, 1, Ogre::TextureTypes::Type2D, Ogre::PFG_RGBA32_FLOAT );
        Reset();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    Release();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextExposureMeter::Release( void )
{GUCEF_TRACE;

    for ( Int32 p=0; p<(Int32) PASS_COUNT && IsCreated(); ++p )
    {
        m_materials[ p ].reset();
        COgreNextQuadPass::RemoveMaterial( GetMaterialName( p ) );
    }
    m_prefix.Clear();
    if ( GUCEF_NULL != m_ticket )
        Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->destroyAsyncTextureTicket( m_ticket );
    m_ticket = GUCEF_NULL;
    if ( GUCEF_NULL != m_history )
        Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->destroyTexture( m_history );
    m_history = GUCEF_NULL;
    m_isTicketPending = m_hasEv100 = m_hasLuminance = false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextExposureMeter::IsCreated( void ) const
{GUCEF_TRACE;

    return !m_prefix.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextExposureMeter::GetHistoryTexture( void ) const
{GUCEF_TRACE;

    return m_history;
}

/*-------------------------------------------------------------------------*/

void
COgreNextExposureMeter::AddTextures( Ogre::CompositorNodeDef& node ) const
{GUCEF_TRACE;

    AddTexture( node, LuminanceTextureName, LuminanceSize, Ogre::PFG_RGBA16_FLOAT );
    AddTexture( node, ExposureTextureName, 1, Ogre::PFG_RGBA32_FLOAT );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextExposureMeter::GetTargetPassCount( void )
{GUCEF_TRACE;

    return PASS_COUNT;
}

/*-------------------------------------------------------------------------*/

void
COgreNextExposureMeter::AddPasses( Ogre::CompositorNodeDef& node, const CORE::CString& sceneTexture, const CORE::CString& historyTexture ) const
{GUCEF_TRACE;

    COgreNextQuadPass::Add( node, LuminanceTextureName, GetMaterialName( PASS_LUMINANCE ), sceneTexture.C_String(), sceneTexture.C_String() );
    COgreNextQuadPass::Add( node, ExposureTextureName, GetMaterialName( PASS_ADAPT ), LuminanceTextureName, historyTexture.C_String() );
    COgreNextQuadPass::Add( node, historyTexture, GetMaterialName( PASS_KEEP ), ExposureTextureName, ExposureTextureName );
}

/*-------------------------------------------------------------------------*/

void
COgreNextExposureMeter::Reset( void )
{GUCEF_TRACE;

    m_isReset = true;
    m_hasEv100 = m_hasLuminance = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextExposureMeter::Update( const MATERIAL::CLookSettings& settings, Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    if ( m_isTicketPending && m_ticket->queryIsTransferDone() )
    {
        const Ogre::TextureBox box = m_ticket->map( 0 );
        const Float32* values = static_cast< const Float32* >( box.data );
        // the values of the time before a reset are not those of the settings
        if ( !m_isReset )
        {
            m_ev100 = values[ 0 ];
            m_log2Luminance = values[ 1 ];
            m_hasEv100 = true;
            m_hasLuminance = values[ 2 ] > 0.5f;
        }
        m_ticket->unmap();
        m_isTicketPending = false;
    }

    const Float32 lowest = settings.m_exposureMinEv100;
    const Float32 highest = settings.m_exposureMaxEv100 < lowest ? lowest : settings.m_exposureMaxEv100;
    const Float32 start = settings.m_exposureEv100 < lowest ? lowest : ( settings.m_exposureEv100 > highest ? highest : settings.m_exposureEv100 );
    const bool histogram = MATERIAL::CLookSettings::EXPOSUREMODE_AUTO_HISTOGRAM == settings.m_exposureMode;
    // the part of the way to the target of this frame, for a brighter and for a darker picture (MATERIAL::CExposureMath::AdaptEv100())
    const Float32 delta = deltaSeconds > 0.0f ? deltaSeconds : 0.0f;
    const Float32 up = settings.m_adaptationSpeedUp > 0.0f ? 1.0f - expf( -delta * settings.m_adaptationSpeedUp ) : 1.0f;
    const Float32 down = settings.m_adaptationSpeedDown > 0.0f ? 1.0f - expf( -delta * settings.m_adaptationSpeedDown ) : 1.0f;
    const Float32 low = settings.m_histogramLowPercent < 0.0f ? 0.0f : ( settings.m_histogramLowPercent > 100.0f ? 100.0f : settings.m_histogramLowPercent );
    const Float32 high = settings.m_histogramHighPercent < low ? low : ( settings.m_histogramHighPercent > 100.0f ? 100.0f : settings.m_histogramHighPercent );
    for ( Int32 p=0; p<(Int32) PASS_COUNT; ++p )
    {
        Ogre::GpuProgramParametersSharedPtr parameters = COgreNextQuadPass::GetParameters( m_materials[ p ] );
        parameters->setNamedConstant( "meterParams", Ogre::Vector4( (Ogre::Real) p, settings.m_centreWeighted && !histogram ? 1.0f : 0.0f, histogram ? 1.0f : 0.0f, m_isReset ? 1.0f : 0.0f ) );
        parameters->setNamedConstant( "adaptParams", Ogre::Vector4( lowest, highest, up, down ) );
        parameters->setNamedConstant( "histogramParams", Ogre::Vector4( low * 0.01f, high * 0.01f, start, 0.0f ) );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextExposureMeter::NoteDrawn( void )
{GUCEF_TRACE;

    m_isReset = false;
    if ( GUCEF_NULL == m_ticket || m_isTicketPending )
        return;
    m_ticket->download( m_history, 0, true );
    m_isTicketPending = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextExposureMeter::GetEv100( Float32& ev100 ) const
{GUCEF_TRACE;

    ev100 = m_ev100;
    return m_hasEv100;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextExposureMeter::GetSceneLuminance( Float32& luminance ) const
{GUCEF_TRACE;

    luminance = powf( 2.0f, m_log2Luminance );
    return m_hasLuminance;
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
