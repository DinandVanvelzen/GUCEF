/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

#include <limits>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#include "TestStageBackend.h"
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#include "AssetWorkbenchLib_CIStageFrameCallback.h"
#include "AssetWorkbenchLib_CIStageObject.h"
#include "AssetWorkbenchLib_CIStageModel.h"
#include "AssetWorkbenchLib_CIStageScene.h"
#include "AssetWorkbenchLib_CIStageMaterialPreview.h"
#include "AssetWorkbenchLib_CIStageCaptureTarget.h"
#include "AssetWorkbenchLib_CIStageLineSet.h"
#include "AssetWorkbenchLib_CIStageDebugOverlay.h"
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#include "AssetWorkbenchLib_CIStageEffectsFeature.h"
#include "AssetWorkbenchLib_CIStagePreparedModel.h"
#include "AssetWorkbenchLib_CStageCapabilities.h"
#include "AssetWorkbenchLib_CWorkbenchCapabilityGate.h"
#include "AssetWorkbenchLib_CStageCameraState.h"
#include "AssetWorkbenchLib_CStageContentInfo.h"
#include "AssetWorkbenchLib_CStageSceneTree.h"
#include "AssetWorkbenchLib_CStageDecodedImage.h"
#include "AssetWorkbenchLib_CStageBoneAssignments.h"
#include "AssetWorkbenchLib_CStageLineBuilder.h"
#include "AssetWorkbenchLib_CStageVisibilityMask.h"
#include "AssetWorkbenchLib_SMeshStatistics.h"
#include "AssetWorkbenchLib_SSubMeshGeometry.h"
#include "AssetWorkbenchLib_CAssetMounter.h"
#include "AssetWorkbenchLib_CCatalogWorkspace.h"
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#include "AssetWorkbenchLib_CWorkbenchPackDecorator.h"
#include "AssetWorkbenchLib_CTextureView.h"
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#include "AssetWorkbenchLib_CBlockDecoder.h"

#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchStageSeam.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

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

/** Resource locations that record what they are asked to do */
class CRecordingLocations : public CIStageResourceLocations
{
    public:

    CRecordingLocations( void ) : m_available( true ) {}

    virtual bool IsAvailable( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_available; }
    virtual bool AddLocation( const CORE::CString& group, const CORE::CString& vfsPath, bool recursive ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_calls.push_back( "add:" + group + "|" + vfsPath + "|" + ( recursive ? "1" : "0" ) );
        m_groups.insert( group );
        return true;
    }
    virtual bool AddScopedLocation( const CORE::CString& group, const CORE::CString& area, const CORE::CString& pack ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_calls.push_back( "scoped:" + group + "|" + area + "|" + pack );
        return true;
    }
    virtual void RemoveGroup( const CORE::CString& group ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_calls.push_back( "remove:" + group );
        m_groups.erase( group );
    }
    virtual bool GroupExists( const CORE::CString& group ) const GUCEF_VIRTUAL_OVERRIDE { return m_groups.find( group ) != m_groups.end(); }
    virtual bool InitialiseGroup( const CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool Exists( const CORE::CString&, const CORE::CString& ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual void List( const CORE::CString&, const CORE::CString&, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE { names.clear(); }
    virtual bool Open( const CORE::CString&, const CORE::CString&, CORE::CDynamicBuffer& ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual UInt32 InvalidateListings( const CORE::CString& vfsPath ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_calls.push_back( "invalidate:" + vfsPath );
        return 1;
    }
    virtual UInt32 LoadMaterialScriptsNear( const CORE::CString&, const CORE::CString& ) GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual UInt32 LoadCookedMaterialScripts( const CORE::CString&, const CORE::CString&, const CORE::CString::StringVector& ) GUCEF_VIRTUAL_OVERRIDE { return 0; }

    /** What the call with this index was; empty for a call that was not made */
    CORE::CString CallAt( size_t index ) const { return index < m_calls.size() ? m_calls[ index ] : CORE::CString::Empty; }

    bool m_available;
    CORE::CString::StringVector m_calls;
    CORE::CString::StringSet m_groups;
};

/** A backend with resource locations that keep a record */
class CLocationsBackend : public CTestStageBackend
{
    public:

    explicit CLocationsBackend( const CORE::CString& target ) : CTestStageBackend( target ), m_recorded() {}

    virtual CIStageResourceLocations& GetResourceLocations( void ) GUCEF_VIRTUAL_OVERRIDE { return m_recorded; }

    CRecordingLocations m_recorded;
};

/** An image decoder that gives what it was set up with */
class CScriptedDecoder : public CIStageImageDecoder
{
    public:

    CScriptedDecoder( void ) : m_result( true ), m_reads( 0 ), m_firstReads( 0 ) {}

    virtual bool Read( const CORE::CString&, CStageDecodedImage& image, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_reads;
        image = m_image;
        problem = m_problem;
        return m_result;
    }

    virtual bool ReadFirstPicture( const CORE::CString&, CStageDecodedImage& image, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_firstReads;
        image = m_image;
        problem = m_problem;
        return m_result;
    }

    bool m_result;
    CStageDecodedImage m_image;
    CORE::CString m_problem;
    UInt32 m_reads;
    UInt32 m_firstReads;
};

/** The facts of a decoded picture of 4 x 4 pixels */
void
SetFacts( CStageDecodedImage& image, const char* formatName, bool compressed )
{
    image.SetFormatName( formatName );
    image.SetSize( 4, 4 );
    image.SetMemoryBytes( 123 );
    image.SetMipLevelCount( 3 );
    image.SetCompressed( compressed );
    image.SetHasAlpha( true );
}

/** A pixel map of 8 bit RGBA of one colour */
IMAGE::TPixelMapPtr
MakeRgbaMap( UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b )
{
    IMAGE::TPixelMapPtr map( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( map->GetDataPtr() );
    for ( UInt32 i=0; i<width*height; ++i )
    {
        data[ i * 4 ] = r;
        data[ i * 4 + 1 ] = g;
        data[ i * 4 + 2 ] = b;
        data[ i * 4 + 3 ] = 255;
    }
    return map;
}

/** Records the events of a registry, and whether the backend of the event can still be found when it is told */
class CRegistryWatcher : public CORE::CObserver
{
    public:

    UInt32 registeredCount;
    UInt32 unregisteringCount;
    CORE::CString lastRegistered;
    CORE::CString lastUnregistering;
    bool foundWhileUnregistering;

    explicit CRegistryWatcher( CWorkbenchStageBackendRegistry& registry )
        : CORE::CObserver(), registeredCount( 0 ), unregisteringCount( 0 ), lastRegistered(), lastUnregistering(), foundWhileUnregistering( false ), m_registry( registry )
    {
        SubscribeTo( &registry, CWorkbenchStageBackendRegistry::BackendRegisteredEvent );
        SubscribeTo( &registry, CWorkbenchStageBackendRegistry::BackendUnregisteringEvent );
    }

    virtual ~CRegistryWatcher() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::TCloneableString* target = dynamic_cast< const CORE::TCloneableString* >( eventData );
        const CORE::CString text = GUCEF_NULL == target ? CORE::CString::Empty : target->GetData();
        if ( id == CWorkbenchStageBackendRegistry::BackendRegisteredEvent )
        {
            ++registeredCount;
            lastRegistered = text;
        }
        else
        if ( id == CWorkbenchStageBackendRegistry::BackendUnregisteringEvent )
        {
            ++unregisteringCount;
            lastUnregistering = text;
            foundWhileUnregistering = GUCEF_NULL != m_registry.TryGet( text );
        }
    }

    private:

    CWorkbenchStageBackendRegistry& m_registry;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestRegistryOneBackendPerTarget( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage backend registry: it holds one backend per cook target, backends of other targets coexist, a second backend for a target and a backend without a target are refused" )
    try
    {
        CWorkbenchStageBackendRegistry registry;
        CTestStageBackend ogre( "ogre" );
        CTestStageBackend ogreNext( "ogrenext" );
        CTestStageBackend second( "ogre" );
        CTestStageBackend nameless( "" );

        ASSERT_TRUE( 0 == registry.GetBackendCount() );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGet( "ogre" ) );

        ASSERT_TRUE( registry.Register( ogre ) );
        ogreNext.SetCapturesUsable( false );
        ASSERT_TRUE( registry.Register( ogreNext ) );
        ASSERT_TRUE( 2 == registry.GetBackendCount() );

        ASSERT_FALSE( registry.Register( second ) );    // the target has a backend
        ASSERT_FALSE( registry.Register( ogre ) );      // the same backend twice
        ASSERT_FALSE( registry.Register( nameless ) );  // no cook target
        ASSERT_TRUE( 2 == registry.GetBackendCount() );

        ASSERT_TRUE( &ogre == registry.TryGet( "ogre" ) );
        ASSERT_TRUE( &ogreNext == registry.TryGet( "ogrenext" ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGet( "other" ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGet( "" ) );

        // the backend answers through the registry
        CORE::CString problem;
        CIWorkbenchStageBackend* found = registry.TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != found );
        ASSERT_TRUE( found->CheckUsable( STAGEUSE_WINDOWS, problem ) );
        ASSERT_FALSE( found->CheckUsable( STAGEUSE_CAPTURES, problem ) );
        ASSERT_TRUE( problem.Length() > 0 );
        ASSERT_TRUE( "ogrenext" == found->GetCookTarget() );

        // an unregistered backend that has the name of a registered one does not take its place
        ASSERT_FALSE( registry.Unregister( second ) );
        ASSERT_TRUE( &ogre == registry.TryGet( "ogre" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRegistryTargetsAndUnregister( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage backend registry: it lists the targets in the order they registered, a backend that unregistered is gone and its target can have another backend" )
    try
    {
        CWorkbenchStageBackendRegistry registry;
        CTestStageBackend a( "ogrenext" );
        CTestStageBackend b( "ogre" );
        CTestStageBackend c( "third" );

        CORE::CString::StringVector targets;
        registry.GetTargets( targets );
        ASSERT_TRUE( targets.empty() );

        ASSERT_TRUE( registry.Register( a ) );
        ASSERT_TRUE( registry.Register( b ) );
        ASSERT_TRUE( registry.Register( c ) );
        registry.GetTargets( targets );
        ASSERT_TRUE( 3 == targets.size() && "ogrenext" == targets[ 0 ] && "ogre" == targets[ 1 ] && "third" == targets[ 2 ] );

        ASSERT_TRUE( registry.Unregister( b ) );
        ASSERT_FALSE( registry.Unregister( b ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGet( "ogre" ) );
        ASSERT_TRUE( 2 == registry.GetBackendCount() );
        registry.GetTargets( targets );
        ASSERT_TRUE( 2 == targets.size() && "ogrenext" == targets[ 0 ] && "third" == targets[ 1 ] );

        // the target is free again
        CTestStageBackend replacement( "ogre" );
        ASSERT_TRUE( registry.Register( replacement ) );
        ASSERT_TRUE( &replacement == registry.TryGet( "ogre" ) );
        registry.GetTargets( targets );
        ASSERT_TRUE( 3 == targets.size() && "ogre" == targets[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRegistryEvents( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage backend registry: it sends BackendRegisteredEvent and BackendUnregisteringEvent with the cook target, the backend is still found while the second one is handled, and a refusal sends nothing" )
    try
    {
        CWorkbenchStageBackendRegistry registry;
        CRegistryWatcher watcher( registry );
        CTestStageBackend ogre( "ogre" );
        CTestStageBackend duplicate( "ogre" );

        ASSERT_TRUE( registry.Register( ogre ) );
        ASSERT_TRUE( 1 == watcher.registeredCount && "ogre" == watcher.lastRegistered );
        ASSERT_TRUE( 0 == watcher.unregisteringCount );

        ASSERT_FALSE( registry.Register( duplicate ) );
        ASSERT_FALSE( registry.Unregister( duplicate ) );
        ASSERT_TRUE( 1 == watcher.registeredCount && 0 == watcher.unregisteringCount );

        ASSERT_TRUE( registry.Unregister( ogre ) );
        ASSERT_TRUE( 1 == watcher.unregisteringCount && "ogre" == watcher.lastUnregistering );
        ASSERT_TRUE( watcher.foundWhileUnregistering );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGet( "ogre" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestWorkbenchGlobalRegistry( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Workbench global: it is made on first use, holds the one registry of the library, and a backend registered there is found again" )
    try
    {
        CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
        ASSERT_TRUE( GUCEF_NULL != global );
        ASSERT_TRUE( global == CWorkbenchGlobal::Instance() );
        ASSERT_TRUE( global == CWorkbenchGlobal::InstanceIfCreated() );

        CWorkbenchStageBackendRegistry& registry = global->GetStageBackendRegistry();
        ASSERT_TRUE( &registry == &CWorkbenchGlobal::Instance()->GetStageBackendRegistry() );

        CTestStageBackend seam( "seam-global-test" );
        ASSERT_TRUE( registry.Register( seam ) );
        ASSERT_TRUE( &seam == CWorkbenchGlobal::Instance()->GetStageBackendRegistry().TryGet( "seam-global-test" ) );
        ASSERT_FALSE( registry.Register( seam ) );
        ASSERT_TRUE( registry.Unregister( seam ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGet( "seam-global-test" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCapabilityGateModes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Capability gate: a mode and a display mode that need a capability are offered only to a target that has it, the others always, and the answer names the target and the flag" )
    try
    {
        CTestStageBackend none( "ogrenext" );
        CTestStageBackend all( "ogre" );
        all.Capabilities().SetAll();
        CORE::CString message;

        // a window without a line offers everything
        ASSERT_TRUE( CWorkbenchCapabilityGate::IsWorkspaceAvailable( GUCEF_NULL, "effects", message ) && message.IsNULLOrEmpty() );
        ASSERT_TRUE( CWorkbenchCapabilityGate::Has( GUCEF_NULL, CStageCapabilities::CAPABILITY_SHADOWS ) );

        // the modes that need none are offered to a target without capabilities
        const char* const free[] = { "catalog", "import", "photobooth", "unknown" };
        for ( UInt32 i=0; i<sizeof( free ) / sizeof( free[ 0 ] ); ++i )
        {
            ASSERT_TRUE( CWorkbenchCapabilityGate::IsWorkspaceAvailable( &none, free[ i ], message ) && message.IsNULLOrEmpty() );
            CStageCapabilities::ECapability needed = CStageCapabilities::CAPABILITY_COUNT;
            ASSERT_FALSE( CWorkbenchCapabilityGate::GetWorkspaceRequirement( free[ i ], needed ) );
        }

        // the modes that do
        const char* const gated[] = { "animator", "rigging", "effects" };
        const CStageCapabilities::ECapability needs[] = { CStageCapabilities::CAPABILITY_POSEEDITING, CStageCapabilities::CAPABILITY_POSEEDITING, CStageCapabilities::CAPABILITY_EFFECTS };
        for ( UInt32 i=0; i<3; ++i )
        {
            CStageCapabilities::ECapability needed = CStageCapabilities::CAPABILITY_COUNT;
            ASSERT_TRUE( CWorkbenchCapabilityGate::GetWorkspaceRequirement( gated[ i ], needed ) && needs[ i ] == needed );
            ASSERT_FALSE( CWorkbenchCapabilityGate::IsWorkspaceAvailable( &none, gated[ i ], message ) );
            ASSERT_TRUE( CORE::CString( "the mode " ) + gated[ i ] + " is not available for target ogrenext: it lacks " + CStageCapabilities::GetName( needs[ i ] ) == message );
            ASSERT_TRUE( CWorkbenchCapabilityGate::IsWorkspaceAvailable( &all, gated[ i ], message ) && message.IsNULLOrEmpty() );
            CTestStageBackend one( "ogrenext" );
            one.Capabilities().Set( needs[ i ], true );
            ASSERT_TRUE( CWorkbenchCapabilityGate::IsWorkspaceAvailable( &one, gated[ i ], message ) );
        }

        // the display mode of the weight colours
        for ( Int32 mode=0; mode<(Int32) STAGEDISPLAYMODE_COUNT; ++mode )
        {
            const EStageDisplayMode displayMode = static_cast< EStageDisplayMode >( mode );
            const bool weights = STAGEDISPLAYMODE_WEIGHT_COLOURS == displayMode;
            ASSERT_TRUE( weights != CWorkbenchCapabilityGate::IsDisplayModeAvailable( &none, displayMode, "Bone weights", message ) );
            ASSERT_TRUE( weights == !message.IsNULLOrEmpty() );
            ASSERT_TRUE( !weights || "the display mode Bone weights is not available for target ogrenext: it lacks skinWeightDisplay" == message );
            ASSERT_TRUE( CWorkbenchCapabilityGate::IsDisplayModeAvailable( &all, displayMode, "Bone weights", message ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCapabilityGateTools( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Capability gate: a tool call runs for the target of the main window when the target has what the tool needs, a cookTarget of another loaded target says it has no window, one that is not loaded says so" )
    try
    {
        CWorkbenchStageBackendRegistry registry;
        CTestStageBackend ogre( "ogre" );
        CTestStageBackend ogreNext( "ogrenext" );
        ogre.Capabilities().SetAll();
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogreNext ) );
        CORE::CDataNode noArguments( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        CORE::CString message;

        const char* const posing[] = { "rig_edit", "rig_pose_test", "rig_undo", "rig_redo", "rig_save", "clip_preview", "clip_edit" };
        for ( UInt32 i=0; i<sizeof( posing ) / sizeof( posing[ 0 ] ); ++i )
        {
            ASSERT_TRUE( CWorkbenchCapabilityGate::CheckToolCall( &ogre, &registry, posing[ i ], noArguments, message ) && message.IsNULLOrEmpty() );
            ASSERT_FALSE( CWorkbenchCapabilityGate::CheckToolCall( &ogreNext, &registry, posing[ i ], noArguments, message ) );
            ASSERT_TRUE( CORE::CString( "the tool " ) + posing[ i ] + " is not available for target ogrenext: it lacks poseEditing" == message );
        }
        // the tools that read or that need no stage capability
        const char* const open[] = { "session_info", "asset_open", "mode_set", "mesh_reduce", "selection_get", "selection_set", "view_capture", "rig_inspect", "rig_check", "rig_mapping_get", "changes_list", "clip_search", "clip_generate", "clip_retarget", "clip_check", "clip_save" };
        for ( UInt32 i=0; i<sizeof( open ) / sizeof( open[ 0 ] ); ++i )
        {
            ASSERT_TRUE( CWorkbenchCapabilityGate::CheckToolCall( &ogreNext, &registry, open[ i ], noArguments, message ) && message.IsNULLOrEmpty() );
        }

        // the target of the call
        CORE::CDataNode own( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        own.SetAttribute( "cookTarget", "OgreNext" );
        ASSERT_TRUE( CWorkbenchCapabilityGate::CheckToolCall( &ogreNext, &registry, "view_capture", own, message ) );
        ASSERT_FALSE( CWorkbenchCapabilityGate::CheckToolCall( &ogre, &registry, "view_capture", own, message ) );
        ASSERT_TRUE( "target ogrenext has no window in this workbench: the main window shows ogre" == message );
        CORE::CDataNode missing( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        missing.SetAttribute( "cookTarget", "other" );
        ASSERT_FALSE( CWorkbenchCapabilityGate::CheckToolCall( &ogre, &registry, "view_capture", missing, message ) );
        ASSERT_TRUE( CWorkbenchCapabilityGate::MakeTargetNotLoadedMessage( "other" ) == message && "target other is not loaded in this workbench" == message );
        ASSERT_FALSE( CWorkbenchCapabilityGate::CheckToolCall( &ogre, GUCEF_NULL, "view_capture", missing, message ) );
        // an empty value is no choice
        CORE::CDataNode empty( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        empty.SetAttribute( "cookTarget", "" );
        ASSERT_TRUE( CWorkbenchCapabilityGate::CheckToolCall( &ogre, &registry, "view_capture", empty, message ) );
        // a window without a line runs every tool
        ASSERT_TRUE( CWorkbenchCapabilityGate::CheckToolCall( GUCEF_NULL, &registry, "rig_edit", noArguments, message ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCapabilities( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage capabilities: flags are set and cleared one by one, copy and compare, and every flag has its own name" )
    try
    {
        CStageCapabilities none;
        ASSERT_TRUE( 0 == none.GetCount() );
        for ( Int32 i=0; i<(Int32) CStageCapabilities::CAPABILITY_COUNT; ++i )
            ASSERT_FALSE( none.Has( (CStageCapabilities::ECapability) i ) );

        CStageCapabilities caps;
        caps.Set( CStageCapabilities::CAPABILITY_SHADOWS, true );
        caps.Set( CStageCapabilities::CAPABILITY_FORCEDLOD, true );
        ASSERT_TRUE( caps.Has( CStageCapabilities::CAPABILITY_SHADOWS ) && caps.Has( CStageCapabilities::CAPABILITY_FORCEDLOD ) );
        ASSERT_FALSE( caps.Has( CStageCapabilities::CAPABILITY_EFFECTS ) );
        ASSERT_TRUE( 2 == caps.GetCount() );
        ASSERT_TRUE( caps != none );

        CStageCapabilities copy( caps );
        ASSERT_TRUE( copy == caps );
        copy.Set( CStageCapabilities::CAPABILITY_SHADOWS, false );
        ASSERT_TRUE( copy != caps && 1 == copy.GetCount() );

        CStageCapabilities all;
        all.SetAll();
        ASSERT_TRUE( (UInt32) CStageCapabilities::CAPABILITY_COUNT == all.GetCount() );
        all.Clear();
        ASSERT_TRUE( all == none );

        // a value that is no flag changes nothing
        caps.Set( CStageCapabilities::CAPABILITY_COUNT, true );
        ASSERT_TRUE( 2 == caps.GetCount() && !caps.Has( CStageCapabilities::CAPABILITY_COUNT ) );

        GUCEF::set< CORE::CString > names;
        for ( Int32 i=0; i<(Int32) CStageCapabilities::CAPABILITY_COUNT; ++i )
        {
            const CORE::CString name = CStageCapabilities::GetName( (CStageCapabilities::ECapability) i );
            ASSERT_TRUE( name.Length() > 0 );
            names.insert( name );
        }
        ASSERT_TRUE( names.size() == (size_t) CStageCapabilities::CAPABILITY_COUNT );
        ASSERT_TRUE( "directSourceImport" == CORE::CString( CStageCapabilities::GetName( CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT ) ) );
        ASSERT_TRUE( "forcedLod" == CORE::CString( CStageCapabilities::GetName( CStageCapabilities::CAPABILITY_FORCEDLOD ) ) );
        ASSERT_TRUE( 0 == CORE::CString( CStageCapabilities::GetName( CStageCapabilities::CAPABILITY_COUNT ) ).Length() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestValueClasses( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage value classes: the camera state, the content info, the scene tree, the decoded image, the vertex colours and the bone assignments copy and compare" )
    try
    {
        // the camera state
        CStageCameraState camera;
        ASSERT_TRUE( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE == camera.GetProjection() );
        camera.SetPosition( MATH::CTVector3D< Float32 >( 1.0f, 2.0f, 3.0f ) );
        camera.SetFieldOfViewDegrees( 45.0f );
        camera.SetNearClip( 0.1f );
        camera.SetFarClip( 500.0f );
        camera.SetProjection( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC );
        camera.SetOrthoHeight( 8.0f );
        CStageCameraState cameraCopy( camera );
        ASSERT_TRUE( cameraCopy == camera && !( cameraCopy != camera ) );
        ASSERT_TRUE( 2.0f == cameraCopy.GetPosition().y && 8.0f == cameraCopy.GetOrthoHeight() && 500.0f == cameraCopy.GetFarClip() );
        cameraCopy.SetNearClip( 0.2f );
        ASSERT_TRUE( cameraCopy != camera );
        ASSERT_TRUE( camera != CStageCameraState() );

        // the content info
        CStageContentInfo info;
        ASSERT_TRUE( ASSETCONVERTER::ASSETKIND_OTHER == info.GetKind() && !info.HasBounds() && 0 == info.GetMeshCount() );
        SMeshStatistics statistics;
        statistics.vertexCount = 24;
        statistics.triangleCount = 12;
        statistics.materialNames.push_back( "Wood" );
        info.SetKind( ASSETCONVERTER::ASSETKIND_MODEL );
        info.SetHasBounds( true );
        info.SetBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( -1.0f, -1.0f, -1.0f ), MATH::CTPoint3D< Float32 >( 1.0f, 2.0f, 3.0f ) ) );
        info.SetMeshCount( 1 );
        info.SetStatistics( statistics );
        info.SetPictureSize( 64, 32 );
        CStageContentInfo infoCopy( info );
        ASSERT_TRUE( infoCopy == info && 64 == infoCopy.GetPictureWidth() && 32 == infoCopy.GetPictureHeight() );
        ASSERT_TRUE( 24 == infoCopy.GetStatistics().vertexCount && 1 == infoCopy.GetStatistics().materialNames.size() );
        infoCopy.SetMeshCount( 2 );
        ASSERT_TRUE( infoCopy != info );
        statistics.materialNames.push_back( "Stone" );
        CStageContentInfo infoOther( info );
        infoOther.SetStatistics( statistics );
        ASSERT_TRUE( infoOther != info );

        // the scene tree
        CStageSceneTree tree;
        CStageSceneNodeInfo root;
        root.SetId( 1 );
        root.SetName( "Root" );
        CStageSceneNodeInfo child;
        child.SetId( 2 );
        child.SetParentId( 1 );
        child.SetName( "Crate" );
        MATH::CTTransform3D< Float32 > placement;
        placement.position = MATH::CTVector3D< Float32 >( 0.0f, 1.5f, 0.0f );
        child.SetLocalTransform( placement );
        CStageSceneObjectInfo entity;
        entity.SetKind( CStageSceneObjectInfo::KIND_ENTITY );
        entity.SetName( "CrateEntity" );
        entity.SetMeshName( "crate.mesh" );
        CORE::CString::StringVector materials;
        materials.push_back( "CrateMaterial" );
        entity.SetMaterialNames( materials );
        child.AddObject( entity );
        tree.AddNode( root );
        tree.AddNode( child );
        ASSERT_TRUE( 2 == tree.GetNodeCount() && 1 == tree.GetObjectCount() );
        ASSERT_TRUE( GUCEF_NULL != tree.FindNode( 2 ) && "Crate" == tree.FindNode( 2 )->GetName() );
        ASSERT_TRUE( GUCEF_NULL == tree.FindNode( 9 ) && GUCEF_NULL == tree.GetNodeByIndex( 2 ) );
        CStageSceneTree::TIdVector ids;
        tree.GetChildIds( (UInt32) CStageSceneNodeInfo::NoNodeId, ids );
        ASSERT_TRUE( 1 == ids.size() && 1 == ids[ 0 ] );
        tree.GetChildIds( 1, ids );
        ASSERT_TRUE( 1 == ids.size() && 2 == ids[ 0 ] );
        tree.GetChildIds( 2, ids );
        ASSERT_TRUE( ids.empty() );
        CStageSceneTree treeCopy( tree );
        ASSERT_TRUE( treeCopy == tree );
        ASSERT_TRUE( 1.5f == treeCopy.FindNode( 2 )->GetLocalTransform().position.y );
        ASSERT_TRUE( "crate.mesh" == treeCopy.FindNode( 2 )->GetObjects()[ 0 ].GetMeshName() );
        treeCopy.Clear();
        ASSERT_TRUE( 0 == treeCopy.GetNodeCount() && treeCopy != tree );

        // the decoded image
        CStageDecodedImage image;
        image.SetFormatName( "PF_DXT1" );
        image.SetSize( 4, 4 );
        image.SetCompressed( true );
        const UInt8 block[ 8 ] = { 1, 2, 3, 4, 5, 6, 7, 8 };
        image.SetBlocks( STAGEBLOCKFORMAT_BC1, 4, 4, block, 8 );
        ASSERT_FALSE( image.HasFrames() );
        IMAGE::CImage made;
        ASSERT_FALSE( image.MakeImage( made ) );
        CStageDecodedImage imageCopy( image );
        ASSERT_TRUE( imageCopy == image && STAGEBLOCKFORMAT_BC1 == imageCopy.GetBlockFormat() && 8 == imageCopy.GetBlocks().size() && 8 == imageCopy.GetBlocks()[ 7 ] );
        imageCopy.SetBlocks( STAGEBLOCKFORMAT_BC1, 4, 4, block, 7 );
        ASSERT_TRUE( imageCopy != image );
        imageCopy.Clear();
        ASSERT_TRUE( imageCopy == CStageDecodedImage() && imageCopy != image );

        // the bone assignments
        CStageBoneAssignments bones;
        bones.Reset( 3, 4 );
        ASSERT_TRUE( 3 == bones.GetVertexCount() && 4 == bones.GetInfluencesPerVertex() && 12 == bones.GetJoints().size() && 12 == bones.GetWeights().size() );
        ASSERT_TRUE( bones.SetInfluence( 2, 1, 7, 0.25f ) );
        ASSERT_FALSE( bones.SetInfluence( 3, 0, 1, 1.0f ) );
        ASSERT_FALSE( bones.SetInfluence( 0, 4, 1, 1.0f ) );
        ASSERT_TRUE( 7 == bones.GetJoint( 2, 1 ) && 0.25f == bones.GetWeight( 2, 1 ) && 0 == bones.GetJoint( 9, 9 ) && 0.0f == bones.GetWeight( 9, 9 ) );
        ASSERT_TRUE( 7 == bones.GetJoints()[ 2 * 4 + 1 ] );
        CStageBoneAssignments bonesCopy( bones );
        ASSERT_TRUE( bonesCopy == bones );
        bonesCopy.SetInfluence( 2, 1, 7, 0.5f );
        ASSERT_TRUE( bonesCopy != bones );

        // the mesh facts start at zero
        SMeshStatistics zero;
        ASSERT_TRUE( 0 == zero.vertexCount && 0 == zero.textureMemory && !zero.hasSkeleton && 0.0f == zero.boundsMax[ 2 ] && zero.materialNames.empty() );
        SSubMeshGeometry geometry;
        ASSERT_TRUE( 0 == geometry.vertexCount && geometry.positions.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMounterResourceLocations( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage seam: a mounter makes, extends and drops its resource groups through the resource locations it is given, and makes none while they are not available" )
    try
    {
        const CORE::CString dir = MakeCleanTestDir( "stageseammount" );
        ASSERT_TRUE( WriteTestFile( dir + "/Textures/pic.png", "not a picture" ) && WriteTestFile( dir + "/readme.txt", "text" ) );
        CRecordingLocations locations;
        CAssetMounter mounter( locations );
        ASSERT_TRUE( &mounter.GetResourceLocations() == &locations );
        ASSERT_TRUE( mounter.Mount( "avseam", dir ) );

        // no engine: no group, nothing asked
        locations.m_available = false;
        CORE::CString relative;
        ASSERT_TRUE( mounter.GetResourceGroup( "avseam/Textures/pic.png", relative ).IsNULLOrEmpty() );
        ASSERT_TRUE( locations.m_calls.empty() );

        // the group has the mount and the folder with assets as places; it is made once
        locations.m_available = true;
        const CORE::CString group = mounter.GetResourceGroup( "avseam/Textures/pic.png", relative );
        ASSERT_TRUE( "AssetWorkbench/avseam" == group && "Textures/pic.png" == relative );
        ASSERT_TRUE( 3 == locations.m_calls.size() );
        ASSERT_TRUE( "remove:AssetWorkbench/avseam" == locations.CallAt( 0 ) );
        ASSERT_TRUE( "add:AssetWorkbench/avseam|avseam|1" == locations.CallAt( 1 ) );
        ASSERT_TRUE( "add:AssetWorkbench/avseam|avseam/Textures|0" == locations.CallAt( 2 ) );
        ASSERT_TRUE( group == mounter.GetResourceGroup( "avseam/readme.txt", relative ) && 3 == locations.m_calls.size() );

        // places of the group: a folder of the mount, a scoped place; a path outside of the mounts has no group
        locations.m_calls.clear();
        ASSERT_TRUE( mounter.AddResourceLocation( "avseam/Textures", group ) );
        ASSERT_TRUE( 1 == locations.m_calls.size() && "add:AssetWorkbench/avseam|avseam/Textures|1" == locations.CallAt( 0 ) );
        locations.m_calls.clear();
        ASSERT_TRUE( mounter.AddScopedResourceLocation( "avseam", "Textures" ) );
        ASSERT_TRUE( 1 == locations.m_calls.size() && "scoped:AssetWorkbench/avseam|avseam|Textures" == locations.CallAt( 0 ) );
        locations.m_calls.clear();
        ASSERT_FALSE( mounter.AddResourceLocation( "elsewhere", CORE::CString::Empty ) );
        ASSERT_TRUE( locations.m_calls.empty() );

        // the listings are told, a group that is invalidated is made again at the next use, and unmounting drops the group
        ASSERT_TRUE( 1 == mounter.InvalidateArchiveListings( "avseam" ) && "invalidate:avseam" == locations.CallAt( 0 ) );
        locations.m_calls.clear();
        ASSERT_TRUE( mounter.InvalidateResourceGroup( "avseam/readme.txt" ) );
        ASSERT_TRUE( 2 == locations.m_calls.size() && "invalidate:avseam" == locations.CallAt( 0 ) && "remove:AssetWorkbench/avseam" == locations.CallAt( 1 ) );
        ASSERT_TRUE( group == mounter.GetResourceGroup( "avseam/readme.txt", relative ) && locations.GroupExists( group ) );
        locations.m_calls.clear();
        mounter.UnmountAll();
        ASSERT_TRUE( 1 == locations.m_calls.size() && "remove:AssetWorkbench/avseam" == locations.CallAt( 0 ) && !locations.GroupExists( group ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMounterGroupsOfAnotherBackend( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Asset mounter: a group that was made known to the backend of another cook target goes from both when the mount goes or is invalidated, and is made again from the content that is mounted then; a backend that is gone is not asked" )
    try
    {
        const CORE::CString firstDir = MakeCleanTestDir( "stageseamshare1" );
        const CORE::CString secondDir = MakeCleanTestDir( "stageseamshare2" );
        ASSERT_TRUE( WriteTestFile( firstDir + "/Textures/pic.png", "one" ) && WriteTestFile( secondDir + "/Other/pic.png", "two" ) );
        CWorkbenchStageBackendRegistry& registry = CWorkbenchGlobal::Instance()->GetStageBackendRegistry();
        CRecordingLocations locations;
        CLocationsBackend other( "mountertest" );
        ASSERT_TRUE( registry.Register( other ) );
        CAssetMounter mounter( locations );
        ASSERT_TRUE( mounter.Mount( "avshare", firstDir ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avshare/Textures/pic.png", relative );

        // shown in both
        ASSERT_FALSE( mounter.EnsureGroupIn( other, "AssetWorkbench/nowhere" ) );
        ASSERT_TRUE( mounter.EnsureGroupIn( other, group ) && other.m_recorded.GroupExists( group ) );
        ASSERT_TRUE( "add:AssetWorkbench/avshare|avshare/Textures|0" == other.m_recorded.CallAt( 1 ) );
        ASSERT_TRUE( 2 == mounter.InvalidateArchiveListings( "avshare" ) );

        // new files in the mount: made again in both at the next use
        ASSERT_TRUE( mounter.InvalidateResourceGroup( "avshare/Textures/pic.png" ) );
        ASSERT_FALSE( locations.GroupExists( group ) || other.m_recorded.GroupExists( group ) );
        ASSERT_TRUE( group == mounter.GetResourceGroup( "avshare/Textures/pic.png", relative ) && mounter.EnsureGroupIn( other, group ) );

        // the mount goes and comes back with other content
        mounter.UnmountAll();
        ASSERT_FALSE( locations.GroupExists( group ) || other.m_recorded.GroupExists( group ) );
        other.m_recorded.m_calls.clear();
        ASSERT_TRUE( mounter.Mount( "avshare", secondDir ) );
        ASSERT_TRUE( group == mounter.GetResourceGroup( "avshare/Other/pic.png", relative ) && mounter.EnsureGroupIn( other, group ) );
        ASSERT_TRUE( 2 == other.m_recorded.m_calls.size() && "add:AssetWorkbench/avshare|avshare/Other|0" == other.m_recorded.CallAt( 1 ) );

        // the plugin of the other backend unloaded
        ASSERT_TRUE( registry.Unregister( other ) );
        other.m_recorded.m_calls.clear();
        mounter.UnmountAll();
        ASSERT_TRUE( !locations.GroupExists( group ) && other.m_recorded.m_calls.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestConversionTextsPerTarget( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Conversion texts: the command, the label of a row and the title of the viewer name the engine of the cook target" )
    try
    {
        ASSERT_TRUE( "Convert for Ogre" == CCookedOutputResolver::GetConvertCommandText( "ogre" ) && "Convert for OgreNext" == CCookedOutputResolver::GetConvertCommandText( "ogrenext" ) );
        ASSERT_TRUE( "quick look, not converted; use Convert for OgreNext" == CCatalogWorkspace::GetBriefSourceDescription( "quick look: built in memory; cooked output: none (not cooked), use Convert for OgreNext" ) );
        ASSERT_TRUE( "quick look, not converted; use Convert for Ogre; Prefer cooked output is off" ==
                     CCatalogWorkspace::GetBriefSourceDescription( "quick look, use Convert for Ogre; Prefer cooked output is off" ) );
        ASSERT_TRUE( "quick look, not converted" == CCatalogWorkspace::GetBriefSourceDescription( "quick look: loaded at run time" ) );
        CWorkbenchPackDecorator::TModelInfo info;
        info.state = CWorkbenchPackDecorator::MODELSTATE_CURRENT;
        ASSERT_TRUE( "Ogre" == CWorkbenchPackDecorator::GetModelBadgeText( info, "ogre" ) && "OgreNext" == CWorkbenchPackDecorator::GetModelBadgeText( info, "ogrenext" ) );
        ASSERT_TRUE( CWorkbenchPackDecorator::GetModelTooltip( info, "ogrenext" ).HasSubstr( "Converted for OgreNext and current" ) >= 0 );
        info.state = CWorkbenchPackDecorator::MODELSTATE_NOT_CONVERTED;
        ASSERT_TRUE( CWorkbenchPackDecorator::GetModelTooltip( info, "ogre" ).HasSubstr( "Not converted for Ogre:" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestTextureViewDecoders( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage seam: a texture view and the picture reader take what any image decoder makes of a file: pictures, blocks of a block format, facts without pixels, a reason, a failure" )
    try
    {
        // pictures: every level of every frame, the facts as the decoder gives them
        CScriptedDecoder decoder;
        SetFacts( decoder.m_image, "PF_FAKE", false );
        IMAGE::CImage::TMipMapList levels;
        levels.push_back( MakeRgbaMap( 4, 4, 10, 20, 30 ) );
        levels.push_back( MakeRgbaMap( 2, 2, 40, 50, 60 ) );
        IMAGE::CImage::TFrameList frames;
        frames.push_back( levels );
        decoder.m_image.SetFrames( frames );
        CTextureView view;
        ASSERT_TRUE( view.Load( decoder, "fake/pic.png" ) && view.IsLoaded() && 1 == decoder.m_reads && 0 == decoder.m_firstReads );
        ASSERT_TRUE( view.GetInfo().displayable && CORE::CString( "PF_FAKE" ) == view.GetInfo().formatName && 4 == view.GetInfo().width && 3 == view.GetInfo().mipLevels );
        ASSERT_TRUE( 123 == view.GetInfo().memoryBytes && view.GetInfo().hasAlpha && !view.GetInfo().isCompressed && view.GetInfo().note.IsNULLOrEmpty() );
        ASSERT_TRUE( GUCEF_NULL != view.GetImage() && 1 == view.GetImage()->GetFrameCount() && 2 == view.GetImage()->GetMipmapLevels( 0 ) );
        ASSERT_TRUE( PixelIs( view.GetFirstPixelMap(), 1, 1, 10, 20, 30, 0 ) );
        IMAGE::TPixelMapPtr pixels;
        CORE::CString problem;
        ASSERT_TRUE( CWorkbenchImageReader::ReadPixelMap( decoder, "fake/pic.png", pixels, problem ) && 1 == decoder.m_firstReads );
        ASSERT_TRUE( PixelIs( pixels, 3, 3, 10, 20, 30, 0 ) );

        // a picture that is no RGBA with 8 bits is given as that
        IMAGE::TPixelMapPtr rgb( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 2, IMAGE::PSF_RGB, GUCEF::DATATYPE_UINT8 ) );
        UInt8* rgbData = static_cast< UInt8* >( rgb->GetDataPtr() );
        for ( UInt32 i=0; i<4; ++i )
        {
            rgbData[ i * 3 ] = 1; rgbData[ i * 3 + 1 ] = 2; rgbData[ i * 3 + 2 ] = 3;
        }
        IMAGE::CImage::TMipMapList rgbLevels;
        rgbLevels.push_back( rgb );
        IMAGE::CImage::TFrameList rgbFrames;
        rgbFrames.push_back( rgbLevels );
        decoder.m_image.SetFrames( rgbFrames );
        ASSERT_TRUE( CWorkbenchImageReader::ReadPixelMap( decoder, "fake/rgb.png", pixels, problem ) );
        ASSERT_TRUE( IMAGE::PSF_RGBA == pixels->GetPixelStorageFormat() && PixelIs( pixels, 1, 1, 1, 2, 3, 0 ) );
        UInt8 pixel[ 4 ];
        GetPixel( pixels, 0, 0, pixel );
        ASSERT_TRUE( 255 == pixel[ 3 ] );

        // blocks of a block format are decoded: all sixteen pixels of a BC1 block with one colour
        CScriptedDecoder blocks;
        SetFacts( blocks.m_image, "PF_BLOCKS", true );
        const UInt8 bc1[ 8 ] = { 0x00, 0xF8, 0x00, 0xF8, 0, 0, 0, 0 };
        blocks.m_image.SetBlocks( STAGEBLOCKFORMAT_BC1, 4, 4, bc1, sizeof( bc1 ) );
        ASSERT_TRUE( view.Load( blocks, "fake/block.dds" ) && view.GetInfo().displayable && view.GetInfo().isCompressed );
        ASSERT_TRUE( 1 == view.GetImage()->GetFrameCount() && 1 == view.GetImage()->GetMipmapLevels( 0 ) && PixelIs( view.GetFirstPixelMap(), 2, 2, 255, 0, 0, 0 ) );
        ASSERT_TRUE( CWorkbenchImageReader::ReadPixelMap( blocks, "fake/block.dds", pixels, problem ) && PixelIs( pixels, 0, 3, 255, 0, 0, 0 ) );

        // another compressed format gives the facts and no picture
        CScriptedDecoder other;
        SetFacts( other.m_image, "PF_OTHER", true );
        other.m_image.SetBlocks( STAGEBLOCKFORMAT_OTHER, 4, 4, GUCEF_NULL, 0 );
        ASSERT_TRUE( view.Load( other, "fake/other.ktx" ) && view.IsLoaded() && !view.GetInfo().displayable && GUCEF_NULL == view.GetImage() );
        ASSERT_TRUE( view.GetInfo().note.HasSubstr( "PF_OTHER is not decoded for display" ) >= 0 && 4 == view.GetInfo().width );
        ASSERT_FALSE( CWorkbenchImageReader::ReadPixelMap( other, "fake/other.ktx", pixels, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "PF_OTHER is not decoded" ) >= 0 && pixels.IsNULL() );

        // the facts with the reason the pixels could not be made
        CScriptedDecoder reason;
        SetFacts( reason.m_image, "PF_REASON", false );
        reason.m_problem = "The pixels cannot be converted: fake";
        ASSERT_TRUE( view.Load( reason, "fake/reason.png" ) && view.IsLoaded() && !view.GetInfo().displayable );
        ASSERT_TRUE( reason.m_problem == view.GetInfo().note );

        // a file that is not read
        CScriptedDecoder failing;
        failing.m_result = false;
        failing.m_problem = "No codec reads this file";
        ASSERT_FALSE( view.Load( failing, "fake/none.png" ) );
        ASSERT_TRUE( !view.IsLoaded() && GUCEF_NULL == view.GetImage() && failing.m_problem == view.GetInfo().note );
        ASSERT_FALSE( CWorkbenchImageReader::ReadPixelMap( failing, "fake/none.png", pixels, problem ) );
        ASSERT_TRUE( failing.m_problem == problem && pixels.IsNULL() );

        // a view that takes a decoded image directly
        ASSERT_TRUE( view.SetDecoded( decoder.m_image, CORE::CString::Empty, "named" ) && "named" == view.GetInfo().path && view.GetInfo().displayable );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBlockFormatsOfTheDecoder( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage seam: the block decoder is told the block format by its neutral name, and the formats of one family decode alike" )
    try
    {
        ASSERT_TRUE( CBlockDecoder::CanDecode( STAGEBLOCKFORMAT_BC2 ) && CBlockDecoder::CanDecode( STAGEBLOCKFORMAT_BC4_SNORM ) && CBlockDecoder::CanDecode( STAGEBLOCKFORMAT_BC5_SNORM ) );
        ASSERT_FALSE( CBlockDecoder::CanDecode( STAGEBLOCKFORMAT_COUNT ) );
        ASSERT_TRUE( 16 == CBlockDecoder::GetBlocksSize( STAGEBLOCKFORMAT_BC2, 4, 4 ) && 8 == CBlockDecoder::GetBlocksSize( STAGEBLOCKFORMAT_BC4_UNORM, 4, 4 ) && 0 == CBlockDecoder::GetBlocksSize( STAGEBLOCKFORMAT_OTHER, 4, 4 ) );

        // BC2: explicit 4 bit alpha (the first nibble is 15, the second 0), the colour of the second half is red
        const UInt8 bc2[ 16 ] = { 0x0F, 0, 0, 0, 0, 0, 0, 0,   0x00, 0xF8, 0x00, 0xF8, 0, 0, 0, 0 };
        UInt8 pixels[ 4 * 4 * 4 ];
        ASSERT_TRUE( CBlockDecoder::Decode( STAGEBLOCKFORMAT_BC2, bc2, 4, 4, pixels ) );
        ASSERT_TRUE( 255 == pixels[ 0 ] && 0 == pixels[ 1 ] && 255 == pixels[ 3 ] && 0 == pixels[ 7 ] );

        // BC7: mode 6 with both ends white
        const UInt8 bc7[ 16 ] = { 0xC0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,   0x01, 0, 0, 0, 0, 0, 0, 0 };
        ASSERT_TRUE( CBlockDecoder::CanDecode( STAGEBLOCKFORMAT_BC7 ) && 64 == CBlockDecoder::GetBlocksSize( STAGEBLOCKFORMAT_BC7, 5, 8 ) );
        ASSERT_TRUE( CBlockDecoder::Decode( STAGEBLOCKFORMAT_BC7, bc7, 4, 4, pixels ) );
        ASSERT_TRUE( 255 == pixels[ 0 ] && 255 == pixels[ 1 ] && 255 == pixels[ 2 ] && 255 == pixels[ 3 ] && 255 == pixels[ 63 ] );

        // ETC1, which ETC2 contains: a red block with the smallest modifier, 2
        const UInt8 etc[ 8 ] = { 0xFF, 0, 0, 0, 0, 0, 0, 0 };
        ASSERT_TRUE( CBlockDecoder::Decode( STAGEBLOCKFORMAT_ETC1, etc, 4, 4, pixels ) );
        ASSERT_TRUE( 255 == pixels[ 0 ] && 2 == pixels[ 1 ] && 2 == pixels[ 2 ] && 255 == pixels[ 3 ] );
        ASSERT_TRUE( CBlockDecoder::Decode( STAGEBLOCKFORMAT_ETC2_RGB, etc, 4, 4, pixels ) && 255 == pixels[ 0 ] && 2 == pixels[ 1 ] );
        ASSERT_TRUE( 16 == CBlockDecoder::GetBlocksSize( STAGEBLOCKFORMAT_ETC2_RGBA, 4, 4 ) );

        // ASTC: the size of a picture follows from that of the blocks, the decoder is that of a plugin
        ASSERT_TRUE( STAGEBLOCKFORMAT_ASTC_6X6 == CBlockDecoder::GetAstcFormat( 6, 6 ) && STAGEBLOCKFORMAT_OTHER == CBlockDecoder::GetAstcFormat( 7, 7 ) );
        ASSERT_TRUE( 2 == CBlockDecoder::GetBlockRowCount( STAGEBLOCKFORMAT_ASTC_6X6, 7 ) && 64 == CBlockDecoder::GetBlocksSize( STAGEBLOCKFORMAT_ASTC_6X6, 7, 7 ) );
        ASSERT_FALSE( CBlockDecoder::CanDecode( STAGEBLOCKFORMAT_ASTC_6X6 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchStageSeamTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.StageSeam" );

    TestRegistryOneBackendPerTarget();
    TestRegistryTargetsAndUnregister();
    TestRegistryEvents();
    TestWorkbenchGlobalRegistry();
    TestCapabilities();
    TestCapabilityGateModes();
    TestCapabilityGateTools();
    TestValueClasses();
    TestMounterResourceLocations();
    TestMounterGroupsOfAnotherBackend();
    TestConversionTextsPerTarget();
    TestTextureViewDecoders();
    TestBlockFormatsOfTheDecoder();
}

/*-------------------------------------------------------------------------*/
