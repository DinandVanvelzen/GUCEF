/*
 *  AssetWorkbenchStageOGRE: the particles and effects of an Ogre line in a capture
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

#include <algorithm>

#include <Ogre.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H
#include "AssetWorkbenchStageOGRE_CStageEffectLine.h"
#define ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_CSTAGEEFFECTLINE_H ? */

#ifndef ASSETWORKBENCHLIB_CSCENEVIEW_H
#include "AssetWorkbenchLib_CSceneView.h"
#define ASSETWORKBENCHLIB_CSCENEVIEW_H
#endif /* ASSETWORKBENCHLIB_CSCENEVIEW_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageParticlePreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPARTICLEPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CPARTICLEFRAMING_H
#include "AssetWorkbenchLib_CParticleFraming.h"
#define ASSETWORKBENCHLIB_CPARTICLEFRAMING_H
#endif /* ASSETWORKBENCHLIB_CPARTICLEFRAMING_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageEffectPreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CAUDIOPREVIEW_H
#include "AssetWorkbenchLib_CAudioPreview.h"
#define ASSETWORKBENCHLIB_CAUDIOPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CAUDIOPREVIEW_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageCaptureEffects.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** How long particle systems run before a capture: long enough for most effects to fill */
const Float32 CaptureParticleTime = 3.0f;

/** The steps an effect is advanced in before a capture, as a game would */
const Float32 CaptureEffectStep = 1.0f / 30.0f;

/**
 *  The sphere around the placed particle systems of a scene manager; false when none has particles. The centre and radius
 *  come from the particles themselves (CParticleFraming), so that particles far from the rest do not shrink the effect; the
 *  merged world bounds of the systems are the fallback
 */
bool
GetParticleBounds( Ogre::SceneManager* sceneManager, COrbitController::SVector3& center, Float32& radius )
{GUCEF_TRACE;

    CParticleFraming framing;
    Ogre::AxisAlignedBox box;
    CStageEffectLine::TParticleSystemVector systems;
    CStageEffectLine::GetPlacedSystems( *sceneManager, systems );
    for ( size_t s=0; s<systems.size(); ++s )
    {
        Ogre::ParticleSystem* system = systems[ s ];
        if ( 0 == system->getNumParticles() )
            continue;

        // world space particles are placed by the system itself, local space ones by the node of the system
        const Ogre::Node* node = system->getParentNode();
        const bool inLocalSpace = system->getKeepParticlesInLocalSpace() && GUCEF_NULL != node;
        Float32 scale = 1.0f;
        if ( inLocalSpace )
        {
            const Ogre::Vector3 nodeScale = CStageEffectLine::GetWorldScale( *node );
            scale = std::max( std::abs( nodeScale.x ), std::max( std::abs( nodeScale.y ), std::abs( nodeScale.z ) ) );
        }
        const Float32 defaultSize = std::max( (Float32) system->getDefaultWidth(), (Float32) system->getDefaultHeight() );
        const size_t particleCount = system->getNumParticles();
        for ( size_t i=0; i<particleCount; ++i )
        {
            const Ogre::Particle* particle = system->getParticle( i );
            if ( GUCEF_NULL == particle )
                continue;
            const Ogre::Vector3 position = inLocalSpace ? CStageEffectLine::ToWorld( *node, particle->mPosition ) : particle->mPosition;
            const Float32 size = std::max( particle->getOwnWidth(), particle->getOwnHeight() );
            framing.Add( position.x, position.y, position.z, ( size > 0.0f ? size : defaultSize ) * scale );
        }

        Ogre::AxisAlignedBox bounds;
        if ( CStageEffectLine::GetWorldBox( *system, bounds ) )
            box.merge( bounds );
    }
    Float32 x = 0.0f, y = 0.0f, z = 0.0f, framedRadius = 0.0f;
    if ( framing.Compute( x, y, z, framedRadius ) )
    {
        center.x = x;
        center.y = y;
        center.z = z;
        radius = framedRadius;
        return true;
    }
    if ( !box.isFinite() || box.isNull() )
        return false;
    const Ogre::Vector3 middle = box.getCenter();
    center.x = middle.x;
    center.y = middle.y;
    center.z = middle.z;
    radius = std::max( 0.1f, (Float32) box.getHalfSize().length() );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageCaptureEffects::COgreStageCaptureEffects( CIWorkbenchStage& stage )
    : m_stage( stage )
    , m_particles( GUCEF_NULL )
    , m_audio( GUCEF_NULL )
    , m_effect( GUCEF_NULL )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageCaptureEffects::~COgreStageCaptureEffects()
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    // the effect first: it stops its sounds when it goes
    GUCEF_DELETE m_effect;
    GUCEF_DELETE m_audio;
    GUCEF_DELETE m_particles;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageCaptureEffects::RunSceneParticles( CSceneView& scene )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    if ( GUCEF_NULL == dynamic_cast< TStageLineWorkbenchStage* >( &m_stage ) || GUCEF_NULL == TStageLineScene::From( &scene.GetScene() ) )
        return false;
    if ( GUCEF_NULL == m_particles )
        m_particles = GUCEF_NEW COgreStageParticlePreview( &m_stage );
    // particle systems are shown after they have run a while
    if ( m_particles->CollectFromScene( scene.GetScene() ) <= 0 )
        return false;
    m_particles->SetTime( CaptureParticleTime );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageCaptureEffects::ShowParticleScript( const CORE::CString& group, const CORE::CString& relativePath, COrbitController& controller )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    TStageLineWorkbenchStage* stage = dynamic_cast< TStageLineWorkbenchStage* >( &m_stage );
    if ( GUCEF_NULL == stage )
        return false;
    CORE::CString::StringVector templates;
    if ( GUCEF_NULL == m_particles )
        m_particles = GUCEF_NEW COgreStageParticlePreview( &m_stage );
    if ( !COgreStageParticlePreview::ParseParticleScript( group, relativePath, templates ) ||
         0 == m_particles->CreateFromTemplates( templates ) )
        return false;
    m_particles->SetTime( CaptureParticleTime );
    COrbitController::SVector3 center;
    Float32 radius = 1.0f;
    m_particles->GetBoundingSphere( center, radius );
    controller.SetBounds( center, radius );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageCaptureEffects::ShowEffect( const CORE::CString& group, const CORE::CString& relativePath, const CORE::CString& vfsPath, bool withSound, COrbitController& controller )
{GUCEF_TRACE;

    TStageLineRenderContextScope contextScope;

    TStageLineWorkbenchStage* stage = dynamic_cast< TStageLineWorkbenchStage* >( &m_stage );
    if ( GUCEF_NULL == stage )
        return false;

    // the particle templates and materials of the effect are in the scripts next to it
    COgreStageParticlePreview::ParseScriptsNear( group, relativePath );
    if ( GUCEF_NULL == m_audio )
        m_audio = GUCEF_NEW CAudioPreview();
    if ( GUCEF_NULL == m_effect )
        m_effect = GUCEF_NEW COgreStageEffectPreview();
    // the sounds of a special effect play on the null driver: a capture is silent
    if ( withSound && m_audio->Initialize( AUDIO::CAudioSettings(), true ) )
        m_effect->SetAudio( m_audio );
    CORE::CString id;
    if ( !m_effect->Initialize( *stage, GUCEF_NULL ) ||
         !m_effect->LoadFile( vfsPath, id ) || !m_effect->SetEffect( id ) )
        return false;

    // shown at the step with the most particles in its first seconds: one-shot effects are over long before a looping
    // one fills; the player is seeded, so playing it again to that step shows the same particles
    UInt32 bestStep = 0;
    UInt32 mostParticles = 0;
    const UInt32 steps = (UInt32) ( CaptureParticleTime / CaptureEffectStep );
    m_effect->SetTime( 0.0f );
    for ( UInt32 s=1; s<=steps; ++s )
    {
        m_effect->Advance( CaptureEffectStep );
        const UInt32 particleCount = m_effect->GetPlayer().GetStats().particles;
        if ( particleCount >= mostParticles )
        {
            mostParticles = particleCount;
            bestStep = s;
        }
    }
    if ( bestStep < steps )
    {
        m_effect->SetTime( 0.0f );
        for ( UInt32 s=1; s<=bestStep; ++s )
            m_effect->Advance( CaptureEffectStep );
    }
    COrbitController::SVector3 center;
    Float32 radius = 1.0f;
    if ( !GetParticleBounds( stage->GetSceneManager(), center, radius ) )
    {
        center.x = center.y = center.z = 0.0f;
        radius = 1.0f;
    }
    controller.SetBounds( center, radius );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
