/*
 *  pluginglueOGRENEXT_TestApp: helpers that make material graphs for the tests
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
#include <OgreItem.h>
#include <OgreLight.h>
#include <OgreResourceGroupManager.h>
#include <OgreSceneManager.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#include "gucefMATERIAL_CBakedLightingData.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDPROBES_H
#include "pluginglueOGRENEXT_COgreNextBakedProbes.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDPROBES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDPROBES_H ? */

#include "TestOgreNextEffects.h"
#include "TestOgreNextSupport.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextGraphSupport.h"
#include "TestOgreNextShadingModels.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GRAPHTEST;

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

typedef PLUGINGLUE::OGRENEXT::CMaterialGraphPieceWriter     TWriter;
typedef PLUGINGLUE::OGRENEXT::COgreNextMaterialExtension    TExtension;
typedef Ogre::Vector3                                       TVector;

enum EModel
{
    MODEL_LIT = 0,
    MODEL_ANISOTROPIC,
    MODEL_SUBSURFACE,
    MODEL_FOLIAGE,
    MODEL_CLOTH,
    MODEL_PROFILE,
    MODEL_HAIR,

    MODEL_COUNT
};

const char* const ModelNames[ MODEL_COUNT ] = { "defaultLit", "defaultLit", "subsurface", "twoSidedFoliage", "cloth", "subsurfaceProfile", "hair" };

const Float32 Pi = 3.14159265f;

/*-------------------------------------------------------------------------*/

Float32
Clamp01( Float32 x )
{
    return x < 0.0f ? 0.0f : ( x > 1.0f ? 1.0f : x );
}

Float32
Pow5( Float32 x )
{
    return x * x * x * x * x;
}

Float32
Gauss( Float32 width, Float32 x )
{
    return expf( -0.5f * x * x / ( width * width ) ) / ( sqrtf( 2.0f * Pi ) * width );
}

/*-------------------------------------------------------------------------*/

/** A surface with the normal z and the tangent x, and what of the light of one direction goes to the eye: the BRDF and the BTDF with the cosine */
class CModelSurface
{
    public:

    CModelSurface( EModel surfaceModel )
        : model( surfaceModel )
        , base( 0.8f, 0.5f, 0.3f )
        , subsurface( 0.2f, 0.7f, 0.4f )
        , roughness( 0.6f )
        , specular( 0.5f )
        , amount( 0.6f )
        , scatter( 0.8f )
        , anisotropy( 0.7f )
        , thickness( 0.5f )
        , profile()
    {GUCEF_TRACE;

        profile.roughness0 = 0.75f;
        profile.roughness1 = 1.3f;
        profile.lobeMix = 0.4f;
        profile.thicknessRemap[ 0 ] = 0.0f;
        profile.thicknessRemap[ 1 ] = 0.004f;
        profile.meanFreePath[ 0 ] = 0.004f;
        profile.meanFreePath[ 1 ] = 0.002f;
        profile.meanFreePath[ 2 ] = 0.001f;
    }

    TVector Reflect( const TVector& l, const TVector& v ) const
    {GUCEF_TRACE;

        if ( MODEL_HAIR == model )
            return Hair( l, v, TVector( 0.0f, -1.0f, 0.0f ) );

        const Float32 alpha = roughness * roughness;
        const TVector h = ( l + v ).normalisedCopy();
        const Float32 nl = Clamp01( l.z ), nv = Clamp01( v.z ), nh = Clamp01( h.z ), vh = Clamp01( v.dotProduct( h ) );
        Float32 lobe = Ggx( alpha, alpha, l, v, h );
        TVector f0( 0.08f * specular, 0.08f * specular, 0.08f * specular );
        if ( MODEL_ANISOTROPIC == model )
            lobe = Ggx( alpha * ( 1.0f + anisotropy ), alpha * ( 1.0f - anisotropy ), l, v, h );
        if ( MODEL_PROFILE == model )
        {
            const Float32 a0 = roughness * profile.roughness0 * roughness * profile.roughness0, a1 = roughness * profile.roughness1 * roughness * profile.roughness1;
            lobe = Ggx( a0, a0, l, v, h ) * ( 1.0f - profile.lobeMix ) + Ggx( a1, a1, l, v, h ) * profile.lobeMix;
            const Float32 r = ( profile.ior - 1.0f ) / ( profile.ior + 1.0f );
            f0 = TVector( r * r, r * r, r * r );
        }
        TVector result = ( f0 + ( TVector( 1.0f, 1.0f, 1.0f ) - f0 ) * Pow5( 1.0f - vh ) ) * lobe;
        if ( MODEL_CLOTH == model )
        {
            const Float32 a2 = alpha * alpha;
            const Float32 cot4 = powf( nh * nh * ( 1.0f - a2 ) + a2, 2.0f );
            const Float32 distribution = ( 1.0f + 4.0f * a2 * a2 / cot4 ) / ( Pi * ( 1.0f + 4.0f * a2 ) );
            const TVector fresnel = subsurface * ( 1.0f - Pow5( 1.0f - vh ) ) + TVector( 1.0f, 1.0f, 1.0f ) * Pow5( 1.0f - vh );
            result = result * ( 1.0f - amount ) + fresnel * ( amount * distribution / ( 4.0f * ( nl + nv - nl * nv ) ) );
        }

        // the diffuse light of Burley, scaled for the energy (Lagarde and de Rousiers 2014)
        const Float32 fd90 = 0.5f * roughness + 2.0f * vh * vh * roughness;
        const Float32 diffuse = ( 1.0f + ( fd90 - 1.0f ) * Pow5( 1.0f - nl ) ) * ( 1.0f + ( fd90 - 1.0f ) * Pow5( 1.0f - nv ) ) * ( 1.0f + ( 1.0f / 1.51f - 1.0f ) * roughness ) / Pi;
        result = ( result + base * diffuse ) * nl;

        if ( MODEL_SUBSURFACE == model )
        {
            const Float32 through = powf( Clamp01( -l.dotProduct( v ) ), 12.0f ) * ( 3.0f - 2.9f * amount );
            const Float32 around = Clamp01( h.z * amount + 1.0f - amount ) / ( 2.0f * Pi );
            result += subsurface * ( around + ( 1.0f - around ) * through );
        }
        if ( MODEL_FOLIAGE == model )
        {
            const Float32 c = Clamp01( -l.dotProduct( v ) );
            result += subsurface * ( Clamp01( ( 0.5f - l.z ) / 2.25f ) * 0.36f / ( Pi * powf( c * c * ( 0.36f - 1.0f ) + 1.0f, 2.0f ) ) );
        }
        if ( MODEL_PROFILE == model )
        {
            Float32 scales[ 3 ];
            profile.GetBurleyScales( scales );
            const Float32 t = profile.thicknessRemap[ 0 ] + ( profile.thicknessRemap[ 1 ] - profile.thicknessRemap[ 0 ] ) * thickness;
            for ( UInt32 c=0; c<3; ++c )
                result[ c ] += base[ c ] / Pi * profile.transmissionTint[ c ] * MATERIAL::CSubsurfaceProfile::BurleyTransmission( t, scales[ c ] ) * Clamp01( -l.z );
        }
        return result;
    }

    void MakeGraph( TGraph& graph ) const
    {GUCEF_TRACE;

        graph.shadingModel = ModelNames[ model ];
        graph.outputs[ "baseColor" ] = Constant( graph, base.x, base.y, base.z );
        graph.outputs[ "roughness" ] = Constant( graph, roughness );
        graph.outputs[ "specular" ] = Constant( graph, specular );
        if ( MODEL_ANISOTROPIC == model )
            graph.outputs[ "anisotropy" ] = Constant( graph, anisotropy );
        if ( MODEL_SUBSURFACE == model )
            graph.outputs[ "opacity" ] = Constant( graph, amount );
        if ( MODEL_SUBSURFACE == model || MODEL_FOLIAGE == model || MODEL_CLOTH == model )
            graph.outputs[ "subsurfaceColor" ] = Constant( graph, subsurface.x, subsurface.y, subsurface.z );
        if ( MODEL_CLOTH == model || MODEL_HAIR == model )
            graph.outputs[ "customData0" ] = Constant( graph, amount );
        if ( MODEL_HAIR == model )
            graph.outputs[ "metallic" ] = Constant( graph, scatter );
        if ( MODEL_PROFILE == model )
        {
            graph.outputs[ "thickness" ] = Constant( graph, thickness );
            graph.subsurfaceProfile = "test.gupsss.json";
        }
    }

    EModel model;
    TVector base;
    TVector subsurface;
    Float32 roughness;
    Float32 specular;
    Float32 amount;         /**< customData0, or the opacity of subsurface */
    Float32 scatter;
    Float32 anisotropy;
    Float32 thickness;
    MATERIAL::CSubsurfaceProfile profile;

    private:

    /** The distribution and the visibility of GGX with the roughness 'at' along x and 'ab' along y */
    static Float32 Ggx( Float32 at, Float32 ab, const TVector& l, const TVector& v, const TVector& h )
    {GUCEF_TRACE;

        if ( l.z <= 0.0f || v.z <= 0.0f )
            return 0.0f;
        const Float32 d = h.x * h.x / ( at * at ) + h.y * h.y / ( ab * ab ) + h.z * h.z;
        const Float32 masking = l.z * sqrtf( at * at * v.x * v.x + ab * ab * v.y * v.y + v.z * v.z ) + v.z * sqrtf( at * at * l.x * l.x + ab * ab * l.y * l.y + l.z * l.z );
        return 0.5f / ( Pi * at * ab * d * d * masking );
    }

    /** The lobes of a fibre whose direction to the root is n */
    TVector Hair( const TVector& l, const TVector& v, const TVector& n ) const
    {GUCEF_TRACE;

        const Float32 shift = 0.035f, r2 = roughness * roughness;
        const Float32 sinL = n.dotProduct( l ), sinV = n.dotProduct( v );
        const Float32 cosD = cosf( 0.5f * fabsf( asinf( sinV ) - asinf( sinL ) ) );
        const TVector lp = l - n * sinL, vp = v - n * sinV;
        const Float32 cosPhi = lp.dotProduct( vp ) / sqrtf( lp.squaredLength() * vp.squaredLength() + 1e-4f );
        const Float32 cosHalf = sqrtf( Clamp01( 0.5f + 0.5f * cosPhi ) );
        const Float32 r = Gauss( r2 * sqrtf( 2.0f ) * cosHalf, sinL + sinV + 2.0f * shift ) * 0.25f * cosHalf * Fibre( sqrtf( Clamp01( 0.5f + 0.5f * l.dotProduct( v ) ) ) ) * 2.0f * specular;
        const Float32 a = 1.0f / ( 1.19f / cosD + 0.36f * cosD );
        const Float32 h = cosHalf * ( 1.0f + a * ( 0.6f - 0.8f * cosPhi ) );
        const Float32 ftt = 1.0f - Fibre( cosD * sqrtf( Clamp01( 1.0f - h * h ) ) );
        const Float32 tt = Gauss( r2 * 0.5f, sinL + sinV - shift ) * expf( -3.65f * cosPhi - 3.98f ) * ftt * ftt * amount;
        const Float32 ftrt = Fibre( cosD * 0.5f );
        const Float32 trt = Gauss( r2 * 2.0f, sinL + sinV - 4.0f * shift ) * expf( 17.0f * cosPhi - 16.78f ) * ( 1.0f - ftrt ) * ( 1.0f - ftrt ) * ftrt;
        const TVector facing = ( v - n * sinV ).normalisedCopy();
        const Float32 diffuse = Clamp01( ( facing.dotProduct( l ) + 1.0f ) / 4.0f ) / Pi * scatter;
        const Float32 luminance = 0.2126f * base.x + 0.7152f * base.y + 0.0722f * base.z;
        TVector result;
        for ( UInt32 c=0; c<3; ++c )
            result[ c ] = r + tt * powf( base[ c ], 0.5f * sqrtf( 1.0f - h * a * h * a ) / cosD ) + trt * powf( base[ c ], 0.8f / cosD ) + diffuse * sqrtf( base[ c ] ) * base[ c ] / luminance;
        return result;
    }

    static Float32 Fibre( Float32 cosTheta )
    {GUCEF_TRACE;

        return 0.04652f + ( 1.0f - 0.04652f ) * Pow5( 1.0f - cosTheta );
    }
};

/*-------------------------------------------------------------------------*/

/** What a surface sends to the eye when light of 1 comes from everywhere on one side of it: at most 1 when no light is made */
Float32
IntegrateLight( const CModelSurface& surface, Float32 cosView, bool front )
{GUCEF_TRACE;

    const TVector v( sqrtf( 1.0f - cosView * cosView ), 0.0f, cosView );
    const UInt32 rows = 400, columns = 200;
    Float64 sum = 0.0;
    for ( UInt32 i=0; i<rows; ++i )
    {
        const Float32 z = ( (Float32) i + 0.5f ) / ( front ? (Float32) rows : -(Float32) rows ), r = sqrtf( 1.0f - z * z );
        for ( UInt32 k=0; k<columns; ++k )
        {
            const Float32 phi = 2.0f * Pi * ( (Float32) k + 0.5f ) / columns;
            sum += surface.Reflect( TVector( r * cosf( phi ), r * sinf( phi ), z ), v ).y;
        }
    }
    return (Float32) ( sum * 2.0 * Pi / ( rows * columns ) );
}

/*-------------------------------------------------------------------------*/

#define END_OF_RENDERER_TESTCASE    \
        catch ( const Ogre::Exception& e )      \
        {                                       \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Shading model tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE;                          \
        }                                       \
        catch ( ... )                           \
        {                                       \
            ERRORHERE;                          \
        }                                       \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------*/

/** A resource group with the profile of CModelSurface as "test.gupsss.json" */
class CProfileGroup
{
    public:

    CProfileGroup( void )
        : isReady( false )
    {GUCEF_TRACE;

        const CORE::CString dir = MakeCleanTestDir( "shadingmodels" );
        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
        CORE::CDataNode document;
        isReady = LoadJsonCodec() && CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) && CModelSurface( MODEL_PROFILE ).profile.Serialize( document ) &&
                  codec->StoreDataTree( &document, dir + "/test.gupsss.json" ) && VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( dir, GetName(), false, false, "/ogn_shading_models" );
        Ogre::ResourceGroupManager::getSingleton().addResourceLocation( "/ogn_shading_models", "GucefVFS", GetName() );
    }

    ~CProfileGroup()
    {GUCEF_TRACE;

        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( GetName() );
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( GetName() );
        RemoveTestWorkDir();
    }

    static const char* GetName( void )
    {GUCEF_TRACE;

        return "ogn_shading_models";
    }

    bool isReady;
};

/*-------------------------------------------------------------------------*/

/** The middle of the pixel that the scene reads at a place of the plane z = 0 */
TVector
GetPixelCentre( Ogre::Real x, Ogre::Real y )
{GUCEF_TRACE;

    const Float32 halfWidth = 6.0f * 0.414213562f, size = (Float32) CMaterialTestScene::PictureSize;
    const Float32 column = floorf( ( x / halfWidth * 0.5f + 0.5f ) * size ) + 0.5f, row = floorf( ( 0.5f - y / halfWidth * 0.5f ) * size ) + 0.5f;
    return TVector( ( column / size * 2.0f - 1.0f ) * halfWidth, ( 1.0f - row / size * 2.0f ) * halfWidth, 0.0f );
}

/*-------------------------------------------------------------------------*/

void
TestPictures( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shading models: directional and point lights from the front, from the side and from behind give the values of the CPU for every model" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CProfileGroup group;
            ASSERT_TRUE( group.isReady );
            const TVector lights[ 5 ] = { TVector( 0.1f, 0.2f, 1.0f ), TVector( 0.8f, 0.1f, 0.5f ), TVector( -0.2f, 0.9f, 0.4f ), TVector( 0.3f, 0.4f, -0.8f ), TVector( -0.6f, 0.3f, -0.1f ) };
            const Float32 power = 1.5f;
            Int32 worst = 0;
            for ( UInt32 i=0; i<10; ++i )
            {
                CGraphTestMaterials materials( *hlms );
                CMaterialTestScene scene( false );
                for ( UInt32 m=0; m<MODEL_COUNT; ++m )
                {
                    TGraph graph;
                    CModelSurface( (EModel) m ).MakeGraph( graph );
                    TBinding* binding = materials.Add( graph, GUCEF_NULL, group.GetName() );
                    ASSERT_TRUE( GUCEF_NULL != binding && binding->GetIgnoredOutputs().empty() );
                    scene.AddItem( materials.GetName(), TVector( -1.5f + 1.0f * (Ogre::Real) ( m % 4 ), -0.5f + (Ogre::Real) ( m / 4 ), 0.0f ), 0.8f );
                }
                // a point light of OgreNext is divided by 0.5 + the attenuation
                const bool isPoint = i >= 5;
                const TVector direction = lights[ i % 5 ].normalisedCopy();
                Ogre::Light* light = scene.AddLight( isPoint ? Ogre::Light::LT_POINT : Ogre::Light::LT_DIRECTIONAL, isPoint ? direction * 5.0f : TVector::ZERO, -direction, isPoint ? power * 0.5f : power );
                if ( isPoint )
                {
                    // lights without a shadow map are drawn through the clusters
                    light->setAttenuation( 10000.0f, 0.0f, 0.0f, 0.0f );
                    scene.GetSceneManager()->setForwardClustered( true, 4, 4, 4, 8, 0, 0, 0.5f, 50.0f );
                }
                scene.Draw();
                for ( UInt32 m=0; m<MODEL_COUNT; ++m )
                {
                    const TVector place = GetPixelCentre( -1.5f + 1.0f * (Ogre::Real) ( m % 4 ), -0.5f + (Ogre::Real) ( m / 4 ) );
                    const TVector v = ( TVector( 0.0f, 0.0f, 6.0f ) - place ).normalisedCopy();
                    const TVector l = isPoint ? ( direction * 5.0f - place ).normalisedCopy() : direction;
                    const TVector value = CModelSurface( (EModel) m ).Reflect( l, v ) * power;
                    for ( UInt32 c=0; c<3; ++c )
                    {
                        const Int32 expected = (Int32) ( 255.0f * Clamp01( value[ c ] ) + 0.5f ), shown = scene.Byte( place.x, place.y, c );
                        const Int32 difference = abs( shown - expected );
                        worst = difference > worst ? difference : worst;
                        if ( difference > 2 )
                            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Shading model tests on " << renderer << ": model " << m << " with light " << i << " has " << shown << " in channel " << c << ", expected " << expected );
                    }
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Shading model tests on " << renderer << ": the largest difference is " << worst );
            ASSERT_TRUE( worst <= 2 );

            CMaterialTestPbs::TTextVector texts;
            const char* const languages[ 2 ] = { "hlsl", "metal" };
            for ( UInt32 l=0; l<2; ++l )
            {
                hlms->MakeTextsOfLanguage( languages[ l ], texts );
                UInt32 found = 0;
                for ( size_t i=0; i<texts.size(); ++i )
                {
                    ASSERT_TRUE( texts[ i ].HasSubstr( "@insertpiece" ) < 0 && texts[ i ].HasSubstr( "@property" ) < 0 && texts[ i ].HasSubstr( "@value" ) < 0 );
                    found += texts[ i ].HasSubstr( "GucefModelPow5" ) >= 0 ? 1 : 0;
                }
                ASSERT_TRUE( found >= MODEL_COUNT - 1 );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestTangents( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shading models: the tangent output turns the anisotropic highlight, in the space of the tangents and of the world, and an anisotropy of 0 is the lit surface" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CGraphTestMaterials materials( *hlms );
            CMaterialTestScene scene( false );
            for ( UInt32 i=0; i<6; ++i )
            {
                // the mesh, the tangent y in both spaces, no anisotropy, the lit surface, and the other sign
                CModelSurface surface( 4 == i ? MODEL_LIT : MODEL_ANISOTROPIC );
                surface.anisotropy = 3 == i ? 0.0f : ( 5 == i ? -0.7f : 0.7f );
                surface.specular = 1.0f;
                TGraph graph;
                surface.MakeGraph( graph );
                if ( 1 == i || 2 == i )
                {
                    graph.outputs[ "tangent" ] = Constant( graph, 0.0f, 1.0f, 0.0f );
                    graph.tangentSpaceNormal = 1 == i;
                }
                ASSERT_TRUE( GUCEF_NULL != materials.Add( graph ) );
                scene.AddItem( materials.GetName(), TVector( -1.0f + (Ogre::Real) ( i % 3 ), -0.5f + (Ogre::Real) ( i / 3 ), 0.0f ), 0.8f );
            }
            scene.AddLight( Ogre::Light::LT_DIRECTIONAL, TVector::ZERO, TVector( -0.9f, 0.0f, -0.6f ), 2.0f );
            scene.Draw();
            Int32 bytes[ 6 ];
            for ( UInt32 i=0; i<6; ++i )
                bytes[ i ] = scene.Byte( -1.0f + (Ogre::Real) ( i % 3 ), -0.5f + (Ogre::Real) ( i / 3 ), 2 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Shading model tests on " << renderer << ": along the grooves " << bytes[ 0 ] << ", across " << bytes[ 1 ] << " and " << bytes[ 2 ] << ", without " << bytes[ 3 ] << ", lit " << bytes[ 4 ] << ", negative " << bytes[ 5 ] );
            ASSERT_TRUE( abs( bytes[ 1 ] - bytes[ 2 ] ) <= 1 && abs( bytes[ 0 ] - bytes[ 1 ] ) > 5 );
            ASSERT_TRUE( abs( bytes[ 3 ] - bytes[ 4 ] ) <= 1 );
            ASSERT_TRUE( abs( bytes[ 5 ] - bytes[ 0 ] ) > 5 );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestEnvironment( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shading models: foliage and a thin profile show the ambient light from behind, subsurface that of the front, with a hemisphere, with spherical harmonics and with baked probes" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CProfileGroup group;
            const TVector white( 1.0f, 1.0f, 1.0f ), black( 0.0f, 0.0f, 0.0f );
            for ( UInt32 harmonics=0; harmonics<3; ++harmonics )
            {
                hlms->setAmbientLightMode( 0 == harmonics ? Ogre::HlmsPbs::AmbientHemisphereNormal : ( 1 == harmonics ? Ogre::HlmsPbs::AmbientSh : Ogre::HlmsPbs::AmbientAutoNormal ) );
                CGraphTestMaterials materials( *hlms );
                CMaterialTestScene scene( false );
                PLUGINGLUE::OGRENEXT::COgreNextBakedProbes probes( *hlms );
                const EModel models[ 3 ] = { MODEL_FOLIAGE, MODEL_SUBSURFACE, MODEL_PROFILE };
                for ( UInt32 i=0; i<3; ++i )
                {
                    CModelSurface surface( models[ i ] );
                    surface.base = MODEL_PROFILE == models[ i ] ? white : black;
                    surface.subsurface = white;
                    surface.specular = 0.0f;
                    surface.roughness = 1.0f;
                    surface.thickness = 0.0f;
                    TGraph graph;
                    surface.MakeGraph( graph );
                    ASSERT_TRUE( GUCEF_NULL != materials.Add( graph, GUCEF_NULL, group.GetName() ) );
                    scene.AddItem( materials.GetName(), TVector( -1.0f + (Ogre::Real) i, 0.0f, 0.0f ), 0.8f );
                }
                // red in front of the surfaces, green behind them
                if ( 0 == harmonics )
                    scene.GetSceneManager()->setAmbientLight( Ogre::ColourValue( 0.6f, 0.0f, 0.0f ), Ogre::ColourValue( 0.0f, 0.4f, 0.0f ), TVector::UNIT_Z );
                else
                if ( 2 == harmonics )
                {
                    // a field with one probe: the constant and the term of z of the irradiance
                    MATERIAL::CBakedLightingData data;
                    MATERIAL::CBakedLightingData::CProbeField field;
                    field.kind = MATERIAL::CBakedLightingData::BLOCKKIND_GRID;
                    for ( UInt32 a=0; a<3; ++a )
                    {
                        field.gridDims[ a ] = 1;
                        field.boundsMin[ a ] = -1.0f;
                        field.boundsMax[ a ] = 1.0f;
                    }
                    const Float32 constant[ 3 ] = { 0.3f, 0.2f, 0.0f }, along[ 3 ] = { 0.3f, -0.2f, 0.0f };
                    for ( UInt32 k=0; k<27; ++k )
                        field.sh.push_back( 0 == k % 9 ? constant[ k / 9 ] / 0.282095f : ( 2 == k % 9 ? along[ k / 9 ] / 0.325735f : 0.0f ) );
                    data.fields.push_back( field );
                    MATERIAL::CBakedLightingData::TBlockLocationVector places, others;
                    data.GetBlockLocations( places, others );
                    MATERIAL::CBakedLightingDefinition definition;
                    definition.probesFile = "one.gupprobes";
                    MATERIAL::CBakedLightingDefinition::CProbeField entry;
                    entry.kind = MATERIAL::CBakedLightingDefinition::PROBEFIELDKIND_GRID;
                    entry.offset = places[ 0 ].offset;
                    entry.length = places[ 0 ].length;
                    definition.probeFields.push_back( entry );
                    CORE::CString problem;
                    ASSERT_TRUE( probes.Apply( *scene.GetSceneManager(), definition, group.GetName(), &data, problem ) );
                }
                else
                {
                    // the constant and the term of z, which the HLMS reads in the left handed space of the cube maps
                    TVector coefficients[ 9 ];
                    for ( UInt32 k=0; k<9; ++k )
                        coefficients[ k ] = black;
                    coefficients[ 0 ] = TVector( 0.3f, 0.2f, 0.0f );
                    coefficients[ 2 ] = TVector( -0.3f, 0.2f, 0.0f );
                    scene.GetSceneManager()->setSphericalHarmonics( coefficients );
                }
                scene.Draw();
                Int32 bytes[ 3 ][ 2 ];
                for ( UInt32 i=0; i<3; ++i )
                    for ( UInt32 c=0; c<2; ++c )
                        bytes[ i ][ c ] = scene.Byte( -1.0f + (Ogre::Real) i, 0.0f, c );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Shading model tests on " << renderer << ": front and back light of foliage " << bytes[ 0 ][ 0 ] << "," << bytes[ 0 ][ 1 ] << ", subsurface " << bytes[ 1 ][ 0 ] << "," << bytes[ 1 ][ 1 ] <<
                    ", profile " << bytes[ 2 ][ 0 ] << "," << bytes[ 2 ][ 1 ] );
                ASSERT_TRUE( abs( bytes[ 0 ][ 1 ] - 102 ) <= 2 && bytes[ 0 ][ 0 ] <= 2 );
                ASSERT_TRUE( abs( bytes[ 1 ][ 0 ] - 153 ) <= 2 && bytes[ 1 ][ 1 ] <= 2 );
                ASSERT_TRUE( bytes[ 2 ][ 0 ] > 60 && abs( bytes[ 2 ][ 1 ] - 102 ) <= 2 );
            }
            hlms->setAmbientLightMode( Ogre::HlmsPbs::AmbientAutoNormal );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestLayers( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Layers of a terrain: a shader blends the texts of two graphs with their own parameters and textures by the height of the layers" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( "pluginglueOGRENEXT_TestApp/Layers", TVector( 1.0f, 1.0f, 1.0f ) );
            datablock->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
            datablock->setTexture( Ogre::PBSM_DIFFUSE, MakeMaterialTestTexture( "GraphLayerA", 255, 0, 0, 255 ) );
            datablock->setTexture( Ogre::PBSM_DETAIL0, MakeMaterialTestTexture( "GraphLayerB", 0, 255, 0, 255 ) );
            TExtension extension;
            CORE::CString text = "GucefLayerSurface gucefLayer;\nGucefLayerSurface layers[ 2 ];\n", problem;
            UInt32 offsets[ 2 ], sizes[ 2 ];
            const char* const slots[ 2 ][ 2 ] = { { "diffuse_map", "texIndex_diffuseIdx" }, { "detail_map0", "texIndex_detailMapIdx0" } };
            for ( UInt32 i=0; i<2; ++i )
            {
                // the first layer is high on the left, the second on the right; both have the same node names
                const Float32 level = 0 == i ? 0.5f : 0.75f;
                TGraph graph;
                ASSERT_TRUE( graph.AddParameter( "Level", "float", &level, 1 ) && graph.AddTexture( "Known", "2d", false ) );
                const Int32 uv = Input( graph, "texCoord" );
                const Int32 sample = Op( graph, "sample2d", graph.AddTextureNode( "Known" ), uv );
                graph.outputs[ "emissive" ] = Op( graph, "mul", Swizzle( graph, sample, "xyz" ), graph.AddParameterNode( "Level" ) );
                const Int32 x = Swizzle( graph, uv, "x" );
                graph.outputs[ "layerHeight" ] = 0 == i ? Op( graph, "oneMinus", x ) : x;
                graph.outputs[ "normal" ] = Constant( graph, 0.0f, 0.0f, 1.0f );
                graph.outputs[ "worldPositionOffset" ] = Constant( graph, 1.0f, 0.0f, 0.0f );
                MATERIAL::CMaterialGraphStagePlan plan;
                TWriter writer;
                ASSERT_TRUE( plan.Build( graph, problem ) && writer.WriteLayer( plan, problem ) );
                ASSERT_TRUE( 1 == writer.GetIgnoredOutputs().size() && "worldPositionOffset" == writer.GetIgnoredOutputs()[ 0 ] && writer.GetVertexText().IsNULLOrEmpty() && 1 == writer.GetValueSize() );
                sizes[ i ] = writer.GetValueSize();
                offsets[ i ] = hlms->GetParameterBuffer().Allocate( sizes[ i ] );
                const Float32 values[ 4 ] = { level, 0.0f, 0.0f, 0.0f };
                hlms->GetParameterBuffer().Write( offsets[ i ], values, sizes[ i ] );
                writer.AddTo( extension );
                text += "gucefParameterOffset = " + CORE::ToString( offsets[ i ] ) + "u;\n";
                text += CORE::CString( "#define gucefLayerTexture0 textureMaps@value( " ) + slots[ i ][ 0 ] + "_idx )\n#define gucefLayerSampler0 samplerState@value( " + slots[ i ][ 0 ] + "_sampler )\n#define gucefLayerSlice0 " + slots[ i ][ 1 ] + "\n";
                text += writer.GetPixelText();
                text += "#undef gucefLayerTexture0\n#undef gucefLayerSampler0\n#undef gucefLayerSlice0\nlayers[ " + CORE::ToString( i ) + " ] = gucefLayer;\n";
            }
            text += "gucefLayer.emissive = layers[ 0 ].height > layers[ 1 ].height ? layers[ 0 ].emissive : layers[ 1 ].emissive;\n"
                    "float3 gucefSurfaceBaseColor = float3( 0.0, 0.0, 0.0 );\nfloat gucefSurfaceMetallic = 0.0;\nfloat gucefSurfaceSpecular = 0.0;\nfloat gucefSurfaceRoughness = 1.0;\n"
                    "float3 gucefSurfaceEmissive = gucefLayer.emissive;\nfloat gucefSurfaceOpacity = 1.0;\nfloat gucefSurfaceOcclusion = 1.0;\nfloat3 gucefSurfaceNormal = layers[ 0 ].normal;\n";
            extension.SetPiece( Ogre::PixelShader, "GucefGraph_ps_code", text, TExtension::PASS_COLOUR );
            hlms->SetMaterialExtension( *datablock, extension );
            {
                CMaterialTestScene scene( false );
                scene.AddItem( "pluginglueOGRENEXT_TestApp/Layers", TVector::ZERO, 2.0f );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -0.5f, 0.0f, 128, 0, 0 ) && scene.Is( 0.5f, 0.0f, 0, 191, 0 ) );
            }
            hlms->SetMaterialExtension( *datablock, TExtension() );
            for ( UInt32 i=0; i<2; ++i )
                hlms->GetParameterBuffer().Free( offsets[ i ], sizes[ i ] );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestModelsOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestPictures( renderer );
    TestTangents( renderer );
    TestEnvironment( renderer );
    TestLayers( renderer );
    CMaterialTestPbs::Register( true );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextShadingModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.ShadingModels" );

    GUCEF_TESTFW_TESTCASE( "Shading models: a white surface sends back no more light than it gets on each side, but for the models that scatter light from all around" )
        try
        {
            // subsurface and hair add their scattered light without a cosine, as they are authored
            const Float32 limits[ MODEL_COUNT ] = { 1.0f, 1.0f, 1.5f, 1.0f, 1.1f, 1.0f, 1.5f };
            for ( UInt32 m=0; m<MODEL_COUNT; ++m )
            {
                Float32 largest[ 2 ] = { 0.0f, 0.0f };
                for ( UInt32 i=0; i<24; ++i )
                {
                    CModelSurface surface( (EModel) m );
                    surface.base = TVector( 1.0f, 1.0f, 1.0f );
                    surface.subsurface = TVector( 1.0f, 1.0f, 1.0f );
                    if ( MODEL_FOLIAGE == m || MODEL_SUBSURFACE == m )
                        surface.base = TVector( 0.0f, 0.0f, 0.0f );     // both colours share the light
                    surface.roughness = 0.4f + 0.2f * (Float32) ( i / 6 );
                    const UInt32 side = i % 2;
                    const Float32 light = IntegrateLight( surface, 0.2f + 0.4f * (Float32) ( i / 2 % 3 ), 0 == side );
                    largest[ side ] = light > largest[ side ] ? light : largest[ side ];
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Shading model tests: a white surface of the model " << ModelNames[ m ] << " sends back up to " << largest[ 0 ] << " of the light in front and " << largest[ 1 ] << " of that behind" );
                ASSERT_TRUE( largest[ 0 ] > 0.0f && largest[ 0 ] <= limits[ m ] && largest[ 1 ] <= limits[ m ] );
                ASSERT_TRUE( ( largest[ 1 ] > 0.0f ) == ( MODEL_SUBSURFACE == m || MODEL_FOLIAGE == m || MODEL_PROFILE == m || MODEL_HAIR == m ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Shading models: the outputs of another model are ignored, and models that are not there are drawn as the lit one" )
        try
        {
            CORE::CString problem;
            const char* const models[ 4 ] = { "defaultLit", "cloth", "hair", "eye" };
            // what each of them does not have of: anisotropy, tangent, subsurfaceColor, customData0, thickness, clearCoat, normal
            const char* const ignored[ 4 ] = { "subsurfaceColor customData0 thickness anisotropy tangent ", "anisotropy tangent clearCoat thickness ", "anisotropy subsurfaceColor clearCoat thickness normal ", "anisotropy tangent subsurfaceColor customData0 thickness shadingModel " };
            const size_t counts[ 4 ] = { 5, 4, 5, 6 };
            for ( UInt32 m=0; m<4; ++m )
            {
                TGraph graph;
                graph.shadingModel = models[ m ];
                const char* const outputs[ 7 ] = { "anisotropy", "tangent", "subsurfaceColor", "customData0", "thickness", "clearCoat", "normal" };
                for ( UInt32 i=0; i<7; ++i )
                    graph.outputs[ outputs[ i ] ] = Input( graph, 1 == i || 2 == i || 6 == i ? "worldPosition" : "pixelDepth" );
                MATERIAL::CMaterialGraphStagePlan plan;
                TWriter writer;
                ASSERT_TRUE( plan.Build( graph, problem ) && writer.Write( plan, problem ) );
                ASSERT_TRUE( writer.HasClearCoat() == ( 0 == m || 3 == m ) );
                for ( size_t i=0; i<writer.GetIgnoredOutputs().size(); ++i )
                    ASSERT_TRUE( CORE::CString( ignored[ m ] ).HasSubstr( writer.GetIgnoredOutputs()[ i ] + " " ) >= 0 );
                ASSERT_TRUE( writer.GetIgnoredOutputs().size() == counts[ m ] );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    RunOnMaterialTestRenderers( "Shading model tests", TestModelsOnRenderer );
}

/*-------------------------------------------------------------------------*/
