/*
 *  guidriverRmlUIOgreNext_TestApp: Test application for the GUI driver RmlUiOgreNext (guidriverRmlUIOgreNext)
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

#include <stdlib.h>
#include <string.h>

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreWindow.h"
#include "OgreSceneManager.h"
#include "OgreCamera.h"
#include "OgreTextureGpu.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorWorkspace.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_GUCEFMT_H
#include "gucefMT.h"
#define GUCEF_MT_GUCEFMT_H
#endif /* GUCEF_MT_GUCEFMT_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_GUI_H
#include "gucefGUI.h"
#define GUCEF_GUI_H
#endif /* GUCEF_GUI_H ? */

#ifndef GUCEF_GUI_CGUIEFFECT_H
#include "gucefGUI_CGuiEffect.h"
#define GUCEF_GUI_CGUIEFFECT_H
#endif /* GUCEF_GUI_CGUIEFFECT_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#include "guidriverRmlUIOgreNext_CRmlUIOgreNextContext.h"
#include "guidriverRmlUIOgreNext_CRmlUIOgreNextGuiDriver.h"
#include "guidriverRmlUIOgreNext_CRmlUIOgreNextRenderContext.h"
#include "guidriverRmlUIOgreNext_CRmlUIOgreNextRenderInterface.h"

#include "TestRmlUiOgreNextSupport.h"
#include "TestRmlUiOgreNextContext.h"
#include "../../gucefGUI_TestApp/include/gucefGUI_TestSphereSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace RmlUiOgreNextTestSupport;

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

const GUI::CColour Red( 255, 0, 0, 255 );
const GUI::CColour Green( 0, 255, 0, 255 );
const GUI::CColour White( 255, 255, 255, 255 );
const GUI::CColour Yellow( 255, 255, 0, 255 );

typedef GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextContext TOgreNextContext;

const UInt32 WindowWidth = 640;
const UInt32 WindowHeight = 480;

GUI::CColour
PixelAt( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    return GUI::CColour( data[ 0 ], data[ 1 ], data[ 2 ], data[ 3 ] );
}

/** Same colour, give or take a little for the rounding of blending on a GPU (as the RmlUi render tests of gucefGUI) */
bool
Near( const GUI::CColour& a, const GUI::CColour& b, Int32 tolerance = 2 )
{
    return abs( (Int32) a.r - (Int32) b.r ) <= tolerance && abs( (Int32) a.g - (Int32) b.g ) <= tolerance &&
           abs( (Int32) a.b - (Int32) b.b ) <= tolerance;
}

IMAGE::TPixelMapPtr
MakeSolidImage( UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{
    IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    for ( UInt32 i=0; i<width*height; ++i )
    {
        data[ i*4 ] = r;
        data[ i*4+1 ] = g;
        data[ i*4+2 ] = b;
        data[ i*4+3 ] = a;
    }
    return pixels;
}

/** A white atlas with one cell per glyph: every glyph of ASCII 32..126 is a full block */
GUI::TBitmapFontPtr
MakeTestFont( Int32 width, Int32 height )
{
    UInt32 count = 126 - 32 + 1;
    GUI::TBitmapFontPtr font( GUCEF_NEW GUI::CBitmapFont() );
    font->SetAtlas( MakeSolidImage( (UInt32) width * count, (UInt32) height, 255, 255, 255, 255 ) );
    for ( UInt32 cp=32; cp<=126; ++cp )
    {
        GUI::CBitmapFont::TGlyph glyph;
        glyph.source = GUI::CRect( (Int32) ( cp - 32 ) * width, 0, width, height );
        glyph.advance = width;
        font->SetGlyph( cp, glyph );
    }
    font->SetLineHeight( height );
    font->SetBaseline( height );
    font->SetFallbackCodePoint( '?' );
    return font;
}

/** Registers the effects of the effect tests and the cube texture they read (the effect tests of gucefGUI use the same) */
void
RegisterTestEffects( GUI::CGUIContext* context )
{
    GUI::CGuiEffect gradient;
    gradient.SetName( "test-gradient" );
    gradient.AddUniform( "blue", GUI::CGuiEffect::UNIFORM_FLOAT );
    gradient.SetSource( "vec4 Effect( vec2 uv ) { return vec4( uv.x, uv.y, blue, 1.0 ); }\n" );
    context->RegisterEffect( gradient );

    GUI::CGuiEffect cube;
    cube.SetName( "test-cube" );
    cube.AddSampler( "faces", GUI::CGuiEffect::SAMPLER_CUBE );
    cube.AddUniform( "direction", GUI::CGuiEffect::UNIFORM_VEC3 );
    cube.SetSource( "vec4 Effect( vec2 uv ) { return texture( faces, direction ); }\n" );
    context->RegisterEffect( cube );

    const UInt8 colours[ 6 ][ 3 ] = { { 255, 0, 0 }, { 0, 255, 0 }, { 0, 0, 255 }, { 255, 255, 0 }, { 0, 255, 255 }, { 255, 0, 255 } };
    GUCEF::vector< IMAGE::TPixelMapPtr > faces;
    for ( UInt32 f=0; f<6; ++f )
        faces.push_back( MakeSolidImage( 4, 4, colours[ f ][ 0 ], colours[ f ][ 1 ], colours[ f ][ 2 ], 255 ) );
    GUI::CTextureDescription description;
    description.SetType( GUI::CTextureDescription::TEXTURETYPE_CUBE );
    description.SetMipmaps( true );
    context->RegisterTexture( "test-faces", description, faces );
}

/*-------------------------------------------------------------------------*/

/** The recipes of the sphere case are JSON */
void
LoadJsonCodec( void )
{
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
}

GUI::CWidget*
Screen( GUI::CGUIContext* context )
{
    GUI::CWidget* root = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
    root->SetProperty( "Size", "1,0 1,0" );
    context->ShowRoot( root, false );
    return root;
}

bool
Capture( GUI::CGUIContext* context, IMAGE::TPixelMapPtr& pixels )
{
    context->RenderFrame( 16 );
    return context->CaptureFrame( pixels ) && !pixels.IsNULL() && 640 == pixels->GetWidthInPixels() && 480 == pixels->GetHeightInPixels();
}

/** The scene of every kind of drawing of the render tests of gucefGUI (TestGuiRender.cpp, BuildMixedScene) */
void
BuildMixedScene( GUI::CGUIContext* context )
{
    context->RegisterFont( "Block", MakeTestFont( 6, 9 ) );
    IMAGE::TPixelMapPtr checker = MakeSolidImage( 4, 4, 255, 255, 255, 255 );
    UInt8* data = static_cast< UInt8* >( checker->GetDataPtr() );
    for ( UInt32 i=0; i<16; ++i )
    {
        if ( 0 == ( ( i % 4 ) + ( i / 4 ) ) % 2 )
        {
            data[ i*4 ] = 200; data[ i*4+1 ] = 30; data[ i*4+2 ] = 60; data[ i*4+3 ] = ( i % 3 ) ? 255 : 128;
        }
    }
    context->RegisterImage( "Checker", checker );

    GUI::CWidget* screen = Screen( context );
    screen->SetColourProperty( "BackgroundColour", GUI::CColour( 20, 40, 60, 255 ) );

    GUI::CWidget* panel = context->CreateWidget( "Panel", "Panel", screen );
    panel->SetProperty( "Position", "0,13 0,17" );
    panel->SetProperty( "Size", "0,201 0,143" );
    panel->SetColourProperty( "BackgroundColour", GUI::CColour( 90, 120, 30, 200 ) );
    panel->SetColourProperty( "BorderColour", White );
    panel->SetBoolProperty( "Clip", true );
    GUI::CWidget* inner = context->CreateWidget( "Panel", "Inner", panel );
    inner->SetProperty( "Position", "0,150 0,100" );
    inner->SetProperty( "Size", "0,90 0,70" );
    inner->SetColourProperty( "BackgroundColour", GUI::CColour( 250, 200, 10, 255 ) );
    inner->SetFloatProperty( "Opacity", 0.6f );

    GUI::CWidget* frame = context->CreateWidget( "ImageFrame", "Checker", screen );
    frame->SetProperty( "Position", "0,240 0,20" );
    frame->SetProperty( "Size", "0,48 0,36" );
    frame->SetProperty( "Image", "Checker" );
    frame->SetProperty( "ScaleMode", "Stretch" );

    GUI::CWidget* label = context->CreateWidget( "Label", "Label", screen );
    label->SetProperty( "Position", "0,300 0,40" );
    label->SetProperty( "Size", "0,120 0,40" );
    label->SetProperty( "Font", "Block" );
    label->SetProperty( "Text", "Hello there wide world" );
    label->SetBoolProperty( "WordWrap", true );
    label->SetColourProperty( "TextColour", GUI::CColour( 120, 220, 255, 230 ) );

    GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
    surface->SetProperty( "Position", "0,20 0,200" );
    surface->SetProperty( "Size", "0,300 0,200" );
    surface->FillRect( GUI::CRect( 5, 5, 40, 30 ), GUI::CColour( 255, 0, 255, 160 ) );
    surface->StrokeRect( GUI::CRect( 50, 5, 40, 30 ), Green, 3 );
    surface->DrawLine( 0, 199, 299, 50, Yellow );
    surface->DrawLine( 10, 60, 120, 190, Red, 3 );
    surface->DrawLine( 150, 120, 150, 180, White );
    GUI::CDrawSurface::TPointVector points;
    for ( Int32 i=0; i<30; ++i )
    {
        GUI::CDrawSurface::SPoint point;
        point.x = 200 + i * 3;
        point.y = 20 + ( i * 7 ) % 40;
        points.push_back( point );
    }
    surface->DrawPoints( points, White );
    surface->PushClip( GUI::CRect( 100, 60, 50, 50 ) );
    surface->DrawImage( "Checker", GUI::CRect( 90, 50, 70, 70 ), GUI::CRect( 1, 1, 3, 3 ), GUI::CColour( 255, 255, 128, 200 ) );
    surface->PopClip();
    surface->DrawString( "Block", "Text!", 170, 150, GUI::CColour( 255, 160, 0, 255 ) );
    surface->Commit();
}


/** A scene manager, a camera and a workspace that clears the window it is given to one colour */
class CClearWorkspace
{
    public:

    CClearWorkspace( void ) : m_name(), m_sceneManager( GUCEF_NULL ), m_camera( GUCEF_NULL ), m_workspace( GUCEF_NULL ), m_window( GUCEF_NULL ) {}

    ~CClearWorkspace() { Remove(); }

    bool Add( TWindowContext& window, const char* name, const Ogre::ColourValue& colour )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL == root || GUCEF_NULL == window.GetOgreNextWindow() )
            return false;
        try
        {
            m_name = name;
            m_window = &window;
            m_sceneManager = root->createSceneManager( Ogre::ST_GENERIC, 1, name );
            m_camera = m_sceneManager->createCamera( name );
            Ogre::CompositorManager2* compositorManager = root->getCompositorManager2();
            compositorManager->createBasicWorkspaceDef( name, colour );
            m_workspace = compositorManager->addWorkspace( m_sceneManager, window.GetOgreNextWindow()->getTexture(), m_camera, name, true );
            window.AddFrameWorkspace( m_workspace );
            return GUCEF_NULL != m_workspace;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUiOgreNextContextTest: " << e.getFullDescription() );
        }
        return false;
    }

    void Remove( void )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL == root || GUCEF_NULL == m_sceneManager )
            return;
        try
        {
            if ( GUCEF_NULL != m_workspace )
            {
                if ( GUCEF_NULL != m_window )
                    m_window->RemoveFrameWorkspace( m_workspace );
                root->getCompositorManager2()->removeWorkspace( m_workspace );
            }
            root->getCompositorManager2()->removeWorkspaceDefinition( m_name.C_String() );
            m_sceneManager->destroyCamera( m_camera );
            root->destroySceneManager( m_sceneManager );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUiOgreNextContextTest: " << e.getFullDescription() );
        }
        m_workspace = GUCEF_NULL;
        m_camera = GUCEF_NULL;
        m_sceneManager = GUCEF_NULL;
        m_window = GUCEF_NULL;
    }

    private:

    CClearWorkspace( const CClearWorkspace& src );              /**< not implemented */
    CClearWorkspace& operator=( const CClearWorkspace& src );   /**< not implemented */

    private:

    CORE::CString m_name;
    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::CompositorWorkspace* m_workspace;
    TWindowContext* m_window;
};

/*-------------------------------------------------------------------------*/

GUI::TGuiContextPtr
CreateOgreNextContext( const GUI::TWindowContextPtr& window, UInt32 logicalWidth, UInt32 logicalHeight )
{GUCEF_TRACE;

    GUI::TGuiContextPtr context = GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextGuiDriver::RegistrationName, window );
    GUI::CGUIContext* guiContext = ( context.IsNULL() ? GUCEF_NULL : context->AsGUIContext() );
    if ( GUCEF_NULL != guiContext )
        guiContext->SetLogicalResolution( logicalWidth, logicalHeight );
    return context;
}

GUI::TGuiContextPtr
CreateNullContext( UInt32 logicalWidth, UInt32 logicalHeight )
{GUCEF_TRACE;

    GUI::TGuiContextPtr context = GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( "Null", GUI::TWindowContextPtr() );
    GUI::CGUIContext* guiContext = ( context.IsNULL() ? GUCEF_NULL : context->AsGUIContext() );
    if ( GUCEF_NULL != guiContext )
        guiContext->SetLogicalResolution( logicalWidth, logicalHeight );
    return context;
}

/*-------------------------------------------------------------------------*/

void
TestContextCases( const char* rendererName, const char* renderSystemPlugin, EWindowMode mode )
{GUCEF_TRACE;

    const CORE::CString label = CORE::CString( rendererName ) + ( WINDOWMODE_OFFSCREEN == mode ? " offscreen" : " on XWinGL" );
    const CORE::CString prefix = CORE::CString( "RmlUiOgreNext " ) + label + ": ";
    CWindowSystems systems;
    CORE::CString reasonText;
    bool ready = systems.SetUp( rendererName, renderSystemPlugin, mode, reasonText );
    if ( ready )
    {
        // the GUI drivers of the tests and the reference driver go with the window plugins, in front of the Root
        ready = LoadBesideApplication( "guidriverRmlUIOgreNext", WindowPluginGroup ) && LoadBesideApplication( "guidriverNull", WindowPluginGroup ) &&
                GUCEF_NULL != GUI::CGuiGlobal::Instance()->GetGuiManager().GetGuiDriver( GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextGuiDriver::RegistrationName ) &&
                GUCEF_NULL != GUI::CGuiGlobal::Instance()->GetGuiManager().GetGuiDriver( "Null" );
        if ( !ready )
            reasonText = "the plugins guidriverRmlUIOgreNext and guidriverNull are not beside the test application";
    }
    const char* reason = reasonText.C_String();
    GUI::CGUIManager& manager = GUI::CGuiGlobal::Instance()->GetGuiManager();

    // the GL3Plus render system keeps its main context in the first window it made: a Root whose last window is closed
    // cannot take a new one, so the window stays for all cases
    GUI::TWindowContextPtr windowPtr;
    if ( ready )
        windowPtr = MakeWindow( rendererName, mode, WindowWidth, WindowHeight );
    TWindowContext* window = AsContext( windowPtr );

    GUCEF_TESTFW_TESTCASE( ( prefix + "Driver: registered as RmlUiOgreNext, named RmlUi for the backend hints of layouts, contexts only in OgreNext windows" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            GUI::CGUIDriver* driver = manager.GetGuiDriver( "RmlUiOgreNext" );
            ASSERT_TRUE( GUCEF_NULL != driver );
            if ( GUCEF_NULL != driver )
            {
                ASSERT_TRUE( "RmlUi" == driver->GetDriverName() );
                ASSERT_TRUE( driver->HasCapability( "CaptureFrame" ) );
                ASSERT_TRUE( driver->HasCapability( "BitmapFonts" ) );
                ASSERT_TRUE( driver->HasCapability( "DrawSurface" ) );
                ASSERT_FALSE( driver->HasCapability( "PresentFilters" ) );
                ASSERT_TRUE( GUI::CGUIDriver::InterfaceVersion == driver->GetInterfaceVersion() );
            }
            ASSERT_TRUE( manager.CreateGUIContext( "RmlUiOgreNext", GUI::TWindowContextPtr() ).IsNULL() );

            // the window of the platform backend under the OgreNext window is not a window of the backend OgreNext
            GUI::TWindowContextPtr platformWindow = window->GetPlatformWindowContext();
            if ( !platformWindow.IsNULL() )
                ASSERT_TRUE( manager.CreateGUIContext( "RmlUiOgreNext", platformWindow ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Context: an overlay of its window in the order of its layer, with the renderer of the window in the driver properties" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            GUI::TGuiContextPtr contextPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            ASSERT_TRUE( !contextPtr.IsNULL() );
            GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
            if ( GUCEF_NULL != context )
            {
                ASSERT_TRUE( TOgreNextContext::ClassTypeName == context->GetClassTypeName() );
                TOgreNextContext* ogreContext = static_cast< TOgreNextContext* >( context );
                ASSERT_TRUE( ogreContext->IsRegisteredWithWindow() );
                ASSERT_TRUE( window == ogreContext->GetOgreNextWindowContext() );
                ASSERT_TRUE( ogreContext->GetRenderInterface()->IsInitialized() );
                context->SetLayer( 4 );
                ASSERT_TRUE( 4 == ogreContext->GetOverlayOrder() );
                const CORE::CString renderer = manager.GetGuiDriver( "RmlUiOgreNext" )->GetDriverProperty( "Renderer" );
                ASSERT_TRUE( 0 == renderer.HasSubstr( "OgreNext ", true ) && renderer.Length() > 9 );
            }
            contextPtr.Unlink();
            // the window draws on without it
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( window->RenderFrame( &pixels ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Render: A scene of every kind of drawing has the same pixels as the software reference" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            GUI::TGuiContextPtr referencePtr = CreateNullContext( WindowWidth, WindowHeight );
            GUI::TGuiContextPtr ogrePtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            GUI::CGUIContext* reference = referencePtr.IsNULL() ? GUCEF_NULL : referencePtr->AsGUIContext();
            GUI::CGUIContext* ogre = ogrePtr.IsNULL() ? GUCEF_NULL : ogrePtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != reference && GUCEF_NULL != ogre );
            if ( GUCEF_NULL != reference && GUCEF_NULL != ogre )
            {
                BuildMixedScene( reference );
                BuildMixedScene( ogre );

                IMAGE::TPixelMapPtr expected, actual;
                ASSERT_TRUE( Capture( reference, expected ) );
                ASSERT_TRUE( Capture( ogre, actual ) );
                UInt32 different = 0;
                Int32 firstX = -1, firstY = -1;
                for ( Int32 y=0; y<(Int32) WindowHeight && !actual.IsNULL() && !expected.IsNULL(); ++y )
                {
                    for ( Int32 x=0; x<(Int32) WindowWidth; ++x )
                    {
                        if ( !Near( PixelAt( expected, x, y ), PixelAt( actual, x, y ) ) )
                        {
                            if ( 0 == different )
                            {
                                firstX = x;
                                firstY = y;
                            }
                            ++different;
                        }
                    }
                }
                if ( 0 != different )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RmlUiOgreNext differs from the reference in " << different << " pixels, the first at " << firstX << "," << firstY );
                }
                ASSERT_TRUE( 0 == different );

                // nothing changed: the second frame draws from the geometry and textures of the first
                guidriverRmlUI::CRmlUIContext* rml = static_cast< guidriverRmlUI::CRmlUIContext* >( ogre );
                const UInt32 textures = rml->GetTextureCreationCount();
                ASSERT_TRUE( Capture( ogre, actual ) );
                ASSERT_TRUE( textures == rml->GetTextureCreationCount() );
                TOgreNextContext* ogreContext = static_cast< TOgreNextContext* >( ogre );
                ASSERT_TRUE( ogreContext->GetRenderInterface()->GetGeometryCount() > 0 );
                ASSERT_TRUE( ogreContext->GetRenderInterface()->GetTextureCount() > 0 );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Render: the window shows the context over a 3D workspace, layers in their order, blended with premultiplied alpha" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CClearWorkspace scene;
            ASSERT_TRUE( scene.Add( *window, "RmlUiOgreNextLayers", Ogre::ColourValue( 0.0f, 0.0f, 1.0f, 1.0f ) ) );
            GUI::TGuiContextPtr lowerPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            GUI::TGuiContextPtr upperPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            GUI::CGUIContext* lower = lowerPtr.IsNULL() ? GUCEF_NULL : lowerPtr->AsGUIContext();
            GUI::CGUIContext* upper = upperPtr.IsNULL() ? GUCEF_NULL : upperPtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != lower && GUCEF_NULL != upper );
            if ( GUCEF_NULL != lower && GUCEF_NULL != upper )
            {
                upper->SetLayer( 1 );
                GUI::CWidget* red = lower->CreateWidget( "Panel", "Red", GUCEF_NULL );
                red->SetProperty( "Position", "0,10 0,10" );
                red->SetProperty( "Size", "0,100 0,100" );
                red->SetColourProperty( "BackgroundColour", GUI::CColour( 255, 0, 0, 128 ) );
                lower->ShowRoot( red, false );
                GUI::CWidget* green = upper->CreateWidget( "Panel", "Green", GUCEF_NULL );
                green->SetProperty( "Position", "0,60 0,60" );
                green->SetProperty( "Size", "0,100 0,100" );
                green->SetColourProperty( "BackgroundColour", GUI::CColour( 0, 255, 0, 255 ) );
                upper->ShowRoot( green, false );

                // a frame of the window: the redraw lets the layers prepare, the overlays draw after the workspace
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( window->RenderFrame( &pixels ) );
                ASSERT_TRUE( !pixels.IsNULL() && WindowWidth == pixels->GetWidthInPixels() );
                ASSERT_TRUE( PixelIs( pixels, 300, 300, 0, 0, 255 ) );
                ASSERT_TRUE( PixelIs( pixels, 30, 30, 128, 0, 127 ) );
                ASSERT_TRUE( PixelIs( pixels, 80, 80, 0, 255, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 150, 150, 0, 255, 0 ) );

                // the upper layer goes below
                upper->SetLayer( -1 );
                ASSERT_TRUE( window->RenderFrame( &pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 80, 80, 128, 127, 0 ) );

                // the presented frame of a context is the window's picture
                ASSERT_TRUE( lower->CapturePresentedFrame( pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 300, 300, 0, 0, 255 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Render: a context with a smaller logical resolution is scaled onto its present rectangle" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            GUI::TGuiContextPtr contextPtr = CreateOgreNextContext( windowPtr, 320, 240 );
            GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != context );
            if ( GUCEF_NULL != context )
            {
                context->SetPresentMode( GUI::PRESENTMODE_STRETCH );
                GUI::CWidget* panel = context->CreateWidget( "Panel", "Panel", GUCEF_NULL );
                panel->SetProperty( "Position", "0,10 0,10" );
                panel->SetProperty( "Size", "0,20 0,20" );
                panel->SetColourProperty( "BackgroundColour", GUI::CColour( 255, 255, 0, 255 ) );
                context->ShowRoot( panel, false );
                const GUI::CRect present = context->GetPresentRect();
                ASSERT_TRUE( 0 == present.left && 0 == present.top && (Int32) WindowWidth == present.width && (Int32) WindowHeight == present.height );
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( window->RenderFrame( &pixels ) );
                // logical 10..30 is window 20..60
                ASSERT_TRUE( PixelIs( pixels, 20, 20, 255, 255, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 59, 59, 255, 255, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 61, 61, 0, 0, 0 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Capture: the picture of one context has nothing of the workspace and the other layers, at the render size of the context, and presents nothing" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            GUI::TGuiContextPtr lowerPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            GUI::TGuiContextPtr upperPtr = CreateOgreNextContext( windowPtr, 320, 240 );
            GUI::CGUIContext* lower = lowerPtr.IsNULL() ? GUCEF_NULL : lowerPtr->AsGUIContext();
            GUI::CGUIContext* upper = upperPtr.IsNULL() ? GUCEF_NULL : upperPtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != lower && GUCEF_NULL != upper );
            if ( GUCEF_NULL != lower && GUCEF_NULL != upper )
            {
                upper->SetLayer( 1 );
                upper->SetPresentMode( GUI::PRESENTMODE_STRETCH );
                GUI::CWidget* red = lower->CreateWidget( "Panel", "Red", GUCEF_NULL );
                red->SetProperty( "Position", "0,10 0,10" );
                red->SetProperty( "Size", "0,100 0,100" );
                red->SetColourProperty( "BackgroundColour", Red );
                lower->ShowRoot( red, false );
                GUI::CWidget* green = upper->CreateWidget( "Panel", "Green", GUCEF_NULL );
                green->SetProperty( "Position", "0,20 0,20" );
                green->SetProperty( "Size", "0,40 0,40" );
                green->SetColourProperty( "BackgroundColour", Green );
                upper->ShowRoot( green, false );

                // the window has both: the upper layer is stretched, its panel is at 40..120
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( window->RenderFrame( &pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 20, 20, 255, 0, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 60, 60, 0, 255, 0 ) );

                const UInt64 frames = window->GetFrameCount();
                ASSERT_TRUE( Capture( lower, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 20, 20, 255, 0, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 60, 60, 255, 0, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 115, 115, 0, 0, 0 ) );

                // the upper context at its own size: its panel is at 20..60
                upper->RenderFrame( 16 );
                ASSERT_TRUE( upper->CaptureFrame( pixels ) && !pixels.IsNULL() );
                ASSERT_TRUE( 320 == pixels->GetWidthInPixels() && 240 == pixels->GetHeightInPixels() );
                ASSERT_TRUE( PixelIs( pixels, 19, 19, 0, 0, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 20, 20, 0, 255, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 59, 59, 0, 255, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 60, 60, 0, 0, 0 ) );
                ASSERT_TRUE( frames == window->GetFrameCount() );

                // and the window draws both again
                ASSERT_TRUE( window->RenderFrame( &pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 20, 20, 255, 0, 0 ) );
                ASSERT_TRUE( PixelIs( pixels, 60, 60, 0, 255, 0 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Effects: an effect fills its rectangle per pixel with its uniforms, cut to the clip, at the opacity of the tint, and one that is not there draws nothing" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            GUI::TGuiContextPtr contextPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != context );
            if ( GUCEF_NULL != context )
            {
                if ( !context->AreGpuEffectsSupported() )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RmlUiOgreNextContextTest: GUI effects are not available on this render system, the effect case is not run" );
                }
                else
                {
                    RegisterTestEffects( context );
                    ASSERT_TRUE( context->IsEffectAvailable( "test-gradient" ) );
                    ASSERT_TRUE( !context->IsEffectAvailable( "no-such-effect" ) );

                    GUI::CWidget* screen = Screen( context );
                    GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
                    surface->SetProperty( "Size", "1,0 1,0" );
                    const GUI::CGuiEffect* gradient = context->GetEffect( "test-gradient" );
                    GUI::CEffectParameters parameters;
                    gradient->MakeParameters( parameters );
                    ASSERT_TRUE( gradient->SetUniform( parameters, "blue", 0.5f ) );
                    surface->Clear();
                    surface->DrawEffect( "test-gradient", GUI::CRect( 100, 100, 256, 128 ), parameters );
                    surface->DrawEffect( "no-such-effect", GUI::CRect( 400, 100, 50, 50 ), parameters );
                    surface->PushClip( GUI::CRect( 100, 300, 128, 100 ) );
                    surface->DrawEffect( "test-gradient", GUI::CRect( 100, 300, 256, 100 ), parameters, GUI::CColour( 255, 255, 255, 128 ) );
                    surface->PopClip();
                    surface->Commit();

                    // the effects that RmlUi compiles while the render pass is open are in the first picture
                    IMAGE::TPixelMapPtr pixels;
                    ASSERT_TRUE( Capture( context, pixels ) );
                    // uv of pixel centres: ( x + 0.5 ) / width
                    ASSERT_TRUE( Near( PixelAt( pixels, 100, 100 ), GUI::CColour( 0, 1, 128, 255 ), 3 ) );
                    ASSERT_TRUE( Near( PixelAt( pixels, 227, 163 ), GUI::CColour( 127, 128, 128, 255 ), 3 ) );
                    ASSERT_TRUE( Near( PixelAt( pixels, 355, 227 ), GUI::CColour( 254, 254, 128, 255 ), 3 ) );
                    ASSERT_TRUE( Near( PixelAt( pixels, 99, 100 ), GUI::CColour( 0, 0, 0, 255 ) ) && Near( PixelAt( pixels, 356, 100 ), GUI::CColour( 0, 0, 0, 255 ) ) );
                    ASSERT_TRUE( Near( PixelAt( pixels, 420, 120 ), GUI::CColour( 0, 0, 0, 255 ) ) );
                    // half the opacity, and nothing right of the clip
                    ASSERT_TRUE( Near( PixelAt( pixels, 163, 349 ), GUI::CColour( 32, 64, 64, 255 ), 3 ) );
                    ASSERT_TRUE( Near( PixelAt( pixels, 240, 349 ), GUI::CColour( 0, 0, 0, 255 ) ) );

                    // the programs of effects are made before the pass and stay for the next frames
                    TOgreNextContext* ogreContext = static_cast< TOgreNextContext* >( context );
                    const UInt32 programs = ogreContext->GetRenderInterface()->GetEffectProgramCount();
                    const UInt32 skipped = ogreContext->GetRenderInterface()->GetSkippedEffectDrawCount();
                    ASSERT_TRUE( programs > 0 );
                    ASSERT_TRUE( 0 == skipped );
                    ASSERT_TRUE( Capture( context, pixels ) );
                    ASSERT_TRUE( programs == ogreContext->GetRenderInterface()->GetEffectProgramCount() );
                    ASSERT_TRUE( skipped == ogreContext->GetRenderInterface()->GetSkippedEffectDrawCount() );
                    context->DestroyWidget( screen );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Effects: an effect reads a cube texture of the context, a new revision of it is drawn, and a texture that is not there leaves the draw out" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            GUI::TGuiContextPtr contextPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != context && context->AreGpuEffectsSupported() );
            if ( GUCEF_NULL != context && context->AreGpuEffectsSupported() )
            {
                RegisterTestEffects( context );
                ASSERT_TRUE( context->HasTexture( "test-faces" ) );

                GUI::CWidget* screen = Screen( context );
                GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
                surface->SetProperty( "Size", "1,0 1,0" );
                const GUI::CGuiEffect* cube = context->GetEffect( "test-cube" );
                const Float32 directions[ 4 ][ 3 ] = { { 1.0f, 0.1f, 0.2f }, { 0.1f, -1.0f, 0.3f }, { -0.2f, 0.1f, 1.0f }, { 0.0f, 0.0f, -1.0f } };
                surface->Clear();
                for ( UInt32 i=0; i<4; ++i )
                {
                    GUI::CEffectParameters parameters;
                    cube->MakeParameters( parameters );
                    ASSERT_TRUE( cube->SetTexture( parameters, "faces", i < 3 ? "test-faces" : "no-such-texture" ) );
                    ASSERT_TRUE( cube->SetUniform( parameters, "direction", directions[ i ], 3 ) );
                    surface->DrawEffect( "test-cube", GUI::CRect( 50 + 100 * (Int32) i, 50, 64, 64 ), parameters );
                }
                surface->Commit();

                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( Capture( context, pixels ) );
                ASSERT_TRUE( Near( PixelAt( pixels, 82, 82 ), Red ) );
                ASSERT_TRUE( Near( PixelAt( pixels, 182, 82 ), Yellow ) );
                ASSERT_TRUE( Near( PixelAt( pixels, 282, 82 ), GUI::CColour( 0, 255, 255, 255 ) ) );
                ASSERT_TRUE( Near( PixelAt( pixels, 382, 82 ), GUI::CColour( 0, 0, 0, 255 ) ) );

                // a new revision of the texture is drawn
                GUCEF::vector< IMAGE::TPixelMapPtr > faces;
                for ( UInt32 f=0; f<6; ++f )
                    faces.push_back( MakeSolidImage( 4, 4, 255, 255, 255, 255 ) );
                GUI::CTextureDescription description;
                description.SetType( GUI::CTextureDescription::TEXTURETYPE_CUBE );
                ASSERT_TRUE( context->RegisterTexture( "test-faces", description, faces ) );
                ASSERT_TRUE( Capture( context, pixels ) );
                ASSERT_TRUE( Near( PixelAt( pixels, 82, 82 ), White ) );
                context->DestroyWidget( screen );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Effects: effects switched off or one that does not compile are not available, and draw nothing" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            GUI::TGuiContextPtr contextPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != context && context->AreGpuEffectsSupported() );
            if ( GUCEF_NULL != context && context->AreGpuEffectsSupported() )
            {
                RegisterTestEffects( context );
                GUI::CGuiEffect broken;
                broken.SetName( "test-broken" );
                broken.SetSource( "vec4 Effect( vec2 uv ) { return this is not GLSL; }\n" );
                ASSERT_TRUE( context->RegisterEffect( broken ) );
                ASSERT_TRUE( context->IsEffectAvailable( "test-broken" ) );

                GUI::CWidget* screen = Screen( context );
                GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
                surface->SetProperty( "Size", "1,0 1,0" );
                GUI::CEffectParameters parameters;
                context->GetEffect( "test-gradient" )->MakeParameters( parameters );
                GUI::CEffectParameters none;
                surface->Clear();
                surface->DrawEffect( "test-gradient", GUI::CRect( 100, 100, 100, 100 ), parameters );
                surface->DrawEffect( "test-broken", GUI::CRect( 300, 100, 100, 100 ), none );
                surface->Commit();

                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( Capture( context, pixels ) );
                ASSERT_TRUE( !Near( PixelAt( pixels, 150, 150 ), GUI::CColour( 0, 0, 0, 255 ) ) );
                ASSERT_TRUE( Near( PixelAt( pixels, 350, 150 ), GUI::CColour( 0, 0, 0, 255 ) ) );
                ASSERT_TRUE( !context->IsEffectAvailable( "test-broken" ) );
                ASSERT_TRUE( context->GetEffectSupportNote().HasSubstr( "test-broken" ) >= 0 );

                context->SetEffectsEnabled( false );
                ASSERT_TRUE( !context->IsEffectAvailable( "test-gradient" ) );
                ASSERT_TRUE( Capture( context, pixels ) );
                ASSERT_TRUE( Near( PixelAt( pixels, 150, 150 ), GUI::CColour( 0, 0, 0, 255 ) ) );
                context->SetEffectsEnabled( true );
                ASSERT_TRUE( Capture( context, pixels ) );
                ASSERT_TRUE( !Near( PixelAt( pixels, 150, 150 ), GUI::CColour( 0, 0, 0, 255 ) ) );
                context->DestroyWidget( screen );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Spheres: A lit globe, a glowing sphere and a banded one drawn by the GPU are the pictures of the CPU, at small, middle and large radii" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
            if ( !registry.IsRegistered( "json" ) )
                LoadJsonCodec();
            if ( !registry.IsRegistered( "json" ) )
                GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
            GUI::TGuiContextPtr contextPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != context && context->AreGpuEffectsSupported() );

            GUI::CWidget* root = Screen( context );
            GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", root ) );
            surface->SetProperty( "Size", "1,0 1,0" );

            const char* const texts[ 3 ] = { g_globe, g_glow, g_banded };
            const char* const names[ 3 ] = { "globe", "glow", "banded" };
            const Float64 radii[ 3 ] = { 12.0, 48.0, 160.0 };
            for ( UInt32 r=0; r<3; ++r )
            {
                VECTORGFX::CSphereRecipe recipe;
                ASSERT_TRUE( ReadRecipe( texts[ r ], recipe ) );
                VECTORGFX::CSphereShader shader;
                ASSERT_TRUE( shader.Setup( recipe, VECTORGFX::CDrawingParameters() ) );
                ASSERT_TRUE( GUI::CSphereEffect::RegisterEffect( *context, "test-sphere", shader ) );
                for ( UInt32 k=0; k<3; ++k )
                {
                    Float64 mean = 0.0, p99 = 0.0;
                    ASSERT_TRUE( CompareSphere( context, surface, shader, 12345, radii[ k ], 0.1, names[ r ], mean, p99 ) );
                    ASSERT_TRUE( context->IsEffectAvailable( "test-sphere" ) );
                    ASSERT_TRUE( mean <= 1.0 && p99 <= 4.0 );
                }
            }
            GUI::CSphereEffect::UnregisterMaps( *context, "test-sphere-maps" );
            context->DestroyWidget( root );
        }
        catch ( const TESTFW::STestSkipRequest& )
        {
            throw;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Render texture: a RenderContext widget shows an OgreNext texture of the application without a copy, a replaced texture at once, and a widget of another driver is refused" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            Ogre::TextureGpu* cyan = MakeSolidTexture( "RmlUiOgreNextTest/Cyan", 64, 64, 0, 255, 255, 255 );
            Ogre::TextureGpu* magenta = MakeSolidTexture( "RmlUiOgreNextTest/Magenta", 64, 64, 255, 0, 255, 255 );
            ASSERT_TRUE( GUCEF_NULL != cyan && GUCEF_NULL != magenta );

            GUI::TGuiContextPtr contextPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != context && GUCEF_NULL != cyan && GUCEF_NULL != magenta );
            if ( GUCEF_NULL != context && GUCEF_NULL != cyan && GUCEF_NULL != magenta )
            {
                TOgreNextContext* ogreContext = static_cast< TOgreNextContext* >( context );
                GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "RenderContext", "View", GUCEF_NULL ) );
                surface->SetProperty( "Position", "0,100 0,100" );
                surface->SetProperty( "Size", "0,128 0,96" );
                context->ShowRoot( surface, false );
                ASSERT_TRUE( GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextRenderContext::SetOgreNextTexture( *surface, cyan, GUI::CRect( 0, 0, 128, 96 ) ) );
                ASSERT_TRUE( GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextRenderContext::GetOgreNextTexture( *surface ) == cyan );
                GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay::TTextureGpuVector sampled;
                ogreContext->GetSampledRenderTextures( sampled );
                ASSERT_TRUE( 1 == sampled.size() && cyan == sampled[ 0 ] );

                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( Capture( context, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 150, 150, 0, 255, 255 ) );
                ASSERT_TRUE( PixelIs( pixels, 227, 195, 0, 255, 255 ) );
                ASSERT_TRUE( PixelIs( pixels, 228, 150, 0, 0, 0 ) );
                // no texture of the render interface was made for it
                ASSERT_TRUE( 1 == ogreContext->GetRenderInterface()->GetTextureCount() );

                // the application shows another texture in the widget
                ASSERT_TRUE( GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextRenderContext::SetOgreNextTexture( *surface, magenta, GUI::CRect( 0, 0, 128, 96 ) ) );
                ASSERT_TRUE( GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextRenderContext::GetOgreNextTexture( *surface ) == magenta );
                ASSERT_TRUE( Capture( context, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 150, 150, 255, 0, 255 ) );

                ASSERT_TRUE( GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextRenderContext::ClearOgreNextTexture( *surface ) );
                ASSERT_TRUE( GUCEF_NULL == GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextRenderContext::GetOgreNextTexture( *surface ) );
                ASSERT_TRUE( Capture( context, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 150, 150, 0, 0, 0 ) );
                ASSERT_FALSE( GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextRenderContext::SetOgreNextTexture( *surface, GUCEF_NULL, GUI::CRect( 0, 0, 10, 10 ) ) );

                // a widget of another driver's context is refused
                GUI::TGuiContextPtr nullPtr = CreateNullContext( WindowWidth, WindowHeight );
                GUI::CGUIContext* nullContext = nullPtr.IsNULL() ? GUCEF_NULL : nullPtr->AsGUIContext();
                if ( GUCEF_NULL != nullContext )
                {
                    GUI::CDrawSurface* other = static_cast< GUI::CDrawSurface* >( nullContext->CreateWidget( "RenderContext", "View", GUCEF_NULL ) );
                    ASSERT_FALSE( GUIDRIVERRMLUIOGRENEXT::CRmlUIOgreNextRenderContext::SetOgreNextTexture( *other, cyan, GUI::CRect( 0, 0, 10, 10 ) ) );
                }
            }
            contextPtr.Unlink();
            if ( GUCEF_NULL != cyan )
                DestroyTexture( cyan );
            if ( GUCEF_NULL != magenta )
                DestroyTexture( magenta );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Release: a context gives its overlay, geometry and textures back before its render interface goes" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            GUI::TGuiContextPtr contextPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
            ASSERT_TRUE( GUCEF_NULL != context );
            if ( GUCEF_NULL != context )
            {
                BuildMixedScene( context );
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( Capture( context, pixels ) );
                ASSERT_TRUE( !pixels.IsNULL() && !PixelIs( pixels, 30, 30, 0, 0, 0 ) );
            }
            contextPtr.Unlink();
            // the window draws on without it: nothing of the context is left in the picture
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( window->RenderFrame( &pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 30, 30, 0, 0, 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "Driver: stays registered when its contexts are gone, and the window draws on" ).C_String() )
        if ( !ready || GUCEF_NULL == window )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            GUI::TGuiContextPtr contextPtr = CreateOgreNextContext( windowPtr, WindowWidth, WindowHeight );
            ASSERT_TRUE( !contextPtr.IsNULL() );
            contextPtr.Unlink();
            ASSERT_TRUE( GUCEF_NULL != manager.GetGuiDriver( "RmlUiOgreNext" ) );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( window->RenderFrame( &pixels ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    DestroyWindow( windowPtr );
    systems.TearDown();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRmlUiOgreNextContextTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "guidriverRmlUIOgreNext.Context" );

    const EWindowMode mode = GetWindowMode();
    if ( WINDOWMODE_NONE == mode )
    {
        GUCEF_TESTFW_TESTCASE( "RmlUiOgreNext: windows are made only with GUCEF_TEST_X11_WINDOWS=1 on a display (a server for tests such as Xvfb), or without a display" )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0, no GUCEF_TEST_X11_WINDOWS=1 or not a Linux build" );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    // one Root per render system: the Root keeps the render system and the interface (GLX or headless EGL) it was made with
    TestContextCases( "OpenGL", "OgreNextRenderSystem_GL3Plus", mode );
    TestContextCases( "Vulkan", "OgreNextRenderSystem_Vulkan", mode );
}

/*-------------------------------------------------------------------------*/
