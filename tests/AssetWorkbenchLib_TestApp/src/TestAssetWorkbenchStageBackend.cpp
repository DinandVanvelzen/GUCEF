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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "AssetWorkbenchLib_COgreStageBackend.h"
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#include "AssetWorkbenchLib_CWorkbenchStartTargetResolver.h"
#include "AssetWorkbenchLib_CWorkbenchApp.h"
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#include "AssetWorkbenchLib_CAssetCapture.h"
#include "AssetWorkbenchLib_CAssetMounter.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchStageBackend.h"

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
#define NEEDS_WINDOW    if ( GetMainTestWindow().IsNULL() ) GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() )

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A backend of any cook target whose usability the test sets; the rest is that of the backend of Ogre 1.x */
class CFakeTargetBackend : public COgreStageBackend
{
    public:

    CFakeTargetBackend( const CORE::CString& target, bool usable ) : COgreStageBackend(), m_target( target ), m_usable( usable ) {}

    void SetUsable( bool usable ) { m_usable = usable; }

    virtual CORE::CString GetCookTarget( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_target; }
    virtual CORE::CString GetDisplayName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "Fake " + m_target; }
    virtual CORE::CString GetWindowBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "FakeLine-" + m_target; }
    virtual bool CheckUsable( EStageUse use, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE
    {
        problem.Clear();
        if ( m_usable )
            return true;
        problem = "the fake backend is switched off";
        return false;
    }

    private:

    CORE::CString m_target;
    bool m_usable;
};

/** A window that says which graphics API it was made for */
class CFakeWindow : public GUI::CWindowContext
{
    public:

    explicit CFakeWindow( const CORE::CString& graphicsApi ) : GUI::CWindowContext(), m_graphicsApi( graphicsApi ) {}

    virtual UInt32 GetWidth( void ) const GUCEF_VIRTUAL_OVERRIDE { return 16; }
    virtual UInt32 GetHeight( void ) const GUCEF_VIRTUAL_OVERRIDE { return 16; }
    virtual UInt32 GetID( void ) const GUCEF_VIRTUAL_OVERRIDE { return 1; }
    virtual bool IsActive( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "fake"; }
    virtual void SetGuiContext( GUI::TGuiContextPtr& ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual GUI::TGuiContextPtr GetGuiContext( void ) GUCEF_VIRTUAL_OVERRIDE { return GUI::TGuiContextPtr(); }
    virtual CORE::CString GetProperty( const CORE::CString& propertyName ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return "GRAPHICS_API" == propertyName ? m_graphicsApi : CORE::CString::Empty;
    }
    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "CFakeWindow";
        return name;
    }

    private:

    CORE::CString m_graphicsApi;
};

/** Counts the frames it is told about and adds up their times */
class CFrameCounter : public CIStageFrameCallback
{
    public:

    UInt32 frames;
    Float32 secondsTotal;

    CFrameCounter( void ) : CIStageFrameCallback(), frames( 0 ), secondsTotal( 0.0f ) {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++frames;
        secondsTotal += secondsSinceLastFrame;
    }
};

bool
HasNote( const CWorkbenchStartTargetResolver& resolver, const char* text )
{
    for ( size_t i=0; i<resolver.GetNotes().size(); ++i )
        if ( resolver.GetNotes()[ i ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestStartTargetChoice( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Start target: without a request the window opens on ogre; the command line goes over the settings; the names are taken in any letter case" )
    try
    {
        CFakeTargetBackend ogre( "ogre", true );
        CFakeTargetBackend ogrenext( "ogrenext", true );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) );

        CWorkbenchStartTargetResolver resolver;
        ASSERT_TRUE( resolver.Resolve( registry, "", "" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && &ogre == resolver.GetBackend() && !resolver.IsFallback() && resolver.GetNotes().empty() && resolver.GetProblem().IsNULLOrEmpty() );

        ASSERT_TRUE( resolver.Resolve( registry, "", "ogrenext" ) );
        ASSERT_TRUE( "ogrenext" == resolver.GetTarget() && &ogrenext == resolver.GetBackend() && resolver.GetNotes().empty() );

        ASSERT_TRUE( resolver.Resolve( registry, "ogre", "ogrenext" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && resolver.GetNotes().empty() );

        ASSERT_TRUE( resolver.Resolve( registry, " OgreNext ", "ogre" ) );
        ASSERT_TRUE( "ogrenext" == resolver.GetTarget() && "ogrenext" == resolver.GetRequestedTarget() && resolver.GetNotes().empty() );

        ASSERT_TRUE( CWorkbenchStartTargetResolver::IsKnownTarget( "OGRE" ) && CWorkbenchStartTargetResolver::IsKnownTarget( "ogrenext" ) );
        ASSERT_FALSE( CWorkbenchStartTargetResolver::IsKnownTarget( "vulkan" ) || CWorkbenchStartTargetResolver::IsKnownTarget( "" ) );
        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Start target: a value that names no cook target is reported and ignored, the next source is taken" )
    try
    {
        CFakeTargetBackend ogre( "ogre", true );
        CFakeTargetBackend ogrenext( "ogrenext", true );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) );

        CWorkbenchStartTargetResolver resolver;
        ASSERT_TRUE( resolver.Resolve( registry, "vulkan", "" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && 1 == resolver.GetNotes().size() && HasNote( resolver, "--cook-target vulkan" ) );

        ASSERT_TRUE( resolver.Resolve( registry, "", "bogus" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && 1 == resolver.GetNotes().size() && HasNote( resolver, "startCookTarget" ) && HasNote( resolver, "bogus" ) );

        ASSERT_TRUE( resolver.Resolve( registry, "vulkan", "ogrenext" ) );
        ASSERT_TRUE( "ogrenext" == resolver.GetTarget() && 1 == resolver.GetNotes().size() && !resolver.IsFallback() );

        ASSERT_TRUE( resolver.Resolve( registry, "vulkan", "bogus" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && 2 == resolver.GetNotes().size() );
        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Start target: a target without a registered backend opens on the other one, with a note that names the target and the reason" )
    try
    {
        CFakeTargetBackend ogre( "ogre", true );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) );

        CWorkbenchStartTargetResolver resolver;
        ASSERT_TRUE( resolver.Resolve( registry, "ogrenext", "" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && &ogre == resolver.GetBackend() && resolver.IsFallback() && "ogrenext" == resolver.GetRequestedTarget() );
        ASSERT_TRUE( 1 == resolver.GetNotes().size() && HasNote( resolver, "ogrenext" ) && HasNote( resolver, "no stage backend is registered" ) && HasNote( resolver, "opens on ogre" ) );

        // the setting has the same fallback
        ASSERT_TRUE( resolver.Resolve( registry, "", "ogrenext" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && resolver.IsFallback() && 1 == resolver.GetNotes().size() );

        // a new Resolve() starts afresh
        ASSERT_TRUE( resolver.Resolve( registry, "ogre", "" ) );
        ASSERT_TRUE( !resolver.IsFallback() && resolver.GetNotes().empty() );
        ASSERT_TRUE( registry.Unregister( ogre ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Start target: a backend that cannot make windows gives way to the other one with its reason; with none usable the start fails with the message of the design" )
    try
    {
        CFakeTargetBackend ogre( "ogre", true );
        CFakeTargetBackend ogrenext( "ogrenext", false );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) );

        CWorkbenchStartTargetResolver resolver;
        ASSERT_TRUE( resolver.Resolve( registry, "ogrenext", "" ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && resolver.IsFallback() && HasNote( resolver, "switched off" ) && HasNote( resolver, "Fake ogrenext" ) );

        // the other way round
        ogre.SetUsable( false );
        ogrenext.SetUsable( true );
        ASSERT_TRUE( resolver.Resolve( registry, "", "" ) );
        ASSERT_TRUE( "ogrenext" == resolver.GetTarget() && resolver.IsFallback() && "ogre" == resolver.GetRequestedTarget() );

        ogrenext.SetUsable( false );
        ASSERT_FALSE( resolver.Resolve( registry, "", "" ) );
        ASSERT_TRUE( resolver.GetTarget().IsNULLOrEmpty() && GUCEF_NULL == resolver.GetBackend() );
        ASSERT_TRUE( "no stage backend is usable (AssetWorkbenchStageOGRE and AssetWorkbenchStageOGRENEXT did not load or lack their window and GUI plugins; see the log)" == resolver.GetProblem() );
        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );

        CWorkbenchStageBackendRegistry empty;
        ASSERT_FALSE( resolver.Resolve( empty, "ogre", "" ) );
        ASSERT_TRUE( resolver.GetProblem().HasSubstr( "no stage backend is usable" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Start target: a capture is made by the backend of its target or not at all, and the settings do not apply to it" )
    try
    {
        CFakeTargetBackend ogre( "ogre", true );
        CFakeTargetBackend ogrenext( "ogrenext", false );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) );

        CWorkbenchStartTargetResolver resolver;
        ASSERT_FALSE( resolver.Resolve( registry, "ogrenext", "", STAGEUSE_CAPTURES, false ) );
        ASSERT_TRUE( resolver.GetProblem().HasSubstr( "ogrenext" ) >= 0 && resolver.GetProblem().HasSubstr( "switched off" ) >= 0 && GUCEF_NULL == resolver.GetBackend() );
        ASSERT_TRUE( resolver.Resolve( registry, "", "", STAGEUSE_CAPTURES, false ) );
        ASSERT_TRUE( "ogre" == resolver.GetTarget() && !resolver.IsFallback() );
        ogrenext.SetUsable( true );
        ASSERT_TRUE( resolver.Resolve( registry, "ogrenext", "", STAGEUSE_CAPTURES, false ) );
        ASSERT_TRUE( "ogrenext" == resolver.GetTarget() );
        ASSERT_TRUE( registry.Unregister( ogre ) && registry.Unregister( ogrenext ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBackendOfWindow( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Registry: the backend of a window is the one whose window backend made it (the GRAPHICS_API of the window); another window and no window have none" )
    try
    {
        CFakeTargetBackend ogre( "ogre", true );
        CFakeTargetBackend ogrenext( "ogrenext", true );
        CWorkbenchStageBackendRegistry registry;
        ASSERT_TRUE( registry.Register( ogre ) && registry.Register( ogrenext ) );

        GUI::TWindowContextPtr ogreWindow( GUCEF_NEW CFakeWindow( "FakeLine-ogre" ) );
        GUI::TWindowContextPtr nextWindow( GUCEF_NEW CFakeWindow( "FakeLine-ogrenext" ) );
        GUI::TWindowContextPtr plainWindow( GUCEF_NEW CFakeWindow( "None" ) );
        GUI::TWindowContextPtr unknownWindow( GUCEF_NEW CFakeWindow( "" ) );
        ASSERT_TRUE( &ogre == registry.TryGetForWindow( ogreWindow ) );
        ASSERT_TRUE( &ogrenext == registry.TryGetForWindow( nextWindow ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGetForWindow( plainWindow ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGetForWindow( unknownWindow ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGetForWindow( GUI::TWindowContextPtr() ) );
        ASSERT_TRUE( registry.Unregister( ogrenext ) );
        ASSERT_TRUE( GUCEF_NULL == registry.TryGetForWindow( nextWindow ) && &ogre == registry.TryGetForWindow( ogreWindow ) );
        ASSERT_TRUE( registry.Unregister( ogre ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestAppCookTarget( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Command line: --cook-target is read as it is given, also a value that names no cook target; it needs its value" )
    try
    {
        {
            const char* arguments[] = { "AssetWorkbench", "--cook-target", "ogrenext", "--renderer", "OpenGL" };
            CWorkbenchApp app( 5, const_cast< char** >( arguments ) );
            ASSERT_TRUE( app.ParseCommandLine() );
            ASSERT_TRUE( "ogrenext" == app.GetCookTarget() && "OpenGL" == app.GetRenderer() && app.GetOpenLocations().empty() );
        }
        {
            const char* arguments[] = { "AssetWorkbench", "--cook-target", "vulkan" };
            CWorkbenchApp app( 3, const_cast< char** >( arguments ) );
            ASSERT_TRUE( app.ParseCommandLine() && "vulkan" == app.GetCookTarget() );
        }
        {
            const char* arguments[] = { "AssetWorkbench" };
            CWorkbenchApp app( 1, const_cast< char** >( arguments ) );
            ASSERT_TRUE( app.ParseCommandLine() && app.GetCookTarget().IsNULLOrEmpty() );
        }
        {
            const char* arguments[] = { "AssetWorkbench", "--cook-target" };
            CWorkbenchApp app( 2, const_cast< char** >( arguments ) );
            ASSERT_FALSE( app.ParseCommandLine() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: startCookTarget is ogre by default, read from the section AssetWorkbench, written back, and a value that names no cook target is kept but not taken" )
    try
    {
        const char* arguments[] = { "AssetWorkbench" };
        {
            CWorkbenchApp app( 1, const_cast< char** >( arguments ) );
            ASSERT_TRUE( "ogre" == app.GetStartCookTarget() );

            CORE::CDataNode saved;
            ASSERT_TRUE( app.SaveConfig( saved ) );
            const CORE::CDataNode* section = saved.FindChild( "AssetWorkbench" );
            ASSERT_TRUE( GUCEF_NULL != section && "ogre" == section->GetAttributeValueOrChildValueByName( "startCookTarget" ).AsString( "", true ) );

            ASSERT_TRUE( app.SetStartCookTarget( " OgreNext " ) && "ogrenext" == app.GetStartCookTarget() );
            ASSERT_FALSE( app.SetStartCookTarget( "vulkan" ) || app.SetStartCookTarget( "" ) );
            ASSERT_TRUE( "ogrenext" == app.GetStartCookTarget() );
            CORE::CDataNode changed;
            ASSERT_TRUE( app.SaveConfig( changed ) );
            ASSERT_TRUE( "ogrenext" == changed.FindChild( "AssetWorkbench" )->GetAttributeValueOrChildValueByName( "startCookTarget" ).AsString( "", true ) );
        }
        {
            CORE::CDataNode config;
            CORE::CDataNode* section = config.Structure( "AssetWorkbench", '/' );
            section->SetAttribute( "startCookTarget", "ogrenext" );
            CWorkbenchApp app( 1, const_cast< char** >( arguments ) );
            ASSERT_TRUE( app.LoadConfig( config ) );
            ASSERT_TRUE( "ogrenext" == app.GetStartCookTarget() );

            // the way back: what was written is read again
            CORE::CDataNode written;
            ASSERT_TRUE( app.SaveConfig( written ) );
            CWorkbenchApp again( 1, const_cast< char** >( arguments ) );
            ASSERT_TRUE( again.LoadConfig( written ) && "ogrenext" == again.GetStartCookTarget() );
        }
        {
            // an unknown value is kept as it is and ignored when the target is chosen
            CORE::CDataNode config;
            config.Structure( "AssetWorkbench", '/' )->SetAttribute( "startCookTarget", "bogus" );
            CWorkbenchApp app( 1, const_cast< char** >( arguments ) );
            ASSERT_TRUE( app.LoadConfig( config ) && "bogus" == app.GetStartCookTarget() );
            CFakeTargetBackend ogre( "ogre", true );
            CWorkbenchStageBackendRegistry registry;
            ASSERT_TRUE( registry.Register( ogre ) );
            CWorkbenchStartTargetResolver resolver;
            ASSERT_TRUE( resolver.Resolve( registry, app.GetCookTarget(), app.GetStartCookTarget() ) );
            ASSERT_TRUE( "ogre" == resolver.GetTarget() && 1 == resolver.GetNotes().size() && HasNote( resolver, "bogus" ) );
            ASSERT_TRUE( registry.Unregister( ogre ) );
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
TestOgreBackendIdentity( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Ogre backend: the library registers it for the cook target ogre; it names its line, its window backend and its GUI driver, and has all capabilities" )
    try
    {
        CWorkbenchGlobal* global = CWorkbenchGlobal::Instance();
        ASSERT_TRUE( GUCEF_NULL != global );
        CIWorkbenchStageBackend* backend = global->GetStageBackendRegistry().TryGet( "ogre" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        ASSERT_TRUE( &GetOgreTestBackend() == backend );
        ASSERT_TRUE( "ogre" == backend->GetCookTarget() && "ogre" == COgreStageBackend::CookTarget && "Ogre" == backend->GetDisplayName() );
        ASSERT_TRUE( "Ogre" == backend->GetWindowBackendName() && "ImGuiOgre" == backend->GetGuiDriverName() );
        ASSERT_TRUE( CStageCapabilities::CAPABILITY_COUNT == backend->GetCapabilities().GetCount() );

        // a second backend for the cook target is refused
        CFakeTargetBackend other( "ogre", true );
        ASSERT_FALSE( global->GetStageBackendRegistry().Register( other ) );

        CORE::CString::StringSet scenes, materials, models;
        backend->GetDirectSceneExtensions( scenes );
        backend->GetMaterialExtensions( materials );
        backend->GetDirectModelExtensions( models );
        ASSERT_TRUE( 1 == scenes.size() && scenes.end() != scenes.find( "scene" ) );
        ASSERT_TRUE( 1 == materials.size() && materials.end() != materials.find( "material" ) );
        ASSERT_TRUE( models.end() != models.find( "mesh" ) && models.end() == models.find( "png" ) );

        CORE::CValueList params;
        backend->GetOffscreenWindowParameters( params );
        ASSERT_TRUE( params.GetKeyCount() >= 1 );

        // the resource locations and the image decoder are those of the line
        ASSERT_TRUE( 0 == dynamic_cast< COgreStageResourceLocations* >( &backend->GetResourceLocations() ) ? false : true );
        ASSERT_TRUE( 0 == dynamic_cast< COgreStageImageDecoder* >( &backend->GetImageDecoder() ) ? false : true );
        ASSERT_TRUE( GUCEF_NULL == backend->GetEffectsFeature() );
        // a model that does not exist gives a prepared model that is invalid and says why; the backend takes it back
        CIStagePreparedModel* missing = backend->PrepareModel( "group", "name", GUCEF_NULL );
        ASSERT_TRUE( GUCEF_NULL != missing );
        ASSERT_FALSE( missing->IsValid() );
        ASSERT_FALSE( missing->GetProblem().IsNULLOrEmpty() );
        backend->DiscardPrepared( missing );

        // a window that is not one of Ogre is not drawn
        CFrameCounter counter;
        GUI::TWindowContextPtr fake( GUCEF_NEW CFakeWindow( "None" ) );
        ASSERT_FALSE( backend->DrawFrame( fake, counter ) );
        ASSERT_TRUE( 0 == counter.frames );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_FALSE( backend->CaptureWindowFrame( fake, pixels ) || backend->CaptureWindowFrame( GUI::TWindowContextPtr(), pixels ) );
        ASSERT_TRUE( pixels.IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOgreBackendFrames( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Ogre backend: it is usable for windows and captures, draws a frame of a window and tells the callback of that frame, once" )
    try
    {
        NEEDS_WINDOW;
        CIWorkbenchStageBackend& backend = GetOgreTestBackend();
        CORE::CString problem;
        ASSERT_TRUE( backend.CheckUsable( STAGEUSE_WINDOWS, problem ) && problem.IsNULLOrEmpty() );
        ASSERT_TRUE( backend.CheckUsable( STAGEUSE_CAPTURES, problem ) );
        ASSERT_TRUE( !backend.GetActiveRendererName().IsNULLOrEmpty() );
        ASSERT_TRUE( &backend == CWorkbenchGlobal::Instance()->GetStageBackendRegistry().TryGetForWindow( GetMainTestWindow() ) );

        CFrameCounter counter;
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), counter ) );
        ASSERT_TRUE( 1 == counter.frames );
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), counter ) );
        ASSERT_TRUE( 2 == counter.frames && counter.secondsTotal >= 0.0f );

        // without a window the Root alone draws
        CFrameCounter rootOnly;
        ASSERT_TRUE( backend.DrawFrame( GUI::TWindowContextPtr(), rootOnly ) );
        ASSERT_TRUE( 1 == rootOnly.frames );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ogre backend: a callback that was added is told at every frame of the Root, also of a frame drawn for another callback, until it is removed" )
    try
    {
        NEEDS_WINDOW;
        CIWorkbenchStageBackend& backend = GetOgreTestBackend();
        CFrameCounter always, once;
        backend.AddFrameCallback( &always );
        backend.AddFrameCallback( &always );     // added again: still told once per frame
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), once ) );
        ASSERT_TRUE( 1 == always.frames && 1 == once.frames );
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), once ) );
        ASSERT_TRUE( 2 == always.frames && 2 == once.frames );
        backend.RemoveFrameCallback( &always );
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), once ) );
        ASSERT_TRUE( 2 == always.frames && 3 == once.frames );
        backend.RemoveFrameCallback( &always );  // removed again: nothing happens
        backend.RemoveFrameCallback( GUCEF_NULL );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ogre backend: a frame of the window is read back as the picture of the whole window" )
    try
    {
        NEEDS_WINDOW;
        CIWorkbenchStageBackend& backend = GetOgreTestBackend();
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( backend.CaptureWindowFrame( GetMainTestWindow(), pixels ) );
        ASSERT_TRUE( !pixels.IsNULL() && pixels->GetWidthInPixels() == GetMainTestWindow()->GetWidth() && pixels->GetHeightInPixels() == GetMainTestWindow()->GetHeight() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ogre backend: it makes the stage and the capture of a window draws with it, and gives the stage back" )
    try
    {
        NEEDS_WINDOW;
        CIWorkbenchStageBackend& backend = GetOgreTestBackend();
        CIWorkbenchStage* stage = backend.CreateStage( "BackendStage" );
        ASSERT_TRUE( GUCEF_NULL != stage );
        ASSERT_TRUE( stage->Initialize( 64, 64 ) && "BackendStage" == stage->GetName() );
        stage->MarkDirty();
        CFrameCounter counter;
        ASSERT_TRUE( backend.DrawFrame( GetMainTestWindow(), counter ) );
        backend.DestroyStage( stage );

        CAssetCapture capture( GetMainTestWindow(), backend );
        ASSERT_TRUE( &capture.GetBackend() == &backend && capture.GetWindow().GetPointerAlways() == GetMainTestWindow().GetPointerAlways() );
        ASSERT_TRUE( capture.Initialize( 64 ) );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( capture.RenderStage( pixels ) && !pixels.IsNULL() && 64 == pixels->GetWidthInPixels() );
        capture.Shutdown();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestStartTargetOfApp( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Start target of the application: --cook-target ogrenext without that backend chooses the backend of ogre, and the report of the window has an entry that says why" )
    try
    {
        NEEDS_WINDOW;
        // the library registers ogre only: the registry of the process has no backend for ogrenext
        ASSERT_TRUE( GUCEF_NULL == CWorkbenchGlobal::Instance()->GetStageBackendRegistry().TryGet( "ogrenext" ) );
        const char* arguments[] = { "AssetWorkbench", "--cook-target", "ogrenext" };
        CWorkbenchApp app( 3, const_cast< char** >( arguments ) );
        ASSERT_TRUE( app.ParseCommandLine() );
        ASSERT_TRUE( app.ChooseStartTarget() );
        ASSERT_TRUE( &GetOgreTestBackend() == app.GetBackend() );
        ASSERT_TRUE( 1 == app.GetStartTargetNotes().size() && app.GetStartTargetNotes()[ 0 ].HasSubstr( "ogrenext" ) >= 0 && app.GetStartTargetNotes()[ 0 ].HasSubstr( "opens on ogre" ) >= 0 );

        // the shell of a window made on that backend gets the entry
        GUI::TGuiContextPtr contextPtr = CreateWorkbenchContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        CAssetMounter mounter;
        CAssetCapture* capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), *app.GetBackend() );
        CWorkbenchShell* shell = GUCEF_NEW CWorkbenchShell( mounter );
        bool entryFound = false;
        bool backendOfShell = false;
        if ( capture->Initialize( 64 ) && shell->Initialize( *context, capture, MakeCleanTestDir( "start_target_cache" ) ) )
        {
            backendOfShell = app.GetBackend() == shell->GetBackend();
            GUI::CReportViewForm* report = shell->GetReport();
            const UInt32 before = report->GetEntryCount( GUI::CReportViewForm::SEVERITY_WARNING );
            app.ReportStartTargetNotes( *shell );
            entryFound = report->GetEntryCount( GUI::CReportViewForm::SEVERITY_WARNING ) == before + 1;
        }
        shell->Shutdown();
        GUCEF_DELETE shell;
        contextPtr.Unlink();
        capture->Shutdown();
        GUCEF_DELETE capture;
        ASSERT_TRUE( backendOfShell && entryFound );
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
PerformAssetWorkbenchStageBackendTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.StageBackend" );

    TestStartTargetChoice();
    TestBackendOfWindow();
    TestAppCookTarget();
    TestOgreBackendIdentity();
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchStageBackendWindowTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.StageBackendWindow" );

    TestOgreBackendFrames();
    TestStartTargetOfApp();
}

/*-------------------------------------------------------------------------*/
