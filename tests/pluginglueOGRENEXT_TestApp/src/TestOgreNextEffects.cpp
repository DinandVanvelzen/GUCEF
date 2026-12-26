/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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
#include <string.h>

#include "OgreRoot.h"
#include "OgreSceneNode.h"
#include "OgreItem.h"
#include "OgreSubItem.h"
#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreSubMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreParticle.h"
#include "OgreParticleEmitter.h"
#include "OgreParticleSystem.h"
#include "OgreParticleSystemManager.h"
#include "OgreHlmsManager.h"
#include "OgreHlms.h"
#include "OgreHlmsPbsDatablock.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#include "pluginglueOGRENEXT_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_SFX_CIEFFECTSOCKETSOURCE_H
#include "gucefSFX_CIEffectSocketSource.h"
#define GUCEF_SFX_CIEFFECTSOCKETSOURCE_H
#endif /* GUCEF_SFX_CIEFFECTSOCKETSOURCE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#include "pluginglueOGRECOMMON_SfxConversion.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_SFXCONVERSION_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextEffects.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const EffectTestDatablock = "pluginglueOGRENEXT_TestApp/EffectGlow";
const char* const EffectTestBodyDatablock = "pluginglueOGRENEXT_TestApp/EffectBody";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef SFX::CEffectDefinition                    TDefinition;
typedef SFX::SEffectLayer                         TLayer;
typedef SFX::CEffectLibrary                       TLibrary;
typedef PLUGINGLUE::OGRENEXT::CEffectPlayer       TPlayer;
typedef PLUGINGLUE::OGRENEXT::CEffectTarget       TTarget;

const CORE::CString EffectPluginGroup = "ogrenexteffects";
const char* const FountainTemplate = "pluginglueOGRENEXT_TestApp/EffectFountain";
const Float32 Step = 1.0f / 60.0f;

}

/*-------------------------------------------------------------------------*/

bool
SetUpEffectSystems( const char* renderSystemPlugin, const char* renderer, bool gucefPbs )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", EffectPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, renderSystemPlugin, "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefVFS", "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_ParticleFX", "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefTerrain", "OgreNextPlugin", false );
    if ( !CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& setup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector available;
    setup.GetAvailableRenderers( available );
    bool found = false;
    for ( size_t i=0; i<available.size(); ++i )
        found = found || available[ i ].Equals( renderer, false );
    if ( !found )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup::SRenderSystemOption offscreen;
    offscreen.renderer = "OpenGL 3+ Rendering Subsystem";
    offscreen.name = "Interface";
    offscreen.value = "Headless EGL / PBuffer";
    setup.AddRenderSystemOption( offscreen );
    setup.SetGucefPbs( gucefPbs );
    Ogre::NameValuePairList windowParameters;
    if ( 0 == strcmp( "Vulkan", renderer ) )
        windowParameters[ "windowType" ] = "null";
    if ( !setup.InitialiseRoot( renderer ) || GUCEF_NULL == Ogre::Root::getSingleton().createRenderWindow( "EffectsWindow", 64, 64, false, &windowParameters ) || !setup.RegisterHlms() )
        return false;

    Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();
    Ogre::HlmsBlendblock blendblock;
    blendblock.setBlendType( Ogre::SBT_TRANSPARENT_ALPHA );
    hlmsManager->getHlms( Ogre::HLMS_UNLIT )->createDatablock( EffectTestDatablock, EffectTestDatablock, Ogre::HlmsMacroblock(), blendblock, Ogre::HlmsParamVec() );
    Ogre::HlmsPbsDatablock* body = static_cast< Ogre::HlmsPbsDatablock* >( hlmsManager->getHlms( Ogre::HLMS_PBS )->createDatablock( EffectTestBodyDatablock, EffectTestBodyDatablock,
                Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
    body->setDiffuse( Ogre::Vector3( 0.2f, 0.4f, 0.8f ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
TearDownEffectSystems( void )
{GUCEF_TRACE;

    // a template has emitters of the plugin
    if ( GUCEF_NULL != Ogre::ParticleSystemManager::getSingletonPtr() )
        Ogre::ParticleSystemManager::getSingleton().removeAllTemplates( true );
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( EffectPluginGroup );
    pluginControl.ClearMetaDataFromGroup( EffectPluginGroup );
    PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

CEffectTestRig::CEffectTestRig( void )
    : sm( GUCEF_NULL )
    , library()
    , player()
{GUCEF_TRACE;

    static UInt32 counter = 0;
    sm = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1, ( "effects_" + CORE::UInt32ToString( ++counter ) ).STL_String() );
}

/*-------------------------------------------------------------------------*/

CEffectTestRig::~CEffectTestRig()
{GUCEF_TRACE;

    player.Shutdown();
    Ogre::Root::getSingleton().destroySceneManager( sm );
}

/*-------------------------------------------------------------------------*/

UInt32
CountObjects( Ogre::SceneManager* sm, const char* type, bool onlyShown )
{GUCEF_TRACE;

    UInt32 count = 0;
    Ogre::SceneManager::MovableObjectIterator objects = sm->getMovableObjectIterator( type );
    while ( objects.hasMoreElements() )
        if ( objects.getNext()->getVisible() || !onlyShown )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
FindShown( Ogre::SceneManager* sm, const char* type )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator objects = sm->getMovableObjectIterator( type );
    while ( objects.hasMoreElements() )
    {
        Ogre::MovableObject* object = objects.getNext();
        if ( object->getVisible() )
            return object;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
MakeEffectTestItem( Ogre::SceneManager* sm, const char* meshName, Ogre::SceneNode*& node )
{GUCEF_TRACE;

    const Ogre::String& group = Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME;
    if ( !Ogre::MeshManager::getSingleton().getByName( meshName ) )
    {
        const Ogre::String oldName = Ogre::String( meshName ) + "_v1";
        Ogre::v1::MeshPtr old = Ogre::v1::MeshManager::getSingleton().createPlane( oldName, group, Ogre::Plane( Ogre::Vector3::UNIT_Z, 0.0f ), 1.0f, 1.0f );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createByImportingV1( meshName, group, old.get(), true, true, true );
        mesh->load();
        mesh->getSubMesh( 0 )->setMaterialName( EffectTestBodyDatablock );
        old->unload();
        Ogre::v1::MeshManager::getSingleton().remove( oldName );
    }
    Ogre::Item* item = sm->createItem( meshName, group );
    node = sm->getRootSceneNode()->createChildSceneNode();
    node->attachObject( item );
    return item;
}

/*-------------------------------------------------------------------------*/

Ogre::String
GetDatablockName( Ogre::Item* item, UInt32 subItem )
{GUCEF_TRACE;

    const Ogre::String* name = item->getSubItem( subItem )->getDatablock()->getNameStr();
    return GUCEF_NULL != name ? *name : Ogre::String();
}

/*-------------------------------------------------------------------------*/

namespace {

bool
MakeFountainTemplate( void )
{GUCEF_TRACE;

    Ogre::ParticleSystemManager& psm = Ogre::ParticleSystemManager::getSingleton();
    if ( psm.getTemplate( FountainTemplate ) != GUCEF_NULL )
        return true;
    try
    {
        Ogre::ParticleSystem* tmpl = psm.createTemplate( FountainTemplate, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        tmpl->setMaterialName( EffectTestDatablock, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        tmpl->setParticleQuota( 200 );
        tmpl->setDefaultDimensions( 0.3f, 0.3f );
        tmpl->setRenderer( "billboard" );
        Ogre::ParticleEmitter* emitter = tmpl->addEmitter( "Point" );
        emitter->setParameter( "direction", "0 1 0" );
        emitter->setParameter( "angle", "30" );
        emitter->setParameter( "emission_rate", "60" );
        emitter->setParameter( "velocity_min", "1" );
        emitter->setParameter( "velocity_max", "2" );
        emitter->setParameter( "time_to_live_min", "1" );
        emitter->setParameter( "time_to_live_max", "2" );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Effect tests: no particle template: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

TDefinition
MakeParticleEffect( const char* id )
{GUCEF_TRACE;

    TDefinition def;
    def.m_id = id;
    def.m_duration = 2.0f;
    def.m_fadeOutTime = 0.25f;
    def.m_category = "area";
    TLayer layer;
    layer.name = "sparks";
    layer.kind = SFX::EFFECTLAYERKIND_PARTICLE;
    layer.attach = SFX::EFFECTATTACH_WORLD;
    layer.particleTemplate = FountainTemplate;
    layer.worldSpace = false;
    def.m_layers.push_back( layer );
    return def;
}

/*-------------------------------------------------------------------------*/

TDefinition
MakeTintEffect( const char* id, Int32 priority, const MATH::TFloat32LinearColour& colour )
{GUCEF_TRACE;

    TDefinition def;
    def.m_id = id;
    def.m_duration = 0.0f;
    def.m_fadeOutTime = 0.0f;
    TLayer layer;
    layer.name = "tint";
    layer.kind = SFX::EFFECTLAYERKIND_TINT;
    layer.attach = SFX::EFFECTATTACH_SOCKET;
    layer.colour = colour;
    layer.tintStrength = 0.5f;
    layer.tintPriority = priority;
    def.m_layers.push_back( layer );
    return def;
}

/*-------------------------------------------------------------------------*/

/** Collects the end events of a player */
class CEndCollector : public CORE::CObservingNotifier
{
    public:

    GUCEF::vector< PLUGINGLUE::OGRENEXT::SEffectEndedInfo > ended;

    CEndCollector( TPlayer& player )
    {
        SubscribeTo( &player, TPlayer::EffectEndedEvent );
    }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( TPlayer::EffectEndedEvent == eventid && GUCEF_NULL != eventdata )
            ended.push_back( *static_cast< PLUGINGLUE::OGRENEXT::TEffectEndedEventData* >( eventdata ) );
    }

    UInt32 CountReason( PLUGINGLUE::OGRENEXT::TEffectEndReason reason ) const
    {
        UInt32 n = 0;
        for ( size_t i=0; i<ended.size(); ++i )
            if ( ended[ i ].reason == reason )
                ++n;
        return n;
    }
};

/*-------------------------------------------------------------------------*/

/** The particles of the visible particle systems of a scene: their count and a position checksum */
void
Observe( Ogre::SceneManager* sm, UInt32& count, double& checksum )
{GUCEF_TRACE;

    count = 0;
    checksum = 0.0;
    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( "ParticleSystem" );
    while ( it.hasMoreElements() )
    {
        Ogre::ParticleSystem* ps = static_cast< Ogre::ParticleSystem* >( it.getNext() );
        if ( !ps->getVisible() )
            continue;
        for ( size_t i=0; i<ps->getNumParticles(); ++i )
        {
            const Ogre::Particle* p = ps->getParticle( i );
            ++count;
            checksum += p->mPosition.x * 1.0 + p->mPosition.y * 3.0 + p->mPosition.z * 7.0 + p->mTimeToLive * 0.5;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
Near( double a, double b )
{
    return fabs( a - b ) <= 1e-3 * ( 1.0 + fabs( a ) );
}

/*-------------------------------------------------------------------------*/

void
TestPlayerLifecycle( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect player: play, age, stop with a fade, finish, stale handles, events and pooling" )
        try
        {
            ASSERT_TRUE( MakeFountainTemplate() );
            CEffectTestRig rig;
            ASSERT_TRUE( rig.library.Add( MakeParticleEffect( "fx/fountain" ) ) );
            ASSERT_FALSE( rig.player.IsInitialized() );
            ASSERT_FALSE( rig.player.Initialize( GUCEF_NULL, &rig.library ) );
            ASSERT_TRUE( rig.player.Initialize( rig.sm, &rig.library ) );
            ASSERT_FALSE( rig.player.Initialize( rig.sm, &rig.library ) );
            CEndCollector events( rig.player );

            ASSERT_TRUE( 0 == rig.player.PlayAt( "fx/unknown", Ogre::Vector3::ZERO ) );
            PLUGINGLUE::OGRENEXT::TEffectHandle h = rig.player.PlayAt( "fx/fountain", Ogre::Vector3( 1, 2, 3 ) );
            ASSERT_TRUE( 0 != h && rig.player.IsPlaying( h ) );
            ASSERT_TRUE( 1 == rig.player.GetStats().playing );
            ASSERT_TRUE( rig.player.GetDefinition( h ) && rig.player.GetDefinition( h )->m_id == "fx/fountain" );

            for ( UInt32 i=0; i<30; ++i )
                rig.player.Update( Step );
            ASSERT_TRUE( fabsf( rig.player.GetAge( h ) - 0.5f ) < 1e-3f );
            UInt32 count = 0; double sum = 0;
            Observe( rig.sm, count, sum );
            ASSERT_TRUE( count > 10 && count <= 200 );

            const UInt32 created = rig.player.GetStats().ogreObjectsCreated;
            ASSERT_TRUE( created > 0 );
            ASSERT_TRUE( rig.player.Stop( h, false ) );
            ASSERT_TRUE( rig.player.IsPlaying( h ) );           // fading
            ASSERT_TRUE( 1 == rig.player.GetStats().fading );
            for ( UInt32 i=0; i<240; ++i )
                rig.player.Update( Step );
            ASSERT_FALSE( rig.player.IsPlaying( h ) );
            ASSERT_FALSE( rig.player.Stop( h ) );
            ASSERT_TRUE( 0 == rig.player.GetStats().playing );
            ASSERT_TRUE( 1 == events.CountReason( PLUGINGLUE::OGRENEXT::EFFECTENDREASON_STOPPED ) );
            ASSERT_TRUE( events.ended[ 0 ].handle == h );
            ASSERT_TRUE( rig.player.GetStats().ogreObjectsPooled > 0 );

            // a played effect takes the parked objects back and its handle differs from the ended one
            PLUGINGLUE::OGRENEXT::TEffectHandle h2 = rig.player.PlayAt( "fx/fountain", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != h2 && h2 != h && !rig.player.IsPlaying( h ) && rig.player.IsPlaying( h2 ) );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );

            // it finishes on its own
            for ( UInt32 i=0; i<(UInt32) ( 5.0f / Step ); ++i )     // the particles live on after the emitters stop
                rig.player.Update( Step );
            ASSERT_FALSE( rig.player.IsPlaying( h2 ) );
            ASSERT_TRUE( 1 == events.CountReason( PLUGINGLUE::OGRENEXT::EFFECTENDREASON_FINISHED ) );
            ASSERT_TRUE( created == rig.player.GetStats().ogreObjectsCreated );

            // Shutdown ends what plays
            PLUGINGLUE::OGRENEXT::TEffectHandle h3 = rig.player.PlayAt( "fx/fountain", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != h3 );
            rig.player.Shutdown();
            ASSERT_FALSE( rig.player.IsInitialized() );
            ASSERT_TRUE( 1 == events.CountReason( PLUGINGLUE::OGRENEXT::EFFECTENDREASON_SHUTDOWN ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPlayerDeterminism( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect player: the same seed shows the same particles, and a start age equals playing from the start" )
        try
        {
            ASSERT_TRUE( MakeFountainTemplate() );
            CEffectTestRig a, b, c;
            TDefinition def = MakeParticleEffect( "fx/fountain" );
            def.m_duration = 10.0f;
            ASSERT_TRUE( a.library.Add( def ) && b.library.Add( def ) && c.library.Add( def ) );
            ASSERT_TRUE( a.player.Initialize( a.sm, &a.library ) );
            ASSERT_TRUE( b.player.Initialize( b.sm, &b.library ) );
            ASSERT_TRUE( c.player.Initialize( c.sm, &c.library ) );

            TPlayer::SPlayParams params;
            params.seed = 1234;
            ASSERT_TRUE( 0 != a.player.PlayAt( "fx/fountain", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params ) );
            ASSERT_TRUE( 0 != c.player.PlayAt( "fx/fountain", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params ) );
            TPlayer::SPlayParams seeked = params;
            seeked.startAge = 1.0f;
            PLUGINGLUE::OGRENEXT::TEffectHandle hb = b.player.PlayAt( "fx/fountain", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, seeked );
            ASSERT_TRUE( 0 != hb );
            ASSERT_TRUE( fabsf( b.player.GetAge( hb ) - 1.0f ) < 1e-3f );

            // different step sizes reach the same state: 60 of 1/60 against 12 of 5/60
            for ( UInt32 i=0; i<60; ++i )
                a.player.Update( Step );
            for ( UInt32 i=0; i<12; ++i )
                c.player.Update( 5.0f * Step );

            UInt32 ca = 0, cb = 0, cc = 0;
            double sa = 0, sb = 0, sc = 0;
            Observe( a.sm, ca, sa );
            Observe( b.sm, cb, sb );
            Observe( c.sm, cc, sc );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Effect tests: determinism: " << ca << " " << sa << " | " << cb << " " << sb << " | " << cc << " " << sc );
            ASSERT_TRUE( ca > 10 );
            ASSERT_TRUE( ca == cc && Near( sa, sc ) );
            ASSERT_TRUE( ca == cb && Near( sa, sb ) );

            // and they keep agreeing
            for ( UInt32 i=0; i<30; ++i )
            {
                a.player.Update( Step );
                b.player.Update( Step );
            }
            Observe( a.sm, ca, sa );
            Observe( b.sm, cb, sb );
            ASSERT_TRUE( ca == cb && Near( sa, sb ) );

            // another seed shows other particles
            CEffectTestRig d;
            ASSERT_TRUE( d.library.Add( def ) && d.player.Initialize( d.sm, &d.library ) );
            params.seed = 4321;
            ASSERT_TRUE( 0 != d.player.PlayAt( "fx/fountain", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params ) );
            for ( UInt32 i=0; i<90; ++i )
                d.player.Update( Step );
            UInt32 cd = 0; double sd = 0;
            Observe( d.sm, cd, sd );
            ASSERT_FALSE( cd == ca && Near( sd, sa ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPlayerBudget( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect player: the budget evicts by priority, spares neverEvict, and counts particle quotas" )
        try
        {
            ASSERT_TRUE( MakeFountainTemplate() );
            CEffectTestRig rig;
            TDefinition low = MakeParticleEffect( "fx/low" );
            low.m_priority = 1;
            TDefinition high = MakeParticleEffect( "fx/high" );
            high.m_priority = 10;
            TDefinition pinned = MakeParticleEffect( "fx/pinned" );
            pinned.m_priority = 0;
            pinned.m_neverEvict = true;
            ASSERT_TRUE( rig.library.Add( low ) && rig.library.Add( high ) && rig.library.Add( pinned ) );
            ASSERT_TRUE( rig.player.Initialize( rig.sm, &rig.library ) );
            CEndCollector events( rig.player );
            rig.player.SetBudget( "area", TPlayer::SBudget( 2, 0 ) );

            PLUGINGLUE::OGRENEXT::TEffectHandle hl = rig.player.PlayAt( "fx/low", Ogre::Vector3::ZERO );
            PLUGINGLUE::OGRENEXT::TEffectHandle hp = rig.player.PlayAt( "fx/pinned", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != hl && 0 != hp );
            PLUGINGLUE::OGRENEXT::TEffectHandle hh = rig.player.PlayAt( "fx/high", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 != hh );
            ASSERT_FALSE( rig.player.IsPlaying( hl ) );         // the lowest priority that may go
            ASSERT_TRUE( rig.player.IsPlaying( hp ) && rig.player.IsPlaying( hh ) );
            ASSERT_TRUE( 1 == rig.player.GetStats().evictions );
            ASSERT_TRUE( 1 == events.CountReason( PLUGINGLUE::OGRENEXT::EFFECTENDREASON_EVICTED ) );

            // a lower priority play does not displace what is higher
            PLUGINGLUE::OGRENEXT::TEffectHandle hl2 = rig.player.PlayAt( "fx/low", Ogre::Vector3::ZERO );
            ASSERT_TRUE( 0 == hl2 || !rig.player.IsPlaying( hl2 ) );
            ASSERT_TRUE( rig.player.IsPlaying( hp ) && rig.player.IsPlaying( hh ) );

            rig.player.ClearBudgets();
            ASSERT_TRUE( 0 != rig.player.PlayAt( "fx/low", Ogre::Vector3::ZERO ) );
            rig.player.StopAll( true );
            ASSERT_TRUE( 0 == rig.player.GetStats().playing );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPlayerTargetsAndTint( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect player: targets, tint priority, material restore and target release" )
        try
        {
            CEffectTestRig rig;
            ASSERT_TRUE( rig.library.Add( MakeTintEffect( "fx/red", 1, MATH::TFloat32LinearColour( 1, 0, 0, 1 ) ) ) );
            ASSERT_TRUE( rig.library.Add( MakeTintEffect( "fx/green", 5, MATH::TFloat32LinearColour( 0, 1, 0, 1 ) ) ) );
            ASSERT_TRUE( rig.player.Initialize( rig.sm, &rig.library ) );
            CEndCollector events( rig.player );

            Ogre::SceneNode* node = GUCEF_NULL;
            Ogre::Item* item = MakeEffectTestItem( rig.sm, "pluginglueOGRENEXT_TestApp/Body", node );
            const Ogre::String original = GetDatablockName( item, 0 );

            TTarget description( node, 1.0f );
            description.entities.push_back( item );
            PLUGINGLUE::OGRENEXT::TEffectTargetId target = rig.player.RegisterTarget( description );
            ASSERT_TRUE( 0 != target && rig.player.IsTarget( target ) && 1 == rig.player.GetStats().targets );
            ASSERT_FALSE( rig.player.IsTarget( target + 1 ) );

            PLUGINGLUE::OGRENEXT::TEffectHandle red = rig.player.Play( "fx/red", target );
            ASSERT_TRUE( 0 != red && target == rig.player.GetTarget( red ) );
            rig.player.Update( Step );
            const Ogre::String redName = GetDatablockName( item, 0 );
            ASSERT_TRUE( redName != original );
            ASSERT_TRUE( rig.player.GetStats().tintMaterials > 0 );

            PLUGINGLUE::OGRENEXT::TEffectHandle green = rig.player.Play( "fx/green", target );
            ASSERT_TRUE( 0 != green );
            rig.player.Update( Step );
            const Ogre::String greenName = GetDatablockName( item, 0 );
            ASSERT_TRUE( greenName != original && greenName != redName );      // the higher priority wins

            ASSERT_TRUE( rig.player.Stop( green, true ) );
            rig.player.Update( Step );
            ASSERT_TRUE( GetDatablockName( item, 0 ) == redName );

            // releasing the target ends its effects and gives the item its own datablock back
            ASSERT_TRUE( rig.player.ReleaseTarget( target ) );
            ASSERT_FALSE( rig.player.IsTarget( target ) );
            ASSERT_FALSE( rig.player.IsPlaying( red ) );
            ASSERT_TRUE( 1 == events.CountReason( PLUGINGLUE::OGRENEXT::EFFECTENDREASON_TARGETRELEASED ) );
            ASSERT_TRUE( GetDatablockName( item, 0 ) == original );
            ASSERT_FALSE( rig.player.ReleaseTarget( target ) );
            ASSERT_TRUE( 0 == rig.player.Play( "fx/red", target ) );

            // a destroyed item under a tint does not make the restore crash
            PLUGINGLUE::OGRENEXT::TEffectTargetId target2 = rig.player.RegisterTarget( description );
            ASSERT_TRUE( 0 != rig.player.Play( "fx/red", target2 ) );
            rig.player.Update( Step );
            ASSERT_TRUE( rig.player.UpdateTarget( target2, TTarget( node, 1.0f ) ) );
            node->detachObject( item );
            rig.sm->destroyItem( item );
            rig.player.StopAll( true );
            rig.player.Update( Step );
            ASSERT_TRUE( rig.player.ReleaseTarget( target2 ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** One socket, "hand", with a fixed world transform */
class CFixedSocket : public SFX::CIEffectSocketSource
{
    public:

    Ogre::Vector3 position;
    Ogre::Quaternion orientation;

    CFixedSocket( const Ogre::Vector3& p, const Ogre::Quaternion& q ) : position( p ), orientation( q ) {}

    virtual UInt32 FindSocket( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE { return "hand" == name ? 0 : (UInt32) InvalidSocket; }
    virtual UInt32 GetSocketCount( void ) const GUCEF_VIRTUAL_OVERRIDE { return 1; }
    virtual bool GetSocketWorldTransform( UInt32 socketIndex, MATH::TFloat32Vector3D& p, MATH::TFloat32Quaternion& q ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( 0 != socketIndex )
            return false;
        PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( position, p );
        PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::AssignToMath( orientation, q );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

bool
Near( const Ogre::Vector3& a, const Ogre::Vector3& b )
{GUCEF_TRACE;

    return a.distance( b ) < 1.0e-3f;
}

/*-------------------------------------------------------------------------*/

/** The derived transform of the node of the one placed particle system of a scene */
bool
PlacedSystem( Ogre::SceneManager* sm, Ogre::Vector3& position, Ogre::Quaternion& orientation )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator it = sm->getMovableObjectIterator( "ParticleSystem" );
    while ( it.hasMoreElements() )
    {
        Ogre::ParticleSystem* ps = static_cast< Ogre::ParticleSystem* >( it.getNext() );
        Ogre::SceneNode* node = ps->getParentSceneNode();
        if ( GUCEF_NULL != node && ps->getVisible() )
        {
            position = node->_getDerivedPositionUpdated();
            orientation = node->_getDerivedOrientationUpdated();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/**
 *  Plays a one-layer particle effect on the socket "hand" of a target whose base faces -X (yawed 90 degrees) and whose
 *  hand points its +Y along -X (rolled 90 degrees), and gives where its particle system is placed
 */
bool
PlayOriented( TLayer layer, const TPlayer::SPlayParams& params, const Ogre::Vector3* beamEnd, Ogre::Vector3& position, Ogre::Quaternion& orientation )
{GUCEF_TRACE;

    CEffectTestRig rig;
    TDefinition def;
    def.m_id = "fx/oriented";
    layer.name = "p";
    layer.kind = SFX::EFFECTLAYERKIND_PARTICLE;
    layer.attach = SFX::EFFECTATTACH_SOCKET;
    layer.socket = "hand";
    layer.particleTemplate = FountainTemplate;
    def.m_layers.push_back( layer );
    if ( !rig.library.Add( def ) || !rig.player.Initialize( rig.sm, &rig.library ) )
        return false;

    Ogre::SceneNode* base = rig.sm->getRootSceneNode()->createChildSceneNode( Ogre::SCENE_DYNAMIC, Ogre::Vector3( 5, 0, 0 ), Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_Y ) );
    CFixedSocket hand( Ogre::Vector3( 5, 1, 0 ), Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_Z ) );
    PLUGINGLUE::OGRENEXT::TEffectTargetId target = rig.player.RegisterTarget( TTarget( base, 1.0f, &hand ) );
    PLUGINGLUE::OGRENEXT::TEffectHandle h = rig.player.Play( "fx/oriented", target, params );
    if ( 0 == h )
        return false;
    if ( GUCEF_NULL != beamEnd && !rig.player.SetBeamEnd( h, *beamEnd ) )
        return false;
    rig.player.Update( Step );
    const bool placed = PlacedSystem( rig.sm, position, orientation );
    rig.player.Stop( h, true );
    rig.player.ReleaseTarget( target );
    return placed;
}

/*-------------------------------------------------------------------------*/

void
TestPlayerOrient( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect player: orient modes point a layer the socket's, the world's, the target's front or the aim's way" )
        try
        {
            ASSERT_TRUE( MakeFountainTemplate() );
            const TPlayer::SPlayParams none;
            Ogre::Vector3 p;
            Ogre::Quaternion q;

            // attach: the socket's way; the offset is in the socket's space
            TLayer layer;
            layer.offset = MATH::TFloat32Vector3D( 0.0f, 1.0f, 0.0f );
            ASSERT_TRUE( PlayOriented( layer, none, GUCEF_NULL, p, q ) );
            ASSERT_TRUE( Near( q * Ogre::Vector3::UNIT_Y, Ogre::Vector3::NEGATIVE_UNIT_X ) );
            ASSERT_TRUE( Near( p, Ogre::Vector3( 4, 1, 0 ) ) );

            // world: up stays up at the socket, the offset in world axes
            layer.orient = SFX::EFFECTORIENT_WORLD;
            ASSERT_TRUE( PlayOriented( layer, none, GUCEF_NULL, p, q ) );
            ASSERT_TRUE( Near( q * Ogre::Vector3::UNIT_Y, Ogre::Vector3::UNIT_Y ) && Near( q * Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_X ) );
            ASSERT_TRUE( Near( p, Ogre::Vector3( 5, 2, 0 ) ) );

            // world with the layer's rotation: pitched 90 degrees, its up is world +Z
            layer.rotation = MATH::TFloat32Vector3D( 90.0f, 0.0f, 0.0f );
            ASSERT_TRUE( PlayOriented( layer, none, GUCEF_NULL, p, q ) );
            ASSERT_TRUE( Near( q * Ogre::Vector3::UNIT_Y, Ogre::Vector3::UNIT_Z ) );
            ASSERT_TRUE( Near( p, Ogre::Vector3( 5, 2, 0 ) ) );     // the rotation does not move the offset
            layer.rotation = MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );

            // the rotation of the play turns the layer and its offset
            TPlayer::SPlayParams flipped;
            flipped.rotation = Ogre::Quaternion( Ogre::Degree( 180 ), Ogre::Vector3::UNIT_X );
            ASSERT_TRUE( PlayOriented( layer, flipped, GUCEF_NULL, p, q ) );
            ASSERT_TRUE( Near( q * Ogre::Vector3::UNIT_Y, Ogre::Vector3::NEGATIVE_UNIT_Y ) );
            ASSERT_TRUE( Near( p, Ogre::Vector3( 5, 0, 0 ) ) );

            // facing: the target's front (-Z of its base, here -X), level, whatever the hand does
            layer.orient = SFX::EFFECTORIENT_FACING;
            ASSERT_TRUE( PlayOriented( layer, none, GUCEF_NULL, p, q ) );
            ASSERT_TRUE( Near( q * Ogre::Vector3::NEGATIVE_UNIT_Z, Ogre::Vector3::NEGATIVE_UNIT_X ) && Near( q * Ogre::Vector3::UNIT_Y, Ogre::Vector3::UNIT_Y ) );

            // aim: -Z at the aim point of the play, up kept up
            layer.orient = SFX::EFFECTORIENT_AIM;
            layer.offset = MATH::TFloat32Vector3D( 0.0f, 0.0f, 0.0f );
            TPlayer::SPlayParams aimed;
            aimed.hasAimPoint = true;
            aimed.aimPoint = Ogre::Vector3( 5, 1, 10 );
            ASSERT_TRUE( PlayOriented( layer, aimed, GUCEF_NULL, p, q ) );
            ASSERT_TRUE( Near( q * Ogre::Vector3::NEGATIVE_UNIT_Z, Ogre::Vector3::UNIT_Z ) && Near( q * Ogre::Vector3::UNIT_Y, Ogre::Vector3::UNIT_Y ) );

            // aim without an aim point: at the first beam target
            const Ogre::Vector3 beamEnd( 15, 1, 0 );
            ASSERT_TRUE( PlayOriented( layer, none, &beamEnd, p, q ) );
            ASSERT_TRUE( Near( q * Ogre::Vector3::NEGATIVE_UNIT_Z, Ogre::Vector3::UNIT_X ) );

            // aim straight up still gives an orthonormal frame
            aimed.aimPoint = Ogre::Vector3( 5, 20, 0 );
            ASSERT_TRUE( PlayOriented( layer, aimed, GUCEF_NULL, p, q ) );
            ASSERT_TRUE( Near( q * Ogre::Vector3::NEGATIVE_UNIT_Z, Ogre::Vector3::UNIT_Y ) && fabsf( q.Norm() - 1.0f ) < 1.0e-3f );

            // and without either: the socket's way
            ASSERT_TRUE( PlayOriented( layer, none, GUCEF_NULL, p, q ) );
            ASSERT_TRUE( Near( q * Ogre::Vector3::UNIT_Y, Ogre::Vector3::NEGATIVE_UNIT_X ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPlayerSceneDestroyedFirst( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effect player: a scene manager destroyed before the player makes the player forget its objects" )
        try
        {
            ASSERT_TRUE( MakeFountainTemplate() );
            TLibrary library;
            TPlayer player;
            ASSERT_TRUE( library.Add( MakeParticleEffect( "fx/fountain" ) ) );
            Ogre::SceneManager* sm = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1, "effects_gone" );
            ASSERT_TRUE( player.Initialize( sm, &library ) );
            ASSERT_TRUE( 0 != player.PlayAt( "fx/fountain", Ogre::Vector3::ZERO ) );
            player.Update( Step );
            Ogre::Root::getSingleton().destroySceneManager( sm );
            ASSERT_FALSE( player.IsInitialized() );
            player.Update( Step );
            player.Shutdown();
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Effect tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformEffectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.Effects" );

    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "Effects: the OgreNext systems with the NULL render system" )
        try
        {
            ready = SetUpEffectSystems();
            ASSERT_TRUE( ready );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( ready )
    {
        TestPlayerLifecycle();
        TestPlayerDeterminism();
        TestPlayerBudget();
        TestPlayerTargetsAndTint();
        TestPlayerSceneDestroyedFirst();
        TestPlayerOrient();
    }
    TearDownEffectSystems();
}

/*-------------------------------------------------------------------------*/
