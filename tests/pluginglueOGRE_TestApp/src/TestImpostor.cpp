/*
 *  pluginglueOGRE_TestApp: tests of the pluginglueOGRE plugin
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
#include <math.h>
#include <algorithm>
#include <exception>

#include "OgreRoot.h"
#include "OgreRenderTexture.h"
#include "OgreRenderWindow.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreViewport.h"
#include "OgreLight.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgreMesh.h"
#include "OgreEntity.h"
#include "OgreResourceGroupManager.h"
#include "OgreDataStream.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreImage.h"
#include "OgreException.h"
#include "OgreRay.h"
#include "OgreScriptCompiler.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"

#include "gucef_test_framework.h"
#include "gucefCORE.h"
#include "gucefVFS.h"

#include "pluginglueOGRE_pluginAPI.h"
#include "pluginglueOGRE_COgreRootSetup.h"
#include "pluginglueOGRE_COgreGlobal.h"
#include "pluginglueOGRE_CImpostorMath.h"
#include "pluginglueOGRE_CImpostorDefinition.h"
#include "pluginglueOGRE_CImpostorSubRenderState.h"

#include "TestSupport.h"
#include "TestImpostor.h"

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

typedef PLUGINGLUE::OGRE::CImpostorMath             TMath;
typedef PLUGINGLUE::OGRE::CImpostorMath::TVector3   TVector3;
typedef PLUGINGLUE::OGRE::CImpostorDefinition       TDefinition;
typedef PLUGINGLUE::OGRE::CImpostorSubRenderState   TState;

const char* const OgrePluginGroup = "ogreimpostortests";
const char* const TestGroup = "pluginglueOGRE_TestApp.ImpostorTests";
const char* const DefinitionGroup = "pluginglueOGRE_TestApp.ImpostorDefinitions";
const char* const DefinitionArchive = "impostor_test";
const char* const DefinitionMount = "/impostor_test";
const char* const QuadMesh = "pluginglueOGRE_TestApp/ImpostorQuad.mesh";
const char* const AlbedoAtlas = "pluginglueOGRE_TestApp/ImpostorAlbedo";
const char* const NormalAtlas = "pluginglueOGRE_TestApp/ImpostorNormal";
const UInt32 Frames = 5;
const UInt32 FrameTexels = 32;
const UInt32 AtlasTexels = Frames * FrameTexels;
const Float32 Radius = 1.2f;
const Float32 BoxHalf[ 3 ] = { 0.6f, 0.8f, 0.5f };
const UInt32 ViewWidth = 256;
const UInt32 ViewHeight = 256;
const Float32 FieldOfView = 0.6f;
const Float32 Cutoff = 0.5f;

/** The colours of the faces of the box: +X, -X, +Y, -Y, +Z (the front), -Z */
const Float32 FaceColours[ 6 ][ 3 ] = { { 0.9f, 0.1f, 0.1f }, { 0.1f, 0.8f, 0.2f }, { 0.9f, 0.9f, 0.2f },
                                        { 0.3f, 0.3f, 0.3f }, { 0.2f, 0.3f, 0.9f }, { 0.7f, 0.2f, 0.8f } };

TVector3 Centre( void ) { return TVector3( 0.0f, 1.0f, 0.0f ); }

/*-------------------------------------------------------------------------*/

CORE::CString
GetNoRenderReason( void )
{GUCEF_TRACE;

    const char* gpu = ::getenv( "GUCEF_TEST_RENDER_GPU" );
    if ( GUCEF_NULL != gpu && '0' == gpu[ 0 ] )
        return "GUCEF_TEST_RENDER_GPU=0 skips the rendering tests";
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    const char* display = ::getenv( "DISPLAY" );
    const char* wayland = ::getenv( "WAYLAND_DISPLAY" );
    if ( ( GUCEF_NULL != display && '\0' != display[ 0 ] ) || ( GUCEF_NULL != wayland && '\0' != wayland[ 0 ] ) )
        return "the tests render without a display server only (unset DISPLAY and WAYLAND_DISPLAY)";
    #endif
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
Near( const TVector3& a, const TVector3& b, Float32 tolerance )
{GUCEF_TRACE;

    return fabsf( a.x - b.x ) <= tolerance && fabsf( a.y - b.y ) <= tolerance && fabsf( a.z - b.z ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

/** The synthetic baked atlases: RGBA bytes of AtlasTexels x AtlasTexels, rows from the top */
class CAtlas
{
    public:

    CAtlas( void )
        : m_albedo( (size_t) AtlasTexels * AtlasTexels * 4, 0 )
        , m_normal( (size_t) AtlasTexels * AtlasTexels * 4, 128 )
    {
    }

    /**
     *  Bakes the box by casting a ray along -d through the centre of every texel of every frame (CImpostorMath frame
     *  space and atlas layout): the colour and the normal of the face it hits, coverage 1; coverage 0 where it misses
     */
    void Bake( TMath::TMapping mapping )
    {
        for ( UInt32 fy=0; fy<Frames; ++fy )
        {
            for ( UInt32 fx=0; fx<Frames; ++fx )
            {
                const TVector3 d = TMath::FrameDirection( mapping, fx, fy, Frames );
                TVector3 right;
                TVector3 up;
                TMath::FrameBasis( d, right, up );
                for ( UInt32 j=0; j<FrameTexels; ++j )
                {
                    for ( UInt32 i=0; i<FrameTexels; ++i )
                    {
                        const Float32 s = ( (Float32) i + 0.5f ) / (Float32) FrameTexels;
                        const Float32 t = 1.0f - ( (Float32) j + 0.5f ) / (Float32) FrameTexels;
                        const TVector3 onPlane = Centre() + right * ( ( 2.0f * s - 1.0f ) * Radius ) + up * ( ( 2.0f * t - 1.0f ) * Radius );
                        const size_t texel = ( ( (size_t) fy * FrameTexels + j ) * AtlasTexels + (size_t) fx * FrameTexels + i ) * 4;
                        Int32 face = -1;
                        if ( !HitBox( onPlane + d * 10.0f, d * -1.0f, face ) )
                            continue;
                        static const Float32 normals[ 6 ][ 3 ] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };
                        for ( UInt32 c=0; c<3; ++c )
                        {
                            m_albedo[ texel + c ] = ToByte( FaceColours[ face ][ c ] );
                            m_normal[ texel + c ] = ToByte( 0.5f + 0.5f * normals[ face ][ c ] );
                        }
                        m_albedo[ texel + 3 ] = 255;
                        m_normal[ texel + 3 ] = 128;
                    }
                }
            }
        }
    }

    GUCEF::vector< UInt8 >& GetAlbedo( void ) { return m_albedo; }
    GUCEF::vector< UInt8 >& GetNormal( void ) { return m_normal; }

    /** Bilinear sampling with clamp to the edge and texel centres at (i + 0.5) / size, as the GPU sampler of the state */
    static void SampleAlbedo( void* user, Float32 u, Float32 v, Float32 rgba[ 4 ] ) { static_cast< CAtlas* >( user )->Sample( true, u, v, rgba ); }
    static void SampleNormal( void* user, Float32 u, Float32 v, Float32 rgba[ 4 ] ) { static_cast< CAtlas* >( user )->Sample( false, u, v, rgba ); }

    private:

    static UInt8 ToByte( Float32 value ) { return (UInt8) std::max( 0.0f, std::min( 255.0f, floorf( value * 255.0f + 0.5f ) ) ); }

    /** The face of the box (centre Centre(), half sizes BoxHalf) that the ray hits first */
    static bool HitBox( const TVector3& origin, const TVector3& direction, Int32& face )
    {
        const Float32 o[ 3 ] = { origin.x - Centre().x, origin.y - Centre().y, origin.z - Centre().z };
        const Float32 dir[ 3 ] = { direction.x, direction.y, direction.z };
        Float32 enter = -1.0e30f;
        Float32 leave = 1.0e30f;
        for ( UInt32 a=0; a<3; ++a )
        {
            if ( fabsf( dir[ a ] ) < 1.0e-9f )
            {
                if ( fabsf( o[ a ] ) > BoxHalf[ a ] )
                    return false;
                continue;
            }
            Float32 t0 = ( -BoxHalf[ a ] - o[ a ] ) / dir[ a ];
            Float32 t1 = ( BoxHalf[ a ] - o[ a ] ) / dir[ a ];
            Int32 enterFace = (Int32) ( 2 * a + 1 );
            if ( t0 > t1 )
            {
                std::swap( t0, t1 );
                enterFace = (Int32) ( 2 * a );
            }
            if ( t0 > enter )
            {
                enter = t0;
                face = enterFace;
            }
            leave = std::min( leave, t1 );
        }
        return enter <= leave && leave > 0.0f;
    }

    void Sample( bool isAlbedo, Float32 u, Float32 v, Float32 rgba[ 4 ] ) const
    {
        const GUCEF::vector< UInt8 >& bytes = isAlbedo ? m_albedo : m_normal;
        const Float32 x = u * (Float32) AtlasTexels - 0.5f;
        const Float32 y = v * (Float32) AtlasTexels - 0.5f;
        const Float32 x0 = floorf( x );
        const Float32 y0 = floorf( y );
        const Float32 fx = x - x0;
        const Float32 fy = y - y0;
        const Int32 last = (Int32) AtlasTexels - 1;
        const Int32 xa = std::max( 0, std::min( last, (Int32) x0 ) );
        const Int32 xb = std::max( 0, std::min( last, (Int32) x0 + 1 ) );
        const Int32 ya = std::max( 0, std::min( last, (Int32) y0 ) );
        const Int32 yb = std::max( 0, std::min( last, (Int32) y0 + 1 ) );
        for ( UInt32 c=0; c<4; ++c )
        {
            const Float32 a = bytes[ ( (size_t) ya * AtlasTexels + xa ) * 4 + c ] / 255.0f;
            const Float32 b = bytes[ ( (size_t) ya * AtlasTexels + xb ) * 4 + c ] / 255.0f;
            const Float32 d = bytes[ ( (size_t) yb * AtlasTexels + xa ) * 4 + c ] / 255.0f;
            const Float32 e = bytes[ ( (size_t) yb * AtlasTexels + xb ) * 4 + c ] / 255.0f;
            rgba[ c ] = ( a * ( 1.0f - fx ) + b * fx ) * ( 1.0f - fy ) + ( d * ( 1.0f - fx ) + e * fx ) * fy;
        }
    }

    GUCEF::vector< UInt8 > m_albedo;
    GUCEF::vector< UInt8 > m_normal;
};

/*-------------------------------------------------------------------------*/

void
TestFrameRules( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Impostor: frame directions cover the upper hemisphere (hemi-octahedral) and the sphere (octahedral) with unit vectors; centre frame (0, 1, 0)" )
        try
        {
            const UInt32 counts[ 3 ] = { 3, 5, 8 };
            for ( UInt32 k=0; k<3; ++k )
            {
                const UInt32 n = counts[ k ];
                bool hasBelow = false;
                for ( UInt32 y=0; y<n; ++y )
                {
                    for ( UInt32 x=0; x<n; ++x )
                    {
                        const TVector3 hemi = TMath::FrameDirection( TMath::MAPPING_HEMI_OCTAHEDRAL, x, y, n );
                        ASSERT_TRUE( fabsf( hemi.Dot( hemi ) - 1.0f ) < 1.0e-5f );
                        ASSERT_TRUE( hemi.y >= -1.0e-6f );
                        const TVector3 full = TMath::FrameDirection( TMath::MAPPING_OCTAHEDRAL, x, y, n );
                        ASSERT_TRUE( fabsf( full.Dot( full ) - 1.0f ) < 1.0e-5f );
                        hasBelow = hasBelow || full.y < -0.5f;
                    }
                }
                ASSERT_TRUE( hasBelow );
                if ( 1 == n % 2 )
                {
                    ASSERT_TRUE( Near( TMath::FrameDirection( TMath::MAPPING_HEMI_OCTAHEDRAL, n / 2, n / 2, n ), TVector3( 0, 1, 0 ), 1.0e-6f ) );
                    ASSERT_TRUE( Near( TMath::FrameDirection( TMath::MAPPING_OCTAHEDRAL, n / 2, n / 2, n ), TVector3( 0, 1, 0 ), 1.0e-6f ) );
                }
                // the corner frames of the hemi-octahedron lie on the horizon: +X, -Z, +Z, -X
                ASSERT_TRUE( Near( TMath::FrameDirection( TMath::MAPPING_HEMI_OCTAHEDRAL, n - 1, n - 1, n ), TVector3( 1, 0, 0 ), 1.0e-6f ) );
                ASSERT_TRUE( Near( TMath::FrameDirection( TMath::MAPPING_HEMI_OCTAHEDRAL, n - 1, 0, n ), TVector3( 0, 0, 1 ), 1.0e-6f ) );
            }
            // grid -> direction -> grid
            for ( UInt32 i=0; i<=20; ++i )
            {
                for ( UInt32 j=0; j<=20; ++j )
                {
                    const Float32 gx = -1.0f + 0.1f * (Float32) i;
                    const Float32 gy = -1.0f + 0.1f * (Float32) j;
                    for ( UInt32 m=0; m<2; ++m )
                    {
                        const TMath::TMapping mapping = 0 == m ? TMath::MAPPING_HEMI_OCTAHEDRAL : TMath::MAPPING_OCTAHEDRAL;
                        Float32 rx = 0.0f;
                        Float32 ry = 0.0f;
                        TMath::DirectionToGrid( mapping, TMath::GridToDirection( mapping, gx, gy ), rx, ry );
                        // the octahedral fold maps both sides of an edge of the square to one direction
                        const bool onEdge = TMath::MAPPING_OCTAHEDRAL == mapping && ( fabsf( fabsf( gx ) + fabsf( gy ) - 1.0f ) < 1.0e-5f || fabsf( gx ) > 0.99f || fabsf( gy ) > 0.99f );
                        if ( !onEdge )
                            ASSERT_TRUE( fabsf( rx - gx ) < 1.0e-5f && fabsf( ry - gy ) < 1.0e-5f );
                    }
                }
            }
            // the frame space: right handed and orthonormal; the front frame has right +X and up +Y
            TVector3 right;
            TVector3 up;
            TMath::FrameBasis( TVector3( 0, 0, 1 ), right, up );
            ASSERT_TRUE( Near( right, TVector3( 1, 0, 0 ), 1.0e-6f ) && Near( up, TVector3( 0, 1, 0 ), 1.0e-6f ) );
            TMath::FrameBasis( TVector3( 0, 1, 0 ), right, up );
            ASSERT_TRUE( Near( right, TVector3( 1, 0, 0 ), 1.0e-6f ) && Near( up, TVector3( 0, 0, -1 ), 1.0e-6f ) );
            const TVector3 d = TMath::FrameDirection( TMath::MAPPING_HEMI_OCTAHEDRAL, 1, 3, 5 );
            TMath::FrameBasis( d, right, up );
            ASSERT_TRUE( fabsf( right.Dot( up ) ) < 1.0e-6f && fabsf( right.Dot( d ) ) < 1.0e-6f && Near( right.Cross( up ), d, 1.0e-5f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Impostor: the view along a frame direction gives that frame weight 1; weights are >= 0 and add up to 1; atlas coordinates" )
        try
        {
            for ( UInt32 m=0; m<2; ++m )
            {
                const TMath::TMapping mapping = 0 == m ? TMath::MAPPING_HEMI_OCTAHEDRAL : TMath::MAPPING_OCTAHEDRAL;
                for ( UInt32 y=0; y<4; ++y )
                {
                    for ( UInt32 x=0; x<4; ++x )
                    {
                        UInt32 fx[ 3 ], fy[ 3 ];
                        Float32 w[ 3 ];
                        TMath::SelectFrames( mapping, 4, TMath::FrameDirection( mapping, x, y, 4 ), fx, fy, w );
                        Float32 own = 0.0f;
                        for ( UInt32 i=0; i<3; ++i )
                            if ( fx[ i ] == x && fy[ i ] == y )
                                own += w[ i ];
                        // the octahedral edge frames have a twin on the opposite edge (same direction)
                        const bool hasTwin = TMath::MAPPING_OCTAHEDRAL == mapping && ( 0 == x || 3 == x || 0 == y || 3 == y );
                        if ( !hasTwin )
                            ASSERT_TRUE( fabsf( own - 1.0f ) < 1.0e-4f );
                    }
                }
            }
            for ( UInt32 i=0; i<200; ++i )
            {
                const Float32 a = 0.0314159f * (Float32) i;
                const TVector3 view( cosf( a * 3.0f ), 0.2f + 0.8f * fabsf( sinf( a ) ), sinf( a * 3.0f ) );
                UInt32 fx[ 3 ], fy[ 3 ];
                Float32 w[ 3 ];
                TMath::SelectFrames( TMath::MAPPING_HEMI_OCTAHEDRAL, 8, view, fx, fy, w );
                ASSERT_TRUE( w[ 0 ] >= -1.0e-6f && w[ 1 ] >= -1.0e-6f && w[ 2 ] >= -1.0e-6f && fabsf( w[ 0 ] + w[ 1 ] + w[ 2 ] - 1.0f ) < 1.0e-5f );
                ASSERT_TRUE( fx[ 0 ] < 8 && fx[ 1 ] < 8 && fx[ 2 ] < 8 && fy[ 0 ] < 8 && fy[ 1 ] < 8 && fy[ 2 ] < 8 );
            }
            Float32 u = 0.0f;
            Float32 v = 0.0f;
            TMath::AtlasCoordinates( 4, 1, 2, 0.5f, 1.0f, u, v );
            ASSERT_TRUE( fabsf( u - 0.375f ) < 1.0e-7f && fabsf( v - 0.5f ) < 1.0e-7f );
            Float32 s = 0.0f;
            Float32 t = 0.0f;
            // a ray straight down the front frame at the top right corner of the square
            ASSERT_TRUE( TMath::FrameCoordinates( Centre(), 2.0f, TVector3( 0, 0, 1 ), TVector3( 1.0f, 2.0f, 5.0f ), TVector3( 0, 0, -1 ), s, t ) );
            ASSERT_TRUE( fabsf( s - 0.75f ) < 1.0e-6f && fabsf( t - 0.75f ) < 1.0e-6f );
            ASSERT_FALSE( TMath::FrameCoordinates( Centre(), 2.0f, TVector3( 0, 0, 1 ), TVector3( 3.0f, 1.0f, 5.0f ), TVector3( 0, 0, -1 ), s, t ) );
            ASSERT_FALSE( TMath::FrameCoordinates( Centre(), 2.0f, TVector3( 0, 0, 1 ), TVector3( 0.0f, 1.0f, 5.0f ), TVector3( 1, 0, 0 ), s, t ) );
            ASSERT_TRUE( fabsf( TMath::BillboardHalfSize( 1.0f, 2.0f ) - 1.0f / sqrtf( 0.75f ) ) < 1.0e-6f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Impostor: the definition document round trip, the refused values and the parameters refused by name" )
        try
        {
            TDefinition definition;
            definition.SetName( "box" );
            definition.SetMapping( TMath::MAPPING_OCTAHEDRAL );
            definition.SetFramesPerSide( 6 );
            definition.SetAtlasSize( 1536 );
            definition.SetAlbedoAlphaTexture( "box_impostor_albedo.png" );
            definition.SetNormalDepthTexture( "box_impostor_normal.png" );
            definition.SetCentre( TVector3( 0.5f, 1.25f, -2.0f ) );
            definition.SetRadius( 3.5f );
            definition.SetAlphaCutoff( 0.4f );
            CORE::CDataNode document;
            ASSERT_TRUE( definition.Serialize( document ) );
            TDefinition read;
            CORE::CString problem;
            ASSERT_TRUE( read.Deserialize( document, problem ) );
            ASSERT_TRUE( "box" == read.GetName() && TMath::MAPPING_OCTAHEDRAL == read.GetMapping() && 6 == read.GetFramesPerSide() && 1536 == read.GetAtlasSize() );
            ASSERT_TRUE( "box_impostor_albedo.png" == read.GetAlbedoAlphaTexture() && "box_impostor_normal.png" == read.GetNormalDepthTexture() );
            ASSERT_TRUE( Near( read.GetCentre(), TVector3( 0.5f, 1.25f, -2.0f ), 0.0f ) && 3.5f == read.GetRadius() && 0.4f == read.GetAlphaCutoff() );

            CORE::CDataNode other( document );
            other.SetAttribute( "version", 2 );
            ASSERT_FALSE( read.Deserialize( other, problem ) );
            other = document;
            other.SetAttribute( "mapping", "sphere" );
            ASSERT_FALSE( read.Deserialize( other, problem ) );
            other = document;
            other.SetAttribute( "atlasSize", 1000 );
            ASSERT_FALSE( read.Deserialize( other, problem ) );
            other = document;
            other.SetAttribute( "format", "gupies" );
            ASSERT_FALSE( read.Deserialize( other, problem ) );

            ASSERT_TRUE( TState::IsUnavailableParameter( "depth_offset" ) );
            TState state;
            ASSERT_FALSE( state.setParameter( "depth_offset", "true" ) );
            ASSERT_FALSE( state.setParameter( "mapping", "cube" ) );
            ASSERT_FALSE( state.setParameter( "frames", "0" ) );
            ASSERT_FALSE( state.setParameter( "radius", "-1" ) );
            ASSERT_TRUE( state.setParameter( "frames", "7" ) && state.setParameter( "centre", "1 2 3" ) && state.setParameter( "mapping", "octahedral" ) );
            ASSERT_TRUE( 7 == state.GetDefinition().GetFramesPerSide() && Near( state.GetDefinition().GetCentre(), TVector3( 1, 2, 3 ), 0.0f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

/*-------------------------------------------------------------------------*/

/** The Ogre systems with the OpenGL 3+ render system, a headless window, the shader generator, the quad mesh and the atlases */
bool
SetUpOgre( CAtlas& atlas )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgreCodec_GucefIMAGE" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_Impostor", 64, 64, false, &params ) )
        return false;
    if ( !setup.StartShaderGenerator() )
        return false;

    Ogre::ResourceGroupManager::getSingleton().createResourceGroup( TestGroup );
    // the quad of the impostor LOD: texture coordinates (u to the right, v = 0 at the top); the bounds are the sphere box
    Ogre::ManualObject quad( "impostorQuad" );
    quad.begin( "BaseWhiteNoLighting", Ogre::RenderOperation::OT_TRIANGLE_LIST, Ogre::RGN_INTERNAL );
    const float corners[ 4 ][ 2 ] = { { 0, 1 }, { 1, 1 }, { 1, 0 }, { 0, 0 } };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad.position( 2.0f * corners[ i ][ 0 ] - 1.0f, 1.0f - 2.0f * corners[ i ][ 1 ], 0.0f );
        quad.normal( 0.0f, 0.0f, 1.0f );
        quad.textureCoord( corners[ i ][ 0 ], corners[ i ][ 1 ] );
    }
    quad.triangle( 0, 1, 2 );
    quad.triangle( 0, 2, 3 );
    quad.end();
    Ogre::MeshPtr mesh = quad.convertToMesh( QuadMesh, TestGroup );
    const Ogre::Vector3 centre( Centre().x, Centre().y, Centre().z );
    mesh->_setBounds( Ogre::AxisAlignedBox( centre - Ogre::Vector3( Radius ), centre + Ogre::Vector3( Radius ) ), false );
    mesh->_setBoundingSphereRadius( centre.length() + Radius );

    atlas.Bake( TMath::MAPPING_HEMI_OCTAHEDRAL );
    for ( UInt32 a=0; a<2; ++a )
    {
        Ogre::Image image;
        image.loadDynamicImage( 0 == a ? &atlas.GetAlbedo()[ 0 ] : &atlas.GetNormal()[ 0 ], AtlasTexels, AtlasTexels, 1, Ogre::PF_BYTE_RGBA );
        Ogre::TextureManager::getSingleton().loadImage( 0 == a ? AlbedoAtlas : NormalAtlas, TestGroup, image, Ogre::TEX_TYPE_2D, 0 );
    }

    // the json codec of the definition documents
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    if ( registry.TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
    return registry.TryLookup( "json", codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
TearDownOgre( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( TestGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( TestGroup );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

void
ParseMaterialScript( const Ogre::String& script )
{GUCEF_TRACE;

    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, TestGroup );
}

/*-------------------------------------------------------------------------*/

/** The impostor state of the generated technique of a material; NULL when it has none */
const TState*
FindImpostorState( const Ogre::String& material )
{GUCEF_TRACE;

    Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( material, TestGroup );
    if ( !found )
        return GUCEF_NULL;
    for ( unsigned short t=0; t<found->getNumTechniques(); ++t )
    {
        Ogre::Technique* technique = found->getTechnique( t );
        if ( technique->getSchemeName() != Ogre::MSN_SHADERGEN || 0 == technique->getNumPasses() )
            continue;
        const Ogre::Any& data = technique->getPass( 0 )->getUserObjectBindings().getUserAny( Ogre::RTShader::TargetRenderState::UserKey );
        if ( !data.has_value() )
            continue;
        const Ogre::RTShader::TargetRenderStatePtr state = Ogre::any_cast< Ogre::RTShader::TargetRenderStatePtr >( data );
        return state ? static_cast< const TState* >( state->getSubRenderState( TState::GetTypeName() ) ) : GUCEF_NULL;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** One entity of the impostor quad seen by a perspective camera into a texture */
class CImpostorScene
{
    public:

    CImpostorScene( const char* textureName, const Ogre::Vector3& cameraPosition )
        : m_sceneManager( GUCEF_NULL ), m_camera( GUCEF_NULL ), m_node( GUCEF_NULL ), m_pixels( (size_t) ViewWidth * ViewHeight * 4 ), m_texture(), m_target( GUCEF_NULL )
    {
        m_sceneManager = Ogre::Root::getSingleton().createSceneManager();
        m_sceneManager->setAmbientLight( Ogre::ColourValue( 0, 0, 0, 1 ) );
        m_camera = m_sceneManager->createCamera( "camera" );
        m_camera->setNearClipDistance( 0.5f );
        m_camera->setFarClipDistance( 200.0f );
        m_camera->setFOVy( Ogre::Radian( FieldOfView ) );
        m_camera->setAspectRatio( (Ogre::Real) ViewWidth / (Ogre::Real) ViewHeight );
        Ogre::SceneNode* cameraNode = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        cameraNode->setPosition( cameraPosition );
        cameraNode->attachObject( m_camera );
        m_texture = Ogre::TextureManager::getSingleton().createManual( textureName, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewWidth, ViewHeight, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        m_target = m_texture->getBuffer()->getRenderTarget();
        m_target->setAutoUpdated( false );
        Ogre::Viewport* viewport = m_target->addViewport( m_camera );
        viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
        viewport->setOverlaysEnabled( false );
        viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    }

    ~CImpostorScene()
    {
        m_target->removeAllViewports();
        Ogre::TextureManager::getSingleton().remove( m_texture );
        m_texture.reset();
        Ogre::Root::getSingleton().destroySceneManager( m_sceneManager );
    }

    void AddImpostor( const Ogre::String& material, const Ogre::Vector3& position, const Ogre::Quaternion& orientation, Ogre::Real scale )
    {
        Ogre::Entity* entity = m_sceneManager->createEntity( "impostor", QuadMesh, TestGroup );
        entity->setMaterialName( material, TestGroup );
        m_node = m_sceneManager->getRootSceneNode()->createChildSceneNode( position, orientation );
        m_node->setScale( Ogre::Vector3( scale ) );
        m_node->attachObject( entity );
    }

    void LookAt( const Ogre::Vector3& target )
    {
        m_camera->getParentSceneNode()->lookAt( target, Ogre::Node::TS_WORLD );
    }

    void AddLight( const Ogre::Vector3& direction )
    {
        Ogre::Light* light = m_sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
        light->setDiffuseColour( Ogre::ColourValue::White );
        light->setSpecularColour( Ogre::ColourValue::Black );
        Ogre::SceneNode* node = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        node->attachObject( light );
        node->setDirection( direction.normalisedCopy(), Ogre::Node::TS_WORLD );
    }

    void Draw( void )
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            Ogre::Root::getSingleton()._fireFrameStarted();
            m_target->update();
        }
        m_target->copyContentsToMemory( Ogre::Box( 0, 0, ViewWidth, ViewHeight ), Ogre::PixelBox( ViewWidth, ViewHeight, 1, Ogre::PF_BYTE_RGBA, &m_pixels[ 0 ] ) );
    }

    const UInt8* GetPixel( UInt32 x, UInt32 y ) const { return &m_pixels[ ( (size_t) y * ViewWidth + x ) * 4 ]; }

    /**
     *  The CPU reference of a pixel: covered by the square (and not within 'edge' of its border), the blended colour and
     *  coverage and the normal in the world (CImpostorMath::EvaluateRay on the synthetic atlas)
     */
    bool Reference( CAtlas& atlas, UInt32 x, UInt32 y, bool& isNearEdge, Float32 rgba[ 4 ], Ogre::Vector3& worldNormal ) const
    {
        const Ogre::Ray ray = m_camera->getCameraToViewportRay( ( x + 0.5f ) / ViewWidth, ( y + 0.5f ) / ViewHeight );
        const Ogre::Vector3 position = m_node->_getDerivedPosition();
        const Ogre::Quaternion inverse = m_node->_getDerivedOrientation().Inverse();
        const Ogre::Real scale = m_node->_getDerivedScale().x;
        const Ogre::Vector3 cameraOS = inverse * ( m_camera->getDerivedPosition() - position ) / scale;
        const Ogre::Vector3 originOS = inverse * ( ray.getOrigin() - position ) / scale;
        const Ogre::Vector3 directionOS = inverse * ray.getDirection();
        const TVector3 centre = Centre();
        const TVector3 view( cameraOS.x - centre.x, cameraOS.y - centre.y, cameraOS.z - centre.z );
        const Float32 distance = sqrtf( view.Dot( view ) );
        const TVector3 d( view.x / distance, view.y / distance, view.z / distance );
        // the point where the pixel ray meets the square through the centre facing the camera
        const TVector3 origin( originOS.x, originOS.y, originOS.z );
        const TVector3 direction( directionOS.x, directionOS.y, directionOS.z );
        const Float32 along = ( centre - origin ).Dot( d ) / direction.Dot( d );
        const TVector3 point = origin + direction * along;
        TVector3 right;
        TVector3 up;
        TMath::FrameBasis( d, right, up );
        const Float32 halfSize = TMath::BillboardHalfSize( Radius, distance );
        const Float32 sx = fabsf( ( point - centre ).Dot( right ) );
        const Float32 sy = fabsf( ( point - centre ).Dot( up ) );
        isNearEdge = fabsf( sx - halfSize ) < 1.0e-3f * halfSize || fabsf( sy - halfSize ) < 1.0e-3f * halfSize;
        if ( sx > halfSize || sy > halfSize )
            return false;
        const TVector3 cameraPoint( cameraOS.x, cameraOS.y, cameraOS.z );
        TVector3 normal;
        TMath::EvaluateRay( TMath::MAPPING_HEMI_OCTAHEDRAL, Frames, centre, Radius, view, point, point - cameraPoint,
                            &CAtlas::SampleAlbedo, &atlas, &CAtlas::SampleNormal, &atlas, rgba, normal );
        worldNormal = ( m_node->_getDerivedOrientation() * Ogre::Vector3( normal.x, normal.y, normal.z ) ).normalisedCopy();
        return true;
    }

    private:

    CImpostorScene( const CImpostorScene& src );
    CImpostorScene& operator=( const CImpostorScene& src );

    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::SceneNode* m_node;
    GUCEF::vector< UInt8 > m_pixels;
    Ogre::TexturePtr m_texture;
    Ogre::RenderTarget* m_target;
};

/*-------------------------------------------------------------------------*/

/** The impostor state script of the synthetic atlas */
Ogre::String
ImpostorScript( bool withNormal )
{GUCEF_TRACE;

    return Ogre::String( "    gucef_impostor frames " ) + Ogre::StringConverter::toString( Frames ) + " mapping hemiOctahedral centre \"0 1 0\" radius " +
           Ogre::StringConverter::toString( Radius ) + " cutoff " + Ogre::StringConverter::toString( Cutoff ) + " albedo \"" + AlbedoAtlas + "\"" +
           ( withNormal ? Ogre::String( " normal \"" ) + NormalAtlas + "\"" : Ogre::String() ) + "\n";
}

/*-------------------------------------------------------------------------*/

/**
 *  Draws the impostor of the material and compares every pixel with the CPU reference: black where the square does not
 *  reach or the coverage is below the cutoff, else the colour (lit: times the Lambert term of the directional light).
 *  Pixels at the square border and with a coverage within 0.01 of the cutoff are not compared (counted).
 */
void
CompareWithReference( CAtlas& atlas, const char* textureName, const Ogre::String& material, const Ogre::Vector3& cameraPosition,
                      const Ogre::Vector3& position, const Ogre::Quaternion& orientation, Ogre::Real scale, const Ogre::Vector3* lightDirection,
                      Float32& largestError, UInt32& kept, UInt32& discarded, UInt32& skipped )
{GUCEF_TRACE;

    CImpostorScene scene( textureName, cameraPosition );
    scene.AddImpostor( material, position, orientation, scale );
    scene.LookAt( position + orientation * ( Ogre::Vector3( Centre().x, Centre().y, Centre().z ) * scale ) );
    if ( GUCEF_NULL != lightDirection )
        scene.AddLight( *lightDirection );
    scene.Draw();

    largestError = 0.0f;
    kept = 0;
    discarded = 0;
    skipped = 0;
    for ( UInt32 y=0; y<ViewHeight; ++y )
    {
        for ( UInt32 x=0; x<ViewWidth; ++x )
        {
            Float32 rgba[ 4 ] = { 0, 0, 0, 0 };
            Ogre::Vector3 normal;
            bool isNearEdge = false;
            const bool covered = scene.Reference( atlas, x, y, isNearEdge, rgba, normal );
            if ( isNearEdge || ( covered && fabsf( rgba[ 3 ] - Cutoff ) < 0.01f ) )
            {
                ++skipped;
                continue;
            }
            Float32 expected[ 3 ] = { 0, 0, 0 };
            if ( covered && rgba[ 3 ] >= Cutoff )
            {
                Float32 lambert = 1.0f;
                if ( GUCEF_NULL != lightDirection )
                    lambert = std::max( 0.0f, (Float32) normal.dotProduct( -lightDirection->normalisedCopy() ) );
                for ( UInt32 c=0; c<3; ++c )
                    expected[ c ] = rgba[ c ] * lambert;
                ++kept;
            }
            else
            {
                ++discarded;
            }
            const UInt8* pixel = scene.GetPixel( x, y );
            for ( UInt32 c=0; c<3; ++c )
                largestError = std::max( largestError, fabsf( (Float32) pixel[ c ] - expected[ c ] * 255.0f ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
TestImpostorDrawing( CAtlas& atlas )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Impostor: the impostor of a coloured box seen from the front shows the front colour; outside the box it is discarded" )
        try
        {
            ParseMaterialScript( Ogre::String( "material Impostor/Unlit\n{\n technique\n {\n  pass\n  {\n   lighting off\n   diffuse 1 1 1 1\n"
                                               "   cull_hardware none\n   rtshader_system\n   {\n" ) + ImpostorScript( false ) + "   }\n  }\n }\n}\n" );
            CImpostorScene scene( "pluginglueOGRE_TestApp/ImpostorFront", Ogre::Vector3( 0, 1, 20 ) );
            scene.AddImpostor( "Impostor/Unlit", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, 1 );
            scene.LookAt( Ogre::Vector3( 0, 1, 0 ) );
            scene.Draw();
            const TState* state = FindImpostorState( "Impostor/Unlit" );
            ASSERT_TRUE( GUCEF_NULL != state && !state->IsLit() && !state->IsInstanced() );
            const UInt8* centre = scene.GetPixel( ViewWidth / 2, ViewHeight / 2 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Impostor tests: front centre pixel " << (UInt32) centre[ 0 ] << " " << (UInt32) centre[ 1 ] << " " << (UInt32) centre[ 2 ] );
            for ( UInt32 c=0; c<3; ++c )
                ASSERT_TRUE( fabsf( (Float32) centre[ c ] - FaceColours[ 4 ][ c ] * 255.0f ) <= 1.0f );
            // the box is 1.2 m wide: 1 m to the side of the centre is beyond it but inside the square
            const Float32 pixelsPerMetre = 0.5f * (Float32) ViewHeight / ( 20.0f * tanf( 0.5f * FieldOfView ) );
            const UInt8* beside = scene.GetPixel( ViewWidth / 2 + (UInt32) ( 1.0f * pixelsPerMetre ), ViewHeight / 2 );
            ASSERT_TRUE( 0 == beside[ 0 ] && 0 == beside[ 1 ] && 0 == beside[ 2 ] );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Impostor tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Impostor: unlit, a turned, moved and scaled impostor seen between frames: every pixel vs CImpostorMath::EvaluateRay" )
        try
        {
            const Ogre::Quaternion turn( Ogre::Degree( 40 ), Ogre::Vector3::UNIT_Y );
            const Ogre::Vector3 position( 2, 0, -1 );
            const Ogre::Vector3 camera = position + Ogre::Vector3( 5.5f, 5.0f, 8.0f );
            Float32 error = 0.0f;
            UInt32 kept = 0, discarded = 0, skipped = 0;
            CompareWithReference( atlas, "pluginglueOGRE_TestApp/ImpostorUnlit", "Impostor/Unlit", camera, position, turn, 1.25f, GUCEF_NULL, error, kept, discarded, skipped );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Impostor tests: unlit largest error " << error << "/255 over " << kept << " kept and " << discarded <<
                       " discarded pixels, " << skipped << " not compared" );
            ASSERT_TRUE( kept > 2000 && discarded > 2000 );
            ASSERT_TRUE( error <= 1.5f );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Impostor tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Impostor: per pixel lighting with GUCEF_Transform: the normal of the atlas lights the impostor, every pixel vs the CPU reference" )
        try
        {
            ParseMaterialScript( Ogre::String( "material Impostor/Lit\n{\n technique\n {\n  pass\n  {\n   lighting on\n   ambient 0 0 0 1\n   diffuse 1 1 1 1\n"
                                               "   specular 0 0 0 1 0\n   cull_hardware none\n   rtshader_system\n   {\n    lighting_stage per_pixel\n"
                                               "    gucef_transform lod_dither false\n" ) + ImpostorScript( true ) + "   }\n  }\n }\n}\n" );
            const Ogre::Vector3 light( -0.4f, -0.5f, -0.75f );
            const Ogre::Quaternion turn( Ogre::Degree( -25 ), Ogre::Vector3::UNIT_Y );
            Float32 error = 0.0f;
            UInt32 kept = 0, discarded = 0, skipped = 0;
            CompareWithReference( atlas, "pluginglueOGRE_TestApp/ImpostorLit", "Impostor/Lit", Ogre::Vector3( -4.0f, 6.0f, 9.0f ), Ogre::Vector3::ZERO, turn, 1.0f,
                                  &light, error, kept, discarded, skipped );
            const TState* state = FindImpostorState( "Impostor/Lit" );
            ASSERT_TRUE( GUCEF_NULL != state && state->IsLit() );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Impostor tests: lit largest error " << error << "/255 over " << kept << " kept and " << discarded <<
                       " discarded pixels, " << skipped << " not compared" );
            ASSERT_TRUE( kept > 2000 && discarded > 2000 );
            ASSERT_TRUE( error <= 2.0f );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Impostor tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Impostor: the definition resource (codec by the last extension), an unknown codec, depth_offset, a lit pass without a normal atlas and GucefPbrLighting are refused" )
        try
        {
            const CORE::CString dir = MakeCleanTestDir( "impostor" );
            TDefinition definition;
            definition.SetName( "box" );
            definition.SetFramesPerSide( Frames );
            definition.SetAlbedoAlphaTexture( AlbedoAtlas );
            definition.SetNormalDepthTexture( NormalAtlas );
            definition.SetCentre( Centre() );
            definition.SetRadius( Radius );
            definition.SetAlphaCutoff( Cutoff );
            CORE::CDataNode document;
            ASSERT_TRUE( definition.Serialize( document ) );
            CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) && !codec.IsNULL() );
            ASSERT_TRUE( codec->StoreDataTree( &document, CORE::CombinePath( dir, "box.gupimpostor.json" ) ) );
            ASSERT_TRUE( codec->StoreDataTree( &document, CORE::CombinePath( dir, "box.gupimpostor.nosuchcodec" ) ) );
            ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( dir, "box.gupimpostor.json" ) ) );
            // the files reach Ogre through the VFS, in a group of their own (the resources are found in any group)
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( dir, DefinitionArchive, false, false, DefinitionMount ) );
            Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
            groups.createResourceGroup( DefinitionGroup );
            groups.addResourceLocation( DefinitionMount, "GucefVFS", DefinitionGroup );
            groups.initialiseResourceGroup( DefinitionGroup );
            ASSERT_TRUE( groups.resourceExists( DefinitionGroup, "box.gupimpostor.json" ) );

            TState state;
            ASSERT_TRUE( state.setParameter( "definition", "box.gupimpostor.json" ) );
            ASSERT_TRUE( "box.gupimpostor.json" == state.GetDefinitionResource() && Frames == state.GetDefinition().GetFramesPerSide() );
            ASSERT_FALSE( state.setParameter( "definition", "box.gupimpostor.nosuchcodec" ) );

            // the definition drawn as the values of the script are: the same pixels
            ParseMaterialScript( "material Impostor/Definition\n{\n technique\n {\n  pass\n  {\n   lighting off\n   diffuse 1 1 1 1\n   cull_hardware none\n"
                                 "   rtshader_system\n   {\n    gucef_impostor definition \"box.gupimpostor.json\"\n   }\n  }\n }\n}\n" );
            Float32 error = 0.0f;
            UInt32 kept = 0, discarded = 0, skipped = 0;
            CompareWithReference( atlas, "pluginglueOGRE_TestApp/ImpostorDefinition", "Impostor/Definition", Ogre::Vector3( 3.0f, 4.0f, 10.0f ), Ogre::Vector3::ZERO,
                                  Ogre::Quaternion::IDENTITY, 1.0f, GUCEF_NULL, error, kept, discarded, skipped );
            ASSERT_TRUE( kept > 2000 && error <= 1.5f );

            // refused: the scripts give passes without the impostor state
            ParseMaterialScript( "material Impostor/DepthOffset\n{\n technique\n {\n  pass\n  {\n   lighting off\n   rtshader_system\n   {\n"
                                 "    gucef_impostor definition \"box.gupimpostor.json\" depth_offset true\n   }\n  }\n }\n}\n" );
            // lit without a normal atlas, and lit by GucefPbrLighting (which does not take the normal of the impostor)
            ParseMaterialScript( "material Impostor/LitNoNormal\n{\n technique\n {\n  pass\n  {\n   lighting on\n   rtshader_system\n   {\n" + ImpostorScript( false ) +
                                 "   }\n  }\n }\n}\n" );
            ParseMaterialScript( "material Impostor/PbrLighting\n{\n technique\n {\n  pass\n  {\n   lighting on\n   rtshader_system\n   {\n"
                                 "    gucef_lighting defaultLit\n" + ImpostorScript( true ) + "   }\n  }\n }\n}\n" );
            CImpostorScene scene( "pluginglueOGRE_TestApp/ImpostorRefused", Ogre::Vector3( 0, 1, 20 ) );
            scene.AddImpostor( "Impostor/DepthOffset", Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, 1 );
            scene.Draw();
            ASSERT_TRUE( GUCEF_NULL == FindImpostorState( "Impostor/DepthOffset" ) );
            const char* const refused[ 2 ] = { "Impostor/LitNoNormal", "Impostor/PbrLighting" };
            for ( UInt32 r=0; r<2; ++r )
            {
                CImpostorScene other( ( Ogre::String( "pluginglueOGRE_TestApp/ImpostorRefused" ) + Ogre::StringConverter::toString( r ) ).c_str(), Ogre::Vector3( 0, 1, 20 ) );
                other.AddImpostor( refused[ r ], Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, 1 );
                other.Draw();
                ASSERT_TRUE( GUCEF_NULL == FindImpostorState( refused[ r ] ) );
            }
            groups.destroyResourceGroup( DefinitionGroup );
            VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( DefinitionArchive );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Impostor tests: " << e.getFullDescription() );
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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformImpostorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.Impostor" );

    TestFrameRules();

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    CAtlas atlas;
    GUCEF_TESTFW_TESTCASE( "Impostor: the Ogre systems with the OpenGL 3+ render system, a headless window, the shader generator, the quad and the synthetic atlas" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre( atlas );
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Impostor tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() )
        return;

    if ( ready )
        TestImpostorDrawing( atlas );
    TearDownOgre();
}

/*-------------------------------------------------------------------------*/
