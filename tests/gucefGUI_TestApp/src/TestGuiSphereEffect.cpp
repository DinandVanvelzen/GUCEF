/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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
#include <algorithm>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_GUI_CSPHEREEFFECT_H
#include "gucefGUI_CSphereEffect.h"
#define GUCEF_GUI_CSPHEREEFFECT_H
#endif /* GUCEF_GUI_CSPHEREEFFECT_H ? */

#include "gucefGUI_TestCommon.h"
#include "gucefGUI_TestSphereSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The sphere test for the driver: its GPU draws what the CPU draws */
void
RunSphereEffectTests( const char* driverName, GUCEF::GUI::TGuiContextPtr ( *createContext )( void ) )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "Spheres (" ) + driverName + "): A lit globe, a glowing sphere and a banded one drawn by the GPU are the pictures of the CPU, at small, middle and large radii" ).C_String() )
    try
    {
        if ( !LoadLayoutCodecs() )
            GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context || !context->AreGpuEffectsSupported() )
            GUCEF_TESTFW_SKIP( "no GPU context for effects" );

        GUI::CWidget* root = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
        root->SetProperty( "Size", "1,0 1,0" );
        context->ShowRoot( root, false );
        GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", root ) );
        surface->SetProperty( "Size", "1,0 1,0" );

        const char* const texts[ 3 ] = { g_globe, g_glow, g_banded };
        const char* const names[ 3 ] = { "globe", "glow", "banded" };
        const Float64 radii[ 3 ] = { 12.0, 48.0, 160.0 };
        const UInt32 seeds[ 2 ] = { 12345, 777 };
        for ( UInt32 r=0; r<3; ++r )
        {
            VECTORGFX::CSphereRecipe recipe;
            ASSERT_TRUE( ReadRecipe( texts[ r ], recipe ) );
            VECTORGFX::CSphereShader shader;
            ASSERT_TRUE( shader.Setup( recipe, VECTORGFX::CDrawingParameters() ) );
            ASSERT_TRUE( GUI::CSphereEffect::RegisterEffect( *context, "test-sphere", shader ) );
            for ( UInt32 s=0; s<2; ++s )
            {
                for ( UInt32 k=0; k<3; ++k )
                {
                    Float64 mean = 0.0, p99 = 0.0;
                    ASSERT_TRUE( CompareSphere( context, surface, shader, seeds[ s ], radii[ k ], 0.1 + 0.2 * s, names[ r ], mean, p99 ) );
                    ASSERT_TRUE( context->IsEffectAvailable( "test-sphere" ) );
                    // the same GPU and CPU differ in the rounding of a value now and then: other GPUs, with other filtering, a bit more
                    ASSERT_TRUE( mean <= 1.0 && p99 <= 4.0 );
                }
            }
        }
        GUI::CSphereEffect::UnregisterMaps( *context, "test-sphere-maps" );
        ASSERT_FALSE( context->HasTexture( GUI::CSphereEffect::GetTextureAlias( "test-sphere-maps", 0 ) ) );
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
}

}

void
PerformGuiSphereEffectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.SphereEffect" );

    RunSphereEffectTests( "RmlUi", &CreateRmlUiContext );
    RunSphereEffectTests( "ImGui", &CreateImGuiContext );
}

/*-------------------------------------------------------------------------*/
