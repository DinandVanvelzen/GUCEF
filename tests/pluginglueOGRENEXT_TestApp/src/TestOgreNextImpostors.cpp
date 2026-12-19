/*
 *  pluginglueOGRENEXT_TestApp: tests of the impostors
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
#include <OgreCamera.h>
#include <OgreHlmsJson.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreRenderSystem.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureBox.h>
#include <OgreTextureGpuManager.h>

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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_SFX_CIMPOSTORDEFINITION_H
#include "gucefSFX_CImpostorDefinition.h"
#define GUCEF_SFX_CIMPOSTORDEFINITION_H
#endif /* GUCEF_SFX_CIMPOSTORDEFINITION_H ? */

#ifndef GUCEF_SFX_CIMPOSTORMATH_H
#include "gucefSFX_CImpostorMath.h"
#define GUCEF_SFX_CIMPOSTORMATH_H
#endif /* GUCEF_SFX_CIMPOSTORMATH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H
#include "pluginglueOGRENEXT_COgreNextImpostorMaterial.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H
#include "pluginglueOGRENEXT_COgreNextInstanceBuilder.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H ? */

#include "TestOgreNextImpostors.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextSupport.h"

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

#define END_OF_RENDERER_TESTCASE    \
        catch ( const Ogre::Exception& e )      \
        {                                       \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Impostor tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE;                          \
        }                                       \
        catch ( ... )                           \
        {                                       \
            ERRORHERE;                          \
        }                                       \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef SFX::CImpostorMath             TMath;
typedef SFX::CImpostorMath::TVector3   TVector3;
typedef SFX::CImpostorDefinition       TDefinition;
typedef PLUGINGLUE::OGRENEXT::COgreNextImpostorMaterial   TImpostorMaterial;

const char* const PlaneMesh = "pluginglueOGRENEXT_TestApp/MaterialPlane";
const char* const ImpostorDatablock = "ImpostorTest";
const char* const GroundDatablock = "ImpostorTestGround";
const UInt32 Frames = 5;
const UInt32 FrameTexels = 32;
const UInt32 AtlasTexels = Frames * FrameTexels;
const Float32 Radius = 1.2f;
const Float32 BoxHalf[ 3 ] = { 0.6f, 0.8f, 0.5f };
const Float32 Cutoff = 0.5f;

/** The colours of the faces of the box in sRGB: +X, -X, +Y, -Y, +Z (the front), -Z */
const Float32 FaceColours[ 6 ][ 3 ] = { { 0.9f, 0.1f, 0.1f }, { 0.1f, 0.8f, 0.2f }, { 0.9f, 0.9f, 0.2f },
                                        { 0.3f, 0.3f, 0.3f }, { 0.2f, 0.3f, 0.9f }, { 0.7f, 0.2f, 0.8f } };

TVector3 Centre( void ) { return TVector3( 0.0f, 1.0f, 0.0f ); }

/** A byte of a texture in sRGB as the sampler gives it */
Float32
ToLinear( UInt8 value )
{GUCEF_TRACE;

    const Float32 v = (Float32) value / 255.0f;
    return v <= 0.04045f ? v / 12.92f : powf( ( v + 0.055f ) / 1.055f, 2.4f );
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
     *  Bakes the box by casting a ray along -d through the centre of every texel of every frame (SFX::CImpostorMath frame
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

    static Float32 Value( UInt8 value, bool isColour ) { return isColour ? ToLinear( value ) : (Float32) value / 255.0f; }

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
            const bool isColour = isAlbedo && c < 3;
            const Float32 a = Value( bytes[ ( (size_t) ya * AtlasTexels + xa ) * 4 + c ], isColour );
            const Float32 b = Value( bytes[ ( (size_t) ya * AtlasTexels + xb ) * 4 + c ], isColour );
            const Float32 d = Value( bytes[ ( (size_t) yb * AtlasTexels + xa ) * 4 + c ], isColour );
            const Float32 e = Value( bytes[ ( (size_t) yb * AtlasTexels + xb ) * 4 + c ], isColour );
            rgba[ c ] = ( a * ( 1.0f - fx ) + b * fx ) * ( 1.0f - fy ) + ( d * ( 1.0f - fx ) + e * fx ) * fy;
        }
    }

    GUCEF::vector< UInt8 > m_albedo;
    GUCEF::vector< UInt8 > m_normal;
};

/*-------------------------------------------------------------------------*/

/** An atlas in the format of OgreNext, which needs no codec */
void
AddAtlas( const CContentGroup& group, const char* name, GUCEF::vector< UInt8 >& texels )
{GUCEF_TRACE;

    Ogre::Image2 image;
    image.createEmptyImage( AtlasTexels, AtlasTexels, 1, Ogre::TextureTypes::Type2D, Ogre::PFG_RGBA8_UNORM );
    for ( UInt32 y=0; y<AtlasTexels; ++y )
        memcpy( image.getData( 0 ).at( 0, y, 0 ), &texels[ (size_t) y * AtlasTexels * 4 ], AtlasTexels * 4 );
    CORE::CDynamicBuffer bytes;
    Ogre::DataStreamPtr stream = image.encode( "oitd", 0, 1 );
    bytes.CopyFrom( (UInt32) stream->size(), static_cast< Ogre::MemoryDataStream* >( stream.get() )->getPtr() );
    group.AddFile( name, bytes );
}

/*-------------------------------------------------------------------------*/

TDefinition
MakeDefinition( TMath::TMapping mapping, bool isLit )
{GUCEF_TRACE;

    TDefinition definition;
    definition.SetName( "box" );
    definition.SetMapping( mapping );
    definition.SetFramesPerSide( Frames );
    definition.SetAtlasSize( AtlasTexels );
    definition.SetCentre( Centre() );
    definition.SetRadius( Radius );
    definition.SetAlphaCutoff( Cutoff );
    definition.SetAlbedoAlphaTexture( TMath::MAPPING_OCTAHEDRAL == mapping ? "full_colour.oitd" : "half_colour.oitd" );
    if ( isLit )
        definition.SetNormalDepthTexture( TMath::MAPPING_OCTAHEDRAL == mapping ? "full_normal.oitd" : "half_normal.oitd" );
    return definition;
}

/*-------------------------------------------------------------------------*/

/** The square of an impostor in a scene; its bounds are those of the sphere */
Ogre::Item*
AddImpostor( CMaterialTestScene& scene, const Ogre::Vector3& position, const Ogre::Quaternion& orientation, Ogre::Real scale )
{GUCEF_TRACE;

    Ogre::Item* item = scene.AddItem( ImpostorDatablock, position, scale );
    item->getParentSceneNode()->setOrientation( orientation );
    item->setLocalAabb( Ogre::Aabb( Ogre::Vector3( Centre().x, Centre().y, Centre().z ), Ogre::Vector3( Radius, Radius, Radius ) ) );
    return item;
}

/*-------------------------------------------------------------------------*/

TVector3 ToMath( const Ogre::Vector3& v ) { return TVector3( v.x, v.y, v.z ); }

/**
 *  What a ray of the world shows of an impostor. 'viewer' is where it is seen from, or the direction to there when the rays are parallel. False when
 *  the ray is beside the square; 'isNearEdge' when it is at its border
 */
bool
Reference( CAtlas& atlas, TMath::TMapping mapping, const Ogre::Node& node, const Ogre::Vector3& viewer, bool isParallel, const Ogre::Ray& ray, bool& isNearEdge, Float32 rgba[ 4 ], Ogre::Vector3& worldNormal )
{GUCEF_TRACE;

    const Ogre::Quaternion inverse = node._getDerivedOrientation().Inverse();
    const Ogre::Real scale = node._getDerivedScale().x;
    const TVector3 centre = Centre();
    const TVector3 view = isParallel ? ToMath( inverse * viewer ) : ToMath( inverse * ( viewer - node._getDerivedPosition() ) / scale ) - centre;
    const Float32 distance = sqrtf( view.Dot( view ) );
    const TVector3 d = view * ( 1.0f / distance );
    const TVector3 origin = ToMath( inverse * ( ray.getOrigin() - node._getDerivedPosition() ) / scale );
    const TVector3 direction = ToMath( inverse * ray.getDirection() );
    const TVector3 point = origin + direction * ( ( centre - origin ).Dot( d ) / direction.Dot( d ) );
    TVector3 right, up, normal;
    TMath::FrameBasis( d, right, up );
    const Float32 halfSize = isParallel ? Radius : TMath::BillboardHalfSize( Radius, distance );
    const Float32 sx = fabsf( ( point - centre ).Dot( right ) ), sy = fabsf( ( point - centre ).Dot( up ) );
    isNearEdge = fabsf( sx - halfSize ) < 1.0e-2f * halfSize || fabsf( sy - halfSize ) < 1.0e-2f * halfSize;
    if ( sx > halfSize || sy > halfSize )
        return false;
    TMath::EvaluateRay( mapping, Frames, centre, Radius, view, point, direction, &CAtlas::SampleAlbedo, &atlas, &CAtlas::SampleNormal, &atlas, rgba, normal );
    worldNormal = ( node._getDerivedOrientation() * Ogre::Vector3( normal.x, normal.y, normal.z ) ).normalisedCopy();
    return true;
}

/*-------------------------------------------------------------------------*/

/** The place of the plane z = 0 of the test scene in the middle of a pixel */
Ogre::Real
PixelPlace( UInt32 pixel )
{GUCEF_TRACE;

    return ( ( (Ogre::Real) pixel + 0.5f ) / 64.0f - 1.0f ) * 6.0f * 0.414213562f;
}

/*-------------------------------------------------------------------------*/

/** Compares every pixel with the reference. 'light' is the direction of a light whose diffuse light is that of a surface that faces it, or null for the colours */
void
ComparePixels( const char* renderer, const char* what, const CMaterialTestScene& scene, CAtlas& atlas, TMath::TMapping mapping, const Ogre::Node& node, const Ogre::Vector3* light )
{GUCEF_TRACE;

    const Ogre::Vector3 eye( 0.0f, 0.0f, 6.0f );
    Float32 largest = 0.0f;
    UInt32 kept = 0, empty = 0, skipped = 0;
    for ( UInt32 row=0; row<CMaterialTestScene::PictureSize; ++row )
    {
        for ( UInt32 column=0; column<CMaterialTestScene::PictureSize; ++column )
        {
            const Ogre::Real x = PixelPlace( column ), y = -PixelPlace( row );
            const Ogre::Ray ray( eye, ( Ogre::Vector3( x, y, 0.0f ) - eye ).normalisedCopy() );
            Float32 rgba[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            Ogre::Vector3 normal( Ogre::Vector3::ZERO );
            bool isNearEdge = false;
            const bool isCovered = Reference( atlas, mapping, node, eye, false, ray, isNearEdge, rgba, normal );
            if ( isNearEdge || ( isCovered && fabsf( rgba[ 3 ] - Cutoff ) < 0.02f ) )
            {
                ++skipped;
                continue;
            }
            Float32 factor = 0.0f;
            if ( isCovered && rgba[ 3 ] >= Cutoff )
            {
                ++kept;
                factor = GUCEF_NULL == light ? 255.0f : 255.0f * std::max( 0.0f, (Float32) normal.dotProduct( -light->normalisedCopy() ) );
            }
            else
                ++empty;
            for ( UInt32 c=0; c<3; ++c )
                largest = std::max( largest, fabsf( (Float32) scene.Byte( x, y, c ) - factor * rgba[ c ] ) );
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Impostor tests on " << renderer << ": " << what << ": " << kept << " pixels of the object, " << empty << " beside it, " << skipped << " at a border; largest difference " << largest );
    ASSERT_TRUE( kept > 700 && empty > 700 && skipped < 1200 && largest <= 4.0f );
}

/*-------------------------------------------------------------------------*/

void
TestImpostorPictures( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Impostors: every pixel is that of SFX::CImpostorMath from several sides, with their colours, lit by their normals, and as a shadow" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            CAtlas atlases[ 2 ];
            for ( UInt32 m=0; m<2; ++m )
            {
                atlases[ m ].Bake( 0 == m ? TMath::MAPPING_HEMI_OCTAHEDRAL : TMath::MAPPING_OCTAHEDRAL );
                AddAtlas( group, 0 == m ? "half_colour.oitd" : "full_colour.oitd", atlases[ m ].GetAlbedo() );
                AddAtlas( group, 0 == m ? "half_normal.oitd" : "full_normal.oitd", atlases[ m ].GetNormal() );
            }
            Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
            const Ogre::Quaternion turns[ 4 ] = { Ogre::Quaternion::IDENTITY, Ogre::Quaternion( Ogre::Degree( 35.0f ), Ogre::Vector3::UNIT_Y ), Ogre::Quaternion( Ogre::Degree( 40.0f ), Ogre::Vector3( 1.0f, 0.4f, 0.1f ).normalisedCopy() ),
                                                  Ogre::Quaternion( Ogre::Degree( -120.0f ), Ogre::Vector3( 1.0f, 0.3f, 0.0f ).normalisedCopy() ) };
            {
                CMaterialTestScene scene( false );
                Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( ImpostorDatablock, Ogre::Vector3::UNIT_SCALE );
                datablock->setSpecular( Ogre::Vector3::ZERO );
                datablock->setBrdf( Ogre::PbsBrdf::BlinnPhongLegacyMath );
                const Ogre::Vector3 direction( 0.5f, -0.4f, -1.0f );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, direction, Ogre::Math::PI );
                Ogre::Item* item = AddImpostor( scene, Ogre::Vector3( 0.0f, 0.0f, 0.0f ), Ogre::Quaternion::IDENTITY, 1.25f );
                for ( UInt32 way=0; way<16; ++way )
                {
                    const UInt32 turn = way % 4, m = way / 4 % 2;
                    const bool isLit = way >= 8;
                    // the half sphere has no views from below
                    if ( 0 == m && 3 == turn )
                        continue;
                    CORE::CString problem;
                    const TMath::TMapping mapping = 0 == m ? TMath::MAPPING_HEMI_OCTAHEDRAL : TMath::MAPPING_OCTAHEDRAL;
                    ASSERT_TRUE( TImpostorMaterial::Apply( *hlms, *datablock, MakeDefinition( mapping, isLit ), CContentGroup::GetName(), problem ) );
                    Ogre::Node* node = item->getParentNode();
                    node->setOrientation( turns[ turn ] );
                    node->setPosition( turns[ turn ] * Ogre::Vector3( 0.0f, -1.25f, 0.0f ) );
                    textures->waitForStreamingCompletion();
                    scene.Draw();
                    const CORE::CString what = CORE::CString( TMath::GetMappingName( mapping ) ) + ( isLit ? " lit " : " " ) + CORE::ToString( turn );
                    ComparePixels( renderer, what.C_String(), scene, atlases[ m ], mapping, *node, isLit ? &direction : GUCEF_NULL );
                }

                // what cannot be used changes nothing
                CORE::CString problem;
                TDefinition broken = MakeDefinition( TMath::MAPPING_OCTAHEDRAL, true );
                broken.SetNormalDepthTexture( "none.oitd" );
                ASSERT_TRUE( !TImpostorMaterial::Apply( *hlms, *datablock, broken, CContentGroup::GetName(), problem ) && problem.HasSubstr( "none.oitd" ) >= 0 );
                broken.SetRadius( 0.0f );
                ASSERT_FALSE( TImpostorMaterial::Apply( *hlms, *datablock, broken, CContentGroup::GetName(), problem ) );
                ASSERT_FALSE( TImpostorMaterial::Apply( *hlms, *datablock, "none.gupimpostor.json", CContentGroup::GetName(), problem ) );
            }
            {
                // the shadow on a wall behind it is what the light sees
                CMaterialTestScene scene( true );
                MakeMaterialTestDatablock( GroundDatablock, Ogre::Vector3::UNIT_SCALE )->setSpecular( Ogre::Vector3::ZERO );
                Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( ImpostorDatablock, Ogre::Vector3::UNIT_SCALE );
                CORE::CString problem;
                ASSERT_TRUE( TImpostorMaterial::Apply( *hlms, *datablock, MakeDefinition( TMath::MAPPING_OCTAHEDRAL, true ), CContentGroup::GetName(), problem ) );
                const Ogre::Vector3 direction = Ogre::Vector3( 0.6f, -0.35f, -1.0f ).normalisedCopy();
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, direction, Ogre::Math::PI );
                scene.AddItem( GroundDatablock, Ogre::Vector3( 0.0f, 0.0f, -2.0f ), 9.0f );
                Ogre::Item* item = AddImpostor( scene, Ogre::Vector3( -0.8f, -0.4f, 0.0f ), turns[ 1 ], 1.0f );
                textures->waitForStreamingCompletion();
                scene.Draw();
                const Ogre::Vector3 eye( 0.0f, 0.0f, 6.0f );
                UInt32 dark = 0, different = 0, all = 0;
                for ( UInt32 row=0; row<CMaterialTestScene::PictureSize; ++row )
                {
                    for ( UInt32 column=0; column<CMaterialTestScene::PictureSize; ++column )
                    {
                        const Ogre::Real x = PixelPlace( column ), y = -PixelPlace( row );
                        Float32 rgba[ 4 ];
                        Ogre::Vector3 normal;
                        bool isNearEdge = false;
                        const Ogre::Ray ray( eye, ( Ogre::Vector3( x, y, 0.0f ) - eye ).normalisedCopy() );
                        // not where the object itself is in front
                        if ( Reference( atlases[ 1 ], TMath::MAPPING_OCTAHEDRAL, *item->getParentNode(), eye, false, ray, isNearEdge, rgba, normal ) && rgba[ 3 ] >= Cutoff - 0.02f )
                            continue;
                        const Ogre::Vector3 wall( x * 8.0f / 6.0f, y * 8.0f / 6.0f, -2.0f );
                        const bool isDark = Reference( atlases[ 1 ], TMath::MAPPING_OCTAHEDRAL, *item->getParentNode(), -direction, true, Ogre::Ray( wall, direction ), isNearEdge, rgba, normal ) && rgba[ 3 ] >= Cutoff;
                        ++all;
                        dark += isDark ? 1 : 0;
                        different += isDark != ( scene.Byte( x, y, 0 ) < 100 ) ? 1 : 0;
                    }
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Impostor tests on " << renderer << ": the shadow has " << dark << " of " << all << " pixels of the wall, " << different << " differ" );
                ASSERT_TRUE( dark > 700 && different < 200 );
            }
            ASSERT_TRUE( hlms->IsInOtherLanguages( "GucefImpostorUv" ) );
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestImpostorFiles( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Impostors: a material file names one, a written file keeps it, and an instance field draws the same as items" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CContentGroup group;
            CAtlas atlas;
            atlas.Bake( TMath::MAPPING_OCTAHEDRAL );
            AddAtlas( group, "full_colour.oitd", atlas.GetAlbedo() );
            AddAtlas( group, "full_normal.oitd", atlas.GetNormal() );
            CORE::CDataNode document;
            CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
            CORE::CDynamicBuffer bytes;
            CORE::CDynamicBufferAccess access( &bytes, false );
            ASSERT_TRUE( LoadJsonCodec() && CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) &&
                         MakeDefinition( TMath::MAPPING_OCTAHEDRAL, true ).Serialize( document ) && codec->StoreDataTree( &document, &access ) );
            group.AddFile( "box.gupimpostor.json", bytes );
            Ogre::HlmsManager* manager = Ogre::Root::getSingleton().getHlmsManager();
            Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
            Ogre::String text = "{ \"pbs\" : { \"ImpostorTest\" : { \"gucef\" : { \"impostor\" : \"box.gupimpostor.json\" }, \"brdf\" : \"blinn_phong_legacy_math\", \"specular\" : { \"value\" : [ 0, 0, 0 ] } }, \"Lost\" : { \"gucef\" : { \"impostor\" : \"none.gupimpostor.json\" } } } }";
            const Ogre::Vector3 direction( 0.5f, -0.4f, -1.0f );
            for ( UInt32 round=0; round<2; ++round )
            {
                {
                    Ogre::HlmsJson json( manager, GUCEF_NULL );
                    json.loadMaterials( "impostor.material.json", CContentGroup::GetName(), text.c_str(), "" );
                }
                Ogre::HlmsDatablock* datablock = hlms->getDatablock( ImpostorDatablock );
                ASSERT_TRUE( GUCEF_NULL != datablock && GUCEF_NULL != hlms->getDatablock( "Lost" ) );
                ASSERT_TRUE( hlms->GetGraphMaterials().GetImpostor( *datablock ) == "box.gupimpostor.json" && hlms->GetGraphMaterials().GetImpostor( *hlms->getDatablock( "Lost" ) ).IsNULLOrEmpty() );
                {
                    CMaterialTestScene scene( false );
                    scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, direction, Ogre::Math::PI );
                    Ogre::Item* item = AddImpostor( scene, Ogre::Vector3( 0.0f, -1.25f, 0.0f ), Ogre::Quaternion::IDENTITY, 1.25f );
                    textures->waitForStreamingCompletion();
                    scene.Draw();
                    ComparePixels( renderer, 0 == round ? "file" : "written file", scene, atlas, TMath::MAPPING_OCTAHEDRAL, *item->getParentNode(), &direction );
                    item->setVisible( false );

                    SFX::CInstanceBatchFile::SBatch batch;
                    batch.name = "Boxes";
                    batch.mesh = PlaneMesh;
                    batch.materials.push_back( ImpostorDatablock );
                    for ( UInt32 i=0; i<9; ++i )
                    {
                        const Ogre::Quaternion turn( Ogre::Degree( 25.0f * (Ogre::Real) i ), Ogre::Vector3::UNIT_Y );
                        const Float32 p[ 3 ] = { (Float32) ( i % 3 ) * 1.2f - 1.2f, (Float32) ( i / 3 ) * 1.2f - 1.6f, 0.0f }, r[ 4 ] = { turn.x, turn.y, turn.z, turn.w }, s[ 3 ] = { 0.5f, 0.5f, 0.5f };
                        batch.AddInstance( p, r, s );
                    }
                    GUCEF::vector< Int32 > pictures[ 2 ];
                    for ( UInt32 way=0; way<2; ++way )
                    {
                        PLUGINGLUE::OGRENEXT::COgreNextInstanceBuilder builder;
                        CORE::CString problem;
                        builder.SetFieldThreshold( 0 == way ? 0 : 1 );
                        ASSERT_TRUE( builder.Build( *scene.GetSceneManager(), GUCEF_NULL, batch, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME.c_str(), problem ) );
                        ASSERT_TRUE( ( GUCEF_NULL != builder.GetField( 0 ) ) == ( 1 == way ) );
                        scene.Draw();
                        for ( UInt32 row=0; row<CMaterialTestScene::PictureSize; ++row )
                            for ( UInt32 column=0; column<CMaterialTestScene::PictureSize; ++column )
                                pictures[ way ].push_back( scene.Byte( PixelPlace( column ), PixelPlace( row ), 0 ) + 256 * scene.Byte( PixelPlace( column ), PixelPlace( row ), 1 ) );
                    }
                    UInt32 lit = 0, different = 0;
                    Int32 largest = 0;
                    for ( size_t i=0; i<pictures[ 0 ].size(); ++i )
                    {
                        const Int32 difference = std::max( abs( pictures[ 0 ][ i ] % 256 - pictures[ 1 ][ i ] % 256 ), abs( pictures[ 0 ][ i ] / 256 - pictures[ 1 ][ i ] / 256 ) );
                        lit += 0 != pictures[ 0 ][ i ] ? 1 : 0;
                        different += difference > 1 ? 1 : 0;
                        largest = std::max( largest, difference );
                    }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Impostor tests on " << renderer << ": items and field: " << lit << " pixels, " << different << " differ, by up to " << largest );
                    ASSERT_TRUE( 0 == different && lit > 1500 );
                }
                if ( 0 == round )
                {
                    Ogre::HlmsJson json( manager, GUCEF_NULL );
                    text = "";
                    json.saveMaterials( hlms, text, "" );
                    ASSERT_TRUE( Ogre::String::npos != text.find( "\"gucef\" : {\"impostor\":\"box.gupimpostor.json\"}" ) );
                    hlms = CMaterialTestPbs::Register( true );
                }
            }
            CMaterialTestPbs::Register( true );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

void
TestImpostorsOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestImpostorPictures( renderer );
    TestImpostorFiles( renderer );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextImpostorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.Impostors" );
    RunOnMaterialTestRenderers( "Impostor tests", TestImpostorsOnRenderer );
}

/*-------------------------------------------------------------------------*/
