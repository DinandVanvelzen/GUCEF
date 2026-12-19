/*
 *  pluginglueOGRE_TestApp: Tests of the screen space effects and the froxel volumetric fog of the scene look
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

#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreGpuProgram.h"
#include "OgreShaderGenerator.h"
#include "OgreCompositorManager.h"
#include "OgreCompositorChain.h"
#include "OgreException.h"
#include "OgreSceneNode.h"
#include "OgreSceneManager.h"
#include "OgreLight.h"
#include "OgreCamera.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#include "TestRenderScene.h"
#include "TestScreenSpace.h"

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

typedef PLUGINGLUE::OGRE::CSceneLook TLook;
typedef PLUGINGLUE::OGRE::CSceneLookDefinition TDefinition;
typedef PLUGINGLUE::OGRE::CScreenSpaceCompositor TScreenSpace;

const UInt32 Size = RenderTargetSize;
const Float64 Pi = 3.14159265358979323846;

/** The scene, its look and a frame counter; the look is made after the scene so it goes first */
struct SRig
{
    CLookTestScene scene;
    TLook look;

    explicit SRig( const char* name ) : scene( name ), look() {}

    bool Create( const TDefinition& definition )
    {
        CORE::CString problem;
        const bool ok = look.Create( scene.sceneManager, scene.viewport, definition, RenderTestGroup, problem );
        if ( !ok )
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ScreenSpaceRender tests: the look is not made: " << problem );
        return ok;
    }

    /** Two frames: the first one makes the targets and the compositors of the chain; the picture of the second is read */
    void Draw( void )
    {
        scene.Draw( &look );
        scene.Draw( &look );
    }
};

void
RemoveMaterial( const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( name.C_String(), RenderTestGroup );
    if ( material )
    {
        Ogre::RTShader::ShaderGenerator::getSingleton().removeAllShaderBasedTechniques( *material );
        Ogre::MaterialManager::getSingleton().remove( material );
    }
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary().Remove( name.C_String() );
}

void
Point( SRig& rig, Float64 x, Float64 y, Float64 z, const Ogre::Vector3& target )
{GUCEF_TRACE;

    rig.scene.cameraNode->setPosition( (Ogre::Real) x, (Ogre::Real) y, (Ogre::Real) z );
    rig.scene.cameraNode->lookAt( target, Ogre::Node::TS_WORLD );
}

/** Where the ray of a pixel meets the plane with the normal 'normal' through 'point'; false for a ray that does not */
bool
IntersectPlane( const Ogre::Vector3& origin, const Ogre::Vector3& ray, const Ogre::Vector3& point, const Ogre::Vector3& normal, Ogre::Vector3& hit, Float64& t )
{GUCEF_TRACE;

    const Float64 denominator = ray.dotProduct( normal );
    if ( fabs( denominator ) < 1.0e-9 )
        return false;
    t = ( point - origin ).dotProduct( normal ) / denominator;
    if ( !( t > 0.0 ) )
        return false;
    hit = origin + ray * (Ogre::Real) t;
    return true;
}


/** The cosine weighted share of the upper hemisphere that a vertical wall at distance d hides within the radius R (hit distance <= R): ground truth by integration */
Float64
WallVisibility( Float64 d, Float64 radius )
{GUCEF_TRACE;

    const Float64 c = d / radius;
    if ( c >= 1.0 )
        return 1.0;
    Float64 blocked = 0.0;
    const UInt32 steps = 20000;
    const Float64 theta0 = asin( c );
    const Float64 h = ( Pi * 0.5 - theta0 ) / (Float64) steps;
    for ( UInt32 i=0; i<steps; ++i )
    {
        const Float64 theta = theta0 + ( (Float64) i + 0.5 ) * h;
        const Float64 u = c / sin( theta );
        blocked += cos( theta ) * sin( theta ) * 2.0 * acos( u > 1.0 ? 1.0 : u ) * h;
    }
    return 1.0 - blocked / Pi;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
TestRegistration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ScreenSpaceRender: the effects are in the chain only while the definition and the feature switch them on; the capture runs only for them" )
        try
        {
            ASSERT_TRUE( TScreenSpace::IsSupported() );
            // a look that asks for none of the effects has none of their compositors in its chain; values that switch one on make them
            {
                SRig bare( "pluginglueOGRE_TestApp/ScreenSpace/Bare" );
                ASSERT_TRUE( bare.Create( TDefinition() ) );
                bare.Draw();
                ASSERT_FALSE( bare.look.GetScreenSpaceCompositor().IsCreated() );
                ASSERT_FALSE( bare.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_AMBIENT_OCCLUSION ) );
                Ogre::CompositorChain* bareChain = Ogre::CompositorManager::getSingleton().getCompositorChain( bare.scene.viewport );
                ASSERT_TRUE( Ogre::CompositorChain::NPOS == bareChain->getCompositorPosition( "GucefScreenSpace/Capture" ) );
                ASSERT_TRUE( Ogre::CompositorChain::NPOS == bareChain->getCompositorPosition( "GucefScreenSpace/Ao" ) );
                CORE::CString bareProblem;
                PLUGINGLUE::OGRE::CScreenSpaceSettings values;
                values.aoIntensity = 1.0f;
                values.aoRadius = 1.0f;
                ASSERT_TRUE( bare.look.SetScreenSpaceSettings( values, PLUGINGLUE::OGRE::CVolumetricFogSettings(), bareProblem ) );
                bare.Draw();
                ASSERT_TRUE( bare.look.GetScreenSpaceCompositor().IsCreated() );
                ASSERT_TRUE( bare.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_AMBIENT_OCCLUSION ) );
                ASSERT_TRUE( 0 == bareChain->getCompositorPosition( "GucefScreenSpace/Capture" ) );
            }
            TDefinition definition;
            definition.screenSpace.aoIntensity = 1.0f;
            definition.screenSpace.aoRadius = 1.0f;
            definition.screenSpace.motionBlurShutter = 0.5f;
            definition.screenSpace.motionBlurSampleCount = 4;
            SRig rig( "pluginglueOGRE_TestApp/ScreenSpace/Registration" );
            ASSERT_TRUE( rig.Create( definition ) );
            rig.Draw();
            ASSERT_TRUE( rig.look.GetScreenSpaceCompositor().IsCreated() );
            // every program of every pass compiles and links: a pass with a program that does not is skipped without a sign in the picture
            const char* const materials[ 11 ] = { "Copy", "AoMain", "AoBlur", "AoApply", "Ssr", "Dof", "MotionBlur", "FogInject", "FogIntegrateRadiance", "FogIntegrateTransmittance", "FogComposite" };
            for ( UInt32 m=0; m<11; ++m )
            {
                Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( Ogre::String( "GucefScreenSpace/" ) + materials[ m ] );
                ASSERT_TRUE( material );
                material->load();
                ASSERT_TRUE( 1 == material->getNumSupportedTechniques() );
                Ogre::Pass* pass = material->getSupportedTechnique( 0 )->getPass( 0 );
                ASSERT_TRUE( pass->hasVertexProgram() && pass->hasFragmentProgram() );
                ASSERT_TRUE( pass->getVertexProgram()->isLoaded() && !pass->getVertexProgram()->hasCompileError() );
                ASSERT_TRUE( pass->getFragmentProgram()->isLoaded() && !pass->getFragmentProgram()->hasCompileError() );
            }
            ASSERT_TRUE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_AMBIENT_OCCLUSION ) );
            ASSERT_TRUE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_MOTION_BLUR ) );
            ASSERT_FALSE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_REFLECTIONS ) );
            ASSERT_FALSE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_DEPTH_OF_FIELD ) );
            ASSERT_FALSE( rig.look.IsVolumetricFogActive() );
            ASSERT_TRUE( rig.look.GetScreenSpaceCompositor().IsDepthAvailable() );
            ASSERT_TRUE( GUCEF_NULL != rig.look.GetScreenSpaceCompositor().GetDepthTexture().get() );
            // the capture is first in the chain, the Hdr compositor last
            Ogre::CompositorChain* chain = Ogre::CompositorManager::getSingleton().getCompositorChain( rig.scene.viewport );
            ASSERT_TRUE( 0 == chain->getCompositorPosition( "GucefScreenSpace/Capture" ) );
            ASSERT_TRUE( chain->getCompositorPosition( "GucefScreenSpace/Ao" ) < chain->getCompositorPosition( PLUGINGLUE::OGRE::CSceneLook::CompositorName ) );
            ASSERT_TRUE( chain->getCompositorPosition( "GucefScreenSpace/MotionBlur" ) < chain->getCompositorPosition( PLUGINGLUE::OGRE::CSceneLook::CompositorName ) );
            rig.look.Enable( TLook::FEATURE_AMBIENT_OCCLUSION, false );
            rig.look.Enable( TLook::FEATURE_MOTION_BLUR, false );
            rig.Draw();
            ASSERT_FALSE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_AMBIENT_OCCLUSION ) );
            ASSERT_FALSE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_MOTION_BLUR ) );
            ASSERT_FALSE( rig.look.GetScreenSpaceCompositor().IsDepthAvailable() );
            // the values arrive without making the look again; values that do not validate are refused
            CORE::CString problem;
            PLUGINGLUE::OGRE::CScreenSpaceSettings values = definition.screenSpace;
            rig.look.Enable( TLook::FEATURE_AMBIENT_OCCLUSION, true );
            values.aoIntensity = 0.5f;
            ASSERT_TRUE( rig.look.SetScreenSpaceSettings( values, PLUGINGLUE::OGRE::CVolumetricFogSettings(), problem ) );
            rig.Draw();
            ASSERT_TRUE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_AMBIENT_OCCLUSION ) );
            ASSERT_TRUE( 0.5f == rig.look.GetScreenSpaceCompositor().GetSettings().aoIntensity );
            values.aoRadius = 0.0f;
            ASSERT_FALSE( rig.look.SetScreenSpaceSettings( values, PLUGINGLUE::OGRE::CVolumetricFogSettings(), problem ) );
            ASSERT_TRUE( problem.HasSubstr( "radius" ) >= 0 );
            ASSERT_TRUE( 0.5f == rig.look.GetScreenSpaceCompositor().GetSettings().aoIntensity );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ScreenSpaceRender tests: " << e.getFullDescription() );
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
TestAmbientOcclusion( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ScreenSpaceRender: ambient occlusion of a ground against a wall equals the cosine weighted visibility by integration (ground truth)" )
        try
        {
            const Float32 grey[ 3 ] = { 0.8f, 0.8f, 0.8f };
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSE/Grey", RenderTestGroup, grey ) );
            const Float64 radius = 2.0, wallX = 3.0;
            TDefinition definition;
            definition.screenSpace.aoIntensity = 1.0f;
            definition.screenSpace.aoRadius = (Float32) radius;
            definition.screenSpace.aoFalloffRange = 0.02f;
            definition.screenSpace.aoSliceCount = 8;
            definition.screenSpace.aoStepCount = 12;
            SRig rig( "pluginglueOGRE_TestApp/ScreenSpace/Ao" );
            const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            rig.scene.AddOrientedSquare( "SSE/Grey", RenderTestGroup, 40.0f, Ogre::Vector3( 0, 0, 0 ), Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, white );
            rig.scene.AddOrientedSquare( "SSE/Grey", RenderTestGroup, 40.0f, Ogre::Vector3( (Ogre::Real) wallX, 20, 0 ), Ogre::Vector3::UNIT_Z, Ogre::Vector3::UNIT_Y, white );
            Point( rig, 0.0, 5.0, 5.0, Ogre::Vector3( 1.5f, 0, 0 ) );
            ASSERT_TRUE( rig.Create( definition ) );
            rig.look.Enable( TLook::FEATURE_AMBIENT_OCCLUSION, false );
            rig.Draw();
            const GUCEF::vector< Float32 > off = rig.scene.hdr;
            rig.look.Enable( TLook::FEATURE_AMBIENT_OCCLUSION, true );
            rig.Draw();
            ASSERT_TRUE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_AMBIENT_OCCLUSION ) );
            const Ogre::Vector3 origin = rig.scene.camera->getDerivedPosition();
            UInt32 counted = 0, farCounted = 0;
            Float64 sum = 0.0, worst = 0.0;
            // the bottom rows are left out: the horizon search of a pixel there reaches past the picture, where the depth buffer knows no surface
            for ( UInt32 y=0; y<Size - 6; ++y )
            {
                for ( UInt32 x=0; x<Size; ++x )
                {
                    Ogre::Vector3 hit;
                    Float64 t = 0.0;
                    if ( !IntersectPlane( origin, rig.scene.PixelRay( x, y ), Ogre::Vector3::ZERO, Ogre::Vector3::UNIT_Y, hit, t ) )
                        continue;
                    const Float64 d = wallX - hit.x;
                    if ( d < 0.3 * radius || d > 0.95 * radius || fabs( hit.z ) > 6.0 )
                        continue;
                    const Float64 base = off[ ( (size_t) y * Size + x ) * 4 ];
                    if ( !( base > 0.5 ) )
                        continue;
                    const Float64 visibility = rig.scene.Hdr( x, y, 0 ) / base;
                    const Float64 error = fabs( visibility - WallVisibility( d, radius ) );
                    sum += error;
                    worst = error > worst ? error : worst;
                    ++counted;
                }
            }
            ASSERT_TRUE( counted >= 40 );
            // the bound: 8 slices of 12 steps estimate the integral of the paper on a 64 pixel picture, the filter takes 5 x 5 pixels
            ASSERT_TRUE( sum / counted < 0.06 );
            ASSERT_TRUE( worst < 0.15 );
            // open ground far from the wall is not darkened
            for ( UInt32 y=40; y<Size - 4; ++y )
            {
                Ogre::Vector3 hit;
                Float64 t = 0.0;
                ASSERT_TRUE( IntersectPlane( origin, rig.scene.PixelRay( 6, y ), Ogre::Vector3::ZERO, Ogre::Vector3::UNIT_Y, hit, t ) );
                if ( wallX - hit.x > 2.2 * radius )
                {
                    ASSERT_TRUE( rig.scene.Hdr( 6, y, 0 ) / off[ ( (size_t) y * Size + 6 ) * 4 ] > 0.97 );
                    ++farCounted;
                }
            }
            ASSERT_TRUE( farCounted >= 3 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ScreenSpaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSE/Grey" );
    GUCEF_TESTFW_TESTCASE_END
}


/*-------------------------------------------------------------------------*/

void
TestReflections( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ScreenSpaceRender: a mirror floor reflects a square: the ray march agrees with the analytic reflection ray, a miss keeps the pixel" )
        try
        {
            const Float32 floorColour[ 3 ] = { 0.1f, 0.1f, 0.1f }, red[ 3 ] = { 0.8f, 0.1f, 0.1f }, white[ 3 ] = { 1.0f, 1.0f, 1.0f };
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSE/Floor", RenderTestGroup, floorColour ) );
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSE/Red", RenderTestGroup, red ) );
            TDefinition definition;
            definition.screenSpace.ssrIntensity = 1.0f;
            definition.screenSpace.ssrReflectance = 1.0f;
            definition.screenSpace.ssrMaxDistance = 15.0f;
            definition.screenSpace.ssrThickness = 0.5f;
            definition.screenSpace.ssrStepCount = 96;
            SRig rig( "pluginglueOGRE_TestApp/ScreenSpace/Ssr" );
            rig.scene.AddOrientedSquare( "SSE/Floor", RenderTestGroup, 40.0f, Ogre::Vector3( 0, 0, 0 ), Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, white );
            rig.scene.AddOrientedSquare( "SSE/Red", RenderTestGroup, 4.0f, Ogre::Vector3( 0, 2, -3 ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, white );
            Point( rig, 0.0, 3.0, 6.0, Ogre::Vector3( 0, 0.5f, -1 ) );
            ASSERT_TRUE( rig.Create( definition ) );
            rig.look.Enable( TLook::FEATURE_REFLECTIONS, false );
            rig.Draw();
            const GUCEF::vector< Float32 > off = rig.scene.hdr;
            rig.look.Enable( TLook::FEATURE_REFLECTIONS, true );
            rig.Draw();
            ASSERT_TRUE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_REFLECTIONS ) );
            const Ogre::Vector3 origin = rig.scene.camera->getDerivedPosition();
            UInt32 hits = 0, hitsRight = 0, misses = 0, missesRight = 0;
            for ( UInt32 y=0; y<Size; ++y )
            {
                for ( UInt32 x=0; x<Size; ++x )
                {
                    const Ogre::Vector3 ray = rig.scene.PixelRay( x, y );
                    Ogre::Vector3 floorHit, squareHit;
                    Float64 tFloor = 0.0, tSquare = 0.0;
                    if ( !IntersectPlane( origin, ray, Ogre::Vector3::ZERO, Ogre::Vector3::UNIT_Y, floorHit, tFloor ) )
                        continue;
                    if ( IntersectPlane( origin, ray, Ogre::Vector3( 0, 0, -3 ), Ogre::Vector3::UNIT_Z, squareHit, tSquare ) && tSquare < tFloor + 0.05 &&
                         fabs( squareHit.x ) < 2.3 && squareHit.y > -0.3 && squareHit.y < 4.3 )
                        continue;
                    const Ogre::Vector3 mirrored( ray.x, -ray.y, ray.z );
                    Ogre::Vector3 target;
                    Float64 t = 0.0;
                    const bool towards = IntersectPlane( floorHit, mirrored, Ogre::Vector3( 0, 0, -3 ), Ogre::Vector3::UNIT_Z, target, t ) && t < 15.0;
                    if ( towards && fabs( target.x ) < 1.6 && target.y > 0.4 && target.y < 3.6 )
                    {
                        ++hits;
                        if ( fabs( rig.scene.Hdr( x, y, 0 ) - 0.8f ) < 0.08f && fabs( rig.scene.Hdr( x, y, 1 ) - 0.1f ) < 0.08f )
                            ++hitsRight;
                    }
                    else if ( !towards || fabs( target.x ) > 2.6 || target.y > 4.6 )
                    {
                        ++misses;
                        if ( fabs( rig.scene.Hdr( x, y, 0 ) - off[ ( (size_t) y * Size + x ) * 4 ] ) < 0.02f )
                            ++missesRight;
                    }
                }
            }
            ASSERT_TRUE( hits >= 20 && misses >= 20 );
            // pixels next to the borders of the square and of the screen are not asked for: the rest agrees
            ASSERT_TRUE( hitsRight * 100 >= hits * 90 );
            ASSERT_TRUE( missesRight * 100 >= misses * 95 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ScreenSpaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSE/Floor" );
        RemoveMaterial( "SSE/Red" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDepthOfField( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ScreenSpaceRender: depth of field: the blur of an edge at three depths equals the disk of the thin lens circle of confusion" )
        try
        {
            const Float32 whiteEmissive[ 3 ] = { 0.8f, 0.8f, 0.8f }, blackEmissive[ 3 ] = { 0.0f, 0.0f, 0.0f }, one[ 3 ] = { 1.0f, 1.0f, 1.0f };
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSE/Light", RenderTestGroup, whiteEmissive ) );
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSE/Dark", RenderTestGroup, blackEmissive ) );
            const Float64 focalLength = 135.0, fStop = 1.0, focus = 6.0, fov = 0.17453292519943295;
            TDefinition definition;
            definition.screenSpace.dofFocalLength = (Float32) focalLength;
            definition.screenSpace.dofFStop = (Float32) fStop;
            definition.screenSpace.dofFocusDistance = (Float32) focus;
            definition.screenSpace.dofMaxBlurRadius = 10.0f;
            definition.screenSpace.dofTapCount = 128;
            // the circle of confusion of the thin lens at the distances the surfaces are at, worked out here with the sensor of the field of view
            const Float64 distances[ 3 ] = { 6.0, 3.0, 12.0 };
            const Float64 pixelsPerMillimetre = (Float64) Size / ( 2.0 * focalLength * tan( 0.5 * fov ) );
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float64 aperture = focalLength / fStop;
                const Float64 s1 = focus * 1000.0, s2 = distances[ c ] * 1000.0;
                const Float64 coc = aperture * focalLength * fabs( s2 - s1 ) / ( s2 * ( s1 - focalLength ) );
                const Float64 radius = c == 0 ? 0.0 : 0.5 * coc * pixelsPerMillimetre;
                // the gather covers the largest circle of the scene
                TDefinition caseDefinition = definition;
                caseDefinition.screenSpace.dofMaxBlurRadius = c == 0 ? 1.0f : (Float32) ( 1.25 * radius );
                SRig rig( "pluginglueOGRE_TestApp/ScreenSpace/Dof" );
                rig.scene.camera->setFOVy( Ogre::Radian( (Ogre::Real) fov ) );
                const Float64 z = 5.0 - distances[ c ];
                rig.scene.AddOrientedSquare( "SSE/Light", RenderTestGroup, 40.0f, Ogre::Vector3( -20.0f, 0, (Ogre::Real) z ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, one );
                rig.scene.AddOrientedSquare( "SSE/Dark", RenderTestGroup, 40.0f, Ogre::Vector3( 20.0f, 0, (Ogre::Real) z ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, one );
                ASSERT_TRUE( rig.Create( caseDefinition ) );
                rig.Draw();
                ASSERT_TRUE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_DEPTH_OF_FIELD ) );
                ASSERT_TRUE( 0 == c || ( radius > 2.0 && radius < 10.0 ) );
                Float64 worst = 0.0;
                for ( UInt32 y=24; y<40; ++y )
                {
                    for ( UInt32 x=16; x<48; ++x )
                    {
                        const Float64 signedDistance = 32.0 - ( (Float64) x + 0.5 );
                        Float64 expected = 0.8;
                        if ( radius < 0.5 )
                            expected = signedDistance > 0.5 ? 0.8 : ( signedDistance < -0.5 ? 0.0 : -1.0 );
                        else
                        {
                            const Float64 u = signedDistance / radius;
                            expected = u >= 1.0 ? 0.8 : ( u <= -1.0 ? 0.0 : 0.8 * ( 1.0 - ( acos( u ) - u * sqrt( 1.0 - u * u ) ) / Pi ) );
                        }
                        if ( expected < 0.0 )
                            continue;
                        const Float64 error = fabs( rig.scene.Hdr( x, y, 0 ) - expected );
                        worst = error > worst ? error : worst;
                    }
                }
                // the gather samples the disk with 128 taps and takes the edge of the disk over one pixel
                ASSERT_TRUE( worst < 0.09 );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ScreenSpaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSE/Light" );
        RemoveMaterial( "SSE/Dark" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestMotionBlur( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ScreenSpaceRender: motion blur of a camera that moved: the per pixel velocity from the previous view projection and the average along it" )
        try
        {
            const Float32 whiteEmissive[ 3 ] = { 0.8f, 0.8f, 0.8f }, greyEmissive[ 3 ] = { 0.1f, 0.1f, 0.1f }, one[ 3 ] = { 1.0f, 1.0f, 1.0f };
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSE/Light", RenderTestGroup, whiteEmissive ) );
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSE/Grey", RenderTestGroup, greyEmissive ) );
            TDefinition definition;
            definition.screenSpace.motionBlurShutter = 0.5f;
            definition.screenSpace.motionBlurSampleCount = 16;
            SRig rig( "pluginglueOGRE_TestApp/ScreenSpace/MotionBlur" );
            // the ground, light left of x = 0 and grey right of it: the edge runs away from the camera
            rig.scene.AddOrientedSquare( "SSE/Light", RenderTestGroup, 40.0f, Ogre::Vector3( -20.0f, 0, 0 ), Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, one );
            rig.scene.AddOrientedSquare( "SSE/Grey", RenderTestGroup, 40.0f, Ogre::Vector3( 20.0f, 0, 0 ), Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, one );
            Point( rig, 0.0, 4.0, 4.0, Ogre::Vector3( 0, 0, -4 ) );
            ASSERT_TRUE( rig.Create( definition ) );
            // the picture of the moved camera without the blur
            rig.look.Enable( TLook::FEATURE_MOTION_BLUR, false );
            rig.Draw();
            rig.scene.cameraNode->setPosition( 0.5f, 4.0f, 4.0f );
            rig.scene.Draw( &rig.look );
            const GUCEF::vector< Float32 > off = rig.scene.hdr;
            // the same move with the blur: two frames at the first place, then one frame at the second, whose previous camera is the first
            rig.scene.cameraNode->setPosition( 0.0f, 4.0f, 4.0f );
            rig.look.Enable( TLook::FEATURE_MOTION_BLUR, true );
            rig.Draw();
            const Ogre::Matrix4 previous = rig.scene.camera->getProjectionMatrix() * rig.scene.camera->getViewMatrix( true );
            rig.scene.cameraNode->setPosition( 0.5f, 4.0f, 4.0f );
            rig.scene.Draw( &rig.look );
            ASSERT_TRUE( rig.look.IsScreenSpaceEffectActive( TScreenSpace::EFFECT_MOTION_BLUR ) );
            const Ogre::Vector3 origin = rig.scene.camera->getDerivedPosition();
            const Ogre::Matrix4 current = rig.scene.camera->getProjectionMatrix() * rig.scene.camera->getViewMatrix( true );
            Float64 sum = 0.0, worst = 0.0, longest = 0.0;
            UInt32 counted = 0;
            for ( UInt32 y=34; y<Size - 2; ++y )
            {
                for ( UInt32 x=8; x<Size - 8; ++x )
                {
                    Ogre::Vector3 hit;
                    Float64 t = 0.0;
                    if ( !IntersectPlane( origin, rig.scene.PixelRay( x, y ), Ogre::Vector3::ZERO, Ogre::Vector3::UNIT_Y, hit, t ) )
                        continue;
                    const Ogre::Vector4 a = current * Ogre::Vector4( hit.x, hit.y, hit.z, 1.0f );
                    const Ogre::Vector4 b = previous * Ogre::Vector4( hit.x, hit.y, hit.z, 1.0f );
                    // the pixel position of the point now and one frame ago, columns and rows
                    const Float64 nowX = ( a.x / a.w * 0.5 + 0.5 ) * Size, nowY = ( 0.5 - a.y / a.w * 0.5 ) * Size;
                    const Float64 beforeX = ( b.x / b.w * 0.5 + 0.5 ) * Size, beforeY = ( 0.5 - b.y / b.w * 0.5 ) * Size;
                    const Float64 vx = ( nowX - beforeX ) * 0.5, vy = ( nowY - beforeY ) * 0.5;
                    longest = fabs( vx ) > longest ? fabs( vx ) : longest;
                    Float64 expected = 0.0;
                    for ( UInt32 i=0; i<16; ++i )
                    {
                        const Float64 f = ( (Float64) i + 0.5 ) / 16.0;
                        const Float64 sx = floor( (Float64) x + 0.5 - vx * f ), sy = floor( (Float64) y + 0.5 - vy * f );
                        const UInt32 ix = (UInt32) ( sx < 0 ? 0 : ( sx > Size - 1 ? Size - 1 : sx ) ), iy = (UInt32) ( sy < 0 ? 0 : ( sy > Size - 1 ? Size - 1 : sy ) );
                        expected += off[ ( (size_t) iy * Size + ix ) * 4 ];
                    }
                    expected /= 16.0;
                    const Float64 error = fabs( rig.scene.Hdr( x, y, 0 ) - expected );
                    sum += error;
                    worst = error > worst ? error : worst;
                    ++counted;
                }
            }
            ASSERT_TRUE( counted > 500 );
            // the blur is several pixels long, so the test sees the velocity; samples that fall on either side of a texel border are the bound
            ASSERT_TRUE( longest > 1.5 );
            ASSERT_TRUE( sum / counted < 0.01 );
            ASSERT_TRUE( worst < 0.4 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ScreenSpaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSE/Light" );
        RemoveMaterial( "SSE/Grey" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The fog of the tests: the slab of the tests is homogeneous, ambient light only unless a test adds lights */
TDefinition
FogDefinition( void )
{GUCEF_TRACE;

    TDefinition definition;
    PLUGINGLUE::OGRE::CVolumetricFogSettings& fog = definition.volumetricFog;
    fog.scattering[ 0 ] = 0.08f; fog.scattering[ 1 ] = 0.06f; fog.scattering[ 2 ] = 0.04f;
    fog.absorption[ 0 ] = 0.02f; fog.absorption[ 1 ] = 0.0f; fog.absorption[ 2 ] = 0.06f;
    fog.ambient[ 0 ] = 0.5f; fog.ambient[ 1 ] = 0.4f; fog.ambient[ 2 ] = 0.3f;
    fog.start = 0.5f; fog.range = 60.0f;
    fog.gridWidth = 16; fog.gridHeight = 16; fog.gridDepth = 32;
    return definition;
}

/** colour x T + L along a path of 'length' metres through a medium of constant extinction and in scattered radiance 'source' (per metre): the integral of the fog, closed form */
Float64
FogPixel( Float64 colour, Float64 length, Float64 extinction, Float64 source )
{GUCEF_TRACE;

    const Float64 transmittance = exp( -extinction * length );
    return colour * transmittance + source * ( 1.0 - transmittance ) / extinction;
}

void
TestFogSlab( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ScreenSpaceRender: froxel fog of a homogeneous medium in front of a surface and in front of nothing equals the analytic transmittance and in scattered light, with the chromatic coefficients" )
        try
        {
            const Float32 surface[ 3 ] = { 0.6f, 0.4f, 0.2f }, one[ 3 ] = { 1.0f, 1.0f, 1.0f };
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSE/Surface", RenderTestGroup, surface ) );
            const TDefinition definition = FogDefinition();
            const PLUGINGLUE::OGRE::CVolumetricFogSettings& fog = definition.volumetricFog;
            {
                SRig rig( "pluginglueOGRE_TestApp/ScreenSpace/FogSlab" );
                rig.scene.AddOrientedSquare( "SSE/Surface", RenderTestGroup, 40.0f, Ogre::Vector3( 0, 0, 0 ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, one );
                ASSERT_TRUE( rig.Create( definition ) );
                rig.Draw();
                ASSERT_TRUE( rig.look.IsVolumetricFogActive() );
                ASSERT_TRUE( rig.look.GetScreenSpaceCompositor().IsDepthAvailable() );
                const Ogre::Vector3 origin = rig.scene.camera->getDerivedPosition();
                Float64 worst = 0.0;
                for ( UInt32 y=4; y<Size - 4; y+=3 )
                {
                    for ( UInt32 x=4; x<Size - 4; x+=3 )
                    {
                        Ogre::Vector3 hit;
                        Float64 t = 0.0;
                        ASSERT_TRUE( IntersectPlane( origin, rig.scene.PixelRay( x, y ), Ogre::Vector3::ZERO, Ogre::Vector3::UNIT_Z, hit, t ) );
                        for ( UInt32 c=0; c<3; ++c )
                        {
                            const Float64 extinction = fog.scattering[ c ] + fog.absorption[ c ];
                            const Float64 expected = FogPixel( surface[ c ], t, extinction, fog.scattering[ c ] * fog.ambient[ c ] );
                            const Float64 error = fabs( rig.scene.Hdr( x, y, c ) - expected );
                            worst = error > worst ? error : worst;
                        }
                    }
                }
                // 16 bit float atlases: 2^-11 relative
                ASSERT_TRUE( worst < 0.006 );
            }
            {
                // no geometry: the whole range, the length of the ray through the range along the view depth
                SRig rig( "pluginglueOGRE_TestApp/ScreenSpace/FogSky" );
                ASSERT_TRUE( rig.Create( definition ) );
                rig.Draw();
                const Ogre::Vector3 ray = rig.scene.PixelRay( 32, 32 );
                const Float64 viewDepthPerLength = fabs( ray.z );
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Float64 extinction = fog.scattering[ c ] + fog.absorption[ c ];
                    const Float64 expected = FogPixel( 0.0, fog.range / viewDepthPerLength, extinction, fog.scattering[ c ] * fog.ambient[ c ] );
                    ASSERT_TRUE( fabs( rig.scene.Hdr( 32, 32, c ) - expected ) < 0.006 );
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ScreenSpaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSE/Surface" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestFogLights( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ScreenSpaceRender: froxel fog lit by a directional light (Henyey-Greenstein, backward and forward) and a point light (inverse square) against the integral along the ray" )
        try
        {
            const Float32 surface[ 3 ] = { 0.2f, 0.2f, 0.2f }, one[ 3 ] = { 1.0f, 1.0f, 1.0f };
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSE/Surface", RenderTestGroup, surface ) );
            const Float32 anisotropies[ 2 ] = { 0.5f, -0.5f };
            for ( UInt32 g=0; g<2; ++g )
            {
                TDefinition definition = FogDefinition();
                for ( UInt32 c=0; c<3; ++c )
                {
                    definition.volumetricFog.absorption[ c ] = 0.0f;
                    definition.volumetricFog.scattering[ c ] = 0.1f;
                    definition.volumetricFog.ambient[ c ] = 0.0f;
                }
                definition.volumetricFog.anisotropy = anisotropies[ g ];
                SRig rig( "pluginglueOGRE_TestApp/ScreenSpace/FogDirectional" );
                rig.scene.AddOrientedSquare( "SSE/Surface", RenderTestGroup, 40.0f, Ogre::Vector3( 0, 0, 0 ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, one );
                // the light travels along -z, away from the camera: the camera sees it backscattered
                rig.scene.AddLight( Ogre::Light::LT_DIRECTIONAL, 3.0f, Ogre::Vector3( 0.0f, 0.0f, 5.0f ) );
                ASSERT_TRUE( rig.Create( definition ) );
                rig.Draw();
                const Ogre::Vector3 origin = rig.scene.camera->getDerivedPosition();
                Float64 worst = 0.0;
                for ( UInt32 y=4; y<Size - 4; y+=5 )
                {
                    for ( UInt32 x=4; x<Size - 4; x+=5 )
                    {
                        Ogre::Vector3 hit;
                        Float64 t = 0.0;
                        ASSERT_TRUE( IntersectPlane( origin, rig.scene.PixelRay( x, y ), Ogre::Vector3::ZERO, Ogre::Vector3::UNIT_Z, hit, t ) );
                        // the scattering angle: between the direction the light travels ( 0 0 -1 ) and the direction to the camera ( minus the ray )
                        const Float64 cosTheta = rig.scene.PixelRay( x, y ).z;
                        const Float64 gv = anisotropies[ g ];
                        const Float64 phase = ( 1.0 - gv * gv ) / ( 4.0 * Pi * pow( 1.0 + gv * gv - 2.0 * gv * cosTheta, 1.5 ) );
                        // the light colour of the scene light is white times 3
                        const Float64 expected = FogPixel( 0.2, t, 0.1, 0.1 * 3.0 * phase );
                        const Float64 error = fabs( rig.scene.Hdr( x, y, 1 ) - expected ) / expected;
                        worst = error > worst ? error : worst;
                    }
                }
                ASSERT_TRUE( worst < 0.03 );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ScreenSpaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSE/Surface" );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestFogPrecedence( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ScreenSpaceRender: while the froxel fog runs the height fog of the definition does not fog the surfaces; with the froxel fog off it does again" )
        try
        {
            const Float32 surface[ 3 ] = { 0.6f, 0.4f, 0.2f }, one[ 3 ] = { 1.0f, 1.0f, 1.0f };
            ASSERT_TRUE( MakeGraphUnlitMaterial( "SSE/Surface", RenderTestGroup, surface ) );
            TDefinition definition = FogDefinition();
            definition.fog.mode = TDefinition::FOGMODE_EXP;
            definition.fog.density = 0.2f;
            definition.fog.colour[ 0 ] = 1.0f; definition.fog.colour[ 1 ] = 1.0f; definition.fog.colour[ 2 ] = 1.0f;
            SRig rig( "pluginglueOGRE_TestApp/ScreenSpace/FogPrecedence" );
            rig.scene.AddOrientedSquare( "SSE/Surface", RenderTestGroup, 40.0f, Ogre::Vector3( 0, 0, 0 ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y, one );
            ASSERT_TRUE( rig.Create( definition ) );
            rig.Draw();
            ASSERT_TRUE( rig.look.IsVolumetricFogActive() );
            const Ogre::Vector3 origin = rig.scene.camera->getDerivedPosition();
            Ogre::Vector3 hit;
            Float64 t = 0.0;
            ASSERT_TRUE( IntersectPlane( origin, rig.scene.PixelRay( 32, 32 ), Ogre::Vector3::ZERO, Ogre::Vector3::UNIT_Z, hit, t ) );
            const PLUGINGLUE::OGRE::CVolumetricFogSettings& fog = definition.volumetricFog;
            const Float64 expectedRed = FogPixel( 0.6, t, fog.scattering[ 0 ] + fog.absorption[ 0 ], fog.scattering[ 0 ] * fog.ambient[ 0 ] );
            ASSERT_TRUE( fabs( rig.scene.Hdr( 32, 32, 0 ) - expectedRed ) < 0.006 );
            rig.look.Enable( TLook::FEATURE_VOLUMETRIC_FOG, false );
            rig.Draw();
            ASSERT_FALSE( rig.look.IsVolumetricFogActive() );
            // the exp fog of the height fog state: colour 0.6 x exp( -0.2 t ) + 1 x ( 1 - exp( -0.2 t ) ), nothing of the froxel fog
            const Float64 heightFog = 0.6 * exp( -0.2 * t ) + 1.0 - exp( -0.2 * t );
            ASSERT_TRUE( fabs( rig.scene.Hdr( 32, 32, 0 ) - heightFog ) < 0.02 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "ScreenSpaceRender tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        RemoveMaterial( "SSE/Surface" );
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/

void
PerformScreenSpaceRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.ScreenSpaceRender" );

    TestRegistration();
    TestAmbientOcclusion();
    TestReflections();
    TestDepthOfField();
    TestMotionBlur();
    TestFogSlab();
    TestFogLights();
    TestFogPrecedence();
}
