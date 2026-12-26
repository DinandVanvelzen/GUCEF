/*
 *  pluginglueOGRE: the compositors of the screen space effects of a viewport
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
#include "OgreRenderSystemCapabilities.h"
#include "OgreMaterialManager.h"
#include "OgreTextureManager.h"
#include "OgreCompositorManager.h"
#include "OgreCompositorChain.h"
#include "OgreMaterial.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreGpuProgramParams.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreRenderTexture.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H
#include "pluginglueOGRE_CScreenSpaceCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCREENSPACECOMPOSITOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const CaptureName = "GucefScreenSpace/Capture";
const char* const EffectNames[ CScreenSpaceCompositor::EFFECT_COUNT ] = { "GucefScreenSpace/Ao", "GucefScreenSpace/Ssr", "GucefScreenSpace/Dof", "GucefScreenSpace/MotionBlur" };

bool
IsEffectOn( const MATERIAL::CScreenSpaceSettings& settings, CScreenSpaceCompositor::EEffect effect )
{GUCEF_TRACE;

    switch ( effect )
    {
        case CScreenSpaceCompositor::EFFECT_AMBIENT_OCCLUSION: return settings.IsAmbientOcclusionOn();
        case CScreenSpaceCompositor::EFFECT_REFLECTIONS: return settings.IsReflectionOn();
        case CScreenSpaceCompositor::EFFECT_DEPTH_OF_FIELD: return settings.IsDepthOfFieldOn();
        default: return settings.IsMotionBlurOn();
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CScreenSpaceCompositor::GetEffectCompositorName( EEffect effect )
{GUCEF_TRACE;

    return EffectNames[ effect ];
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceCompositor::IsSupported( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() )
        return false;
    const Ogre::RenderSystemCapabilities* capabilities = root->getRenderSystem()->getCapabilities();
    if ( GUCEF_NULL == capabilities || !capabilities->hasCapability( Ogre::RSC_TEXTURE_FLOAT ) || capabilities->getNumMultiRenderTargets() < 2 )
        return false;
    Ogre::TextureManager* textures = Ogre::TextureManager::getSingletonPtr();
    Ogre::CompositorManager* compositors = Ogre::CompositorManager::getSingletonPtr();
    return GUCEF_NULL != textures && GUCEF_NULL != compositors && textures->isFormatSupported( Ogre::TEX_TYPE_2D, Ogre::PF_DEPTH32F, Ogre::TU_RENDERTARGET ) &&
           compositors->getByName( CaptureName ) && Ogre::MaterialManager::getSingleton().resourceExists( "GucefScreenSpace/Copy" );
}

/*-------------------------------------------------------------------------*/

Ogre::GpuProgramParametersSharedPtr
CScreenSpaceCompositor::GetFragmentParameters( Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    if ( !material || 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() )
        return Ogre::GpuProgramParametersSharedPtr();
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    if ( !pass->hasFragmentProgram() )
        return Ogre::GpuProgramParametersSharedPtr();
    Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
    parameters->setIgnoreMissingParams( true );
    return parameters;
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::SetTextureUnits( Ogre::GpuProgramParametersSharedPtr parameters )
{GUCEF_TRACE;

    parameters->setNamedConstant( "sceneTex", (int) 0 );
    parameters->setNamedConstant( "depthTex", (int) 1 );
    parameters->setNamedConstant( "auxTex", (int) 2 );
    parameters->setNamedConstant( "auxTex2", (int) 3 );
    parameters->setNamedConstant( "injectTex", (int) 4 );
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::SetViewParameters( Ogre::GpuProgramParametersSharedPtr parameters, Ogre::Viewport* viewport )
{GUCEF_TRACE;

    const Ogre::Matrix4 projection = viewport->getCamera()->getProjectionMatrix();
    const Ogre::Real width = (Ogre::Real) viewport->getActualWidth();
    const Ogre::Real height = (Ogre::Real) viewport->getActualHeight();
    const bool isReverse = Ogre::Root::getSingleton().getRenderSystem()->isReverseDepthBufferEnabled();
    parameters->setNamedConstant( "texSize", Ogre::Vector4( width, height, 1.0f / width, 1.0f / height ) );
    parameters->setNamedConstant( "projXY", Ogre::Vector4( projection[ 0 ][ 0 ], projection[ 1 ][ 1 ], projection[ 0 ][ 2 ], projection[ 1 ][ 2 ] ) );
    parameters->setNamedConstant( "depthParams", Ogre::Vector4( projection[ 2 ][ 2 ], projection[ 2 ][ 3 ], isReverse ? 1.0f : 2.0f, isReverse ? 0.0f : -1.0f ) );
}

/*-------------------------------------------------------------------------*/

CScreenSpaceCompositor::CScreenSpaceCompositor( void )
    : Ogre::CompositorInstance::Listener()
    , m_viewport( GUCEF_NULL )
    , m_before()
    , m_settings()
    , m_capture( GUCEF_NULL )
    , m_depthUsers( 0 )
    , m_viewProjection( Ogre::Matrix4::IDENTITY )
    , m_previousViewProjection( Ogre::Matrix4::IDENTITY )
    , m_hasCamera( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<EFFECT_COUNT; ++i )
    {
        m_effects[ i ] = GUCEF_NULL;
        m_enabled[ i ] = true;
    }
}

/*-------------------------------------------------------------------------*/

CScreenSpaceCompositor::~CScreenSpaceCompositor()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceCompositor::Create( Ogre::Viewport* viewport, const CORE::CString& /*resourceGroup*/, const CORE::CString& beforeCompositor, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == viewport )
    {
        problem = "CScreenSpaceCompositor::Create: a viewport is needed";
        return false;
    }
    if ( !IsSupported() )
    {
        problem = "CScreenSpaceCompositor::Create: the render system has no depth texture next to a float colour texture in one target, or the data of the screen space effects is not loaded";
        return false;
    }
    Ogre::CompositorManager& compositors = Ogre::CompositorManager::getSingleton();
    try
    {
        m_viewport = viewport;
        m_before = beforeCompositor;
        m_capture = compositors.addCompositor( viewport, CaptureName, 0 );
        if ( GUCEF_NULL == m_capture || GUCEF_NULL == m_capture->getTechnique() )
        {
            problem = "CScreenSpaceCompositor::Create: the render system does not support the capture target of the screen space effects (a colour and a depth texture in one target)";
            Destroy();
            return false;
        }
        m_capture->addListener( this );
        m_capture->setEnabled( false );
        Ogre::CompositorChain* chain = compositors.getCompositorChain( viewport );
        for ( UInt32 i=0; i<EFFECT_COUNT; ++i )
        {
            int position = -1;
            if ( !beforeCompositor.IsNULLOrEmpty() )
            {
                const size_t found = chain->getCompositorPosition( beforeCompositor.STL_String() );
                if ( Ogre::CompositorChain::NPOS != found )
                    position = (int) found;
            }
            m_effects[ i ] = compositors.addCompositor( viewport, EffectNames[ i ], position );
            if ( GUCEF_NULL == m_effects[ i ] || GUCEF_NULL == m_effects[ i ]->getTechnique() )
            {
                problem = CORE::CString( "CScreenSpaceCompositor::Create: the render system does not support the compositor " ) + EffectNames[ i ];
                Destroy();
                return false;
            }
            m_effects[ i ]->addListener( this );
            m_effects[ i ]->setEnabled( false );
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CScreenSpaceCompositor::Create: " + CORE::CString( e.getFullDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::Destroy( void )
{GUCEF_TRACE;

    Ogre::CompositorManager* compositors = Ogre::CompositorManager::getSingletonPtr();
    if ( GUCEF_NULL != compositors && GUCEF_NULL != m_viewport )
    {
        try
        {
            for ( UInt32 i=0; i<EFFECT_COUNT; ++i )
            {
                if ( GUCEF_NULL != m_effects[ i ] )
                {
                    m_effects[ i ]->removeListener( this );
                    compositors->removeCompositor( m_viewport, EffectNames[ i ] );
                }
            }
            if ( GUCEF_NULL != m_capture )
            {
                m_capture->removeListener( this );
                compositors->removeCompositor( m_viewport, CaptureName );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CScreenSpaceCompositor: a compositor is not removed: " << e.getFullDescription() );
        }
    }
    for ( UInt32 i=0; i<EFFECT_COUNT; ++i )
        m_effects[ i ] = GUCEF_NULL;
    m_capture = GUCEF_NULL;
    m_viewport = GUCEF_NULL;
    m_before.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceCompositor::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_capture;
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceCompositor::MoveCaptureToFront( CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_capture )
        return true;
    Ogre::CompositorManager& compositors = Ogre::CompositorManager::getSingleton();
    try
    {
        Ogre::CompositorChain* chain = compositors.getCompositorChain( m_viewport );
        if ( 0 == chain->getCompositorPosition( CaptureName ) )
            return true;
        const bool wasEnabled = m_capture->getEnabled();
        m_capture->removeListener( this );
        compositors.removeCompositor( m_viewport, CaptureName );
        m_capture = compositors.addCompositor( m_viewport, CaptureName, 0 );
        if ( GUCEF_NULL == m_capture )
        {
            problem = "CScreenSpaceCompositor::MoveCaptureToFront: the capture compositor is not added again";
            return false;
        }
        m_capture->addListener( this );
        m_capture->setEnabled( wasEnabled );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CScreenSpaceCompositor::MoveCaptureToFront: " + CORE::CString( e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::UpdateRunning( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_capture )
        return;
    bool any = m_depthUsers > 0;
    for ( UInt32 i=0; i<EFFECT_COUNT; ++i )
    {
        const bool run = m_enabled[ i ] && IsEffectOn( m_settings, (EEffect) i );
        any = any || run;
        if ( GUCEF_NULL != m_effects[ i ] && m_effects[ i ]->getEnabled() != run )
            m_effects[ i ]->setEnabled( run );
    }
    if ( m_capture->getEnabled() != any )
        m_capture->setEnabled( any );
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::SetSettings( const MATERIAL::CScreenSpaceSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
    UpdateRunning();
}

/*-------------------------------------------------------------------------*/

const MATERIAL::CScreenSpaceSettings&
CScreenSpaceCompositor::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::SetEnabled( EEffect effect, bool enabled )
{GUCEF_TRACE;

    m_enabled[ effect ] = enabled;
    UpdateRunning();
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceCompositor::IsEnabled( EEffect effect ) const
{GUCEF_TRACE;

    return m_enabled[ effect ];
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceCompositor::IsRunning( EEffect effect ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_effects[ effect ] && m_effects[ effect ]->getEnabled();
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::SetDepthUsers( UInt32 count )
{GUCEF_TRACE;

    m_depthUsers = count;
    UpdateRunning();
}

/*-------------------------------------------------------------------------*/

bool
CScreenSpaceCompositor::IsDepthAvailable( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_capture && m_capture->getEnabled();
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::NoteCamera( Ogre::Camera* camera )
{GUCEF_TRACE;

    if ( GUCEF_NULL == camera )
        return;
    const Ogre::Matrix4 current = camera->getProjectionMatrix() * camera->getViewMatrix( true );
    m_previousViewProjection = m_hasCamera ? m_viewProjection : current;
    m_viewProjection = current;
    m_hasCamera = true;
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr
CScreenSpaceCompositor::GetDepthTexture( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_capture || !m_capture->getEnabled() )
        return Ogre::TexturePtr();
    return m_capture->getTextureInstance( "scene", 1 );
}

/*-------------------------------------------------------------------------*/

Ogre::RenderTarget*
CScreenSpaceCompositor::GetSceneTarget( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_capture || !m_capture->getEnabled() )
        return GUCEF_NULL;
    return m_capture->getRenderTarget( "scene" );
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::BindDepth( Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    Ogre::TexturePtr depth = GetDepthTexture();
    if ( !depth || !material || 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() )
        return;
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    if ( pass->getNumTextureUnitStates() < 2 )
        return;
    Ogre::TextureUnitState* unit = pass->getTextureUnitState( 1 );
    if ( unit->_getTexturePtr() != depth )
        unit->setTexture( depth );
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::notifyMaterialSetup( Ogre::uint32 /*passId*/, Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    Ogre::GpuProgramParametersSharedPtr parameters = GetFragmentParameters( material );
    if ( !parameters )
        return;
    try
    {
        SetTextureUnits( parameters );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CScreenSpaceCompositor: The texture units of a pass cannot be set: " << e.getDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
CScreenSpaceCompositor::notifyMaterialRender( Ogre::uint32 passId, Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    Ogre::GpuProgramParametersSharedPtr parameters = GetFragmentParameters( material );
    if ( !parameters || GUCEF_NULL == m_viewport || GUCEF_NULL == m_viewport->getCamera() || PassCapture == passId )
        return;
    try
    {
        SetViewParameters( parameters, m_viewport );
        if ( PassAmbientOcclusionBlur != passId && PassAmbientOcclusionApply != passId )
            BindDepth( material );
        const MATERIAL::CScreenSpaceSettings& s = m_settings;
        const Ogre::Real projectionX = m_viewport->getCamera()->getProjectionMatrix()[ 0 ][ 0 ];
        switch ( passId )
        {
            case PassAmbientOcclusion:
            {
                parameters->setNamedConstant( "effect0", Ogre::Vector4( s.m_aoRadius, s.m_aoFalloffRange, (Ogre::Real) s.m_aoSliceCount, (Ogre::Real) s.m_aoStepCount ) );
                parameters->setNamedConstant( "effect1", Ogre::Vector4( s.m_aoFinalPower, 0.0f, 0.0f, 0.0f ) );
                break;
            }
            case PassAmbientOcclusionBlur:
            {
                // a neighbour within half the radius of the effect in depth belongs to the same surface
                parameters->setNamedConstant( "effect0", Ogre::Vector4( 0.0f, 0.5f * s.m_aoRadius, 0.0f, 0.0f ) );
                break;
            }
            case PassAmbientOcclusionApply:
            {
                parameters->setNamedConstant( "effect0", Ogre::Vector4( s.m_aoIntensity, 0.0f, 0.0f, 0.0f ) );
                break;
            }
            case PassReflections:
            {
                parameters->setNamedConstant( "effect0", Ogre::Vector4( s.m_ssrIntensity, s.m_ssrReflectance, s.m_ssrMaxDistance, s.m_ssrThickness ) );
                parameters->setNamedConstant( "effect1", Ogre::Vector4( (Ogre::Real) s.m_ssrStepCount, 0.0f, 0.0f, 0.0f ) );
                break;
            }
            case PassDepthOfField:
            {
                const Ogre::Real width = (Ogre::Real) m_viewport->getActualWidth();
                const Ogre::Real pixelsPerMillimetre = s.m_dofSensorWidth > 0.0f ? width / s.m_dofSensorWidth : width * projectionX / ( 2.0f * s.m_dofFocalLength );
                parameters->setNamedConstant( "effect0", Ogre::Vector4( s.m_dofFocalLength, s.m_dofFStop, s.m_dofFocusDistance * 1000.0f, pixelsPerMillimetre ) );
                parameters->setNamedConstant( "effect1", Ogre::Vector4( s.m_dofMaxBlurRadius, (Ogre::Real) s.m_dofTapCount, 0.0f, 0.0f ) );
                break;
            }
            case PassMotionBlur:
            {
                parameters->setNamedConstant( "reproject", m_previousViewProjection * m_viewProjection.inverse() );
                parameters->setNamedConstant( "effect0", Ogre::Vector4( s.m_motionBlurShutter, (Ogre::Real) s.m_motionBlurSampleCount, s.m_motionBlurMaxPixels, 0.0f ) );
                break;
            }
            default:
                break;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CScreenSpaceCompositor: The parameters of the pass " << passId << " cannot be set: " << e.getDescription() );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
