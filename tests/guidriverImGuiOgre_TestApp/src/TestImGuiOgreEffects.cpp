/*
 *  guidriverImGuiOgre_TestApp: tests of the gucefGUI driver ImGuiOgre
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

#include <string.h>

#include "imgui.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GUI_CGUIEFFECT_H
#include "gucefGUI_CGuiEffect.h"
#define GUCEF_GUI_CGUIEFFECT_H
#endif /* GUCEF_GUI_CGUIEFFECT_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#include "guidriverImGuiOgre_TestSupport.h"
#include "TestImGuiOgreScenes.h"

// the recipes and the comparison of the GPU with the CPU of the sphere tests of every driver
#include "../../gucefGUI_TestApp/include/gucefGUI_TestSphereSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMGUIOGRETEST {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUIDRIVERIMGUI;

namespace {

bool
HaveWindow( void )
{
    return TESTWINDOWMODE_NONE != GetTestWindowMode() && !GetMainTestWindow().IsNULL();
}

/** Same colour, give or take a little for the rounding of blending on a GPU */
bool
NearTo( const GUI::CColour& a, const GUI::CColour& b, Int32 tolerance = 2 )
{
    return Near( a, b, tolerance );
}

bool
CaptureFrame( GUI::CGUIContext* context, IMAGE::TPixelMapPtr& pixels )
{
    context->RenderFrame( 16 );
    return context->CaptureFrame( pixels ) && !pixels.IsNULL() && pixels->GetWidthInPixels() >= 640 && pixels->GetHeightInPixels() >= 480;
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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformImGuiOgreEffectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Effects" );

    if ( TESTWINDOWMODE_NONE == GetTestWindowMode() )
    {
        GUCEF_TESTFW_TESTCASE( "Effects: windows for the effect tests" )
        GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        GUCEF_TESTFW_TESTCASE_END
        return;
    }

    GUCEF_TESTFW_TESTCASE( "Effects (ImGuiOgre): an effect fills its rectangle per pixel with its uniforms, cut to the clip, at the opacity of the tint, and one that is not there draws nothing" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( "no Ogre window can be made" );
        GUI::TGuiContextPtr contextPtr = CreateImGuiOgreContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        if ( GUCEF_NULL != context )
        {
            ASSERT_TRUE( context->AreGpuEffectsSupported() );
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

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( CaptureFrame( context, pixels ) );
            // uv of pixel centres: ( x + 0.5 ) / width
            ASSERT_TRUE( NearTo( PixelAt( pixels, 100, 100 ), GUI::CColour( 0, 1, 128, 255 ), 3 ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 227, 163 ), GUI::CColour( 127, 128, 128, 255 ), 3 ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 355, 227 ), GUI::CColour( 254, 254, 128, 255 ), 3 ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 99, 100 ), Black ) && NearTo( PixelAt( pixels, 356, 100 ), Black ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 420, 120 ), Black ) );
            // half the opacity, and nothing right of the clip
            ASSERT_TRUE( NearTo( PixelAt( pixels, 163, 349 ), GUI::CColour( 32, 64, 64, 255 ), 3 ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 240, 349 ), Black ) );
            context->DestroyWidget( screen );
        }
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

    GUCEF_TESTFW_TESTCASE( "Effects (ImGuiOgre): an effect reads a cube texture of the context, a new revision of it is drawn, and a texture that is not there leaves the draw out" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( "no Ogre window can be made" );
        GUI::TGuiContextPtr contextPtr = CreateImGuiOgreContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        if ( GUCEF_NULL != context )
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
            ASSERT_TRUE( CaptureFrame( context, pixels ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 82, 82 ), Red ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 182, 82 ), Yellow ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 282, 82 ), GUI::CColour( 0, 255, 255, 255 ) ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 382, 82 ), Black ) );

            // a new revision of the texture is drawn
            GUCEF::vector< IMAGE::TPixelMapPtr > faces;
            for ( UInt32 f=0; f<6; ++f )
                faces.push_back( MakeSolidImage( 4, 4, 255, 255, 255, 255 ) );
            GUI::CTextureDescription description;
            description.SetType( GUI::CTextureDescription::TEXTURETYPE_CUBE );
            ASSERT_TRUE( context->RegisterTexture( "test-faces", description, faces ) );
            ASSERT_TRUE( CaptureFrame( context, pixels ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 82, 82 ), White ) );
            context->DestroyWidget( screen );
        }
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

    GUCEF_TESTFW_TESTCASE( "Effects (ImGuiOgre): effects switched off or one that does not compile are not available, and draw nothing" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( "no Ogre window can be made" );
        GUI::TGuiContextPtr contextPtr = CreateImGuiOgreContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        ASSERT_TRUE( GUCEF_NULL != context );
        if ( GUCEF_NULL != context )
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
            ASSERT_TRUE( CaptureFrame( context, pixels ) );
            ASSERT_TRUE( !NearTo( PixelAt( pixels, 150, 150 ), Black ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 350, 150 ), Black ) );
            ASSERT_TRUE( !context->IsEffectAvailable( "test-broken" ) );
            ASSERT_TRUE( context->GetEffectSupportNote().HasSubstr( "test-broken" ) >= 0 );

            context->SetEffectsEnabled( false );
            ASSERT_TRUE( !context->IsEffectAvailable( "test-gradient" ) );
            ASSERT_TRUE( CaptureFrame( context, pixels ) );
            ASSERT_TRUE( NearTo( PixelAt( pixels, 150, 150 ), Black ) );
            context->SetEffectsEnabled( true );
            ASSERT_TRUE( CaptureFrame( context, pixels ) );
            ASSERT_TRUE( !NearTo( PixelAt( pixels, 150, 150 ), Black ) );
            context->DestroyWidget( screen );
        }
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

    GUCEF_TESTFW_TESTCASE( "Spheres (ImGuiOgre): A lit globe, a glowing sphere and a banded one drawn by the GPU are the pictures of the CPU, at small, middle and large radii" )
    try
    {
        CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
        if ( !registry.IsRegistered( "json" ) )
            LoadTestPlugin( "dstorepluginJSONPARSER", "dstoreplugin" );
        if ( !registry.IsRegistered( "json" ) )
            GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( "no Ogre window can be made" );
        GUI::TGuiContextPtr contextPtr = CreateImGuiOgreContext();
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMGUIOGRETEST */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
