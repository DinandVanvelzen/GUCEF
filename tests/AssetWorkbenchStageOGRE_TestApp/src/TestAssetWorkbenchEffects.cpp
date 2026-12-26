/*
 *  AssetWorkbenchStageOGRE_TestApp: tests of the asset workbench and its stage on the Ogre engine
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

#include <Ogre.h>
#include <OgreParticleSystem.h>
#include <OgreParticleEmitter.h>
#include <OgreParticle.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#include "gucefANIMATION.h"
#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageEffectPreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTPREVIEW_H ? */

#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CEffectsWorkspace.h"
#include "AssetWorkbenchLib_CEffectLayerForm.h"
#include "AssetWorkbenchLib_CSocketEditorForm.h"
#include "AssetWorkbenchLib_CAnimatorWorkspace.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchEffects.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef SFX::CEffectDefinition TDefinition;
typedef SFX::SEffectLayer TLayer;

const char* const GlowMaterial = "avfx_glow";
const char* const FountainTemplate = "avfx_fountain";
const char* const EffectId = "test.burn";

CORE::CString
FxMount( void )
{
    return CAssetMounter::LocalStoreRoot + "/avfx";
}

CORE::CString
FxPath( const CORE::CString& relative )
{
    return "/" + FxMount() + "/" + relative;
}

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1e-3f )
{
    return a - b <= tolerance && b - a <= tolerance;
}

/** An additive material and a fountain of points (60 per second for 1 to 2 seconds): what the particle layers of the test effects play */
bool
MakeParticleTemplate( void )
{
    Ogre::ParticleSystemManager& psm = Ogre::ParticleSystemManager::getSingleton();
    if ( psm.getTemplate( FountainTemplate ) != GUCEF_NULL )
        return true;
    try
    {
        Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
        if ( !materials.resourceExists( GlowMaterial, Ogre::RGN_INTERNAL ) )
        {
            Ogre::MaterialPtr glow = materials.create( GlowMaterial, Ogre::RGN_INTERNAL );
            Ogre::Pass* pass = glow->getTechnique( 0 )->getPass( 0 );
            pass->setLightingEnabled( false );
            pass->setSceneBlending( Ogre::SBT_ADD );
            pass->setDepthWriteEnabled( false );
        }
        Ogre::ParticleSystem* tmpl = psm.createTemplate( FountainTemplate, Ogre::RGN_INTERNAL );
        tmpl->setMaterialName( GlowMaterial, Ogre::RGN_INTERNAL );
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
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Effects tests: no particle template: " << e.getFullDescription() );
        return false;
    }
}

void
RemoveParticleTemplate( void )
{
    try
    {
        Ogre::ParticleSystemManager& psm = Ogre::ParticleSystemManager::getSingleton();
        if ( psm.getTemplate( FountainTemplate ) != GUCEF_NULL )
            psm.removeTemplate( FountainTemplate );
        Ogre::MaterialManager::getSingleton().remove( GlowMaterial, Ogre::RGN_INTERNAL );
    }
    catch ( const Ogre::Exception& )
    {
    }
}

/** The effect of the files: sparks (particles on the socket hand_r) and a glow (a light) */
TDefinition
MakeBurn( const char* id )
{
    TDefinition def;
    def.m_id = id;
    def.m_duration = 2.0f;
    def.m_fadeOutTime = 0.25f;
    def.m_category = "status";
    TLayer sparks;
    sparks.name = "sparks";
    sparks.kind = SFX::EFFECTLAYERKIND_PARTICLE;
    sparks.attach = SFX::EFFECTATTACH_SOCKET;
    sparks.socket = "hand_r";
    sparks.particleTemplate = FountainTemplate;
    def.m_layers.push_back( sparks );
    TLayer glow;
    glow.name = "glow";
    glow.kind = SFX::EFFECTLAYERKIND_LIGHT;
    glow.attach = SFX::EFFECTATTACH_SOCKET;
    glow.socket = "hand_r";
    glow.colour = MATH::TFloat32LinearColour( 1.0f, 0.5f, 0.1f, 1.0f );
    def.m_layers.push_back( glow );
    return def;
}

CORE::CString
ToJson( const TDefinition& definition )
{
    CORE::CString json;
    SFX::CEffectLibrary::WriteDefinitionToJson( definition, json );
    return json;
}

/** The workbench in a window of the tests with an effect file and the test model mounted */
class CEffectsFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUIDRIVEROGRE::COgreWindowContext* window;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    CORE::CString writableName;
    bool ready;

    explicit CEffectsFixture( const CORE::CString& name )
        : contextPtr()
        , context( GUCEF_NULL )
        , window( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , writableName()
        , ready( false )
    {
        if ( GetMainTestWindow().IsNULL() || !MakeParticleTemplate() )
            return;
        window = AsOgreWindow( GetMainTestWindow() );
        dir = MakeCleanTestDir( name );
        if ( !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) || !WriteTestFile( dir + "/fx/burn.gupvfx", ToJson( MakeBurn( EffectId ) ) ) )
            return;
        // the folder is written to by Save: a writable mount of its own at the same VFS location (the mounter mounts folders read only)
        writableName = "avfxtest/" + name;
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( writableName, dir, VFS::CVFS::FileSystemArchiveTypeName, FxMount(), true, false, dir ) )
        {
            writableName.Clear();
            return;
        }
        if ( !mounter.Mount( FxMount(), dir ) )
            return;
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetOgreTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter );
        ready = shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) );
    }

    ~CEffectsFixture()
    {
        if ( GUCEF_NULL != shell )
        {
            shell->Shutdown();
            GUCEF_DELETE shell;
        }
        contextPtr.Unlink();
        if ( GUCEF_NULL != capture )
        {
            capture->Shutdown();
            GUCEF_DELETE capture;
        }
        mounter.UnmountAll();
        if ( !writableName.IsNULLOrEmpty() )
            VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( writableName );
    }

    GUI::CWorkspaceManager& Workspaces( void )
    {
        return shell->GetFrame()->GetWorkspaces();
    }

    void Frames( UInt32 count )
    {
        CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        for ( UInt32 i=0; i<count; ++i )
        {
            pulseGenerator->ForceDirectPulse();
            shell->Update( 5 );
            window->RenderFrame( GUCEF_NULL );
        }
    }

    bool WaitWhileBusy( void )
    {
        for ( UInt32 i=0; i<4000 && shell->IsBusy(); ++i )
        {
            Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        Frames( 2 );
        return !shell->IsBusy();
    }

    /** The effect file of the mount opened: the Effects mode shows it */
    bool OpenBurn( void )
    {
        if ( !shell->OpenAsset( FxPath( "fx/burn.gupvfx" ) ) )
            return false;
        Frames( 3 );
        return true;
    }

    /** The test model as the host of the effect */
    bool HostOnModel( void )
    {
        CEffectsWorkspace* effects = shell->GetEffectsWorkspace();
        effects->RefreshHosts();
        const CORE::CString::StringVector& models = effects->GetHostModels();
        UInt32 index = 0;
        for ( ; index<models.size(); ++index )
            if ( models[ index ].HasSubstr( "model.gltf" ) >= 0 )
                break;
        if ( index >= models.size() || !effects->SelectHost( (UInt32) CEffectsWorkspace::HOSTENTRY_COUNT + index ) )
            return false;
        if ( !WaitWhileBusy() )
            return false;
        Frames( 3 );
        return COgreStageEffectPreview::HOST_CHARACTER == OgreEffectsOf( *shell ).GetHost() && 0 != OgreEffectsOf( *shell ).GetCharacterTarget();
    }

    /** The statistics of the player after the time moved to a moment of the time line, paused */
    UInt32 ParticlesAt( UInt32 timeInMs )
    {
        shell->GetTimeline()->Pause();
        shell->GetTimeline()->SetTime( timeInMs );
        Frames( 1 );
        return OgreEffectsOf( *shell ).GetStats().particles;
    }
};

/** The sum of the positions of every particle of every particle system of the scene: a fingerprint of where they are */
Float32
SumParticlePositions( Ogre::SceneManager* sceneManager )
{
    Float32 sum = 0.0f;
    Ogre::SceneManager::MovableObjectIterator systems = sceneManager->getMovableObjectIterator( "ParticleSystem" );
    while ( systems.hasMoreElements() )
    {
        Ogre::ParticleSystem* system = static_cast< Ogre::ParticleSystem* >( systems.getNext() );
        for ( size_t p=0; p<system->getNumParticles(); ++p )
        {
            const Ogre::Particle* particle = system->getParticle( p );
            sum += particle->mPosition.x + 2.0f * particle->mPosition.y + 3.0f * particle->mPosition.z;
        }
    }
    return sum;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestEffectMeshParticles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effects: the preview lists a line per particle layer that draws meshes and names a mesh that cannot be loaded when the effect plays" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CEffectsFixture fixture( "fx_meshes" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        COgreStageEffectPreview& preview = OgreEffectsOf( *fixture.shell );
        ASSERT_TRUE( fixture.OpenBurn() && preview.HasEffect() );
        CORE::CString::StringVector lines;
        preview.GetMeshParticleLines( lines );
        ASSERT_TRUE( lines.empty() );

        TDefinition definition( *preview.GetEffect() );
        definition.m_id = "test.debris";
        TLayer layer;
        layer.name = "debris";
        layer.kind = SFX::EFFECTLAYERKIND_PARTICLE;
        layer.particleTemplate = FountainTemplate;
        layer.meshes.push_back( "debris_a.mesh" );
        layer.meshes.push_back( "debris_b.mesh" );
        definition.m_layers.push_back( layer );
        TLayer plain;
        plain.name = "dust";
        plain.kind = SFX::EFFECTLAYERKIND_PARTICLE;
        plain.particleTemplate = FountainTemplate;
        definition.m_layers.push_back( plain );
        ASSERT_TRUE( preview.ApplyDefinition( definition ) && preview.SetEffect( definition.m_id, COgreStageEffectPreview::EFFECTKIND_VISUAL ) );
        fixture.Frames( 2 );
        preview.GetMeshParticleLines( lines );
        ASSERT_TRUE( 1 == lines.size() && "mesh particles: debris: debris_a.mesh, debris_b.mesh" == lines[ 0 ] );
        // neither file is in a resource group: both are named
        ASSERT_TRUE( 2 == preview.GetMissingMeshes().size() && "debris_a.mesh" == preview.GetMissingMeshes()[ 0 ] && "debris_b.mesh" == preview.GetMissingMeshes()[ 1 ] );
        CORE::CDataNode inspector;
        preview.WriteInspectorData( inspector );
        const CORE::CDataNode* effect = inspector.FindChild( "Effect" );
        ASSERT_TRUE( GUCEF_NULL != effect && "mesh particles: debris: debris_a.mesh, debris_b.mesh" == effect->GetAttributeValueOrChildValueByName( "MeshParticles0" ).AsString() && "debris_a.mesh" == effect->GetAttributeValueOrChildValueByName( "MissingMesh0" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestEffectsOpenAndHosts( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effects: a .gupvfx of a mount opens in the Effects mode with the effect selected and playing, on the ground and on the character of a model, and the forms of the tabs Layers and Sockets are in their panels" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CEffectsFixture fixture( "fx_open" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        CEffectsWorkspace* effects = shell.GetEffectsWorkspace();
        ASSERT_TRUE( GUCEF_NULL != effects );
        if ( GUCEF_NULL == effects )
            return;
        COgreStageEffectPreview& preview = OgreEffectsOf( shell );

        // the mode is the sixth: Ctrl+6
        ASSERT_TRUE( 5 == fixture.Workspaces().GetIndexOf( CEffectsWorkspace::WorkspaceId ) );
        ASSERT_TRUE( fixture.OpenBurn() );
        ASSERT_TRUE( CEffectsWorkspace::WorkspaceId == fixture.Workspaces().GetActiveId() && effects->IsActive() );
        ASSERT_TRUE( preview.HasEffect() && EffectId == preview.GetEffectId() && preview.IsPlaying() );
        ASSERT_TRUE( FxMount() + "/fx/burn.gupvfx" == preview.GetPathOf( EffectId ) || "avfx/fx/burn.gupvfx" == preview.GetPathOf( EffectId ) || preview.GetPathOf( EffectId ).HasSubstr( "fx/burn.gupvfx" ) >= 0 );
        ASSERT_TRUE( effects->GetListedEffects().size() == 1 && EffectId == effects->GetListedEffects()[ 0 ] );

        // the forms of the tabs
        CEffectLayerForm* layers = effects->GetLayerForm();
        CSocketEditorForm* sockets = effects->GetSocketForm();
        ASSERT_TRUE( GUCEF_NULL != layers && GUCEF_NULL != sockets );
        if ( GUCEF_NULL == layers || GUCEF_NULL == sockets )
            return;
        ASSERT_TRUE( layers->HasEffect() && 2 == layers->GetLayerCount() && EffectId == layers->GetDefinition().m_id && -1 == layers->GetSelectedLayer() );
        ASSERT_TRUE( layers->GetRootWidget()->GetParentWidget() == effects->GetLayerPanel() && sockets->GetRootWidget()->GetParentWidget() == effects->GetSocketPanel() );
        ASSERT_TRUE( !layers->IsModified() && GUCEF_NULL != layers->GetInspector() && GUCEF_NULL != sockets->GetInspector() );

        // on the ground: no host, the effect plays at the origin
        ASSERT_TRUE( effects->SelectHost( CEffectsWorkspace::HOSTENTRY_NONE ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( COgreStageEffectPreview::HOST_NONE == preview.GetHost() && preview.IsPlaying() );
        shell.GetTimeline()->Play();
        for ( UInt32 i=0; i<20; ++i )
            fixture.Frames( 1 );
        shell.GetTimeline()->Update( 600 );
        ASSERT_TRUE( preview.GetStats().playing >= 1 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestEffects: on the ground: " << preview.DescribeStats() );

        // on the character
        ASSERT_TRUE( fixture.HostOnModel() );
        ASSERT_TRUE( preview.HasEffect() && EffectId == preview.GetEffectId() );
        preview.Restart();
        fixture.Frames( 2 );
        ASSERT_TRUE( preview.GetStats().targets >= 1 && preview.IsPlaying() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestEffects: on the character: " << preview.DescribeStats() );

        // back on the ground, and out of the mode and in again (Ctrl+6): the effect is still the selected one
        ASSERT_TRUE( effects->SelectHost( CEffectsWorkspace::HOSTENTRY_NONE ) );
        ASSERT_TRUE( fixture.Workspaces().SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_FALSE( effects->IsActive() || sockets->AreGizmosVisible() );
        ASSERT_TRUE( fixture.Workspaces().SwitchTo( CEffectsWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( effects->IsActive() && preview.HasEffect() && EffectId == preview.GetEffectId() && layers->HasEffect() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestEffectsScrub( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effects: scrubbing the time line to a time, away and back gives the same picture: the same number of particles at the same places, on the ground and on the character" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CEffectsFixture fixture( "fx_scrub" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        COgreStageEffectPreview& preview = OgreEffectsOf( shell );
        ASSERT_TRUE( fixture.OpenBurn() );
        Ogre::SceneManager* sceneManager = OgreStageOf( shell ).GetSceneManager();

        // on the ground
        ASSERT_TRUE( shell.GetEffectsWorkspace()->SelectHost( CEffectsWorkspace::HOSTENTRY_NONE ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( preview.HasOwnClip() && GUCEF_NULL != shell.GetTimeline() );
        const UInt32 first = fixture.ParticlesAt( 1200 );
        const Float32 firstWhere = SumParticlePositions( sceneManager );
        ASSERT_TRUE( first > 0 );
        const UInt32 away = fixture.ParticlesAt( 100 );
        ASSERT_TRUE( away < first );
        const UInt32 again = fixture.ParticlesAt( 1200 );
        ASSERT_TRUE( again == first );
        ASSERT_TRUE( Near( firstWhere, SumParticlePositions( sceneManager ), 1e-2f ) );

        // on the character: its clip is the time line; the effect plays again with the time as its age
        ASSERT_TRUE( fixture.HostOnModel() );
        preview.SetTime( 1.2f );
        fixture.Frames( 1 );
        const UInt32 hosted = preview.GetStats().particles;
        const Float32 hostedWhere = SumParticlePositions( sceneManager );
        preview.SetTime( 0.1f );
        fixture.Frames( 1 );
        ASSERT_TRUE( preview.GetStats().particles < hosted || 0 == hosted );
        preview.SetTime( 1.2f );
        fixture.Frames( 1 );
        ASSERT_TRUE( preview.GetStats().particles == hosted );
        ASSERT_TRUE( Near( hostedWhere, SumParticlePositions( sceneManager ), 1e-2f ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestEffectLayerEdits( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effects: the layer form edits the playing definition live: a field changes it, an invalid edit is refused and leaves it as it was (also through the inspector), curves and colours are text, and layers are added, copied, moved and removed" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CEffectsFixture fixture( "fx_layers" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        COgreStageEffectPreview& preview = OgreEffectsOf( shell );
        ASSERT_TRUE( fixture.OpenBurn() );
        CEffectLayerForm* form = shell.GetEffectsWorkspace()->GetLayerForm();
        ASSERT_TRUE( GUCEF_NULL != form && form->HasEffect() );
        if ( GUCEF_NULL == form )
            return;
        CORE::CString problem;
        GUI::CPropertyInspectorForm* inspector = form->GetInspector();

        // the effect itself: its fields
        ASSERT_TRUE( inspector->GetRowCount() >= 9 && EffectId == inspector->GetValue( "@id" ) && "status" == inspector->GetValue( "@category" ) );
        ASSERT_TRUE( form->ApplyProperty( "@duration", "3", problem ) );
        ASSERT_TRUE( Near( 3.0f, preview.GetEffect()->m_duration ) && form->IsModified() && Near( 3.0f, form->GetDefinition().m_duration ) );
        ASSERT_FALSE( form->ApplyProperty( "@duration", "soon", problem ) || problem.IsNULLOrEmpty() );
        ASSERT_FALSE( form->ApplyProperty( "@id", "", problem ) );
        ASSERT_TRUE( EffectId == preview.GetEffect()->m_id );
        ASSERT_FALSE( form->ApplyProperty( "@size", "2", problem ) );        // a field of a layer, none is selected

        // a layer: a field changes the definition the preview plays
        ASSERT_TRUE( form->SelectLayer( 0 ) && 0 == form->GetSelectedLayer() );
        ASSERT_TRUE( inspector->GetRowCount() >= 14 && "sparks" == inspector->GetValue( "@name" ) && "particle" == inspector->GetValue( "@kind" ) );
        const SFX::CEffectDefinition* before = preview.GetEffect().GetPointer();
        ASSERT_TRUE( form->ApplyProperty( "@size", "2.5", problem ) );
        ASSERT_TRUE( preview.GetEffect().GetPointer() != before && Near( 2.5f, preview.GetEffect()->m_layers[ 0 ].size ) && preview.IsPlaying() );
        ASSERT_TRUE( form->ApplyProperty( "@colour", "0.25, 0.5, 0.75, 1", problem ) );
        ASSERT_TRUE( Near( 0.5f, preview.GetEffect()->m_layers[ 0 ].colour.g ) && Near( 0.75f, preview.GetEffect()->m_layers[ 0 ].colour.b ) );
        ASSERT_TRUE( form->ApplyProperty( "@offset", "0, 1.5, 0", problem ) && Near( 1.5f, preview.GetEffect()->m_layers[ 0 ].offset.y ) );
        ASSERT_FALSE( form->ApplyProperty( "@colour", "1, 0, 0", problem ) );                          // three numbers
        ASSERT_TRUE( Near( 0.5f, preview.GetEffect()->m_layers[ 0 ].colour.g ) );

        // curves: "t:v, t:v", at most 8 points
        ASSERT_TRUE( form->ApplyProperty( "@scaleCurve", "0:0.2, 0.1:1, 1:0.5", problem ) );
        ASSERT_TRUE( 3 == preview.GetEffect()->m_layers[ 0 ].scaleCurve.GetPointCount() && Near( 0.1f, preview.GetEffect()->m_layers[ 0 ].scaleCurve.GetPointX( 1 ) ) );
        ASSERT_TRUE( "0:0.2, 0.1:1, 1:0.5" == CEffectLayerForm::FormatCurve( preview.GetEffect()->m_layers[ 0 ].scaleCurve ) );
        ASSERT_FALSE( form->ApplyProperty( "@alphaCurve", "0:1, 0.1:1, 0.2:1, 0.3:1, 0.4:1, 0.5:1, 0.6:1, 0.7:1, 0.8:1", problem ) || problem.HasSubstr( "8" ) < 0 );
        ASSERT_TRUE( 0 == preview.GetEffect()->m_layers[ 0 ].alphaCurve.GetPointCount() );
        ASSERT_FALSE( form->ApplyProperty( "@alphaCurve", "0:1, a:b", problem ) );
        ASSERT_TRUE( form->ApplyProperty( "@alphaCurve", "", problem ) );

        // only the fields of the kind: a particle layer has a template, no beam members
        ASSERT_TRUE( "avfx_fountain" == inspector->GetValue( "particle@particleTemplate" ) && inspector->GetValue( "beam@beamSegments" ).IsNULLOrEmpty() );
        ASSERT_FALSE( form->ApplyProperty( "beam@beamSegments", "4", problem ) );

        // an invalid edit leaves the definition as it was
        const SFX::CEffectDefinition* stable = preview.GetEffect().GetPointer();
        ASSERT_FALSE( form->ApplyProperty( "particle@particleTemplate", "", problem ) );
        ASSERT_TRUE( preview.GetEffect().GetPointer() == stable && "avfx_fountain" == preview.GetEffect()->m_layers[ 0 ].particleTemplate && !form->GetStatus().IsNULLOrEmpty() );
        ASSERT_FALSE( form->ApplyProperty( "@name", "glow", problem ) );                               // a layer name twice
        ASSERT_TRUE( "sparks" == preview.GetEffect()->m_layers[ 0 ].name );

        // through the inspector, as a user edit: a valid value is applied, an invalid one is taken back
        ASSERT_TRUE( inspector->SetValue( "@size", "4" ) );
        ASSERT_TRUE( Near( 4.0f, preview.GetEffect()->m_layers[ 0 ].size ) );
        CORE::CString refused;
        inspector->SetValue( "particle@particleTemplate", "", &refused );
        ASSERT_TRUE( "avfx_fountain" == preview.GetEffect()->m_layers[ 0 ].particleTemplate && "avfx_fountain" == inspector->GetValue( "particle@particleTemplate" ) );
        ASSERT_TRUE( inspector->SetValue( "@name", "embers" ) );
        ASSERT_TRUE( "embers" == preview.GetEffect()->m_layers[ 0 ].name && "embers" == form->GetDefinition().m_layers[ 0 ].name );

        // the kind of a layer: the fields of the new kind
        ASSERT_TRUE( form->ApplyProperty( "@kind", "beam", problem ) );
        ASSERT_TRUE( SFX::EFFECTLAYERKIND_BEAM == preview.GetEffect()->m_layers[ 0 ].kind && "12" == inspector->GetValue( "beam@beamSegments" ) );
        ASSERT_TRUE( form->ApplyProperty( "beam@beamSegments", "6", problem ) && 6 == preview.GetEffect()->m_layers[ 0 ].beamSegments );
        ASSERT_FALSE( form->ApplyProperty( "beam@beamSegments", "0", problem ) );
        ASSERT_TRUE( form->ApplyProperty( "@kind", "particle", problem ) && SFX::EFFECTLAYERKIND_PARTICLE == preview.GetEffect()->m_layers[ 0 ].kind );

        // add, copy, move, remove
        ASSERT_TRUE( 2 == form->GetLayerCount() );
        ASSERT_TRUE( form->AddLayer( SFX::EFFECTLAYERKIND_GROUNDDECAL, problem ) );
        ASSERT_TRUE( 3 == form->GetLayerCount() && 3 == preview.GetEffect()->m_layers.size() && 1 == form->GetSelectedLayer() );
        ASSERT_TRUE( SFX::EFFECTLAYERKIND_GROUNDDECAL == preview.GetEffect()->m_layers[ 1 ].kind && SFX::EFFECTATTACH_GROUND == preview.GetEffect()->m_layers[ 1 ].attach );
        form->SelectKind( SFX::EFFECTLAYERKIND_TINT );
        ASSERT_TRUE( form->Press( "Add" ) && 4 == preview.GetEffect()->m_layers.size() && SFX::EFFECTLAYERKIND_TINT == preview.GetEffect()->m_layers[ 2 ].kind );
        ASSERT_TRUE( form->Press( "Duplicate" ) && 5 == preview.GetEffect()->m_layers.size() && 3 == form->GetSelectedLayer() );
        ASSERT_TRUE( preview.GetEffect()->m_layers[ 3 ].name != preview.GetEffect()->m_layers[ 2 ].name );
        const CORE::CString moved = preview.GetEffect()->m_layers[ 3 ].name;
        ASSERT_TRUE( form->Press( "Up" ) && moved == preview.GetEffect()->m_layers[ 2 ].name && 2 == form->GetSelectedLayer() );
        ASSERT_TRUE( form->Press( "Down" ) && moved == preview.GetEffect()->m_layers[ 3 ].name );
        ASSERT_FALSE( form->MoveLayer( 0, -1, problem ) );
        ASSERT_TRUE( form->Press( "Remove" ) && 4 == preview.GetEffect()->m_layers.size() );
        ASSERT_FALSE( form->RemoveLayer( 99, problem ) );
        ASSERT_TRUE( 4 == preview.GetEffect()->m_layers.size() && preview.IsPlaying() );
        ASSERT_TRUE( form->SelectLayer( -1 ) && inspector->GetValue( "@id" ) == EffectId );

        // a definition that is still valid after all of it
        CORE::CString invalid;
        ASSERT_TRUE( preview.GetEffect()->Validate( invalid ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestEffectSaveAndReload( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effects: a new effect has one particle layer, Save writes the .gupvfx the form shows, the file read again is the definition, the list shows it, and a rename of the id keeps the library in step" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CEffectsFixture fixture( "fx_save" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        COgreStageEffectPreview& preview = OgreEffectsOf( shell );
        CEffectsWorkspace* effects = shell.GetEffectsWorkspace();
        ASSERT_TRUE( fixture.OpenBurn() );
        CEffectLayerForm* form = effects->GetLayerForm();
        CORE::CString problem;

        // new: one particle layer, not in a file, selected and playing
        ASSERT_TRUE( form->Press( "New" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( "new_effect" == preview.GetEffectId() && 1 == preview.GetEffect()->m_layers.size() && SFX::EFFECTLAYERKIND_PARTICLE == preview.GetEffect()->m_layers[ 0 ].kind );
        ASSERT_TRUE( preview.GetPathOf( "new_effect" ).IsNULLOrEmpty() && form->IsModified() && preview.IsPlaying() );
        ASSERT_TRUE( 2 == effects->GetListedEffects().size() );
        ASSERT_TRUE( form->GetPath().HasSubstr( "new_effect.gupvfx" ) >= 0 );

        // edit and save as: the path field names where
        ASSERT_TRUE( form->SelectLayer( 0 ) );
        ASSERT_TRUE( form->ApplyProperty( "@size", "1.75", problem ) );
        ASSERT_TRUE( form->ApplyProperty( "particle@particleTemplate", FountainTemplate, problem ) );
        ASSERT_TRUE( form->ApplyProperty( "@scaleCurve", "0:0, 1:1", problem ) );
        form->SelectLayer( -1 );
        ASSERT_TRUE( form->ApplyProperty( "@category", "aoe", problem ) && form->ApplyProperty( "@looping", "true", problem ) );
        form->SetPath( FxMount() + "/fx/saved.gupvfx" );
        ASSERT_TRUE( form->Press( "SaveAs" ) );
        ASSERT_TRUE( !form->IsModified() && ( FxMount() + "/fx/saved.gupvfx" ) == preview.GetPathOf( "new_effect" ) );
        fixture.Frames( 1 );

        // the file on disk is the definition
        SFX::CEffectDefinition onDisk;
        CORE::CDataNode tree;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, FxMount() + "/fx/saved.gupvfx", "json" ) );
        ASSERT_TRUE( SFX::CEffectLibrary::ReadDefinition( tree, onDisk ) );
        ASSERT_TRUE( ToJson( onDisk ) == ToJson( *preview.GetEffect() ) && "aoe" == onDisk.m_category && onDisk.m_looping && Near( 1.75f, onDisk.m_layers[ 0 ].size ) );
        ASSERT_TRUE( ToJson( onDisk ) == ToJson( form->GetDefinition() ) );

        // read again from the mounts: the same effect, still in the list, and the form has it
        ASSERT_TRUE( effects->ReloadEffects() >= 2 );
        fixture.Frames( 2 );
        ASSERT_TRUE( ToJson( *preview.GetEffect() ) == ToJson( onDisk ) && !form->IsModified() );
        bool listed = false;
        for ( size_t i=0; i<effects->GetListedEffects().size(); ++i )
            listed = listed || "new_effect" == effects->GetListedEffects()[ i ];
        ASSERT_TRUE( listed );

        // a new definition of the file is shown by the form after a further edit and a Save (to the path the effect has)
        ASSERT_TRUE( form->ApplyProperty( "@priority", "7", problem ) && form->IsModified() );
        ASSERT_TRUE( form->Press( "Save" ) && !form->IsModified() );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, FxMount() + "/fx/saved.gupvfx", "json" ) );
        ASSERT_TRUE( SFX::CEffectLibrary::ReadDefinition( tree, onDisk ) && 7 == onDisk.m_priority );

        // an id that is taken is refused, an id that is free renames the effect in the library
        ASSERT_FALSE( form->ApplyProperty( "@id", EffectId, problem ) || problem.IsNULLOrEmpty() );
        ASSERT_TRUE( "new_effect" == preview.GetEffectId() );
        ASSERT_TRUE( form->ApplyProperty( "@id", "renamed", problem ) );
        ASSERT_TRUE( "renamed" == preview.GetEffectId() && preview.GetLibrary().Contains( "renamed" ) );
        ASSERT_FALSE( form->Save( "somewhere/not_an_effect.txt", problem ) );
        ASSERT_FALSE( form->Save( "", problem ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSocketEditor( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effects: the socket editor lists the humanoid defaults of a model, a socket on a bone follows the bone when the pose changes, the offset (euler degrees) round trips, the sockets that cannot be bound are named, gizmos mark them, and Save writes .sockets.json next to the model, which is read again" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CEffectsFixture fixture( "fx_sockets" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        CEffectsWorkspace* effects = shell.GetEffectsWorkspace();
        ASSERT_TRUE( fixture.OpenBurn() );
        ASSERT_TRUE( fixture.HostOnModel() );
        CSocketEditorForm* form = effects->GetSocketForm();
        ASSERT_TRUE( GUCEF_NULL != form );
        if ( GUCEF_NULL == form )
            return;
        CModelAnimator& animator = shell.GetModelView().GetAnimator();
        CORE::CString problem;

        // the euler angles of the offset: 90 degrees about y
        const MATH::TFloat32Quaternion quarter = CSocketEditorForm::EulerDegreesToQuaternion( 0.0f, 90.0f, 0.0f );
        ASSERT_TRUE( Near( 0.70710678f, quarter.y, 1e-4f ) && Near( 0.70710678f, quarter.w, 1e-4f ) && Near( 0.0f, quarter.x, 1e-4f ) );
        Float32 ex = 0.0f, ey = 0.0f, ez = 0.0f;
        CSocketEditorForm::QuaternionToEulerDegrees( CSocketEditorForm::EulerDegreesToQuaternion( 20.0f, -35.0f, 70.0f ), ex, ey, ez );
        ASSERT_TRUE( Near( 20.0f, ex, 1e-2f ) && Near( -35.0f, ey, 1e-2f ) && Near( 70.0f, ez, 1e-2f ) );

        // the humanoid defaults of a model without a .sockets.json file
        ASSERT_TRUE( form->GetSocketsPath().HasSubstr( "model.sockets.json" ) >= 0 );
        ASSERT_TRUE( 7 == form->GetSocketCount() && !form->IsModified() && animator.GetSocketSet().sockets.size() == 7 );
        ASSERT_TRUE( GUCEF_NULL != form->GetSocketSet().FindSocket( "hand_r" ) && GUCEF_NULL != form->GetSocketSet().FindSocket( "overhead" ) );
        // the test model has no humanoid mapping: the sockets of roles cannot be bound, and the form says which
        ASSERT_TRUE( !form->GetProblems().IsNULLOrEmpty() );

        // hand_r on the bone Bone1, a little above it
        Int32 handIndex = -1;
        for ( UInt32 i=0; i<form->GetSocketCount(); ++i )
            if ( "hand_r" == form->GetSocketSet().sockets[ i ].name )
                handIndex = (Int32) i;
        ASSERT_TRUE( handIndex >= 0 && form->SelectSocket( handIndex ) && handIndex == form->GetSelected() );
        ASSERT_TRUE( "RightHand" == form->GetInspector()->GetValue( "@role" ) && CORE::CString( CSocketEditorForm::NoneText ) == form->GetInspector()->GetValue( "@bone" ) );
        ASSERT_FALSE( form->ApplyProperty( "@bone", "NoSuchBone", problem ) );
        ASSERT_TRUE( form->ApplyProperty( "@bone", "Bone1", problem ) );
        ASSERT_TRUE( form->GetSocketSet().sockets[ (size_t) handIndex ].role.IsNULLOrEmpty() && "Bone1" == animator.GetSocketSet().sockets[ (size_t) handIndex ].bone );
        ASSERT_TRUE( form->ApplyProperty( "@position", "0, 1, 0", problem ) && form->ApplyProperty( "@rotation", "0, 90, 0", problem ) && form->IsModified() );
        fixture.Frames( 2 );
        ASSERT_TRUE( Near( 1.0f, animator.GetSocketSet().sockets[ (size_t) handIndex ].offset.position.y ) );
        ASSERT_FALSE( form->ApplyProperty( "@position", "0, 1", problem ) );
        ASSERT_FALSE( form->ApplyProperty( "@name", "head", problem ) );                  // a name twice
        ASSERT_TRUE( "hand_r" == form->GetSocketSet().sockets[ (size_t) handIndex ].name );

        // it is resolved: it follows the bone when the pose changes (the clip of the model turns Bone1)
        const CIStageSocketAttachment& attacher = animator.GetSocketAttachment();
        Int32 resolvedIndex = -1;
        for ( UInt32 i=0; i<(UInt32) attacher.GetResolvedSockets().size(); ++i )
            if ( "hand_r" == attacher.GetResolvedSockets()[ i ].name )
                resolvedIndex = (Int32) i;
        ASSERT_TRUE( resolvedIndex >= 0 );
        if ( resolvedIndex < 0 )
            return;
        shell.GetTimeline()->Pause();
        ASSERT_TRUE( shell.GetTimeline()->SetTime( 0 ) );
        fixture.Frames( 2 );
        MATH::CTVector3D< Float32 > atStart, atTurn, atStartAgain;
        MATH::CTQuaternion< Float32 > orientation;
        ASSERT_TRUE( attacher.GetSocketWorldTransform( (UInt32) resolvedIndex, atStart, orientation ) );
        ASSERT_TRUE( shell.GetTimeline()->SetTime( 1000 ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( attacher.GetSocketWorldTransform( (UInt32) resolvedIndex, atTurn, orientation ) );
        ASSERT_TRUE( ( Ogre::Vector3( atTurn.x, atTurn.y, atTurn.z ) - Ogre::Vector3( atStart.x, atStart.y, atStart.z ) ).length() > 0.05f );
        ASSERT_TRUE( shell.GetTimeline()->SetTime( 0 ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( attacher.GetSocketWorldTransform( (UInt32) resolvedIndex, atStartAgain, orientation ) );
        ASSERT_TRUE( ( Ogre::Vector3( atStartAgain.x, atStartAgain.y, atStartAgain.z ) - Ogre::Vector3( atStart.x, atStart.y, atStart.z ) ).length() < 1.0e-3f );

        // a socket added on a bone, then removed; one with no name is refused
        const UInt32 before = form->GetSocketCount();
        ASSERT_TRUE( form->AddSocket( "tip", "Bone1", problem ) && before + 1 == form->GetSocketCount() && "tip" == form->GetSocketSet().sockets[ (size_t) form->GetSelected() ].name );
        ASSERT_FALSE( form->AddSocket( "tip", "Bone1", problem ) );
        ASSERT_FALSE( form->AddSocket( "", "", problem ) );
        ASSERT_FALSE( form->AddSocket( "bad", "NoSuchBone", problem ) );
        ASSERT_TRUE( form->ApplyProperty( "@name", "tip2", problem ) && GUCEF_NULL != form->GetSocketSet().FindSocket( "tip2" ) && GUCEF_NULL == form->GetSocketSet().FindSocket( "tip" ) );

        // the gizmos: three axes and a ball per socket that is bound
        form->SetGizmosVisible( true );
        form->Update();
        ASSERT_TRUE( form->AreGizmosVisible() && form->GetGizmoList().GetSphereCount() >= 2 && 3 * form->GetGizmoList().GetSphereCount() == form->GetGizmoList().GetSegmentCount() );
        ASSERT_TRUE( form->RemoveSocket( (UInt32) form->GetSelected(), problem ) && before == form->GetSocketCount() );

        // saved next to the model, and read again
        ASSERT_TRUE( form->Save( problem ) && !form->IsModified() );
        CORE::CDataNode tree;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, form->GetSocketsPath(), "json" ) );
        ASSERT_TRUE( form->RemoveSocket( (UInt32) handIndex, problem ) && GUCEF_NULL == form->GetSocketSet().FindSocket( "hand_r" ) );
        ASSERT_TRUE( form->LoadForShownModel() );
        const ANIMATION::CSocketSet::SSocket* hand = form->GetSocketSet().FindSocket( "hand_r" );
        ASSERT_TRUE( GUCEF_NULL != hand && "Bone1" == hand->bone && Near( 1.0f, hand->offset.position.y ) && !form->IsModified() );
        Float32 rx = 0.0f, ry = 0.0f, rz = 0.0f;
        if ( GUCEF_NULL != hand )
            CSocketEditorForm::QuaternionToEulerDegrees( hand->offset.rotation, rx, ry, rz );
        ASSERT_TRUE( Near( 0.0f, rx, 1e-2f ) && Near( 90.0f, ry, 1e-2f ) && Near( 0.0f, rz, 1e-2f ) );
        ASSERT_TRUE( 7 == form->GetSocketCount() && "Bone1" == animator.GetSocketSet().FindSocket( "hand_r" )->bone );

        // the humanoid defaults again, as a button
        ASSERT_TRUE( form->Press( "Humanoid" ) && "RightHand" == form->GetSocketSet().FindSocket( "hand_r" )->role && form->IsModified() );

        // leaving the mode takes the gizmos out
        ASSERT_TRUE( fixture.Workspaces().SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_FALSE( form->AreGizmosVisible() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAnimatorEffectEvents( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Effects: the Effects toggle of the Animator plays the effect of an fx.play event authored with the payload \"<id>@hand_r\" and slot 1 when the clip plays across it, and fx.stop of slot 1 ends it" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CEffectsFixture fixture( "fx_animator" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        COgreStageEffectPreview& preview = OgreEffectsOf( shell );
        CWorkbenchAnimation* animation = shell.GetAnimation();
        CORE::CString problem;
        ASSERT_TRUE( shell.OpenAsset( FxPath( "model.gltf" ) ) );
        ASSERT_TRUE( fixture.WaitWhileBusy() );
        ASSERT_TRUE( fixture.Workspaces().SwitchTo( CAnimatorWorkspace::WorkspaceId ) );
        fixture.Frames( 3 );
        CAnimatorWorkspace* animator = shell.GetAnimatorWorkspace();
        ASSERT_TRUE( animator->IsActive() && !preview.IsAnimatorEffects() );
        ASSERT_TRUE( animator->HandleAction( CAnimatorWorkspace::ActionEffects ) && preview.IsAnimatorEffects() );
        ASSERT_TRUE( preview.GetLibrary().Contains( EffectId ) );

        // a clip of two seconds with the events: play at 0.5 s into slot 1, stop of slot 1 at 1.5 s
        ASSERT_TRUE( animation->NewClip( "fxclip", 2.0f, problem ) );
        fixture.Frames( 2 );
        shell.GetTimeline()->Pause();
        ASSERT_TRUE( shell.GetTimeline()->SetTime( 500 ) );
        ASSERT_TRUE( animation->AddEvent( "fx.play", CORE::CString( EffectId ) + "@hand_r", 1, problem ) );
        ASSERT_TRUE( shell.GetTimeline()->SetTime( 1500 ) );
        ASSERT_TRUE( animation->AddEvent( "fx.stop", CORE::CString::Empty, 1, problem ) );
        ASSERT_TRUE( 2 == animation->GetAuthoring().GetEditor().GetEvents().size() );
        for ( size_t e=0; e<animation->GetAuthoring().GetEditor().GetEvents().size(); ++e )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestEffects: event " << animation->GetAuthoring().GetEditor().GetEvents()[ e ].name << " at " << animation->GetAuthoring().GetEditor().GetEvents()[ e ].time );

        // played from the start: nothing before the event, the effect after it, nothing after the stop (and its fade out)
        ASSERT_TRUE( shell.GetTimeline()->SetTime( 0 ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( 0 == preview.GetStats().playing );
        shell.GetTimeline()->Play();
        shell.GetTimeline()->Update( 300 );
        fixture.Frames( 1 );
        ASSERT_TRUE( 0 == preview.GetStats().playing );
        shell.GetTimeline()->Update( 400 );
        fixture.Frames( 1 );
        ASSERT_TRUE( preview.GetStats().playing >= 1 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestEffects: after fx.play: " << preview.DescribeStats() );
        shell.GetTimeline()->Update( 400 );
        fixture.Frames( 1 );
        ASSERT_TRUE( preview.GetStats().playing >= 1 );
        shell.GetTimeline()->Update( 300 );
        fixture.Frames( 1 );
        shell.GetTimeline()->Update( 300 );
        fixture.Frames( 1 );
        shell.GetTimeline()->Update( 100 );
        shell.GetTimeline()->Pause();
        for ( UInt32 w=0; w<200 && preview.GetStats().playing > 0; ++w )
        {
            fixture.Frames( 1 );
            MT::ThreadDelay( 10 );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestEffects: after fx.stop: " << preview.DescribeStats() );
        // the particle layer fades by letting its particles live out their lives
        ASSERT_TRUE( preview.GetStats().playing == preview.GetStats().fading );

        // scrubbed into the span between the events: the effect is there with its age
        shell.GetTimeline()->Pause();
        ASSERT_TRUE( shell.GetTimeline()->SetTime( 1000 ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( preview.GetStats().playing >= 1 );
        ASSERT_TRUE( shell.GetTimeline()->SetTime( 100 ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( 0 == preview.GetStats().playing );

        // the toggle off: the events play nothing
        ASSERT_TRUE( animator->HandleAction( CAnimatorWorkspace::ActionEffects ) && !preview.IsAnimatorEffects() );
        ASSERT_TRUE( shell.GetTimeline()->SetTime( 1000 ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( 0 == preview.GetStats().playing );
        animation->CloseClip();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchEffectsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Effects" );

    TestEffectsOpenAndHosts();
    TestEffectMeshParticles();
    TestEffectsScrub();
    TestEffectLayerEdits();
    TestEffectSaveAndReload();
    TestSocketEditor();
    TestAnimatorEffectEvents();
    RemoveParticleTemplate();
}
