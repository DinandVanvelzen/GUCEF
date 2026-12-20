/*
 *  guidriverOgreNext_TestApp: Test application for the window backend OgreNext (guidriverOgreNext)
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

#include <Ogre.h>
#include <OgreRoot.h>
#include <OgreRenderSystem.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CWINDOWMANAGER_H
#include "gucefGUI_CWindowManager.h"
#define GUCEF_GUI_CWINDOWMANAGER_H
#endif /* GUCEF_GUI_CWINDOWMANAGER_H ? */

#ifndef GUCEF_GUI_CVIDEOSETTINGS_H
#include "gucefGUI_CVideoSettings.h"
#define GUCEF_GUI_CVIDEOSETTINGS_H
#endif /* GUCEF_GUI_CVIDEOSETTINGS_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CGUIEFFECT_H
#include "gucefGUI_CGuiEffect.h"
#define GUCEF_GUI_CGUIEFFECT_H
#endif /* GUCEF_GUI_CGUIEFFECT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#include "guidriverOgreNext_COgreNextWindowContext.h"
#define GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTWINDOWCONTEXT_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#include "guidriverOgreNext_COgreNextGuiMaterial.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIMATERIAL_H ? */

#ifndef GUIDRIVEROGRENEXT_COGRENEXTGUIEFFECTS_H
#include "guidriverOgreNext_COgreNextGuiEffects.h"
#define GUIDRIVEROGRENEXT_COGRENEXTGUIEFFECTS_H
#endif /* GUIDRIVEROGRENEXT_COGRENEXTGUIEFFECTS_H ? */

#include "TestOgreNextGuiEffects.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUIDRIVEROGRENEXT::COgreNextWindowContext TWindowContext;
typedef GUIDRIVEROGRENEXT::COgreNextGuiMaterial TMaterial;
typedef GUIDRIVEROGRENEXT::COgreNextGuiEffects TEffects;

const UInt32 TargetWidth = 128;
const UInt32 TargetHeight = 96;

/*-------------------------------------------------------------------------*/

/** One effect drawn into a rectangle of the target, in pixels with the origin at the top left */
class CEffectCommand
{
    public:

    CEffectCommand( void ) : name(), parameters(), left( 0 ), top( 0 ), right( 0 ), bottom( 0 ), opacity( 1.0f ), drawn( true ) {}

    CORE::CString name;
    GUI::CEffectParameters parameters;
    float left;
    float top;
    float right;
    float bottom;
    float opacity;
    bool drawn;             ///< whether the draw call was accepted in the last frame
};

typedef GUCEF::vector< CEffectCommand > TCommandVector;

/*-------------------------------------------------------------------------*/

/** A rig that draws effects into the overlay of a window with the material and the effects of the driver */
class CEffectOverlay : public GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay
{
    public:

    CEffectOverlay( void )
        : GUIDRIVEROGRENEXT::CIOgreNextWindowOverlay()
        , m_material( TMaterial::BLENDMODE_PREMULTIPLIED )
        , m_effects()
        , m_context( GUCEF_NULL, GUI::TWindowContextPtr() )
        , m_commands()
        , m_renderSystem( GUCEF_NULL )
        , m_beginFailures( 0 )
    {
    }

    virtual ~CEffectOverlay() GUCEF_VIRTUAL_OVERRIDE
    {
        TearDown();
    }

    bool SetUp( void )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        m_renderSystem = Ogre::Root::getSingleton().getRenderSystem();
        if ( !m_material.Initialize( m_renderSystem ) )
            return false;
        m_context.SetGpuEffectsSupported( true, "the effects of the test" );
        return m_effects.Initialise( m_material );
    }

    void TearDown( void )
    {
        if ( GUCEF_NULL == m_renderSystem )
            return;
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
        m_effects.Release();
        m_material.Release();
        m_renderSystem = GUCEF_NULL;
    }

    virtual Int32 GetOverlayOrder( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 0;
    }

    virtual void RenderOverlay( GUIDRIVEROGRENEXT::COgreNextGuiDrawContext& drawContext ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !m_material.BeginDrawing( drawContext ) )
        {
            ++m_beginFailures;
            return;
        }
        for ( size_t i=0; i<m_commands.size(); ++i )
        {
            CEffectCommand& c = m_commands[ i ];
            c.drawn = m_effects.DrawRectangle( m_context, c.name, c.parameters, c.left, c.top, c.right, c.bottom, (float) TargetWidth, (float) TargetHeight, 1.0f, c.opacity );
        }
        m_material.EndDrawing();
    }

    TMaterial m_material;
    TEffects m_effects;
    GUI::CGUIContext m_context;
    TCommandVector m_commands;
    UInt32 m_beginFailures;

    private:

    Ogre::RenderSystem* m_renderSystem;
};

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
MakeWindow( const char* rendererName, bool offscreen )
{GUCEF_TRACE;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
    if ( backend.IsNULL() )
        return GUI::TWindowContextPtr();
    GUI::CVideoSettings settings;
    settings.SetResolution( TargetWidth, TargetHeight, 32 );
    settings.SetFullscreenState( false );
    settings.SetVSyncState( false );
    settings.SetRenderer( rendererName );
    settings.SetFrequency( 0 );
    CORE::CValueList params;
    params.Set( "PlatformBackend", offscreen ? "Offscreen" : "XWinGL" );
    return backend->CreateWindowContext( "OgreNextGuiEffectsTest", settings, &params );
}

/*-------------------------------------------------------------------------*/

TWindowContext*
AsContext( const GUI::TWindowContextPtr& window )
{GUCEF_TRACE;

    if ( window.IsNULL() || TWindowContext::ClassTypeName != window->GetClassTypeName() )
        return GUCEF_NULL;
    return static_cast< TWindowContext* >( const_cast< GUI::CWindowContext* >( window.GetPointerAlways() ) );
}

/*-------------------------------------------------------------------------*/

void
DestroyWindow( GUI::TWindowContextPtr& window )
{GUCEF_TRACE;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
    if ( !backend.IsNULL() && !window.IsNULL() )
        backend->DestroyWindowContext( window );
    window.Unlink();
}

/*-------------------------------------------------------------------------*/

/** Whether the pixel of the RGBA pixel map has the colour, give or take 'tolerance' per channel */
bool
PixelIs( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, UInt8 r, UInt8 g, UInt8 b, Int32 tolerance )
{GUCEF_TRACE;

    if ( pixels.IsNULL() || x < 0 || y < 0 || x >= (Int32) pixels->GetWidthInPixels() || y >= (Int32) pixels->GetHeightInPixels() )
        return false;
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    const bool same = abs( (Int32) data[ 0 ] - r ) <= tolerance && abs( (Int32) data[ 1 ] - g ) <= tolerance && abs( (Int32) data[ 2 ] - b ) <= tolerance;
    if ( !same )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GuiEffectsTest: pixel " << x << "," << y << " is " << (UInt32) data[ 0 ] << "," << (UInt32) data[ 1 ] << ","
            << (UInt32) data[ 2 ] << "," << (UInt32) data[ 3 ] << ", expected " << (UInt32) r << "," << (UInt32) g << "," << (UInt32) b );
    }
    return same;
}

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
MakeImage( UInt32 width, UInt32 height, const UInt8* rgba )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    memcpy( pixels->GetDataPtr(), rgba, (size_t) width * height * 4 );
    return pixels;
}

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
MakeSolidImage( UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b )
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > data( (size_t) width * height * 4 );
    for ( UInt32 i=0; i<width*height; ++i )
    {
        data[ i * 4 ] = r;
        data[ i * 4 + 1 ] = g;
        data[ i * 4 + 2 ] = b;
        data[ i * 4 + 3 ] = 255;
    }
    return MakeImage( width, height, &data[ 0 ] );
}

/*-------------------------------------------------------------------------*/

CEffectCommand
MakeCommand( GUI::CGUIContext& context, const CORE::CString& effectName, float left, float top, float right, float bottom, float opacity = 1.0f )
{GUCEF_TRACE;

    CEffectCommand command;
    command.name = effectName;
    const GUI::CGuiEffect* effect = context.GetEffect( effectName );
    if ( GUCEF_NULL != effect )
        effect->MakeParameters( command.parameters );
    command.left = left;
    command.top = top;
    command.right = right;
    command.bottom = bottom;
    command.opacity = opacity;
    return command;
}

/*-------------------------------------------------------------------------*/

/** A window with an overlay that draws effects: made and taken down with the cases */
class CEffectWindow
{
    public:

    CEffectWindow( void ) : m_window(), m_context( GUCEF_NULL ), m_overlay(), m_collect( false ), m_registered( false ) {}

    ~CEffectWindow()
    {
        TearDown();
    }

    bool SetUp( const char* rendererName, bool offscreen )
    {
        m_window = MakeWindow( rendererName, offscreen );
        m_context = AsContext( m_window );
        if ( GUCEF_NULL == m_context )
            return false;
        if ( !m_overlay.SetUp() )
            return false;
        m_registered = m_context->RegisterOverlay( &m_overlay );
        return m_registered;
    }

    void TearDown( void )
    {
        if ( m_registered && GUCEF_NULL != m_context )
            m_context->UnregisterOverlay( &m_overlay );
        m_registered = false;
        m_overlay.TearDown();
        DestroyWindow( m_window );
        m_context = GUCEF_NULL;
    }

    /** Draws the commands in a frame and reads the picture back; true when every command was accepted */
    bool Draw( const TCommandVector& commands, IMAGE::TPixelMapPtr& pixels )
    {
        m_overlay.m_commands = commands;

        // the textures and programs are made before the render pass, as uploads end the pass that is open on Vulkan
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
            for ( size_t i=0; i<m_overlay.m_commands.size(); ++i )
                m_overlay.m_effects.Prepare( m_overlay.m_context, m_overlay.m_commands[ i ].name, m_overlay.m_commands[ i ].parameters );
        }
        const bool rendered = m_context->RenderFrame( &pixels );
        if ( m_collect )
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope scope;
            m_overlay.m_effects.CollectUnused( m_overlay.m_context );
        }
        if ( !rendered || 0 != m_overlay.m_beginFailures )
            return false;
        for ( size_t i=0; i<m_overlay.m_commands.size(); ++i )
            if ( !m_overlay.m_commands[ i ].drawn )
                return false;
        return true;
    }

    GUI::TWindowContextPtr m_window;
    TWindowContext* m_context;
    CEffectOverlay m_overlay;
    bool m_collect;

    private:

    bool m_registered;
};

/*-------------------------------------------------------------------------*/

GUI::CGuiEffect
MakeEffect( const char* name, const char* source )
{GUCEF_TRACE;

    GUI::CGuiEffect effect;
    effect.SetName( name );
    effect.SetSource( source );
    return effect;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextGuiEffectsSourceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNextGuiEffects: GLSL render systems have effects, Direct3D 11 and a render system without shading language have none, with a reason" )
        try
        {
            ASSERT_TRUE( TEffects::IsShadingLanguageSupported( "glsl" ) );
            ASSERT_TRUE( TEffects::IsShadingLanguageSupported( "glslvk" ) );
            ASSERT_FALSE( TEffects::IsShadingLanguageSupported( "hlsl" ) );
            ASSERT_FALSE( TEffects::IsShadingLanguageSupported( "metal" ) );
            ASSERT_FALSE( TEffects::IsShadingLanguageSupported( CORE::CString::Empty ) );
            ASSERT_TRUE( TEffects::GetUnsupportedNote( "glsl" ).IsNULLOrEmpty() );
            ASSERT_TRUE( TEffects::GetUnsupportedNote( "hlsl" ).HasSubstr( "hlsl" ) >= 0 );
            ASSERT_FALSE( TEffects::GetUnsupportedNote( CORE::CString::Empty ).IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "OgreNextGuiEffects: the program source declares uniforms in the parameter block and samplers per shading language" )
        try
        {
            GUI::CGuiEffect effect = MakeEffect( "source-test", "vec4 Effect( vec2 uv ) { return texture( map, uv ) * tint[ 1 ]; }" );
            ASSERT_TRUE( effect.AddSampler( "map", GUI::CGuiEffect::SAMPLER_2D ) );
            ASSERT_TRUE( effect.AddSampler( "faces", GUI::CGuiEffect::SAMPLER_CUBE ) );
            ASSERT_TRUE( effect.AddUniform( "tint", GUI::CGuiEffect::UNIFORM_VEC4, 2 ) );

            const CORE::CString gl = TEffects::MakeFragmentSource( effect, "glsl" );
            ASSERT_TRUE( gl.HasSubstr( "uniform sampler2D map;" ) >= 0 );
            ASSERT_TRUE( gl.HasSubstr( "uniform samplerCube faces;" ) >= 0 );
            ASSERT_TRUE( gl.HasSubstr( "uniform vec4 tint[2];" ) >= 0 );
            ASSERT_TRUE( gl.HasSubstr( "uniform vec2 gucef_Size;" ) >= 0 );
            ASSERT_TRUE( gl.HasSubstr( "map_t" ) < 0 );
            ASSERT_TRUE( gl.HasSubstr( "Effect( guiUv )" ) >= 0 );

            const CORE::CString vulkan = TEffects::MakeFragmentSource( effect, "glslvk" );
            ASSERT_TRUE( vulkan.HasSubstr( "layout( ogre_t1 ) uniform texture2D map_t;" ) >= 0 );
            ASSERT_TRUE( vulkan.HasSubstr( "layout( ogre_s1 ) uniform sampler map_s;" ) >= 0 );
            ASSERT_TRUE( vulkan.HasSubstr( "layout( ogre_t2 ) uniform textureCube faces_t;" ) >= 0 );
            ASSERT_TRUE( vulkan.HasSubstr( "#define faces vkSamplerCube( faces_t, faces_s )" ) >= 0 );
            ASSERT_TRUE( vulkan.HasSubstr( "layout( ogre_P0 ) uniform Params {" ) >= 0 );
            ASSERT_TRUE( vulkan.HasSubstr( "uniform vec4 tint[2];" ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextGuiEffectsCases( const char* rendererName, const char* label, bool ready, const char* reason, bool offscreen )
{GUCEF_TRACE;

    const CORE::CString prefix = CORE::CString( "OgreNextGuiEffects " ) + label + ": ";

    GUCEF_TESTFW_TESTCASE( ( prefix + "effects are available, a gradient takes its uniform and the opacity, a second frame makes no new program" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CEffectWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen ) );
            ASSERT_TRUE( rig.m_overlay.m_effects.IsAvailable() );
            ASSERT_FALSE( rig.m_overlay.m_effects.GetNote().IsNULLOrEmpty() );

            GUI::CGUIContext& context = rig.m_overlay.m_context;
            GUI::CGuiEffect gradient = MakeEffect( "test-gradient", "vec4 Effect( vec2 uv ) { return vec4( uv.x, uv.y, blue, 1.0 ); }" );
            ASSERT_TRUE( gradient.AddUniform( "blue", GUI::CGuiEffect::UNIFORM_FLOAT ) );
            ASSERT_TRUE( context.RegisterEffect( gradient ) );
            ASSERT_TRUE( context.IsEffectAvailable( "test-gradient" ) );

            TCommandVector commands;
            commands.push_back( MakeCommand( context, "test-gradient", 0, 0, 64, 48 ) );
            ASSERT_TRUE( gradient.SetUniform( commands[ 0 ].parameters, "blue", 0.5f ) );
            commands.push_back( MakeCommand( context, "test-gradient", 64, 48, 128, 96, 0.5f ) );
            ASSERT_TRUE( gradient.SetUniform( commands[ 1 ].parameters, "blue", 1.0f ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );

            // the pixel centre (x + 0.5) / 64 of the rectangle of 64 x 48
            ASSERT_TRUE( PixelIs( pixels, 32, 24, 129, 130, 128, 4 ) );
            ASSERT_TRUE( PixelIs( pixels, 0, 0, 2, 2, 128, 4 ) );
            ASSERT_TRUE( PixelIs( pixels, 63, 47, 253, 253, 128, 4 ) );
            // half opacity over black: the colour channels are multiplied by the alpha
            ASSERT_TRUE( PixelIs( pixels, 96, 72, 65, 65, 128, 4 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 10, 0, 0, 0, 2 ) );
            ASSERT_TRUE( 1 == rig.m_overlay.m_effects.GetProgramCount() );
            ASSERT_TRUE( 2 == rig.m_overlay.m_material.GetDrawCallCount() );
            const UInt32 psoCount = rig.m_overlay.m_material.GetNumPipelineStateObjects();
            ASSERT_TRUE( psoCount >= 1 );

            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 24, 129, 130, 128, 4 ) );
            ASSERT_TRUE( 1 == rig.m_overlay.m_effects.GetProgramCount() );
            ASSERT_TRUE( psoCount == rig.m_overlay.m_material.GetNumPipelineStateObjects() );

            // registering the effect again makes a new program from the new source
            GUI::CGuiEffect red = MakeEffect( "test-gradient", "vec4 Effect( vec2 uv ) { return vec4( 1.0, 0.0, 0.0, 1.0 ); }" );
            ASSERT_TRUE( context.RegisterEffect( red ) );
            commands.clear();
            commands.push_back( MakeCommand( context, "test-gradient", 0, 0, 64, 48 ) );
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 24, 255, 0, 0, 2 ) );
            ASSERT_TRUE( 1 == rig.m_overlay.m_effects.GetProgramCount() );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a 2D texture is drawn from its own texture unit with point and bilinear sampling, a cube texture is read by direction" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CEffectWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen ) );
            GUI::CGUIContext& context = rig.m_overlay.m_context;

            // red, green / blue, yellow
            static const UInt8 quadrants[ 16 ] = { 255, 0, 0, 255,   0, 255, 0, 255,
                                                   0, 0, 255, 255,   255, 255, 0, 255 };
            GUCEF::vector< IMAGE::TPixelMapPtr > faces;
            faces.push_back( MakeImage( 2, 2, quadrants ) );
            GUI::CTextureDescription point;
            point.SetLinear( false );
            ASSERT_TRUE( context.RegisterTexture( "quadrants-point", point, faces ) );
            GUI::CTextureDescription linear;
            linear.SetLinear( true );
            ASSERT_TRUE( context.RegisterTexture( "quadrants-linear", linear, faces ) );

            GUI::CGuiEffect plain = MakeEffect( "test-plain", "vec4 Effect( vec2 uv ) { return texture( map, uv ); }" );
            ASSERT_TRUE( plain.AddSampler( "map", GUI::CGuiEffect::SAMPLER_2D ) );
            ASSERT_TRUE( context.RegisterEffect( plain ) );

            GUI::CGuiEffect cube = MakeEffect( "test-cube", "vec4 Effect( vec2 uv ) { return texture( faces, direction ); }" );
            ASSERT_TRUE( cube.AddSampler( "faces", GUI::CGuiEffect::SAMPLER_CUBE ) );
            ASSERT_TRUE( cube.AddUniform( "direction", GUI::CGuiEffect::UNIFORM_VEC3 ) );
            ASSERT_TRUE( context.RegisterEffect( cube ) );

            const UInt8 colours[ 6 ][ 3 ] = { { 255, 0, 0 }, { 0, 255, 0 }, { 0, 0, 255 }, { 255, 255, 0 }, { 0, 255, 255 }, { 255, 0, 255 } };
            GUCEF::vector< IMAGE::TPixelMapPtr > cubeFaces;
            for ( UInt32 f=0; f<6; ++f )
                cubeFaces.push_back( MakeSolidImage( 4, 4, colours[ f ][ 0 ], colours[ f ][ 1 ], colours[ f ][ 2 ] ) );
            GUI::CTextureDescription cubeDescription;
            cubeDescription.SetType( GUI::CTextureDescription::TEXTURETYPE_CUBE );
            ASSERT_TRUE( context.RegisterTexture( "cube-faces", cubeDescription, cubeFaces ) );

            TCommandVector commands;
            commands.push_back( MakeCommand( context, "test-plain", 0, 0, 64, 48 ) );
            ASSERT_TRUE( plain.SetTexture( commands[ 0 ].parameters, "map", "quadrants-point" ) );
            commands.push_back( MakeCommand( context, "test-plain", 64, 0, 128, 48 ) );
            ASSERT_TRUE( plain.SetTexture( commands[ 1 ].parameters, "map", "quadrants-linear" ) );
            const Float32 plusX[ 3 ] = { 1.0f, 0.0f, 0.0f };
            const Float32 minusZ[ 3 ] = { 0.0f, 0.0f, -1.0f };
            commands.push_back( MakeCommand( context, "test-cube", 0, 48, 64, 96 ) );
            ASSERT_TRUE( cube.SetTexture( commands[ 2 ].parameters, "faces", "cube-faces" ) );
            ASSERT_TRUE( cube.SetUniform( commands[ 2 ].parameters, "direction", plusX, 3 ) );
            commands.push_back( MakeCommand( context, "test-cube", 64, 48, 128, 96 ) );
            ASSERT_TRUE( cube.SetTexture( commands[ 3 ].parameters, "faces", "cube-faces" ) );
            ASSERT_TRUE( cube.SetUniform( commands[ 3 ].parameters, "direction", minusZ, 3 ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 50, 10, 0, 255, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 40, 0, 0, 255, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 50, 40, 255, 255, 0, 3 ) );
            // bilinear: the middle of the four colours
            ASSERT_TRUE( PixelIs( pixels, 96, 24, 128, 128, 64, 12 ) );
            ASSERT_TRUE( PixelIs( pixels, 30, 70, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 70, 255, 0, 255, 3 ) );
            ASSERT_TRUE( 3 == rig.m_overlay.m_effects.GetTextureCount() );
            ASSERT_TRUE( 2 == rig.m_overlay.m_effects.GetProgramCount() );

            // the next frame reads the same textures
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 50, 10, 0, 255, 0, 3 ) );
            ASSERT_TRUE( 3 == rig.m_overlay.m_effects.GetTextureCount() );

            // a cube texture for a 2D sampler, and a texture that is not registered, leave the draw out
            ASSERT_TRUE( plain.SetTexture( commands[ 0 ].parameters, "map", "cube-faces" ) );
            ASSERT_FALSE( rig.Draw( commands, pixels ) );
            ASSERT_FALSE( rig.m_overlay.m_commands[ 0 ].drawn );
            ASSERT_TRUE( plain.SetTexture( commands[ 0 ].parameters, "map", "not-registered" ) );
            ASSERT_FALSE( rig.Draw( commands, pixels ) );
            ASSERT_FALSE( rig.m_overlay.m_commands[ 0 ].drawn );
            ASSERT_TRUE( rig.m_overlay.m_commands[ 1 ].drawn );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "levels are made by averaging when the texture wants them and read as they are when the faces bring them" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CEffectWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen ) );
            GUI::CGUIContext& context = rig.m_overlay.m_context;

            static const UInt8 quadrants[ 16 ] = { 255, 0, 0, 255,   0, 255, 0, 255,
                                                   0, 0, 255, 255,   255, 255, 0, 255 };
            GUCEF::vector< IMAGE::TPixelMapPtr > faces;
            faces.push_back( MakeImage( 2, 2, quadrants ) );
            GUI::CTextureDescription made;
            made.SetMipmaps( true );
            made.SetLinear( false );
            ASSERT_TRUE( context.RegisterTexture( "levels-made", made, faces ) );

            faces.push_back( MakeSolidImage( 1, 1, 255, 0, 255 ) );
            GUI::CTextureDescription given;
            given.SetMipmaps( true );
            given.SetLinear( false );
            given.SetLevels( 2 );
            ASSERT_TRUE( context.RegisterTexture( "levels-given", given, faces ) );

            GUI::CGuiEffect small = MakeEffect( "test-level", "vec4 Effect( vec2 uv ) { return textureLod( map, uv, 1.0 ); }" );
            ASSERT_TRUE( small.AddSampler( "map", GUI::CGuiEffect::SAMPLER_2D ) );
            ASSERT_TRUE( context.RegisterEffect( small ) );

            TCommandVector commands;
            commands.push_back( MakeCommand( context, "test-level", 0, 0, 64, 48 ) );
            ASSERT_TRUE( small.SetTexture( commands[ 0 ].parameters, "map", "levels-made" ) );
            commands.push_back( MakeCommand( context, "test-level", 64, 0, 128, 48 ) );
            ASSERT_TRUE( small.SetTexture( commands[ 1 ].parameters, "map", "levels-given" ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 10, 128, 128, 64, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 10, 255, 0, 255, 3 ) );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a matrix and an array uniform arrive in the layout of the render system" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CEffectWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen ) );
            GUI::CGUIContext& context = rig.m_overlay.m_context;

            GUI::CGuiEffect matrix = MakeEffect( "test-matrix", "vec4 Effect( vec2 uv ) { return vec4( m[ 1 ] * vec3( 0.0, 1.0, 0.0 ), 1.0 ); }" );
            ASSERT_TRUE( matrix.AddUniform( "m", GUI::CGuiEffect::UNIFORM_MAT3, 2 ) );
            ASSERT_TRUE( context.RegisterEffect( matrix ) );
            GUI::CGuiEffect array = MakeEffect( "test-array", "vec4 Effect( vec2 uv ) { return vec4( tint[ 2 ], 1.0 ) + vec4( pair[ 1 ], 0.0, 0.0 ); }" );
            ASSERT_TRUE( array.AddUniform( "tint", GUI::CGuiEffect::UNIFORM_VEC3, 3 ) );
            ASSERT_TRUE( array.AddUniform( "pair", GUI::CGuiEffect::UNIFORM_VEC2, 2 ) );
            ASSERT_TRUE( context.RegisterEffect( array ) );
            GUI::CGuiEffect scalars = MakeEffect( "test-scalars", "vec4 Effect( vec2 uv ) { return vec4( weights[ 0 ], weights[ 2 ], 0.0, 1.0 ); }" );
            ASSERT_TRUE( scalars.AddUniform( "weights", GUI::CGuiEffect::UNIFORM_FLOAT, 3 ) );
            ASSERT_TRUE( context.RegisterEffect( scalars ) );

            // column after column: the second matrix has the columns ( 0, 0, 0 ), ( 0.2, 0.4, 0.6 ), ( 0, 0, 0 ): m * ( 0, 1, 0 ) is its second column
            const Float32 matrices[ 18 ] = { 1, 0, 0,  0, 1, 0,  0, 0, 1,
                                             0, 0, 0,  0.2f, 0.4f, 0.6f,  0, 0, 0 };
            const Float32 tints[ 9 ] = { 0, 0, 0,  0, 0, 0,  0.1f, 0.5f, 0.9f };
            const Float32 pairs[ 4 ] = { 0, 0,  0.25f, 0 };
            const Float32 weights[ 3 ] = { 0.75f, 0.0f, 0.5f };

            TCommandVector commands;
            commands.push_back( MakeCommand( context, "test-matrix", 0, 0, 64, 48 ) );
            ASSERT_TRUE( matrix.SetUniform( commands[ 0 ].parameters, "m", matrices, 18 ) );
            commands.push_back( MakeCommand( context, "test-array", 64, 0, 128, 48 ) );
            ASSERT_TRUE( array.SetUniform( commands[ 1 ].parameters, "tint", tints, 9 ) );
            ASSERT_TRUE( array.SetUniform( commands[ 1 ].parameters, "pair", pairs, 4 ) );
            commands.push_back( MakeCommand( context, "test-scalars", 0, 48, 64, 96 ) );
            ASSERT_TRUE( scalars.SetUniform( commands[ 2 ].parameters, "weights", weights, 3 ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 24, 51, 102, 153, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 96, 24, 89, 128, 230, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 72, 191, 128, 0, 3 ) );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "an array uniform of which the effect reads the first elements only is drawn" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CEffectWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen ) );
            GUI::CGUIContext& context = rig.m_overlay.m_context;
            GUI::CGuiEffect effect = MakeEffect( "test-short-array", "vec4 Effect( vec2 uv ) { return colours[ 1 ]; }" );
            ASSERT_TRUE( effect.AddUniform( "colours", GUI::CGuiEffect::UNIFORM_VEC4, 8 ) );
            ASSERT_TRUE( context.RegisterEffect( effect ) );

            TCommandVector commands;
            commands.push_back( MakeCommand( context, "test-short-array", 0, 0, 64, 48 ) );
            Float32 colours[ 32 ];
            for ( UInt32 i=0; i<8; ++i )
            {
                colours[ i * 4 ] = 1 == i ? 0.0f : 1.0f;
                colours[ i * 4 + 1 ] = 1 == i ? 1.0f : 0.0f;
                colours[ i * 4 + 2 ] = 0.0f;
                colours[ i * 4 + 3 ] = 1.0f;
            }
            ASSERT_TRUE( effect.SetUniform( commands[ 0 ].parameters, "colours", colours, 32 ) );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 24, 0, 255, 0, 2 ) );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "an effect that does not compile, has too many samplers or is not registered is left out and reported, the others still draw" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CEffectWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen ) );
            GUI::CGUIContext& context = rig.m_overlay.m_context;

            GUI::CGuiEffect broken = MakeEffect( "test-broken", "vec4 Effect( vec2 uv ) { return this is not glsl; }" );
            ASSERT_TRUE( context.RegisterEffect( broken ) );
            GUI::CGuiEffect crowded = MakeEffect( "test-crowded", "vec4 Effect( vec2 uv ) { return vec4( 1.0 ); }" );
            for ( UInt32 i=0; i<8; ++i )
                ASSERT_TRUE( crowded.AddSampler( CORE::CString( "s" ) + CORE::ToString( i ), GUI::CGuiEffect::SAMPLER_2D ) );
            ASSERT_TRUE( context.RegisterEffect( crowded ) );
            GUI::CGuiEffect fine = MakeEffect( "test-fine", "vec4 Effect( vec2 uv ) { return vec4( 0.0, 1.0, 0.0, 1.0 ); }" );
            ASSERT_TRUE( context.RegisterEffect( fine ) );
            GUCEF::vector< IMAGE::TPixelMapPtr > faces;
            faces.push_back( MakeSolidImage( 2, 2, 255, 255, 255 ) );
            ASSERT_TRUE( context.RegisterTexture( "white", GUI::CTextureDescription(), faces ) );

            TCommandVector commands;
            commands.push_back( MakeCommand( context, "test-broken", 0, 0, 64, 48 ) );
            commands.push_back( MakeCommand( context, "test-crowded", 64, 0, 128, 48 ) );
            for ( UInt32 i=0; i<8; ++i )
                ASSERT_TRUE( crowded.SetTexture( commands[ 1 ].parameters, CORE::CString( "s" ) + CORE::ToString( i ), "white" ) );
            commands.push_back( MakeCommand( context, "test-missing", 0, 48, 64, 96 ) );
            commands.push_back( MakeCommand( context, "test-fine", 64, 48, 128, 96 ) );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_FALSE( rig.Draw( commands, pixels ) );
            ASSERT_FALSE( rig.m_overlay.m_commands[ 0 ].drawn );
            ASSERT_FALSE( rig.m_overlay.m_commands[ 1 ].drawn );
            ASSERT_FALSE( rig.m_overlay.m_commands[ 2 ].drawn );
            ASSERT_TRUE( rig.m_overlay.m_commands[ 3 ].drawn );
            ASSERT_TRUE( PixelIs( pixels, 100, 70, 0, 255, 0, 2 ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 24, 0, 0, 0, 2 ) );
            ASSERT_TRUE( PixelIs( pixels, 100, 20, 0, 0, 0, 2 ) );
            ASSERT_FALSE( context.IsEffectAvailable( "test-broken" ) );
            ASSERT_FALSE( context.IsEffectAvailable( "test-crowded" ) );
            ASSERT_TRUE( context.IsEffectAvailable( "test-fine" ) );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "more quads than the quad buffer holds are all drawn, and what the context let go of is released with its pipeline state objects" ).C_String() )
        if ( !ready )
            GUCEF_TESTFW_SKIP( reason );
        try
        {
            CEffectWindow rig;
            ASSERT_TRUE( rig.SetUp( rendererName, offscreen ) );
            GUI::CGUIContext& context = rig.m_overlay.m_context;

            GUI::CGuiEffect shade = MakeEffect( "test-shade", "vec4 Effect( vec2 uv ) { return vec4( level, 1.0 - level, 0.0, 1.0 ); }" );
            ASSERT_TRUE( shade.AddUniform( "level", GUI::CGuiEffect::UNIFORM_FLOAT ) );
            ASSERT_TRUE( context.RegisterEffect( shade ) );

            // 100 quads of 1 x 1 pixels in a row: the buffer starts with room for 64
            TCommandVector commands;
            for ( UInt32 i=0; i<100; ++i )
            {
                commands.push_back( MakeCommand( context, "test-shade", (float) ( i % 100 ), 0, (float) ( i % 100 ) + 1.0f, 1.0f ) );
                ASSERT_TRUE( shade.SetUniform( commands[ i ].parameters, "level", (Float32) i / 100.0f ) );
            }
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 0, 0, 0, 255, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 10, 0, 26, 230, 0, 4 ) );
            ASSERT_TRUE( PixelIs( pixels, 70, 0, 179, 77, 0, 4 ) );
            ASSERT_TRUE( PixelIs( pixels, 99, 0, 252, 3, 0, 4 ) );
            ASSERT_TRUE( 128 == rig.m_overlay.m_effects.GetQuadCapacity() );
            ASSERT_TRUE( 1 == rig.m_overlay.m_effects.GetProgramCount() );
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 70, 0, 179, 77, 0, 4 ) );
            ASSERT_TRUE( 128 == rig.m_overlay.m_effects.GetQuadCapacity() );

            // the effect goes: the program and its pipeline state objects with it, at the next collection
            const UInt32 psoCount = rig.m_overlay.m_material.GetNumPipelineStateObjects();
            ASSERT_TRUE( psoCount >= 1 );
            ASSERT_TRUE( context.UnregisterEffect( "test-shade" ) );
            rig.m_collect = true;
            commands.clear();
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( 0 == rig.m_overlay.m_effects.GetProgramCount() );
            ASSERT_TRUE( 0 == rig.m_overlay.m_material.GetNumPipelineStateObjects() );

            // and the material still draws
            rig.m_collect = false;
            ASSERT_TRUE( context.RegisterEffect( shade ) );
            commands.push_back( MakeCommand( context, "test-shade", 0, 0, 32, 32 ) );
            ASSERT_TRUE( shade.SetUniform( commands[ 0 ].parameters, "level", 1.0f ) );
            ASSERT_TRUE( rig.Draw( commands, pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 16, 16, 255, 0, 0, 2 ) );
            rig.TearDown();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
