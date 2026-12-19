/*
 *  AssetWorkbenchStageOGRE: the effects and particles of an Ogre line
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

#include <Ogre.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H
#include "AssetWorkbenchStageOGRE_CStageEffectLine.h"
#define ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageParticlePreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageEffectPreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CAUDIOPREVIEW_H
#include "AssetWorkbenchLib_CAudioPreview.h"
#define ASSETWORKBENCHLIB_CAUDIOPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CAUDIOPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CEFFECTLAYERFORM_H
#include "AssetWorkbenchLib_CEffectLayerForm.h"
#define ASSETWORKBENCHLIB_CEFFECTLAYERFORM_H
#endif /* ASSETWORKBENCHLIB_CEFFECTLAYERFORM_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H
#include "AssetWorkbenchStageOGRE_COgreStageEffectsFeature.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageEffectsFeature::COgreStageEffectsFeature( void )
    : CIStageEffectsFeature()
    , m_stage( GUCEF_NULL )
    , m_shell( GUCEF_NULL )
    , m_particles( GUCEF_NULL )
    , m_audio( GUCEF_NULL )
    , m_effect( GUCEF_NULL )
    , m_layerForm( GUCEF_NULL )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageEffectsFeature::~COgreStageEffectsFeature()
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    Release();
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::Release( void )
{GUCEF_TRACE;

    // the form and the effect first: the effect stops its sounds when it goes
    GUCEF_DELETE m_layerForm;
    m_layerForm = GUCEF_NULL;
    GUCEF_DELETE m_effect;
    m_effect = GUCEF_NULL;
    GUCEF_DELETE m_audio;
    m_audio = GUCEF_NULL;
    GUCEF_DELETE m_particles;
    m_particles = GUCEF_NULL;
    m_stage = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::SetShell( CWorkbenchShell* shell )
{GUCEF_TRACE;

    m_shell = shell;
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::OnStageGoesAway( const CIWorkbenchStage* stage )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_stage && static_cast< const CIWorkbenchStage* >( m_stage ) == stage )
        Release();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageEffectsFeature::Initialize( CIWorkbenchStage& stage, CIStageModel* )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    TStageLineWorkbenchStage* ogreStage = dynamic_cast< TStageLineWorkbenchStage* >( &stage );
    if ( GUCEF_NULL == ogreStage || GUCEF_NULL == ogreStage->GetSceneManager() )
        return false;
    if ( m_stage == ogreStage )
        return true;

    Release();
    m_particles = GUCEF_NEW COgreStageParticlePreview( ogreStage );
    m_audio = GUCEF_NEW CAudioPreview();
    m_effect = GUCEF_NEW COgreStageEffectPreview();
    m_audio->SetStage( ogreStage );
    if ( !m_effect->Initialize( *ogreStage, GUCEF_NULL ) )
    {
        Release();
        return false;
    }
    m_effect->SetAudio( m_audio );
    m_stage = ogreStage;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageEffectsFeature::LoadLibrary( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( GUCEF_NULL == m_effect )
        return false;
    CORE::CString id;
    return m_effect->LoadFile( vfsPath, id );
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::GetEffectNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_effect )
        m_effect->GetEffectIds( names );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageEffectsFeature::Play( const CORE::CString& name )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    return GUCEF_NULL != m_effect && m_effect->SetEffect( name );
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::Stop( void )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( GUCEF_NULL != m_effect )
        m_effect->Stop();
    if ( GUCEF_NULL != m_particles )
        m_particles->SetPlaying( false );
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::Step( Float32 seconds )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( GUCEF_NULL != m_effect )
        m_effect->Advance( seconds );
    if ( GUCEF_NULL != m_particles && m_particles->GetSystemCount() > 0 )
        m_particles->Advance( seconds );
    if ( GUCEF_NULL != m_audio && m_audio->IsInitialized() )
        m_audio->Update( seconds );
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::SetHostPosition( const MATH::CTVector3D< Float32 >& position )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( GUCEF_NULL != m_effect )
        m_effect->SetHostPosition( position );
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::SetBeamTargetPosition( const MATH::CTVector3D< Float32 >& position )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( GUCEF_NULL != m_effect )
        m_effect->SetBeamTargetPosition( position );
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::GetParticleTemplates( const CORE::CString&, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::ParticleSystemManager::getSingletonPtr() )
        return;
    try
    {
        Ogre::ParticleSystemManager::ParticleSystemTemplateIterator templates = Ogre::ParticleSystemManager::getSingleton().getTemplateIterator();
        while ( templates.hasMoreElements() )
        {
            names.push_back( CORE::CString( templates.peekNextKey().c_str() ) );
            templates.moveNext();
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "COgreStageEffectsFeature: the particle templates cannot be listed: " ) << e.getFullDescription().c_str() );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageEffectsFeature::ShowParticleTemplate( const CORE::CString& name )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( GUCEF_NULL == m_particles || GUCEF_NULL == m_stage )
        return false;
    m_particles->Clear();
    CORE::CString::StringVector templates;
    templates.push_back( name );
    return m_particles->CreateFromTemplates( templates ) > 0;
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::GetStatistics( CORE::CDataNode& statistics ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_particles )
        m_particles->WriteInspectorData( statistics );
    if ( GUCEF_NULL != m_effect )
    {
        CORE::CDataNode* effects = statistics.AddChild( "Effects" );
        effects->SetAttribute( "Playing", m_effect->IsPlaying() ? "true" : "false" );
        effects->SetAttribute( "Particles", CORE::UInt32ToString( m_effect->GetStats().particles ) );
        effects->SetAttribute( "Description", m_effect->DescribeStats() );
    }
}

/*-------------------------------------------------------------------------*/

GUI::CWidget*
COgreStageEffectsFeature::CreateLayerForm( GUI::CWidget* host )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( GUCEF_NULL == m_shell || GUCEF_NULL == host || GUCEF_NULL == m_effect )
        return GUCEF_NULL;
    GUCEF_DELETE m_layerForm;
    m_layerForm = GUCEF_NEW CEffectLayerForm( *m_shell );
    if ( !m_layerForm->Build( host ) )
    {
        GUCEF_DELETE m_layerForm;
        m_layerForm = GUCEF_NULL;
        return GUCEF_NULL;
    }
    return host;
}

CIStageEffectPreview*
COgreStageEffectsFeature::CreateEffectPreview( void )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    return GUCEF_NEW COgreStageEffectPreview();
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::DestroyEffectPreview( CIStageEffectPreview* preview )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    GUCEF_DELETE preview;
}

/*-------------------------------------------------------------------------*/

CIStageParticlePreview*
COgreStageEffectsFeature::CreateParticlePreview( CIWorkbenchStage& stage )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( GUCEF_NULL == dynamic_cast< TStageLineWorkbenchStage* >( &stage ) )
        return GUCEF_NULL;
    return GUCEF_NEW COgreStageParticlePreview( &stage );
}

/*-------------------------------------------------------------------------*/

void
COgreStageEffectsFeature::DestroyParticlePreview( CIStageParticlePreview* preview )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    GUCEF_DELETE preview;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
