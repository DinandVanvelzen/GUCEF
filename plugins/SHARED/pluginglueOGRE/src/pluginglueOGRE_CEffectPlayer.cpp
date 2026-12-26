/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefSFX_CEffectLibrary.h"
#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#include "pluginglueOGRECOMMON_SfxConversion.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "gucefSFX_CIEffectSocketSource.h"
#include "gucefSFX_CIEffectGroundProbe.h"
#include "pluginglueOGRE_CEffectPlayerImpl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CEffectPlayer::EffectEndedEvent = "GUCEF::PLUGINGLUE::" GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME "::CEffectPlayer::EffectEndedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The index of an id is in its low 16 bits, plus one so that no id is 0; the generation is in the high 16 bits */
const UInt32 MaxSlots = 0xFFFF;

TEffectHandle
MakeId( UInt32 index, UInt32 generation )
{GUCEF_TRACE;

    return ( ( generation & 0xFFFF ) << 16 ) | ( index + 1 );
}

/*-------------------------------------------------------------------------*/

bool
SplitId( UInt32 id, UInt32& index, UInt32& generation )
{GUCEF_TRACE;

    const UInt32 low = id & 0xFFFF;
    if ( 0 == low )
        return false;
    index = low - 1;
    generation = id >> 16;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
NextGeneration( UInt32 generation )
{GUCEF_TRACE;

    generation = ( generation + 1 ) & 0xFFFF;
    return 0 == generation ? 1 : generation;
}

/*-------------------------------------------------------------------------*/

UInt32
MixBits( UInt32 x )
{GUCEF_TRACE;

    x ^= x >> 16;
    x *= 0x85EBCA6Bu;
    x ^= x >> 13;
    x *= 0xC2B2AE35u;
    x ^= x >> 16;
    return x;
}

/*-------------------------------------------------------------------------*/

/** The seed of a play without one: from the effect id and the target, so a replay looks the same */
UInt32
MakeDefaultSeed( const CORE::CString& effectId, TEffectTargetId target )
{GUCEF_TRACE;

    UInt32 hash = 2166136261u;
    const char* text = effectId.C_String();
    const UInt32 length = effectId.ByteSize() > 0 ? effectId.ByteSize() - 1 : 0;
    for ( UInt32 i=0; i<length; ++i )
    {
        hash ^= (UInt8) text[ i ];
        hash *= 16777619u;
    }
    hash = MixBits( hash ^ ( target * 0x9E3779B1u ) );
    return 0 == hash ? 1 : hash;
}

/*-------------------------------------------------------------------------*/

UInt32
MakeLayerSeed( UInt32 effectSeed, UInt32 layerIndex )
{GUCEF_TRACE;

    return MixBits( effectSeed + ( layerIndex + 1 ) * 0x9E3779B9u );
}

/*-------------------------------------------------------------------------*/

/** Whether an effect of the library has a light layer */
bool
HasLights( const SFX::CEffectLibrary& library )
{GUCEF_TRACE;

    SFX::CEffectLibrary::TStringVector ids;
    library.GetIds( ids );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const SFX::TEffectDefinitionPtr definition = library.Find( ids[ i ] );
        for ( size_t l=0; !definition.IsNULL() && l<definition->m_layers.size(); ++l )
            if ( SFX::EFFECTLAYERKIND_LIGHT == definition->m_layers[ l ].kind )
                return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** The rotation around the up axis of an orientation: what a ground bound layer faces by */
Ogre::Quaternion
YawOf( const Ogre::Quaternion& orientation )
{GUCEF_TRACE;

    const Ogre::Vector3 forward = orientation * Ogre::Vector3::NEGATIVE_UNIT_Z;
    if ( fabsf( forward.x ) + fabsf( forward.z ) < 1.0e-6f )
        return Ogre::Quaternion::IDENTITY;
    return Ogre::Quaternion( Ogre::Radian( atan2f( -forward.x, -forward.z ) ), Ogre::Vector3::UNIT_Y );
}

/*-------------------------------------------------------------------------*/

/**
 *  The orientation whose -Z points from 'from' to 'to' and whose +Y is as close to world up as it gets; 'fallback'
 *  when the points coincide
 */
Ogre::Quaternion
AimAt( const Ogre::Vector3& from, const Ogre::Vector3& to, const Ogre::Quaternion& fallback )
{GUCEF_TRACE;

    Ogre::Vector3 back = from - to;
    if ( back.squaredLength() < 1.0e-12f )
        return fallback;
    back.normalise();
    Ogre::Vector3 right = Ogre::Vector3::UNIT_Y.crossProduct( back );
    if ( right.squaredLength() < 1.0e-8f )
    {
        // straight up or down: keep the right axis of the fallback, flattened, as the reference
        right = Ogre::Vector3( ( fallback * Ogre::Vector3::UNIT_X ).x, 0.0f, ( fallback * Ogre::Vector3::UNIT_X ).z );
        if ( right.squaredLength() < 1.0e-8f )
            right = Ogre::Vector3::UNIT_X;
    }
    right.normalise();
    Ogre::Vector3 up = back.crossProduct( right );
    up.normalise();
    return Ogre::Quaternion( right, up, back );
}

/*-------------------------------------------------------------------------*/

/** The layer's own rotation: yaw about Y, then pitch about X, then roll about Z, in degrees */
Ogre::Quaternion
LayerRotation( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    if ( 0.0f == layer.rotation.x && 0.0f == layer.rotation.y && 0.0f == layer.rotation.z )
        return Ogre::Quaternion::IDENTITY;
    const Ogre::Quaternion yaw( Ogre::Degree( layer.rotation.y ), Ogre::Vector3::UNIT_Y );
    const Ogre::Quaternion pitch( Ogre::Degree( layer.rotation.x ), Ogre::Vector3::UNIT_X );
    const Ogre::Quaternion roll( Ogre::Degree( layer.rotation.z ), Ogre::Vector3::UNIT_Z );
    return yaw * pitch * roll;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL STRUCTURES                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

SEffectTargetState::SEffectTargetState( void )
    : description()
    , generation( 1 )
    , inUse( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

SEffectLayerFrame::SEffectLayerFrame( void )
    : deltaSeconds( 0.0f )
    , effectAge( 0.0f )
    , layerAge( 0.0f )
    , layerNormalizedTime( 0.0f )
    , fade( 1.0f )
    , lodReduced( false )
    , culled( false )
    , position( Ogre::Vector3::ZERO )
    , orientation( Ogre::Quaternion::IDENTITY )
    , groundHeight( 0.0f )
    , targetRadius( 1.0f )
    , playRadius( 0.0f )
    , stacks( 0 )
    , seed( 0 )
    , flashPhase( 0.0f )
    , priority( 0 )
    , beamPoints( GUCEF_NULL )
    , target( GUCEF_NULL )
    , handle( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

SEffectLayerServices::SEffectLayerServices( void )
    : scene()
    , pools( GUCEF_NULL )
    , tints( GUCEF_NULL )
    , icons( GUCEF_NULL )
    , gasMaxCellsPerAxis( SFX::CGasDefinition::DefaultMaxCellsPerAxis )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIEffectLayerInstance::CIEffectLayerInstance( const SFX::SEffectLayer& layer )
    : m_layer( layer )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIEffectLayerInstance::~CIEffectLayerInstance()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIEffectLayerInstance::BeginFadeOut( SEffectLayerServices& /*services*/ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIEffectLayerInstance::IsDone( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CIEffectLayerInstance::GetParticleQuota( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CIEffectLayerInstance::GetLightCount( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CIEffectLayerInstance::GetParticleCount( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

void
CIEffectLayerInstance::SetParticleTracking( bool /*track*/ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIEffectLayerInstance::TakeParticleBirths( CEffectPlayer::TParticleVector& /*births*/ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIEffectLayerInstance::GetLiveParticles( CEffectPlayer::TParticleVector& /*particles*/ ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CIEffectLayerInstance::BindSourceLayers( const GUCEF::vector< CIEffectLayerInstance* >& /*sources*/ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIEffectLayerInstance::GetGasInfo( CEffectPlayer::SGasInfo& /*info*/ ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

const SFX::SEffectLayer&
CIEffectLayerInstance::GetLayer( void ) const
{GUCEF_TRACE;

    return m_layer;
}

/*-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateLayerInstance( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    switch ( layer.kind )
    {
        case SFX::EFFECTLAYERKIND_PARTICLE:      return CreateParticleLayer( layer );
        case SFX::EFFECTLAYERKIND_BEAM:          return CreateBeamLayer( layer );
        case SFX::EFFECTLAYERKIND_TRAIL:         return CreateTrailLayer( layer );
        case SFX::EFFECTLAYERKIND_GROUNDDECAL:   return CreateGroundDecalLayer( layer );
        case SFX::EFFECTLAYERKIND_ICON:          return CreateIconLayer( layer );
        case SFX::EFFECTLAYERKIND_TINT:          return CreateTintLayer( layer );
        case SFX::EFFECTLAYERKIND_MESHSHELL:     return CreateMeshShellLayer( layer );
        case SFX::EFFECTLAYERKIND_LIGHT:         return CreateLightLayer( layer );
        case SFX::EFFECTLAYERKIND_GAS:           return CreateGasLayer( layer );
        default:                            return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      PUBLIC TYPES                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

SEffectEndedInfo::SEffectEndedInfo( void )
    : handle( 0 )
    , target( 0 )
    , reason( EFFECTENDREASON_FINISHED )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectPlayer::SPlayParams::SPlayParams( void )
    : radius( 1.0f )
    , stacks( 1 )
    , timeScale( 1.0f )
    , startAge( 0.0f )
    , seed( 0 )
    , socketOverride( GUCEF_NULL )
    , priorityBias( 0 )
    , rotation( Ogre::Quaternion::IDENTITY )
    , hasAimPoint( false )
    , aimPoint( Ogre::Vector3::ZERO )
    , trackedLayers( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectPlayer::SGasInfo::SGasInfo( void )
    : totalDensity( 0.0 )
    , maxTemperature( 0.0f )
    , stepsTaken( 0 )
    , drawn( false )
{GUCEF_TRACE;

    cells[ 0 ] = cells[ 1 ] = cells[ 2 ] = 0;
}

/*-------------------------------------------------------------------------*/

CEffectPlayer::SParticle::SParticle( void )
    : id( 0 )
    , position( Ogre::Vector3::ZERO )
    , age( 0.0f )
    , lifetime( 0.0f )
    , velocity( Ogre::Vector3::ZERO )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectPlayer::SBudget::SBudget( void )
    : maxInstances( 0 )
    , maxParticles( 0 )
    , maxLights( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectPlayer::SBudget::SBudget( UInt32 instances, UInt32 particles, UInt32 lights )
    : maxInstances( instances )
    , maxParticles( particles )
    , maxLights( lights )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectPlayer::SStats::SStats( void )
    : playing( 0 )
    , fading( 0 )
    , culled( 0 )
    , lodReduced( 0 )
    , targets( 0 )
    , ogreObjectsCreated( 0 )
    , ogreObjectsPooled( 0 )
    , evictions( 0 )
    , tintMaterials( 0 )
    , lights( 0 )
    , particles( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CEffectPlayerImpl                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One layer of a playing effect, with what the core keeps of it */
struct SEffectLayerRuntime
{
    CIEffectLayerInstance* instance;        /**< NULL when the kind has no layer implementation */
    bool started;
    bool ended;                             /**< stopped, or never to start */
    bool fadeBegun;
    UInt32 seed;
    UInt32 socketIndex;
    bool placed;                            /**< position holds the attach point of a step */
    Ogre::Vector3 position;

    SEffectLayerRuntime( void ) : instance( GUCEF_NULL ), started( false ), ended( false ), fadeBegun( false ), seed( 0 ), socketIndex( SFX::CIEffectSocketSource::InvalidSocket ), placed( false ), position( Ogre::Vector3::ZERO ) {}
};

/** A hop of a beam: a registered target or a fixed point */
struct SEffectBeamHop
{
    TEffectTargetId target;
    Ogre::Vector3 fixedPosition;
    bool isFixed;

    SEffectBeamHop( void ) : target( 0 ), fixedPosition( Ogre::Vector3::ZERO ), isFixed( false ) {}
};

/** A playing effect */
struct SEffectInstance
{
    bool inUse;
    UInt32 generation;
    TEffectHandle handle;
    SFX::TEffectDefinitionPtr definition;
    TEffectTargetId target;
    Ogre::Vector3 worldPosition;            /**< of an effect without a target */
    Ogre::Quaternion worldOrientation;
    Ogre::Vector3 anchorPosition;           /**< where WORLD layers are: the place at the start */
    Ogre::Quaternion anchorOrientation;
    Float32 radius;
    UInt32 stacks;
    Float32 timeScale;
    UInt32 seed;
    Int32 priority;                         /**< the effective priority */
    CORE::CString socketOverride;
    Ogre::Quaternion rotation;              /**< of the play parameters */
    bool hasAimPoint;
    Ogre::Vector3 aimPoint;
    Float32 age;
    Float32 fade;
    bool fading;
    TEffectEndReason endReason;             /**< how it ends once the fade is over */
    bool lodReduced;
    bool culled;
    Float32 distance;                       /**< to the camera, at the last step */
    Ogre::Vector3 position;                 /**< the place of the effect at the last step */
    UInt32 sequence;                        /**< the order of starting */
    UInt32 particleCost;
    UInt32 lightCost;
    GUCEF::vector< SEffectLayerRuntime > layers;
    GUCEF::vector< SEffectBeamHop > hops;
    GUCEF::vector< Ogre::Vector3 > beamPoints;

    SEffectInstance( void )
        : inUse( false ), generation( 1 ), handle( 0 ), definition(), target( 0 )
        , worldPosition( Ogre::Vector3::ZERO ), worldOrientation( Ogre::Quaternion::IDENTITY )
        , anchorPosition( Ogre::Vector3::ZERO ), anchorOrientation( Ogre::Quaternion::IDENTITY )
        , radius( 1.0f ), stacks( 1 ), timeScale( 1.0f ), seed( 0 ), priority( 0 ), socketOverride()
        , rotation( Ogre::Quaternion::IDENTITY ), hasAimPoint( false ), aimPoint( Ogre::Vector3::ZERO )
        , age( 0.0f ), fade( 1.0f ), fading( false ), endReason( EFFECTENDREASON_FINISHED ), lodReduced( false ), culled( false )
        , distance( 0.0f ), position( Ogre::Vector3::ZERO ), sequence( 0 ), particleCost( 0 ), lightCost( 0 )
        , layers(), hops(), beamPoints()
    {}
};

/*-------------------------------------------------------------------------*/

class CEffectPlayerImpl
{
    public:

    explicit CEffectPlayerImpl( CEffectPlayer* player );
    ~CEffectPlayerImpl();

    bool Initialize( Ogre::SceneManager* sceneManager, const SFX::CEffectLibrary* library, Ogre::SceneNode* worldParent );
    void Shutdown( void );
    void Abandon( void );
    bool IsInitialized( void ) const { return m_initialized; }

    TEffectTargetId RegisterTarget( const CEffectTarget& target );
    bool UpdateTarget( TEffectTargetId target, const CEffectTarget& description );
    bool ReleaseTarget( TEffectTargetId target );
    bool IsTarget( TEffectTargetId target ) const;

    TEffectHandle Play( const SFX::TEffectDefinitionPtr& definition, TEffectTargetId target, bool atWorld, const Ogre::Vector3& position,
                        const Ogre::Quaternion& orientation, const CEffectPlayer::SPlayParams& params );

    bool Stop( TEffectHandle handle, bool immediate );
    UInt32 StopAllOn( TEffectTargetId target, bool immediate );
    void StopAll( bool immediate );
    bool IsPlaying( TEffectHandle handle ) const;
    Float32 GetAge( TEffectHandle handle ) const;
    SFX::TEffectDefinitionPtr GetDefinition( TEffectHandle handle ) const;
    TEffectTargetId GetTarget( TEffectHandle handle ) const;
    bool SetTarget( TEffectHandle handle, TEffectTargetId target );
    bool SetWorldTransform( TEffectHandle handle, const Ogre::Vector3& position, const Ogre::Quaternion& orientation );
    bool SetBeamTargets( TEffectHandle handle, const TEffectTargetId* targets, UInt32 count );
    bool SetBeamEnd( TEffectHandle handle, const Ogre::Vector3& position );
    bool SetStacks( TEffectHandle handle, UInt32 stacks );
    bool SetRadius( TEffectHandle handle, Float32 radius );
    bool SetRotation( TEffectHandle handle, const Ogre::Quaternion& rotation );
    bool SetAimPoint( TEffectHandle handle, const Ogre::Vector3& position );
    bool ClearAimPoint( TEffectHandle handle );
    const SEffectLayerRuntime* FindLayer( TEffectHandle handle, const CORE::CString& layer ) const;
    bool GetAttachPoint( TEffectTargetId target, SFX::TEffectAttach attach, const CORE::CString& socket,
                         const Ogre::Vector3& offset, Ogre::Vector3& position ) const;

    void Update( Float32 deltaSeconds );
    Float32 GetTime( void ) const { return m_time; }

    void SetCamera( const Ogre::Camera* camera ) { m_camera = camera; m_icons.SetCamera( camera ); }
    const SFX::CEffectLibrary* GetLibrary( void ) const { return m_library; }
    void SetQualityScale( Float32 scale ) { m_qualityScale = scale > 0.0f ? scale : 1.0f; }
    void SetGroundHeight( Float32 height ) { m_groundHeight = height; }
    void SetGroundProbe( const SFX::CIEffectGroundProbe* probe ) { m_groundProbe = probe; }
    void SetGasMaxCellsPerAxis( UInt32 cells ) { m_gasMaxCells = cells < 4 ? 4 : cells; m_services.gasMaxCellsPerAxis = m_gasMaxCells; }
    UInt32 GetGasMaxCellsPerAxis( void ) const { return m_gasMaxCells; }
    void SetBudget( const CORE::CString& category, const CEffectPlayer::SBudget& budget ) { m_budgets[ category ] = budget; }
    void ClearBudgets( void ) { m_budgets.clear(); }
    bool Prewarm( const CORE::CString& effectId, UInt32 instances );
    bool PreloadMeshes( const CORE::CString& effectId, GUCEF::vector< CORE::CString >* missing );
    const CEffectPlayer::SStats& GetStats( void );
    SFX::TEffectDefinitionPtr Find( const CORE::CString& effectId ) const { return GUCEF_NULL != m_library ? m_library->Find( effectId ) : SFX::TEffectDefinitionPtr(); }

    /** Tells the observers of the effects that ended since the last call; false when an observer destroyed the player: touch nothing after that */
    bool FlushEvents( void );

    private:

    /** Listens for the destruction of the scene manager */
    class CSceneListener : public Ogre::SceneManager::Listener
    {
        public:

        explicit CSceneListener( CEffectPlayerImpl* owner ) : m_owner( owner ) {}

        virtual void sceneManagerDestroyed( Ogre::SceneManager* /*source*/ ) GUCEF_VIRTUAL_OVERRIDE
        {GUCEF_TRACE;

            m_owner->m_listening = false;
            m_owner->Abandon();
            m_owner->FlushEvents();
        }

        private:

        CEffectPlayerImpl* m_owner;
    };

    struct SPendingEnd
    {
        TEffectHandle handle;
        TEffectTargetId target;
        TEffectEndReason reason;
    };

    CEffectPlayerImpl( const CEffectPlayerImpl& src );
    CEffectPlayerImpl& operator=( const CEffectPlayerImpl& src );

    SEffectInstance* FindInstance( TEffectHandle handle ) const;
    SEffectTargetState* FindTarget( TEffectTargetId target ) const;
    SEffectInstance* AcquireInstanceSlot( void );
    void ResolveSockets( SEffectInstance& instance );
    void BindGasSources( SEffectInstance& instance, const SFX::CEffectDefinition& definition );
    void GetBase( const SEffectInstance& instance, Ogre::Vector3& position, Ogre::Quaternion& orientation ) const;
    Float32 GroundHeightAt( const Ogre::Vector3& point ) const;
    void ComputeAttach( SEffectInstance& instance, const SFX::SEffectLayer& layer, const SEffectLayerRuntime& runtime, SEffectLayerFrame& frame ) const;
    void BuildBeamPoints( SEffectInstance& instance );
    void BeginFade( SEffectInstance& instance, TEffectEndReason reason );
    void RestartLayers( SEffectInstance& instance );
    bool AllLayersDone( const SEffectInstance& instance ) const;
    bool StepInstance( SEffectInstance& instance, Float32 delta );
    void EndInstance( SEffectInstance& instance, TEffectEndReason reason );
    bool AdmitBudget( SEffectInstance& candidate );
    void ApplyVisuals( void );
    void ReleaseInstanceSlot( SEffectInstance& instance );
    void DeleteLayers( SEffectInstance& instance, bool stopFirst );

    CEffectPlayer* m_player;
    Ogre::SceneManager* m_sceneManager;
    const SFX::CEffectLibrary* m_library;
    bool m_initialized;
    bool m_listening;

    TEffectSceneContextPtr m_scene;
    CEffectObjectPools m_pools;
    CEffectTintManager m_tints;
    CEffectIconManager m_icons;
    SEffectLayerServices m_services;
    UInt32 m_gasMaxCells;
    CSceneListener m_listener;

    GUCEF::vector< SEffectTargetState* > m_targets;
    GUCEF::vector< UInt32 > m_freeTargets;
    GUCEF::vector< SEffectInstance* > m_instances;
    GUCEF::vector< UInt32 > m_freeInstances;
    GUCEF::vector< SEffectInstance* > m_active;             /**< in the order of starting */

    typedef GUCEF::map< CORE::CString, CEffectPlayer::SBudget > TBudgetMap;
    TBudgetMap m_budgets;

    const Ogre::Camera* m_camera;
    Float32 m_qualityScale;
    Float32 m_groundHeight;
    const SFX::CIEffectGroundProbe* m_groundProbe;
    Float32 m_time;
    Float64 m_flashPhase;
    UInt32 m_sequence;
    UInt32 m_evictions;
    CEffectPlayer::SStats m_stats;
    GUCEF::vector< SPendingEnd > m_pendingEnds;
};

/*-------------------------------------------------------------------------*/

CEffectPlayerImpl::CEffectPlayerImpl( CEffectPlayer* player )
    : m_player( player )
    , m_sceneManager( GUCEF_NULL )
    , m_library( GUCEF_NULL )
    , m_initialized( false )
    , m_listening( false )
    , m_scene()
    , m_pools()
    , m_tints()
    , m_icons()
    , m_services()
    , m_gasMaxCells( SFX::CGasDefinition::DefaultMaxCellsPerAxis )
    , m_listener( this )
    , m_targets()
    , m_freeTargets()
    , m_instances()
    , m_freeInstances()
    , m_active()
    , m_budgets()
    , m_camera( GUCEF_NULL )
    , m_qualityScale( 1.0f )
    , m_groundHeight( 0.0f )
    , m_groundProbe( GUCEF_NULL )
    , m_time( 0.0f )
    , m_flashPhase( 0.0 )
    , m_sequence( 0 )
    , m_evictions( 0 )
    , m_stats()
    , m_pendingEnds()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectPlayerImpl::~CEffectPlayerImpl()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_instances.size(); ++i )
        GUCEF_DELETE m_instances[ i ];
    m_instances.clear();
    for ( size_t i=0; i<m_targets.size(); ++i )
        GUCEF_DELETE m_targets[ i ];
    m_targets.clear();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::Initialize( Ogre::SceneManager* sceneManager, const SFX::CEffectLibrary* library, Ogre::SceneNode* worldParent )
{GUCEF_TRACE;

    if ( m_initialized || GUCEF_NULL == sceneManager || GUCEF_NULL == library )
        return false;

    TEffectSceneContextPtr scene( GUCEF_NEW CEffectSceneContext() );
    if ( !scene->Initialize( sceneManager, worldParent ) )
        return false;

    m_scene = scene;
    m_pools.SetContext( m_scene );
    m_icons.SetContext( m_scene );
    m_services.scene = m_scene;
    m_services.pools = &m_pools;
    m_services.tints = &m_tints;
    m_services.icons = &m_icons;
    m_services.gasMaxCellsPerAxis = m_gasMaxCells;
    m_sceneManager = sceneManager;
    m_library = library;
    m_sceneManager->addListener( &m_listener );
    m_listening = true;

    // before the first light and not with it: a scene that is prepared for lights makes its shaders again
    if ( HasLights( *library ) )
        CEffectLine::PrepareLights( *m_sceneManager );
    m_initialized = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::DeleteLayers( SEffectInstance& instance, bool stopFirst )
{GUCEF_TRACE;

    for ( size_t i=0; i<instance.layers.size(); ++i )
    {
        SEffectLayerRuntime& runtime = instance.layers[ i ];
        if ( GUCEF_NULL == runtime.instance )
            continue;
        if ( stopFirst && runtime.started && !runtime.ended )
            runtime.instance->Stop( m_services );
        GUCEF_DELETE runtime.instance;
        runtime.instance = GUCEF_NULL;
    }
    instance.layers.clear();
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::ReleaseInstanceSlot( SEffectInstance& instance )
{GUCEF_TRACE;

    const UInt32 index = ( instance.handle & 0xFFFF ) - 1;
    instance.inUse = false;
    instance.generation = NextGeneration( instance.generation );
    instance.handle = 0;
    instance.definition = SFX::TEffectDefinitionPtr();
    instance.hops.clear();
    instance.beamPoints.clear();
    instance.socketOverride = CORE::CString::Empty;
    m_freeInstances.push_back( index );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::Shutdown( void )
{GUCEF_TRACE;

    if ( !m_initialized )
        return;
    m_initialized = false;

    // the effects drop their pooled objects, tints and icons
    while ( !m_active.empty() )
        EndInstance( *m_active.front(), EFFECTENDREASON_SHUTDOWN );

    // the targets get their materials back
    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        if ( m_targets[ i ]->inUse )
        {
            m_tints.ReleaseTarget( *m_targets[ i ] );
            m_targets[ i ]->inUse = false;
            m_targets[ i ]->generation = NextGeneration( m_targets[ i ]->generation );
            m_targets[ i ]->description = CEffectTarget();
        }
    }
    m_freeTargets.clear();
    for ( size_t i=0; i<m_targets.size(); ++i )
        m_freeTargets.push_back( (UInt32) i );

    // every reference to a pooled object is dropped: the free lists destroy the objects with the scene alive
    m_pools.Clear();
    m_tints.Shutdown();
    m_icons.Shutdown();
    m_services = SEffectLayerServices();
    if ( !m_scene.IsNULL() )
        m_scene->Shutdown();
    m_scene = TEffectSceneContextPtr();
    m_pools.SetContext( m_scene );
    if ( m_listening && GUCEF_NULL != m_sceneManager )
        m_sceneManager->removeListener( &m_listener );
    m_listening = false;
    m_sceneManager = GUCEF_NULL;
    m_library = GUCEF_NULL;
    m_time = 0.0f;
    m_flashPhase = 0.0;
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::Abandon( void )
{GUCEF_TRACE;

    if ( !m_initialized )
        return;
    m_initialized = false;

    // from here the pooled objects and the managers forget their Ogre objects: the scene manager is gone or cleared
    if ( !m_scene.IsNULL() )
        m_scene->Abandon();
    m_tints.Abandon();
    m_icons.Abandon();

    // the layers are deleted without Stop(): they hold nothing but references to pooled objects, which forget their Ogre objects
    while ( !m_active.empty() )
    {
        SEffectInstance& instance = *m_active.front();
        DeleteLayers( instance, false );
        SPendingEnd end;
        end.handle = instance.handle;
        end.target = instance.target;
        end.reason = EFFECTENDREASON_SHUTDOWN;
        m_pendingEnds.push_back( end );
        m_active.erase( m_active.begin() );
        ReleaseInstanceSlot( instance );
    }

    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        if ( m_targets[ i ]->inUse )
        {
            m_targets[ i ]->inUse = false;
            m_targets[ i ]->generation = NextGeneration( m_targets[ i ]->generation );
            m_targets[ i ]->description = CEffectTarget();
        }
    }
    m_freeTargets.clear();
    for ( size_t i=0; i<m_targets.size(); ++i )
        m_freeTargets.push_back( (UInt32) i );

    m_pools.Clear();
    m_services = SEffectLayerServices();
    m_scene = TEffectSceneContextPtr();
    m_pools.SetContext( m_scene );
    m_sceneManager = GUCEF_NULL;
    m_library = GUCEF_NULL;
    m_listening = false;
    m_time = 0.0f;
    m_flashPhase = 0.0;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::FlushEvents( void )
{GUCEF_TRACE;

    if ( m_pendingEnds.empty() )
        return true;

    GUCEF::vector< SPendingEnd > ended;
    ended.swap( m_pendingEnds );
    CEffectPlayer* player = m_player;
    for ( size_t i=0; i<ended.size(); ++i )
    {
        TEffectEndedEventData data;
        data.handle = ended[ i ].handle;
        data.target = ended[ i ].target;
        data.reason = ended[ i ].reason;
        // false: an observer destroyed the player, which this object belongs to
        if ( !player->NotifyObservers( CEffectPlayer::EffectEndedEvent, &data ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

SEffectTargetState*
CEffectPlayerImpl::FindTarget( TEffectTargetId target ) const
{GUCEF_TRACE;

    UInt32 index = 0;
    UInt32 generation = 0;
    if ( !SplitId( target, index, generation ) || index >= m_targets.size() )
        return GUCEF_NULL;
    SEffectTargetState* state = m_targets[ index ];
    return ( state->inUse && state->generation == generation ) ? state : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

SEffectInstance*
CEffectPlayerImpl::FindInstance( TEffectHandle handle ) const
{GUCEF_TRACE;

    UInt32 index = 0;
    UInt32 generation = 0;
    if ( !SplitId( handle, index, generation ) || index >= m_instances.size() )
        return GUCEF_NULL;
    SEffectInstance* instance = m_instances[ index ];
    return ( instance->inUse && instance->generation == generation ) ? instance : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

TEffectTargetId
CEffectPlayerImpl::RegisterTarget( const CEffectTarget& target )
{GUCEF_TRACE;

    if ( !m_initialized )
        return 0;

    UInt32 index = 0;
    if ( !m_freeTargets.empty() )
    {
        index = m_freeTargets.back();
        m_freeTargets.pop_back();
    }
    else
    {
        if ( m_targets.size() >= MaxSlots )
            return 0;
        m_targets.push_back( GUCEF_NEW SEffectTargetState() );
        index = (UInt32) m_targets.size() - 1;
    }
    SEffectTargetState* state = m_targets[ index ];
    state->description = target;
    state->inUse = true;
    return MakeId( index, state->generation );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::UpdateTarget( TEffectTargetId target, const CEffectTarget& description )
{GUCEF_TRACE;

    SEffectTargetState* state = FindTarget( target );
    if ( GUCEF_NULL == state )
        return false;

    const bool entitiesChanged = state->description.entities != description.entities;
    state->description = description;
    // the entities that left are never touched again; the ones that stay get their own materials back and are tinted again by the next Update()
    if ( entitiesChanged )
        m_tints.ReleaseTarget( *state );

    for ( size_t i=0; i<m_active.size(); ++i )
        if ( m_active[ i ]->target == target )
            ResolveSockets( *m_active[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::ReleaseTarget( TEffectTargetId target )
{GUCEF_TRACE;

    SEffectTargetState* state = FindTarget( target );
    if ( GUCEF_NULL == state )
        return false;

    // the hops of beams onto the target stay where the target was
    const Ogre::Vector3 lastPosition = state->description.GetWorldPosition();
    for ( size_t i=0; i<m_active.size(); ++i )
    {
        for ( size_t h=0; h<m_active[ i ]->hops.size(); ++h )
        {
            SEffectBeamHop& hop = m_active[ i ]->hops[ h ];
            if ( !hop.isFixed && hop.target == target )
            {
                hop.isFixed = true;
                hop.fixedPosition = lastPosition;
            }
        }
    }

    // the effects on the target end now
    size_t i = 0;
    while ( i < m_active.size() )
    {
        if ( m_active[ i ]->target == target )
            EndInstance( *m_active[ i ], EFFECTENDREASON_TARGETRELEASED );
        else
            ++i;
    }

    m_tints.ReleaseTarget( *state );
    m_icons.Apply();

    const UInt32 index = ( target & 0xFFFF ) - 1;
    state->inUse = false;
    state->generation = NextGeneration( state->generation );
    state->description = CEffectTarget();
    m_freeTargets.push_back( index );
    FlushEvents();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::IsTarget( TEffectTargetId target ) const
{GUCEF_TRACE;

    return GUCEF_NULL != FindTarget( target );
}

/*-------------------------------------------------------------------------*/

SEffectInstance*
CEffectPlayerImpl::AcquireInstanceSlot( void )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !m_freeInstances.empty() )
    {
        index = m_freeInstances.back();
        m_freeInstances.pop_back();
    }
    else
    {
        if ( m_instances.size() >= MaxSlots )
            return GUCEF_NULL;
        m_instances.push_back( GUCEF_NEW SEffectInstance() );
        index = (UInt32) m_instances.size() - 1;
    }
    SEffectInstance* instance = m_instances[ index ];
    instance->handle = MakeId( index, instance->generation );
    return instance;
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::BindGasSources( SEffectInstance& instance, const SFX::CEffectDefinition& definition )
{GUCEF_TRACE;

    for ( size_t g=0; g<instance.layers.size() && g<definition.m_layers.size(); ++g )
    {
        const SFX::SEffectLayer& gasLayer = definition.m_layers[ g ];
        if ( SFX::EFFECTLAYERKIND_GAS != gasLayer.kind || GUCEF_NULL == instance.layers[ g ].instance )
            continue;

        GUCEF::vector< CIEffectLayerInstance* > sources;
        for ( size_t s=0; s<gasLayer.gas.m_sources.size(); ++s )
        {
            CIEffectLayerInstance* source = GUCEF_NULL;
            const CORE::CString& name = gasLayer.gas.m_sources[ s ].particleLayer;
            if ( !name.IsNULLOrEmpty() )
            {
                for ( size_t i=0; i<definition.m_layers.size() && i<instance.layers.size(); ++i )
                {
                    if ( SFX::EFFECTLAYERKIND_PARTICLE == definition.m_layers[ i ].kind && definition.m_layers[ i ].name == name )
                    {
                        source = instance.layers[ i ].instance;
                        if ( GUCEF_NULL != source )
                            source->SetParticleTracking( true );
                        break;
                    }
                }
            }
            sources.push_back( source );
        }
        instance.layers[ g ].instance->BindSourceLayers( sources );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::ResolveSockets( SEffectInstance& instance )
{GUCEF_TRACE;

    SEffectTargetState* target = FindTarget( instance.target );
    const SFX::CIEffectSocketSource* sockets = GUCEF_NULL != target ? target->description.sockets : GUCEF_NULL;
    const SFX::CEffectDefinition& definition = *instance.definition;
    for ( size_t i=0; i<instance.layers.size() && i<definition.m_layers.size(); ++i )
    {
        SEffectLayerRuntime& runtime = instance.layers[ i ];
        runtime.socketIndex = SFX::CIEffectSocketSource::InvalidSocket;
        const SFX::SEffectLayer& layer = definition.m_layers[ i ];
        if ( GUCEF_NULL == sockets || SFX::EFFECTATTACH_SOCKET != layer.attach )
            continue;
        const CORE::CString& name = instance.socketOverride.IsNULLOrEmpty() ? layer.socket : instance.socketOverride;
        if ( !name.IsNULLOrEmpty() )
            runtime.socketIndex = sockets->FindSocket( name );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::GetBase( const SEffectInstance& instance, Ogre::Vector3& position, Ogre::Quaternion& orientation ) const
{GUCEF_TRACE;

    const SEffectTargetState* target = FindTarget( instance.target );
    if ( GUCEF_NULL != target )
    {
        position = target->description.GetWorldPosition();
        orientation = GUCEF_NULL != target->description.baseNode ? CEffectLine::GetOrientation( *target->description.baseNode ) : Ogre::Quaternion::IDENTITY;
        return;
    }
    position = instance.worldPosition;
    orientation = instance.worldOrientation;
}

/*-------------------------------------------------------------------------*/

Float32
CEffectPlayerImpl::GroundHeightAt( const Ogre::Vector3& point ) const
{GUCEF_TRACE;

    Float32 height = 0.0f;
    if ( GUCEF_NULL != m_groundProbe && m_groundProbe->GetGroundHeight( GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::ToMath( point ), height ) )
        return height;
    return m_groundHeight;
}

/*-------------------------------------------------------------------------*/

const SEffectLayerRuntime*
CEffectPlayerImpl::FindLayer( TEffectHandle handle, const CORE::CString& layer ) const
{GUCEF_TRACE;

    const SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance || instance->definition.IsNULL() )
        return GUCEF_NULL;
    for ( size_t i=0; i<instance->layers.size() && i<instance->definition->m_layers.size(); ++i )
        if ( instance->definition->m_layers[ i ].name == layer )
            return &instance->layers[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::GetAttachPoint( TEffectTargetId target, SFX::TEffectAttach attach, const CORE::CString& socket,
                                   const Ogre::Vector3& offset, Ogre::Vector3& position ) const
{GUCEF_TRACE;

    const SEffectTargetState* state = FindTarget( target );
    if ( GUCEF_NULL == state || SFX::EFFECTATTACH_WORLD == attach )
        return false;

    const Ogre::Vector3 basePosition = state->description.GetWorldPosition();
    if ( SFX::EFFECTATTACH_GROUND == attach )
    {
        // the offset is in the world axes
        position = basePosition;
        position.y = GroundHeightAt( basePosition );
        position += offset;
        return true;
    }

    // the socket, else the base of the target; the offset is in the frame of that attach point
    Ogre::Vector3 point = basePosition;
    Ogre::Quaternion orientation = GUCEF_NULL != state->description.baseNode ? CEffectLine::GetOrientation( *state->description.baseNode ) : Ogre::Quaternion::IDENTITY;
    const SFX::CIEffectSocketSource* sockets = state->description.sockets;
    if ( GUCEF_NULL != sockets && !socket.IsNULLOrEmpty() )
    {
        const UInt32 index = sockets->FindSocket( socket );
        MATH::TFloat32Vector3D socketPosition;
        MATH::TFloat32Quaternion socketOrientation;
        if ( SFX::CIEffectSocketSource::InvalidSocket != index && sockets->GetSocketWorldTransform( index, socketPosition, socketOrientation ) )
        {
            point = GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::ToOgre( socketPosition );
            orientation = GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::ToOgre( socketOrientation );
        }
    }
    position = point + orientation * offset;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::ComputeAttach( SEffectInstance& instance, const SFX::SEffectLayer& layer, const SEffectLayerRuntime& runtime, SEffectLayerFrame& frame ) const
{GUCEF_TRACE;

    Ogre::Vector3 position = Ogre::Vector3::ZERO;
    Ogre::Quaternion orientation = Ogre::Quaternion::IDENTITY;
    bool groundKnown = false;
    Float32 ground = m_groundHeight;

    switch ( layer.attach )
    {
        case SFX::EFFECTATTACH_WORLD:
        {
            position = instance.anchorPosition;
            orientation = instance.anchorOrientation;
            break;
        }
        case SFX::EFFECTATTACH_GROUND:
        {
            GetBase( instance, position, orientation );
            ground = GroundHeightAt( position );
            groundKnown = true;
            position.y = ground;
            orientation = YawOf( orientation );
            break;
        }
        case SFX::EFFECTATTACH_SOCKET:
        default:
        {
            const SFX::CIEffectSocketSource* sockets = GUCEF_NULL != frame.target ? frame.target->description.sockets : GUCEF_NULL;
            MATH::TFloat32Vector3D socketPosition;
            MATH::TFloat32Quaternion socketOrientation;
            if ( GUCEF_NULL != sockets && SFX::CIEffectSocketSource::InvalidSocket != runtime.socketIndex &&
                 sockets->GetSocketWorldTransform( runtime.socketIndex, socketPosition, socketOrientation ) )
            {
                position = GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::ToOgre( socketPosition );
                orientation = GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::ToOgre( socketOrientation );
            }
            else
            {
                GetBase( instance, position, orientation );
            }
            break;
        }
    }

    // the orient frame; the offset and the rotations are in it
    switch ( layer.orient )
    {
        case SFX::EFFECTORIENT_WORLD:
        {
            orientation = Ogre::Quaternion::IDENTITY;
            break;
        }
        case SFX::EFFECTORIENT_FACING:
        {
            Ogre::Vector3 basePosition;
            Ogre::Quaternion baseOrientation;
            if ( SFX::EFFECTATTACH_WORLD == layer.attach )
                baseOrientation = instance.anchorOrientation;
            else
                GetBase( instance, basePosition, baseOrientation );
            orientation = YawOf( baseOrientation );
            break;
        }
        case SFX::EFFECTORIENT_AIM:
        {
            const Ogre::Vector3* aimPoint = GUCEF_NULL;
            if ( instance.hasAimPoint )
                aimPoint = &instance.aimPoint;
            else
            if ( !instance.beamPoints.empty() )
                aimPoint = &instance.beamPoints[ 0 ];
            if ( GUCEF_NULL != aimPoint )
                orientation = AimAt( position, *aimPoint, orientation );
            break;
        }
        case SFX::EFFECTORIENT_ATTACH:
        default:
            break;
    }
    orientation = orientation * instance.rotation;

    frame.position = position + orientation * Ogre::Vector3( layer.offset.x, layer.offset.y, layer.offset.z );
    frame.orientation = orientation * LayerRotation( layer );
    if ( !groundKnown && SFX::EFFECTLAYERKIND_GROUNDDECAL == layer.kind )
    {
        ground = GroundHeightAt( frame.position );
        groundKnown = true;
    }
    frame.groundHeight = ground;
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::BuildBeamPoints( SEffectInstance& instance )
{GUCEF_TRACE;

    instance.beamPoints.clear();
    for ( size_t h=0; h<instance.hops.size(); ++h )
    {
        const SEffectBeamHop& hop = instance.hops[ h ];
        if ( hop.isFixed )
        {
            instance.beamPoints.push_back( hop.fixedPosition );
            continue;
        }
        const SEffectTargetState* target = FindTarget( hop.target );
        if ( GUCEF_NULL != target )
            instance.beamPoints.push_back( target->description.GetWorldPosition() );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::BeginFade( SEffectInstance& instance, TEffectEndReason reason )
{GUCEF_TRACE;

    if ( instance.fading )
        return;
    instance.fading = true;
    instance.endReason = reason;
    instance.fade = instance.definition->m_fadeOutTime > 0.0f ? 1.0f : 0.0f;
    for ( size_t i=0; i<instance.layers.size(); ++i )
    {
        SEffectLayerRuntime& runtime = instance.layers[ i ];
        if ( GUCEF_NULL != runtime.instance && runtime.started && !runtime.ended && !runtime.fadeBegun )
        {
            runtime.instance->BeginFadeOut( m_services );
            runtime.fadeBegun = true;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::RestartLayers( SEffectInstance& instance )
{GUCEF_TRACE;

    for ( size_t i=0; i<instance.layers.size(); ++i )
    {
        SEffectLayerRuntime& runtime = instance.layers[ i ];
        if ( GUCEF_NULL == runtime.instance )
            continue;
        if ( runtime.started && !runtime.ended )
            runtime.instance->Stop( m_services );
        runtime.started = false;
        runtime.ended = false;
        runtime.fadeBegun = false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::AllLayersDone( const SEffectInstance& instance ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<instance.layers.size(); ++i )
    {
        const SEffectLayerRuntime& runtime = instance.layers[ i ];
        if ( GUCEF_NULL == runtime.instance || runtime.ended || !runtime.started )
            continue;
        if ( !runtime.instance->IsDone() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::StepInstance( SEffectInstance& instance, Float32 delta )
{GUCEF_TRACE;

    const SFX::CEffectDefinition& definition = *instance.definition;
    const bool wasFading = instance.fading;
    instance.age += delta;

    // the lifetime of the effect
    if ( wasFading )
    {
        if ( definition.m_fadeOutTime > 0.0f )
        {
            instance.fade -= delta / definition.m_fadeOutTime;
            if ( instance.fade < 0.0f )
                instance.fade = 0.0f;
        }
        else
        {
            instance.fade = 0.0f;
        }
    }
    else if ( definition.m_duration > 0.0f && instance.age >= definition.m_duration )
    {
        if ( definition.m_looping )
        {
            instance.age = fmodf( instance.age, definition.m_duration );
            RestartLayers( instance );
        }
        else
        {
            BeginFade( instance, EFFECTENDREASON_FINISHED );
        }
    }

    // where the effect is, and how far from the camera
    Ogre::Quaternion baseOrientation;
    GetBase( instance, instance.position, baseOrientation );
    if ( GUCEF_NULL != m_camera )
    {
        const Ogre::Vector3 camera = m_camera->getDerivedPosition();
        instance.distance = ( instance.position - camera ).length();
        if ( definition.m_lodDistance > 0.0f )
        {
            // 10% hysteresis: reduced above 110% of the distance, back to full below 90%
            const Float32 limit = definition.m_lodDistance * m_qualityScale;
            instance.lodReduced = instance.lodReduced ? !( instance.distance < limit * 0.9f ) : ( instance.distance > limit * 1.1f );
        }
        else
        {
            instance.lodReduced = false;
        }
        instance.culled = definition.m_cullDistance > 0.0f && instance.distance > definition.m_cullDistance * m_qualityScale;
    }
    else
    {
        instance.distance = 0.0f;
        instance.lodReduced = false;
        instance.culled = false;
    }

    BuildBeamPoints( instance );

    // the layers
    SEffectTargetState* target = FindTarget( instance.target );
    const Float32 effectLength = definition.GetLength();
    for ( size_t i=0; i<instance.layers.size() && i<definition.m_layers.size(); ++i )
    {
        SEffectLayerRuntime& runtime = instance.layers[ i ];
        if ( GUCEF_NULL == runtime.instance || runtime.ended )
            continue;
        const SFX::SEffectLayer& layer = definition.m_layers[ i ];
        const Float32 layerAge = instance.age - layer.startTime;

        SEffectLayerFrame frame;
        frame.effectAge = instance.age;
        frame.layerAge = layerAge > 0.0f ? layerAge : 0.0f;
        if ( layer.duration > 0.0f )
            frame.layerNormalizedTime = MATH::Clamp01( frame.layerAge / layer.duration );
        else if ( effectLength > 0.0f )
            frame.layerNormalizedTime = MATH::Clamp01( frame.layerAge / effectLength );
        else
            frame.layerNormalizedTime = 0.0f;
        frame.fade = instance.fade;
        frame.lodReduced = instance.lodReduced;
        frame.culled = instance.culled;
        frame.targetRadius = GUCEF_NULL != target ? target->description.boundingRadius : 1.0f;
        frame.playRadius = instance.radius;
        frame.stacks = instance.stacks;
        frame.seed = runtime.seed;
        frame.flashPhase = (Float32) m_flashPhase;
        frame.priority = instance.priority;
        frame.beamPoints = instance.beamPoints.empty() ? GUCEF_NULL : &instance.beamPoints;
        frame.target = target;
        frame.handle = instance.handle;
        ComputeAttach( instance, layer, runtime, frame );
        runtime.placed = true;
        runtime.position = frame.position;

        bool firstFrame = false;
        if ( !runtime.started )
        {
            if ( instance.fading || layerAge < 0.0f )
                continue;
            frame.deltaSeconds = 0.0f;
            if ( !runtime.instance->Start( m_services, frame ) )
            {
                runtime.ended = true;
                continue;
            }
            runtime.started = true;
            firstFrame = true;
        }

        if ( layer.duration > 0.0f && layerAge >= layer.duration && !runtime.fadeBegun )
        {
            runtime.instance->BeginFadeOut( m_services );
            runtime.fadeBegun = true;
        }

        // the first update after Start() carries the age the layer starts with
        frame.deltaSeconds = firstFrame ? frame.layerAge : delta;
        runtime.instance->Update( m_services, frame );

        if ( runtime.fadeBegun && runtime.instance->IsDone() )
        {
            runtime.instance->Stop( m_services );
            runtime.ended = true;
        }
    }

    return instance.fading && instance.fade <= 0.0f && AllLayersDone( instance );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::EndInstance( SEffectInstance& instance, TEffectEndReason reason )
{GUCEF_TRACE;

    DeleteLayers( instance, true );

    SPendingEnd end;
    end.handle = instance.handle;
    end.target = instance.target;
    end.reason = reason;
    m_pendingEnds.push_back( end );

    for ( size_t i=0; i<m_active.size(); ++i )
    {
        if ( m_active[ i ] == &instance )
        {
            m_active.erase( m_active.begin() + i );
            break;
        }
    }
    ReleaseInstanceSlot( instance );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::ApplyVisuals( void )
{GUCEF_TRACE;

    m_tints.Apply();
    m_icons.Apply();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::AdmitBudget( SEffectInstance& candidate )
{GUCEF_TRACE;

    const SFX::CEffectDefinition& definition = *candidate.definition;
    TBudgetMap::const_iterator found = m_budgets.find( definition.m_category );
    if ( found == m_budgets.end() )
        return true;
    const CEffectPlayer::SBudget budget = (*found).second;

    // an effect that is over the budget on its own is refused, unless it may not be stopped by the budget
    if ( !definition.m_neverEvict )
    {
        if ( ( 0 != budget.maxParticles && candidate.particleCost > budget.maxParticles ) ||
             ( 0 != budget.maxLights && candidate.lightCost > budget.maxLights )           )
            return false;
    }

    for ( ;; )
    {
        UInt32 instances = 1;
        UInt32 particles = candidate.particleCost;
        UInt32 lights = candidate.lightCost;
        for ( size_t i=0; i<m_active.size(); ++i )
        {
            if ( m_active[ i ]->definition->m_category == definition.m_category )
            {
                ++instances;
                particles += m_active[ i ]->particleCost;
                lights += m_active[ i ]->lightCost;
            }
        }
        const bool overInstances = 0 != budget.maxInstances && instances > budget.maxInstances;
        const bool overParticles = 0 != budget.maxParticles && particles > budget.maxParticles;
        const bool overLights = 0 != budget.maxLights && lights > budget.maxLights;
        if ( !overInstances && !overParticles && !overLights )
            return true;
        // an effect that adds nothing to what is over is not what the budget is about
        if ( !overInstances && !( overParticles && candidate.particleCost > 0 ) && !( overLights && candidate.lightCost > 0 ) )
            return true;

        // the victim: the lowest priority, then the farthest from the camera, then the oldest; the candidate is the youngest
        SEffectInstance* victim = GUCEF_NULL;
        for ( size_t i=0; i<=m_active.size(); ++i )
        {
            SEffectInstance* entry = i < m_active.size() ? m_active[ i ] : &candidate;
            if ( entry->definition->m_category != definition.m_category || entry->definition->m_neverEvict )
                continue;
            if ( !overInstances && !( overParticles && entry->particleCost > 0 ) && !( overLights && entry->lightCost > 0 ) )
                continue;
            if ( GUCEF_NULL == victim )
            {
                victim = entry;
                continue;
            }
            bool worse = false;
            if ( entry->priority != victim->priority )
                worse = entry->priority < victim->priority;
            else if ( entry->distance != victim->distance )
                worse = entry->distance > victim->distance;
            else
                worse = entry->sequence < victim->sequence;
            if ( worse )
                victim = entry;
        }

        if ( GUCEF_NULL == victim )
            return definition.m_neverEvict;           // nothing may be stopped: only a play that the budget may not stop goes on
        if ( victim == &candidate )
            return false;
        EndInstance( *victim, EFFECTENDREASON_EVICTED );
        ++m_evictions;
    }
}

/*-------------------------------------------------------------------------*/

TEffectHandle
CEffectPlayerImpl::Play( const SFX::TEffectDefinitionPtr& definition, TEffectTargetId target, bool atWorld, const Ogre::Vector3& position,
                         const Ogre::Quaternion& orientation, const CEffectPlayer::SPlayParams& params )
{GUCEF_TRACE;

    if ( !m_initialized || definition.IsNULL() )
        return 0;
    if ( !atWorld && !IsTarget( target ) )
        return 0;

    SEffectInstance* instance = AcquireInstanceSlot();
    if ( GUCEF_NULL == instance )
        return 0;

    instance->inUse = true;
    instance->definition = definition;
    instance->target = atWorld ? 0 : target;
    instance->worldPosition = position;
    instance->worldOrientation = orientation;
    instance->radius = params.radius;
    instance->stacks = params.stacks;
    instance->timeScale = params.timeScale > 0.0f ? params.timeScale : 0.0f;
    instance->seed = 0 != params.seed ? params.seed : MakeDefaultSeed( definition->m_id, instance->target );
    instance->priority = definition->m_priority + params.priorityBias;
    instance->socketOverride = ( GUCEF_NULL != params.socketOverride && '\0' != params.socketOverride[ 0 ] ) ? CORE::CString( params.socketOverride ) : CORE::CString::Empty;
    instance->rotation = params.rotation;
    instance->rotation.normalise();
    instance->hasAimPoint = params.hasAimPoint;
    instance->aimPoint = params.aimPoint;
    instance->age = 0.0f;
    instance->fade = 1.0f;
    instance->fading = false;
    instance->endReason = EFFECTENDREASON_FINISHED;
    instance->lodReduced = false;
    instance->culled = false;
    instance->distance = 0.0f;
    instance->sequence = ++m_sequence;
    instance->particleCost = 0;
    instance->lightCost = 0;
    instance->hops.clear();
    instance->beamPoints.clear();
    instance->layers.clear();
    GetBase( *instance, instance->position, instance->anchorOrientation );
    instance->anchorPosition = instance->position;

    // the layers; the ones of kinds that have no implementation are skipped
    for ( size_t i=0; i<definition->m_layers.size(); ++i )
    {
        SEffectLayerRuntime runtime;
        runtime.instance = CreateLayerInstance( definition->m_layers[ i ] );
        runtime.seed = MakeLayerSeed( instance->seed, (UInt32) i );
        if ( GUCEF_NULL == runtime.instance )
            runtime.ended = true;
        else
        {
            if ( GUCEF_NULL != params.trackedLayers )
                for ( size_t t=0; t<params.trackedLayers->size(); ++t )
                    if ( (*params.trackedLayers)[ t ] == definition->m_layers[ i ].name )
                        runtime.instance->SetParticleTracking( true );
            instance->particleCost += runtime.instance->GetParticleQuota();
            instance->lightCost += runtime.instance->GetLightCount();
        }
        instance->layers.push_back( runtime );
    }
    BindGasSources( *instance, *definition );
    ResolveSockets( *instance );

    // the camera distance of the new effect counts when the budget picks what to stop
    if ( GUCEF_NULL != m_camera )
        instance->distance = ( instance->position - m_camera->getDerivedPosition() ).length();

    if ( !AdmitBudget( *instance ) )
    {
        // refused: the effect never was, so there is no end to tell of
        DeleteLayers( *instance, false );
        ReleaseInstanceSlot( *instance );
        FlushEvents();
        return 0;
    }

    const TEffectHandle handle = instance->handle;
    m_active.push_back( instance );

    // placed and started at its age, so that it is in place at once
    // a non-looping effect started past its duration is stepped to its duration first, so that it stops emitting
    // there and fades from there, as it would have in continuous play
    const Float32 startAge = params.startAge > 0.0f ? params.startAge : 0.0f;
    const Float32 duration = definition->m_duration;
    bool ended = false;
    if ( !definition->m_looping && duration > 0.0f && startAge > duration )
    {
        ended = StepInstance( *instance, duration );
        if ( !ended )
            ended = StepInstance( *instance, startAge - duration );
    }
    else
        ended = StepInstance( *instance, startAge );
    if ( ended )
        EndInstance( *instance, instance->endReason );
    ApplyVisuals();
    FlushEvents();
    return handle;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::Stop( TEffectHandle handle, bool immediate )
{GUCEF_TRACE;

    SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance )
        return false;

    if ( immediate )
    {
        EndInstance( *instance, EFFECTENDREASON_STOPPED );
    }
    else
    {
        if ( instance->fading )
            return true;
        BeginFade( *instance, EFFECTENDREASON_STOPPED );
        if ( instance->fade <= 0.0f && AllLayersDone( *instance ) )
            EndInstance( *instance, EFFECTENDREASON_STOPPED );
    }
    ApplyVisuals();
    FlushEvents();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectPlayerImpl::StopAllOn( TEffectTargetId target, bool immediate )
{GUCEF_TRACE;

    // what is stopped is picked first: ending effects changes the list
    GUCEF::vector< TEffectHandle > handles;
    for ( size_t i=0; i<m_active.size(); ++i )
        if ( m_active[ i ]->target == target )
            handles.push_back( m_active[ i ]->handle );

    UInt32 stopped = 0;
    for ( size_t i=0; i<handles.size(); ++i )
    {
        SEffectInstance* instance = FindInstance( handles[ i ] );
        if ( GUCEF_NULL == instance )
            continue;
        ++stopped;
        if ( immediate )
        {
            EndInstance( *instance, EFFECTENDREASON_STOPPED );
        }
        else if ( !instance->fading )
        {
            BeginFade( *instance, EFFECTENDREASON_STOPPED );
            if ( instance->fade <= 0.0f && AllLayersDone( *instance ) )
                EndInstance( *instance, EFFECTENDREASON_STOPPED );
        }
    }
    ApplyVisuals();
    FlushEvents();
    return stopped;
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::StopAll( bool immediate )
{GUCEF_TRACE;

    GUCEF::vector< TEffectHandle > handles;
    for ( size_t i=0; i<m_active.size(); ++i )
        handles.push_back( m_active[ i ]->handle );

    for ( size_t i=0; i<handles.size(); ++i )
    {
        SEffectInstance* instance = FindInstance( handles[ i ] );
        if ( GUCEF_NULL == instance )
            continue;
        if ( immediate )
        {
            EndInstance( *instance, EFFECTENDREASON_STOPPED );
        }
        else if ( !instance->fading )
        {
            BeginFade( *instance, EFFECTENDREASON_STOPPED );
            if ( instance->fade <= 0.0f && AllLayersDone( *instance ) )
                EndInstance( *instance, EFFECTENDREASON_STOPPED );
        }
    }
    ApplyVisuals();
    FlushEvents();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::IsPlaying( TEffectHandle handle ) const
{GUCEF_TRACE;

    return GUCEF_NULL != FindInstance( handle );
}

/*-------------------------------------------------------------------------*/

Float32
CEffectPlayerImpl::GetAge( TEffectHandle handle ) const
{GUCEF_TRACE;

    const SEffectInstance* instance = FindInstance( handle );
    return GUCEF_NULL != instance ? instance->age : -1.0f;
}

/*-------------------------------------------------------------------------*/

SFX::TEffectDefinitionPtr
CEffectPlayerImpl::GetDefinition( TEffectHandle handle ) const
{GUCEF_TRACE;

    const SEffectInstance* instance = FindInstance( handle );
    return GUCEF_NULL != instance ? instance->definition : SFX::TEffectDefinitionPtr();
}

/*-------------------------------------------------------------------------*/

TEffectTargetId
CEffectPlayerImpl::GetTarget( TEffectHandle handle ) const
{GUCEF_TRACE;

    const SEffectInstance* instance = FindInstance( handle );
    return GUCEF_NULL != instance ? instance->target : 0;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::SetTarget( TEffectHandle handle, TEffectTargetId target )
{GUCEF_TRACE;

    SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance || !IsTarget( target ) )
        return false;
    instance->target = target;
    ResolveSockets( *instance );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::SetWorldTransform( TEffectHandle handle, const Ogre::Vector3& position, const Ogre::Quaternion& orientation )
{GUCEF_TRACE;

    SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance )
        return false;
    instance->worldPosition = position;
    instance->worldOrientation = orientation;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::SetBeamTargets( TEffectHandle handle, const TEffectTargetId* targets, UInt32 count )
{GUCEF_TRACE;

    SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance || ( count > 0 && GUCEF_NULL == targets ) )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        if ( !IsTarget( targets[ i ] ) )
            return false;
    instance->hops.clear();
    for ( UInt32 i=0; i<count; ++i )
    {
        SEffectBeamHop hop;
        hop.target = targets[ i ];
        instance->hops.push_back( hop );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::SetBeamEnd( TEffectHandle handle, const Ogre::Vector3& position )
{GUCEF_TRACE;

    SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance )
        return false;
    instance->hops.clear();
    SEffectBeamHop hop;
    hop.isFixed = true;
    hop.fixedPosition = position;
    instance->hops.push_back( hop );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::SetStacks( TEffectHandle handle, UInt32 stacks )
{GUCEF_TRACE;

    SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance )
        return false;
    instance->stacks = stacks;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::SetRadius( TEffectHandle handle, Float32 radius )
{GUCEF_TRACE;

    SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance )
        return false;
    instance->radius = radius;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::SetRotation( TEffectHandle handle, const Ogre::Quaternion& rotation )
{GUCEF_TRACE;

    SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance )
        return false;
    instance->rotation = rotation;
    instance->rotation.normalise();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::SetAimPoint( TEffectHandle handle, const Ogre::Vector3& position )
{GUCEF_TRACE;

    SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance )
        return false;
    instance->hasAimPoint = true;
    instance->aimPoint = position;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::ClearAimPoint( TEffectHandle handle )
{GUCEF_TRACE;

    SEffectInstance* instance = FindInstance( handle );
    if ( GUCEF_NULL == instance )
        return false;
    instance->hasAimPoint = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayerImpl::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( !m_initialized )
        return;
    if ( !( deltaSeconds > 0.0f ) )
        deltaSeconds = 0.0f;

    m_time += deltaSeconds;
    m_flashPhase += (Float64) deltaSeconds;

    // the effects that are over after this step end afterwards, so that ending does not change the list that is walked
    GUCEF::vector< TEffectHandle > finished;
    for ( size_t i=0; i<m_active.size(); ++i )
    {
        SEffectInstance& instance = *m_active[ i ];
        if ( StepInstance( instance, deltaSeconds * instance.timeScale ) )
            finished.push_back( instance.handle );
    }

    ApplyVisuals();

    if ( !finished.empty() )
    {
        for ( size_t i=0; i<finished.size(); ++i )
        {
            SEffectInstance* instance = FindInstance( finished[ i ] );
            if ( GUCEF_NULL != instance )
                EndInstance( *instance, instance->endReason );
        }
        ApplyVisuals();
    }
    FlushEvents();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::PreloadMeshes( const CORE::CString& effectId, GUCEF::vector< CORE::CString >* missing )
{GUCEF_TRACE;

    if ( !m_initialized || GUCEF_NULL == m_library )
        return false;
    SFX::TEffectDefinitionPtr definition = m_library->Find( effectId );
    if ( definition.IsNULL() )
        return false;

    bool allLoaded = true;
    for ( size_t i=0; i<definition->m_layers.size(); ++i )
    {
        const SFX::SEffectLayer& layer = definition->m_layers[ i ];
        if ( SFX::EFFECTLAYERKIND_PARTICLE != layer.kind )
            continue;
        for ( size_t m=0; m<layer.meshes.size(); ++m )
        {
            // the group is the one that holds the file: the renderer of the particle system looks the mesh up by name in any group
            CORE::CString problem;
            try
            {
                if ( !CEffectLine::LoadMesh( layer.meshes[ m ] ) )
                    problem = "the mesh manager returned no mesh";
            }
            catch ( const Ogre::Exception& e )
            {
                problem = e.getDescription();
            }
            if ( !problem.IsNULLOrEmpty() )
            {
                allLoaded = false;
                if ( GUCEF_NULL != missing )
                    missing->push_back( layer.meshes[ m ] );
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CEffectPlayer: The mesh " << layer.meshes[ m ] << " of the particle layer " << layer.name
                    << " of the effect " << effectId << " cannot be loaded: " << problem );
            }
        }
    }
    return allLoaded;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayerImpl::Prewarm( const CORE::CString& effectId, UInt32 instances )
{GUCEF_TRACE;

    if ( !m_initialized )
        return false;
    SFX::TEffectDefinitionPtr definition = m_library->Find( effectId );
    if ( definition.IsNULL() )
        return false;

    // the meshes of the mesh particle renderers load before the first particle is drawn
    const bool meshesLoaded = PreloadMeshes( effectId, GUCEF_NULL );

    // what the layers acquire, per pooled kind and resource
    typedef std::pair< Int32, CORE::CString > TKey;
    GUCEF::map< TKey, UInt32 > wanted;
    for ( size_t i=0; i<definition->m_layers.size(); ++i )
    {
        const SFX::SEffectLayer& layer = definition->m_layers[ i ];
        switch ( layer.kind )
        {
            case SFX::EFFECTLAYERKIND_PARTICLE:      wanted[ TKey( (Int32) EFFECTPOOLEDKIND_PARTICLESYSTEM, layer.particleTemplate ) ] += instances; break;
            case SFX::EFFECTLAYERKIND_BEAM:          wanted[ TKey( (Int32) EFFECTPOOLEDKIND_BILLBOARDCHAIN, layer.material ) ] += instances; break;
            case SFX::EFFECTLAYERKIND_TRAIL:         wanted[ TKey( (Int32) EFFECTPOOLEDKIND_RIBBONTRAIL, layer.material ) ] += instances; break;
            case SFX::EFFECTLAYERKIND_GROUNDDECAL:
            {
                wanted[ TKey( (Int32) EFFECTPOOLEDKIND_BILLBOARDSET, layer.material ) ] += instances;
                if ( !layer.fillMaterial.IsNULLOrEmpty() )
                    wanted[ TKey( (Int32) EFFECTPOOLEDKIND_BILLBOARDSET, layer.fillMaterial ) ] += instances;
                break;
            }
            case SFX::EFFECTLAYERKIND_MESHSHELL:     wanted[ TKey( (Int32) EFFECTPOOLEDKIND_ENTITY, layer.mesh ) ] += instances; break;
            case SFX::EFFECTLAYERKIND_LIGHT:         wanted[ TKey( (Int32) EFFECTPOOLEDKIND_LIGHT, CORE::CString::Empty ) ] += instances; break;
            case SFX::EFFECTLAYERKIND_GAS:           break;      // the volume and its textures are made by the layer, they are not pooled
            default:                            break;
        }
    }

    bool allMade = true;
    GUCEF::map< TKey, UInt32 >::const_iterator i = wanted.begin();
    while ( i != wanted.end() )
    {
        allMade = m_pools.Prewarm( (TEffectPooledKind) (*i).first.first, (*i).first.second, (*i).second ) && allMade;
        ++i;
    }
    return allMade && meshesLoaded;
}

/*-------------------------------------------------------------------------*/

const CEffectPlayer::SStats&
CEffectPlayerImpl::GetStats( void )
{GUCEF_TRACE;

    m_stats.playing = (UInt32) m_active.size();
    m_stats.fading = 0;
    m_stats.culled = 0;
    m_stats.lodReduced = 0;
    for ( size_t i=0; i<m_active.size(); ++i )
    {
        if ( m_active[ i ]->fading )
            ++m_stats.fading;
        if ( m_active[ i ]->culled )
            ++m_stats.culled;
        if ( m_active[ i ]->lodReduced )
            ++m_stats.lodReduced;
    }
    UInt32 targets = 0;
    for ( size_t i=0; i<m_targets.size(); ++i )
        if ( m_targets[ i ]->inUse )
            ++targets;
    m_stats.targets = targets;
    if ( !m_scene.IsNULL() )
        m_stats.ogreObjectsCreated = m_scene->GetObjectsCreated();
    m_stats.ogreObjectsPooled = m_pools.GetPooledCount();
    m_stats.evictions = m_evictions;
    m_stats.tintMaterials = m_tints.GetCloneCount();
    UInt32 lights = 0;
    UInt32 particles = 0;
    for ( size_t i=0; i<m_active.size(); ++i )
        for ( size_t l=0; l<m_active[ i ]->layers.size(); ++l )
            if ( GUCEF_NULL != m_active[ i ]->layers[ l ].instance )
            {
                lights += m_active[ i ]->layers[ l ].instance->GetLightCount();
                particles += m_active[ i ]->layers[ l ].instance->GetParticleCount();
            }
    m_stats.lights = lights;
    m_stats.particles = particles;
    return m_stats;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CEffectPlayer                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CEffectPlayer::RegisterEvents( void )
{GUCEF_TRACE;

    EffectEndedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CEffectPlayer::CEffectPlayer( void )
    : CORE::CNotifier()
    , m_impl( GUCEF_NULL )
{GUCEF_TRACE;

    RegisterEvents();
    m_impl = GUCEF_NEW CEffectPlayerImpl( this );
}

/*-------------------------------------------------------------------------*/

CEffectPlayer::~CEffectPlayer()
{GUCEF_TRACE;

    m_impl->Shutdown();
    m_impl->FlushEvents();
    GUCEF_DELETE m_impl;
    m_impl = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::Initialize( Ogre::SceneManager* sceneManager, const SFX::CEffectLibrary* library, Ogre::SceneNode* worldParent )
{GUCEF_TRACE;

    return m_impl->Initialize( sceneManager, library, worldParent );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::Shutdown( void )
{GUCEF_TRACE;

    m_impl->Shutdown();
    m_impl->FlushEvents();
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::Abandon( void )
{GUCEF_TRACE;

    m_impl->Abandon();
    m_impl->FlushEvents();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::IsInitialized( void ) const
{GUCEF_TRACE;

    return m_impl->IsInitialized();
}

/*-------------------------------------------------------------------------*/

TEffectTargetId
CEffectPlayer::RegisterTarget( const CEffectTarget& target )
{GUCEF_TRACE;

    return m_impl->RegisterTarget( target );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::UpdateTarget( TEffectTargetId target, const CEffectTarget& description )
{GUCEF_TRACE;

    return m_impl->UpdateTarget( target, description );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::ReleaseTarget( TEffectTargetId target )
{GUCEF_TRACE;

    return m_impl->ReleaseTarget( target );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::IsTarget( TEffectTargetId target ) const
{GUCEF_TRACE;

    return m_impl->IsTarget( target );
}

/*-------------------------------------------------------------------------*/

TEffectHandle
CEffectPlayer::Play( const CORE::CString& effectId, TEffectTargetId target, const SPlayParams& params )
{GUCEF_TRACE;

    return Play( m_impl->Find( effectId ), target, params );
}

/*-------------------------------------------------------------------------*/

TEffectHandle
CEffectPlayer::PlayAt( const CORE::CString& effectId, const Ogre::Vector3& position, const Ogre::Quaternion& orientation, const SPlayParams& params )
{GUCEF_TRACE;

    return PlayAt( m_impl->Find( effectId ), position, orientation, params );
}

/*-------------------------------------------------------------------------*/

TEffectHandle
CEffectPlayer::Play( const SFX::TEffectDefinitionPtr& definition, TEffectTargetId target, const SPlayParams& params )
{GUCEF_TRACE;

    return m_impl->Play( definition, target, false, Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params );
}

/*-------------------------------------------------------------------------*/

TEffectHandle
CEffectPlayer::PlayAt( const SFX::TEffectDefinitionPtr& definition, const Ogre::Vector3& position, const Ogre::Quaternion& orientation, const SPlayParams& params )
{GUCEF_TRACE;

    return m_impl->Play( definition, 0, true, position, orientation, params );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::Stop( TEffectHandle handle, bool immediate )
{GUCEF_TRACE;

    return m_impl->Stop( handle, immediate );
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectPlayer::StopAllOn( TEffectTargetId target, bool immediate )
{GUCEF_TRACE;

    return m_impl->StopAllOn( target, immediate );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::StopAll( bool immediate )
{GUCEF_TRACE;

    m_impl->StopAll( immediate );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::IsPlaying( TEffectHandle handle ) const
{GUCEF_TRACE;

    return m_impl->IsPlaying( handle );
}

/*-------------------------------------------------------------------------*/

Float32
CEffectPlayer::GetAge( TEffectHandle handle ) const
{GUCEF_TRACE;

    return m_impl->GetAge( handle );
}

/*-------------------------------------------------------------------------*/

SFX::TEffectDefinitionPtr
CEffectPlayer::GetDefinition( TEffectHandle handle ) const
{GUCEF_TRACE;

    return m_impl->GetDefinition( handle );
}

/*-------------------------------------------------------------------------*/

TEffectTargetId
CEffectPlayer::GetTarget( TEffectHandle handle ) const
{GUCEF_TRACE;

    return m_impl->GetTarget( handle );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::SetTarget( TEffectHandle handle, TEffectTargetId target )
{GUCEF_TRACE;

    return m_impl->SetTarget( handle, target );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::SetWorldTransform( TEffectHandle handle, const Ogre::Vector3& position, const Ogre::Quaternion& orientation )
{GUCEF_TRACE;

    return m_impl->SetWorldTransform( handle, position, orientation );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::SetBeamTargets( TEffectHandle handle, const TEffectTargetId* targets, UInt32 count )
{GUCEF_TRACE;

    return m_impl->SetBeamTargets( handle, targets, count );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::SetBeamEnd( TEffectHandle handle, const Ogre::Vector3& position )
{GUCEF_TRACE;

    return m_impl->SetBeamEnd( handle, position );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::SetStacks( TEffectHandle handle, UInt32 stacks )
{GUCEF_TRACE;

    return m_impl->SetStacks( handle, stacks );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::SetRadius( TEffectHandle handle, Float32 radius )
{GUCEF_TRACE;

    return m_impl->SetRadius( handle, radius );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::GetAttachPoint( TEffectTargetId target, SFX::TEffectAttach attach, const CORE::CString& socket,
                               const Ogre::Vector3& offset, Ogre::Vector3& position ) const
{GUCEF_TRACE;

    return m_impl->GetAttachPoint( target, attach, socket, offset, position );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::TakeParticleBirths( TEffectHandle handle, const CORE::CString& layer, TParticleVector& births )
{GUCEF_TRACE;

    births.clear();
    const SEffectLayerRuntime* runtime = m_impl->FindLayer( handle, layer );
    return GUCEF_NULL != runtime && GUCEF_NULL != runtime->instance && runtime->instance->TakeParticleBirths( births );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::GetGasInfo( TEffectHandle handle, const CORE::CString& layer, SGasInfo& info ) const
{GUCEF_TRACE;

    const SEffectLayerRuntime* runtime = m_impl->FindLayer( handle, layer );
    return GUCEF_NULL != runtime && GUCEF_NULL != runtime->instance && runtime->started && runtime->instance->GetGasInfo( info );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::SetGasMaxCellsPerAxis( UInt32 cells )
{GUCEF_TRACE;

    m_impl->SetGasMaxCellsPerAxis( cells );
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectPlayer::GetGasMaxCellsPerAxis( void ) const
{GUCEF_TRACE;

    return m_impl->GetGasMaxCellsPerAxis();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::GetLiveParticles( TEffectHandle handle, const CORE::CString& layer, TParticleVector& particles ) const
{GUCEF_TRACE;

    particles.clear();
    const SEffectLayerRuntime* runtime = m_impl->FindLayer( handle, layer );
    return GUCEF_NULL != runtime && GUCEF_NULL != runtime->instance && runtime->instance->GetLiveParticles( particles );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::GetLayerPosition( TEffectHandle handle, const CORE::CString& layer, Ogre::Vector3& position ) const
{GUCEF_TRACE;

    const SEffectLayerRuntime* runtime = m_impl->FindLayer( handle, layer );
    if ( GUCEF_NULL == runtime || !runtime->placed )
        return false;
    position = runtime->position;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::SetRotation( TEffectHandle handle, const Ogre::Quaternion& rotation )
{GUCEF_TRACE;

    return m_impl->SetRotation( handle, rotation );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::SetAimPoint( TEffectHandle handle, const Ogre::Vector3& position )
{GUCEF_TRACE;

    return m_impl->SetAimPoint( handle, position );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::ClearAimPoint( TEffectHandle handle )
{GUCEF_TRACE;

    return m_impl->ClearAimPoint( handle );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    m_impl->Update( deltaSeconds );
}

/*-------------------------------------------------------------------------*/

Float32
CEffectPlayer::GetTime( void ) const
{GUCEF_TRACE;

    return m_impl->GetTime();
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::SetCamera( const Ogre::Camera* camera )
{GUCEF_TRACE;

    m_impl->SetCamera( camera );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::SetQualityScale( Float32 scale )
{GUCEF_TRACE;

    m_impl->SetQualityScale( scale );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::SetGroundHeight( Float32 height )
{GUCEF_TRACE;

    m_impl->SetGroundHeight( height );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::SetGroundProbe( const SFX::CIEffectGroundProbe* probe )
{GUCEF_TRACE;

    m_impl->SetGroundProbe( probe );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::SetBudget( const CORE::CString& category, const SBudget& budget )
{GUCEF_TRACE;

    m_impl->SetBudget( category, budget );
}

/*-------------------------------------------------------------------------*/

void
CEffectPlayer::ClearBudgets( void )
{GUCEF_TRACE;

    m_impl->ClearBudgets();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::Prewarm( const CORE::CString& effectId, UInt32 instances )
{GUCEF_TRACE;

    return m_impl->Prewarm( effectId, instances );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPlayer::PreloadMeshes( const CORE::CString& effectId, CORE::CString::StringVector* missing )
{GUCEF_TRACE;

    return m_impl->PreloadMeshes( effectId, missing );
}

/*-------------------------------------------------------------------------*/

const SFX::CEffectLibrary*
CEffectPlayer::GetLibrary( void ) const
{GUCEF_TRACE;

    return m_impl->GetLibrary();
}

/*-------------------------------------------------------------------------*/

const CEffectPlayer::SStats&
CEffectPlayer::GetStats( void ) const
{GUCEF_TRACE;

    return m_impl->GetStats();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CEffectPlayer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PLUGINGLUE::" GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME "::CEffectPlayer";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
