/*
 *  pluginglueOGRE: the GAS layer of an effect: a CPU gas simulation drawn as a ray marched volume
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

#include "OgreSceneNode.h"
#include "OgreSceneManager.h"
#include "OgreLight.h"
#include "OgreQuaternion.h"
#include "OgreResourceGroupManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CEffectPlayerImpl.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H
#include "pluginglueOGRE_CGasGridSolver.h"
#define GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGASGRIDSOLVER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H
#include "pluginglueOGRE_CGasVolumeRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The longest step the solver takes: a longer frame is divided, at most MaxSubSteps times; the rest of a longer frame is dropped */
const Float32 MaxStepSeconds = 1.0f / 30.0f;
const UInt32 MaxSubSteps = 4;

/** The light transmittance grids are made again every this many updates */
const UInt32 LightingInterval = 4;

}

/**
 *  A gas simulation and its volume. The grid is the box of the gas definition (extents about the pivot) in the frame of
 *  the layer, which follows the attach point of the layer rigidly (position and orientation, no scale): the gas does not
 *  lag behind a moving effect, and the rest frame of the simulation is the layer's.
 *
 *  Every update steps the solver of CGasGridSolver by the time of SFX::CGasDefinition::GetTimeStep() (divided in steps of at
 *  most 1/30 s, at most four). The sources: the sphere sources by the solver itself; a source with a particle layer puts
 *  a splat at every live particle of that layer (position and velocity turned into the frame of the layer, the velocity
 *  of the splat = the velocity of the source + velocityMult x the velocity of the particle) while the layer age is in the
 *  time of the source. While the layer is culled or beyond the LOD distance the simulation does not advance and the
 *  volume is not drawn. A fading stop stops the sources and fades the volume over the layer fade time.
 *
 *  The grid has at most CEffectPlayer::GetGasMaxCellsPerAxis() cells along its longest axis.
 */
class CEffectGasLayer : public CIEffectLayerInstance
{
    public:

    explicit CEffectGasLayer( const SFX::SEffectLayer& layer )
        : CIEffectLayerInstance( layer )
        , m_solver()
        , m_volume( GUCEF_NULL )
        , m_node( GUCEF_NULL )
        , m_scene()
        , m_sources()
        , m_fade()
        , m_stepsTaken( 0 )
        , m_updatesSinceBake( LightingInterval )
        , m_drawn( false )
        , m_failed( false )
    {GUCEF_TRACE;
    }

    virtual ~CEffectGasLayer() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual void BindSourceLayers( const GUCEF::vector< CIEffectLayerInstance* >& sources ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_sources = sources;
    }

    virtual bool Start( SEffectLayerServices& services, const SEffectLayerFrame& /*frame*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ReleaseObjects();
        m_scene = services.scene;
        if ( m_scene.IsNULL() || !m_scene->IsAlive() )
            return false;

        CORE::CString problem;
        const SFX::CGasDefinition& gas = m_layer.gas;
        if ( !gas.Validate( problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectGasLayer: The gas of the layer \"" << m_layer.name << "\" is not valid: " << problem );
            return false;
        }

        m_solver.Reset( gas, services.gasMaxCellsPerAxis );
        const CGasGrid& grid = m_solver.GetGrid();

        Ogre::SceneNode* parent = m_scene->GetWorldParent();
        if ( GUCEF_NULL == parent )
            parent = m_scene->GetSceneManager()->getRootSceneNode();
        m_node = parent->createChildSceneNode( m_scene->MakeName( "gasnode" ).STL_String() );
        m_volume = GUCEF_NEW CGasVolumeRenderable( m_scene->MakeName( "gas" ) );
        if ( !m_volume->Create( Ogre::RGN_DEFAULT, gas, grid.nx, grid.ny, grid.nz, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectGasLayer: The volume of the layer \"" << m_layer.name << "\" cannot be made: " << problem );
            ReleaseObjects();
            return false;
        }
        m_node->attachObject( m_volume );
        m_volume->setVisible( false );
        m_fade.Reset();
        m_stepsTaken = 0;
        m_updatesSinceBake = LightingInterval;
        m_failed = false;
        for ( UInt32 i=0; i<SFX::CGasDefinition::LightCount; ++i )
            m_volume->SetLightColour( i, gas.lights[ i ].colour[ 0 ] * gas.lights[ i ].intensity,
                                         gas.lights[ i ].colour[ 1 ] * gas.lights[ i ].intensity,
                                         gas.lights[ i ].colour[ 2 ] * gas.lights[ i ].intensity );
        return true;
    }

    virtual void Update( SEffectLayerServices& /*services*/, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_volume || m_failed )
            return;

        m_node->setPosition( frame.position );
        m_node->setOrientation( frame.orientation );

        const SFX::CGasDefinition& gas = m_layer.gas;
        const Float32 opacity = m_fade.Step( frame ) * m_layer.GetAlphaAt( frame.layerNormalizedTime ) * m_layer.colour.a;
        const bool simulate = !( frame.culled || frame.lodReduced );
        m_drawn = simulate && opacity > 0.0f;

        if ( simulate && frame.deltaSeconds > 0.0f )
        {
            Float32 total = gas.GetTimeStep( frame.deltaSeconds );
            UInt32 steps = 1;
            if ( !gas.overrideDeltaTime )
            {
                steps = (UInt32) ceilf( total / MaxStepSeconds );
                if ( steps < 1 )
                    steps = 1;
                if ( steps > MaxSubSteps )
                    steps = MaxSubSteps;
                if ( total > MaxStepSeconds * (Float32) steps )
                    total = MaxStepSeconds * (Float32) steps;
            }
            if ( total > 0.0f )
            {
                const Float32 dt = total / (Float32) steps;
                Float32 age = frame.layerAge - ( frame.deltaSeconds > 0.0f ? frame.deltaSeconds : 0.0f );
                for ( UInt32 s=0; s<steps; ++s )
                {
                    age += frame.deltaSeconds / (Float32) steps;
                    CGasGridSolver::TSplatVector splats;
                    CollectSplats( frame, age, dt, splats );
                    m_solver.Step( dt, splats );
                    ++m_stepsTaken;
                }
            }
        }

        if ( m_drawn )
        {
            CORE::CString problem;
            if ( !m_volume->UploadGrid( m_solver.GetGrid(), problem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectGasLayer: The layer \"" << m_layer.name << "\": " << problem );
                m_failed = true;
                m_drawn = false;
            }
            else
            {
                UpdateLighting( frame );
            }
        }
        m_volume->SetOpacity( opacity );
        m_volume->setVisible( m_drawn );
    }

    virtual void BeginFadeOut( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Begin();
        m_solver.SetStageEnabled( GASSTAGE_SOURCES, false );
    }

    virtual bool IsDone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL == m_volume || m_fade.IsDone();
    }

    virtual void Stop( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ReleaseObjects();
        m_scene.Unlink();
        m_sources.clear();
    }

    virtual bool GetGasInfo( CEffectPlayer::SGasInfo& info ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_volume )
            return false;
        const CGasGrid& grid = m_solver.GetGrid();
        info.cells[ 0 ] = grid.nx;
        info.cells[ 1 ] = grid.ny;
        info.cells[ 2 ] = grid.nz;
        info.totalDensity = grid.GetTotalDensity();
        Float32 maxTemperature = 0.0f;
        for ( size_t i=0; i<grid.temperature.size(); ++i )
            if ( grid.temperature[ i ] > maxTemperature )
                maxTemperature = grid.temperature[ i ];
        info.maxTemperature = maxTemperature;
        info.stepsTaken = m_stepsTaken;
        info.drawn = m_drawn;
        return true;
    }

    private:

    /** The splats of the particle sources for one step */
    void CollectSplats( const SEffectLayerFrame& frame, Float32 layerAge, Float32 dt, CGasGridSolver::TSplatVector& splats ) const
    {GUCEF_TRACE;

        const SFX::CGasDefinition& gas = m_layer.gas;
        const Ogre::Quaternion inverse = frame.orientation.Inverse();
        const Float32 origin[ 3 ] = { gas.pivot[ 0 ] - 0.5f * gas.extents[ 0 ], gas.pivot[ 1 ] - 0.5f * gas.extents[ 1 ], gas.pivot[ 2 ] - 0.5f * gas.extents[ 2 ] };
        for ( size_t s=0; s<gas.sources.size() && s<m_sources.size(); ++s )
        {
            const SFX::CGasDefinition::SSource& source = gas.sources[ s ];
            if ( GUCEF_NULL == m_sources[ s ] || source.particleLayer.IsNULLOrEmpty() )
                continue;
            if ( layerAge < source.startTime || ( source.duration > 0.0f && layerAge >= source.startTime + source.duration ) )
                continue;
            if ( m_fade.begun )
                continue;

            CEffectPlayer::TParticleVector particles;
            if ( !m_sources[ s ]->GetLiveParticles( particles ) )
                continue;
            const Float32 amount = source.scaleByDt ? dt : 1.0f;
            for ( size_t p=0; p<particles.size(); ++p )
            {
                const Ogre::Vector3 local = inverse * ( particles[ p ].position - frame.position );
                const Ogre::Vector3 velocity = inverse * particles[ p ].velocity;
                SGasSplat splat;
                splat.position[ 0 ] = (Float32) local.x - origin[ 0 ];
                splat.position[ 1 ] = (Float32) local.y - origin[ 1 ];
                splat.position[ 2 ] = (Float32) local.z - origin[ 2 ];
                splat.density = source.density * amount;
                splat.temperature = source.temperature * amount;
                splat.velocity[ 0 ] = source.velocity[ 0 ] + source.velocityMult * (Float32) velocity.x;
                splat.velocity[ 1 ] = source.velocity[ 1 ] + source.velocityMult * (Float32) velocity.y;
                splat.velocity[ 2 ] = source.velocity[ 2 ] + source.velocityMult * (Float32) velocity.z;
                splat.cellsDensity = source.splatCellsDensity;
                splat.cellsTemperature = source.splatCellsTemperature;
                splat.cellsVelocity = source.splatCellsVelocity;
                splat.falloff = source.falloff;
                splats.push_back( splat );
            }
        }
    }

    /** The first directional light of the scene: the direction toward it and its colour; false without one */
    bool FindSceneLight( Ogre::Vector3& toLight, Ogre::ColourValue& colour ) const
    {GUCEF_TRACE;

        Ogre::SceneManager* manager = m_scene->GetSceneManager();
        if ( GUCEF_NULL == manager )
            return false;
        const Ogre::SceneManager::MovableObjectMap& lights = manager->getMovableObjects( Ogre::MOT_LIGHT );
        for ( Ogre::SceneManager::MovableObjectMap::const_iterator i = lights.begin(); i != lights.end(); ++i )
        {
            Ogre::Light* light = static_cast< Ogre::Light* >( (*i).second );
            if ( Ogre::Light::LT_DIRECTIONAL == light->getType() && light->isVisible() )
            {
                toLight = -light->getDerivedDirection();
                colour = light->getDiffuseColour();
                return true;
            }
        }
        return false;
    }

    /** Bakes the transmittance grids of the enabled lights (every few updates) and sets their colours */
    void UpdateLighting( const SEffectLayerFrame& frame )
    {GUCEF_TRACE;

        if ( ++m_updatesSinceBake < LightingInterval )
            return;
        m_updatesSinceBake = 0;

        const SFX::CGasDefinition& gas = m_layer.gas;
        const Ogre::Quaternion inverse = frame.orientation.Inverse();
        for ( UInt32 i=0; i<SFX::CGasDefinition::LightCount; ++i )
        {
            const SFX::CGasDefinition::SLight& light = gas.lights[ i ];
            CORE::CString problem;
            if ( !light.enabled )
            {
                GUCEF::vector< UInt8 > none;
                m_volume->UploadLighting( i, none, 0, 0, 0, problem );
                m_volume->SetLightColour( i, 0.0f, 0.0f, 0.0f );
                continue;
            }
            Ogre::Vector3 direction( light.direction[ 0 ], light.direction[ 1 ], light.direction[ 2 ] );
            Float32 colour[ 3 ] = { light.colour[ 0 ], light.colour[ 1 ], light.colour[ 2 ] };
            if ( light.fromScene )
            {
                Ogre::Vector3 toLight;
                Ogre::ColourValue sceneColour;
                if ( FindSceneLight( toLight, sceneColour ) )
                {
                    direction = inverse * toLight;
                    colour[ 0 ] = sceneColour.r;
                    colour[ 1 ] = sceneColour.g;
                    colour[ 2 ] = sceneColour.b;
                }
            }
            const Float32 dir[ 3 ] = { (Float32) direction.x, (Float32) direction.y, (Float32) direction.z };
            GUCEF::vector< UInt8 > transmittance;
            UInt32 w = 0, h = 0, d = 0;
            m_solver.BakeLighting( dir, light.shadowDensity, light.maxSteps, transmittance, w, h, d );
            if ( !m_volume->UploadLighting( i, transmittance, w, h, d, problem ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectGasLayer: The layer \"" << m_layer.name << "\": " << problem );
            m_volume->SetLightColour( i, colour[ 0 ] * light.intensity, colour[ 1 ] * light.intensity, colour[ 2 ] * light.intensity );
        }
    }

    void ReleaseObjects( void )
    {GUCEF_TRACE;

        const bool alive = !m_scene.IsNULL() && m_scene->IsAlive();
        if ( GUCEF_NULL != m_node && alive )
        {
            if ( GUCEF_NULL != m_volume )
                m_node->detachObject( m_volume );
            m_scene->GetSceneManager()->destroySceneNode( m_node );
        }
        m_node = GUCEF_NULL;
        if ( GUCEF_NULL != m_volume )
        {
            if ( alive )
                m_volume->Destroy();
            GUCEF_DELETE m_volume;
            m_volume = GUCEF_NULL;
        }
    }

    CGasGridSolver m_solver;
    CGasVolumeRenderable* m_volume;
    Ogre::SceneNode* m_node;
    TEffectSceneContextPtr m_scene;
    GUCEF::vector< CIEffectLayerInstance* > m_sources;
    SEffectLayerFade m_fade;
    UInt32 m_stepsTaken;
    UInt32 m_updatesSinceBake;
    bool m_drawn;
    bool m_failed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateGasLayer( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    return GUCEF_NEW CEffectGasLayer( layer );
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
