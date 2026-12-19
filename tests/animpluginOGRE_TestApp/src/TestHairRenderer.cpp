/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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
#include <stdlib.h>
#include <string.h>

#include "Ogre.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#include "animpluginOGRE_COgreHairAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRENDERER_H
#include "animpluginOGRE_COgreHairRenderer.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRENDERER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRENDERER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairRibbonSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H ? */

#include "pluginglueOGRE_COgreGlobal.h"
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#include "gucefMATERIAL_CMaterialGraph.h"

#include "TestOgreAnimSupport.h"
#include "TestHairRenderer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMPLUGINOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef ANIMATION::CHairStrandsDefinition::SContent TContent;
typedef ANIMATION::CHairStrandsDefinition::SGroup TGroup;
typedef ANIMATION::CHairStrandsDefinition::SLod TLod;
typedef PLUGINGLUE::OGRE::CHairLightingSubRenderState TLighting;
typedef PLUGINGLUE::OGRE::CHairRibbonSubRenderState TRibbon;

const UInt32 ViewSize = 128;

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1.0e-5f )
{
    return fabsf( a - b ) <= tolerance;
}

/** A strand of 'count' points on the straight line from 'from' to 'to' added to the group */
void
AddStrand( TGroup& group, UInt32 count, const Float32 from[ 3 ], const Float32 to[ 3 ] )
{
    group.strandFirstPoint.push_back( (UInt32) ( group.points.size() / 3 ) );
    group.strandPointCount.push_back( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        const Float32 t = count > 1 ? (Float32) i / (Float32) ( count - 1 ) : 0.0f;
        for ( UInt32 c=0; c<3; ++c )
            group.points.push_back( from[ c ] + ( to[ c ] - from[ c ] ) * t );
    }
}

/** A group of one vertical strand from (x, y0, 0) to (x, y1, 0) of two points and a width for every point */
TGroup
MakeVerticalGroup( const char* name, const char* material, Float32 x, Float32 y0, Float32 y1, Float32 width )
{
    TGroup group;
    group.name = name;
    group.material = material;
    group.width = width;
    group.widthOverride = true;
    const Float32 from[ 3 ] = { x, y0, 0.0f };
    const Float32 to[ 3 ] = { x, y1, 0.0f };
    AddStrand( group, 2, from, to );
    return group;
}

/** A group of 8 vertical strands of 8 points each, side by side from x = -0.7 to 0.7, from y = 0 to 1 */
TGroup
MakeComb( const char* name )
{
    TGroup group;
    group.name = name;
    group.width = 0.05f;
    group.widthOverride = true;
    for ( UInt32 s=0; s<8; ++s )
    {
        const Float32 x = -0.7f + 0.2f * (Float32) s;
        const Float32 from[ 3 ] = { x, 0.0f, 0.0f };
        const Float32 to[ 3 ] = { x, 1.0f, 0.0f };
        AddStrand( group, 8, from, to );
    }
    return group;
}

TLod
MakeLod( Float32 screenSize, Float32 curve, Float32 vertex, bool isVisible, UInt32 source )
{
    TLod lod;
    lod.screenSize = screenSize;
    lod.curveDecimation = curve;
    lod.vertexDecimation = vertex;
    lod.visible = isVisible;
    lod.sourceLod = source;
    return lod;
}

/** A unit of the scene: a 2 by 2 plane in the plane z = 0 that hosts the groom, hidden unless 'isVisible' */
Ogre::Entity*
MakeHost( Ogre::SceneManager& sceneManager, const char* name, const char* material, bool isVisible )
{
    Ogre::MeshManager::getSingleton().createPlane( Ogre::String( name ) + "Mesh", CreatureGroup, Ogre::Plane( Ogre::Vector3::UNIT_Z, 0 ), 2.0f, 2.0f, 1, 1, true, 1, 1.0f, 1.0f, Ogre::Vector3::UNIT_Y );
    Ogre::Entity* entity = sceneManager.createEntity( name, Ogre::String( name ) + "Mesh", CreatureGroup );
    if ( GUCEF_NULL != material )
        entity->setMaterialName( material, CreatureGroup );
    entity->setVisible( isVisible );
    entity->setCastShadows( false );
    sceneManager.getRootSceneNode()->createChildSceneNode()->attachObject( entity );
    return entity;
}

/** A script material of one pass without lighting terms of the scene: ambient colour 'ambient', diffuse colour 'diffuse', the rtshader_system lines */
void
ParseMaterial( const Ogre::String& name, const Ogre::String& ambient, const Ogre::String& diffuse, const Ogre::String& rtShader )
{
    const Ogre::String script = "material " + name + "\n{\n technique\n {\n  pass\n  {\n   lighting on\n   cull_hardware none\n   cull_software none\n"
                                "   ambient " + ambient + " 1\n   diffuse " + diffuse + " 1\n   specular 0 0 0 1 0\n   rtshader_system\n   {\n" + rtShader + "   }\n  }\n }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( const_cast< char* >( script.c_str() ), script.size(), false, true ) );
    Ogre::ScriptCompilerManager::getSingleton().parseScript( stream, CreatureGroup );
}

struct SView
{
    Ogre::Vector3 position;
    Ogre::Vector3 target;
    Float32 fovy;
};

/** The picture that a viewport of the shader generator scheme draws of the camera */
void
RenderCamera( Ogre::Camera& camera, const char* textureName, GUCEF::vector< UInt8 >& pixels )
{
    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( textureName, Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, ViewSize, ViewSize, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
    Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    Ogre::Viewport* viewport = target->addViewport( &camera );
    viewport->setBackgroundColour( Ogre::ColourValue( 0, 0, 0, 1 ) );
    viewport->setOverlaysEnabled( false );
    viewport->setMaterialScheme( Ogre::MSN_SHADERGEN );
    for ( UInt32 i=0; i<2; ++i )
    {
        Ogre::Root::getSingleton()._fireFrameStarted();
        target->update();
    }
    pixels.assign( (size_t) ViewSize * ViewSize * 4, 0 );
    target->copyContentsToMemory( Ogre::Box( 0, 0, ViewSize, ViewSize ), Ogre::PixelBox( ViewSize, ViewSize, 1, Ogre::PF_BYTE_RGBA, &pixels[ 0 ] ) );
    target->removeAllViewports();
    Ogre::TextureManager::getSingleton().remove( texture );
}

/** A camera that looks from the position of 'view' at its target, on a node of its own */
Ogre::Camera*
MakeCamera( Ogre::SceneManager& sceneManager, const SView& view, const char* name )
{
    Ogre::Camera* camera = sceneManager.createCamera( name );
    camera->setNearClipDistance( 0.1f );
    camera->setFarClipDistance( 1000.0f );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Radian( view.fovy ) );
    Ogre::SceneNode* cameraNode = sceneManager.getRootSceneNode()->createChildSceneNode( view.position );
    cameraNode->attachObject( camera );
    cameraNode->lookAt( view.target, Ogre::Node::TS_WORLD );
    return camera;
}

/** One picture of the scene from 'view' with a directional light shining along 'rays' */
void
RenderScene( Ogre::SceneManager& sceneManager, const SView& view, const Ogre::Vector3& rays, const Ogre::ColourValue& ambient, const char* textureName, GUCEF::vector< UInt8 >& pixels )
{
    sceneManager.setAmbientLight( ambient );
    Ogre::Camera* camera = MakeCamera( sceneManager, view, ( Ogre::String( textureName ) + "Camera" ).c_str() );
    Ogre::SceneNode* cameraNode = camera->getParentSceneNode();
    Ogre::Light* light = sceneManager.createLight( Ogre::Light::LT_DIRECTIONAL );
    light->setDiffuseColour( Ogre::ColourValue( 1.0f, 1.0f, 1.0f ) );
    light->setSpecularColour( Ogre::ColourValue::Black );
    Ogre::SceneNode* lightNode = sceneManager.getRootSceneNode()->createChildSceneNode();
    lightNode->attachObject( light );
    lightNode->setDirection( rays.normalisedCopy(), Ogre::Node::TS_WORLD );
    RenderCamera( *camera, textureName, pixels );
    sceneManager.destroyCamera( camera );
    sceneManager.destroyLight( light );
    cameraNode->getParentSceneNode()->removeAndDestroyChild( cameraNode );
    lightNode->getParentSceneNode()->removeAndDestroyChild( lightNode );
}

/** The channel c of the pixel ( x, y ) */
UInt32
Channel( const GUCEF::vector< UInt8 >& pixels, UInt32 x, UInt32 y, UInt32 c )
{
    return pixels[ ( (size_t) y * ViewSize + x ) * 4 + c ];
}

/** The pixels of which a channel is above 'threshold' */
UInt32
CountLit( const GUCEF::vector< UInt8 >& pixels, UInt32 threshold )
{
    UInt32 count = 0;
    for ( size_t p=0; p<(size_t) ViewSize * ViewSize; ++p )
        if ( pixels[ p * 4 ] > threshold || pixels[ p * 4 + 1 ] > threshold || pixels[ p * 4 + 2 ] > threshold )
            ++count;
    return count;
}

/** The pixel of a world point for the view, the pinhole of the field of view; false behind the camera */
bool
Project( const SView& view, const Float32 world[ 3 ], Float32& px, Float32& py )
{
    const Ogre::Vector3 forward = ( view.target - view.position ).normalisedCopy();
    const Ogre::Vector3 right = forward.crossProduct( Ogre::Vector3::UNIT_Y ).normalisedCopy();
    const Ogre::Vector3 up = right.crossProduct( forward );
    const Ogre::Vector3 p = Ogre::Vector3( world[ 0 ], world[ 1 ], world[ 2 ] ) - view.position;
    const Float32 depth = p.dotProduct( forward );
    if ( depth <= 0.0f )
        return false;
    const Float32 scale = depth * tanf( view.fovy * 0.5f );
    px = ( p.dotProduct( right ) / scale * 0.5f + 0.5f ) * (Float32) ViewSize;
    py = ( 0.5f - p.dotProduct( up ) / scale * 0.5f ) * (Float32) ViewSize;
    return true;
}

/** The pixels whose centre is inside the convex quad (counter clockwise or clockwise corners) */
UInt32
RasteriseQuad( const Float32 corners[ 4 ][ 2 ] )
{
    UInt32 count = 0;
    for ( UInt32 y=0; y<ViewSize; ++y )
    {
        for ( UInt32 x=0; x<ViewSize; ++x )
        {
            const Float32 cx = (Float32) x + 0.5f;
            const Float32 cy = (Float32) y + 0.5f;
            bool hasPositive = false, hasNegative = false;
            for ( UInt32 e=0; e<4; ++e )
            {
                const Float32* a = corners[ e ];
                const Float32* b = corners[ ( e + 1 ) % 4 ];
                const Float32 cross = ( b[ 0 ] - a[ 0 ] ) * ( cy - a[ 1 ] ) - ( b[ 1 ] - a[ 1 ] ) * ( cx - a[ 0 ] );
                if ( cross > 0.0f ) hasPositive = true;
                if ( cross < 0.0f ) hasNegative = true;
            }
            if ( !( hasPositive && hasNegative ) )
                ++count;
        }
    }
    return count;
}

/** The pixels covered by the world quad a, b, c, d (in order around it) */
UInt32
CoverageOfRectangle( const SView& view, const Float32 a[ 3 ], const Float32 b[ 3 ], const Float32 c[ 3 ], const Float32 d[ 3 ] )
{
    Float32 corners[ 4 ][ 2 ];
    const Float32* world[ 4 ] = { a, b, c, d };
    for ( UInt32 i=0; i<4; ++i )
        if ( !Project( view, world[ i ], corners[ i ][ 0 ], corners[ i ][ 1 ] ) )
            return 0;
    return RasteriseQuad( corners );
}

/** The pixels where two pictures differ by more than 'tolerance' in a channel */
UInt32
CountDifferent( const GUCEF::vector< UInt8 >& a, const GUCEF::vector< UInt8 >& b, UInt32 tolerance )
{
    UInt32 count = 0;
    for ( size_t p=0; p<(size_t) ViewSize * ViewSize; ++p )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 d = (Int32) a[ p * 4 + c ] - (Int32) b[ p * 4 + c ];
            if ( (UInt32) ( d < 0 ? -d : d ) > tolerance )
            {
                ++count;
                break;
            }
        }
    }
    return count;
}

// ---- CPU references of the two hair models: the published formulas in double precision (Karis 2016, Marschner 2003; Kajiya Kay 1989, Scheuermann 2004) ----

struct SVec
{
    double x, y, z;
};

SVec Make( double x, double y, double z ) { SVec v = { x, y, z }; return v; }
SVec Add( const SVec& a, const SVec& b ) { return Make( a.x + b.x, a.y + b.y, a.z + b.z ); }
SVec Sub( const SVec& a, const SVec& b ) { return Make( a.x - b.x, a.y - b.y, a.z - b.z ); }
SVec Scale( const SVec& a, double s ) { return Make( a.x * s, a.y * s, a.z * s ); }
double Dot( const SVec& a, const SVec& b ) { return a.x * b.x + a.y * b.y + a.z * b.z; }
SVec Unit( const SVec& a ) { return Scale( a, 1.0 / sqrt( Dot( a, a ) ) ); }
double Clamp01( double v ) { return v < 0.0 ? 0.0 : ( v > 1.0 ? 1.0 : v ); }

double
Gauss( double b, double theta )
{
    return exp( -0.5 * theta * theta / ( b * b ) ) / ( sqrt( 2.0 * 3.14159265358979323846 ) * b );
}

double
FibreFresnel( double cosTheta )
{
    const double f0 = 0.04652;
    return f0 + ( 1.0 - f0 ) * pow( 1.0 - cosTheta, 5.0 );
}

/** The light of the model marschner of Unreal Engine on a fibre: N toward the root, L toward the light, V toward the viewer, the colour per channel */
SVec
ReferenceMarschner( const SVec& L, const SVec& V, const SVec& N, const SVec& base, double roughness, double specular, double backlit, double scatter, double shift )
{
    const double VoL = Dot( V, L );
    const double sinL = Dot( N, L ), sinV = Dot( N, V );
    const double cosD = cos( 0.5 * fabs( asin( sinV ) - asin( sinL ) ) );
    const SVec Lp = Sub( L, Scale( N, sinL ) ), Vp = Sub( V, Scale( N, sinV ) );
    const double cosPhi = Dot( Lp, Vp ) / sqrt( Dot( Lp, Lp ) * Dot( Vp, Vp ) + 1.0e-4 );
    const double cosHalfPhi = sqrt( Clamp01( 0.5 + 0.5 * cosPhi ) );
    const double nPrime = 1.19 / cosD + 0.36 * cosD;
    const double r2 = roughness * roughness;

    double lobeR = Gauss( r2 * sqrt( 2.0 ) * cosHalfPhi, sinL + sinV + 2.0 * shift ) * 0.25 * cosHalfPhi * FibreFresnel( sqrt( Clamp01( 0.5 + 0.5 * VoL ) ) ) * specular * 2.0;
    SVec S = Make( lobeR, lobeR, lobeR );

    const double a = 1.0 / nPrime;
    const double h = cosHalfPhi * ( 1.0 + a * ( 0.6 - 0.8 * cosPhi ) );
    const double f = FibreFresnel( cosD * sqrt( Clamp01( 1.0 - h * h ) ) );
    const double mTT = Gauss( r2 * 0.5, sinL + sinV - shift ) * exp( -3.65 * cosPhi - 3.98 ) * ( 1.0 - f ) * ( 1.0 - f ) * backlit;
    const double expTT = 0.5 * sqrt( 1.0 - h * a * h * a ) / cosD;
    S = Add( S, Make( mTT * pow( base.x, expTT ), mTT * pow( base.y, expTT ), mTT * pow( base.z, expTT ) ) );

    const double fTRT = FibreFresnel( cosD * 0.5 );
    const double mTRT = Gauss( r2 * 2.0, sinL + sinV - 4.0 * shift ) * exp( 17.0 * cosPhi - 16.78 ) * ( 1.0 - fTRT ) * ( 1.0 - fTRT ) * fTRT;
    const double expTRT = 0.8 / cosD;
    S = Add( S, Make( mTRT * pow( base.x, expTRT ), mTRT * pow( base.y, expTRT ), mTRT * pow( base.z, expTRT ) ) );

    const SVec facing = Unit( Sub( V, Scale( N, Dot( V, N ) ) ) );
    const double wrapped = Clamp01( ( Dot( facing, L ) + 1.0 ) / 4.0 );
    const double diffuse = wrapped * scatter / 3.14159265358979323846;
    const double luma = Dot( base, Make( 0.2126, 0.7152, 0.0722 ) );
    S = Add( S, Make( sqrt( base.x ) * diffuse * base.x / luma, sqrt( base.y ) * diffuse * base.y / luma, sqrt( base.z ) * diffuse * base.z / luma ) );
    return S;
}

double
Smooth( double a, double b, double x )
{
    const double t = Clamp01( ( x - a ) / ( b - a ) );
    return t * t * ( 3.0 - 2.0 * t );
}

double
KajiyaKayLobe( const SVec& t, const SVec& H, double exponent )
{
    const double d = Dot( t, H );
    return Smooth( -1.0, 0.0, d ) * pow( sqrt( fmax( 1.0 - d * d, 0.0 ) ), exponent );
}

/** The light of the model kajiyaKay on a fibre with the tangent T (root to tip) */
SVec
ReferenceKajiyaKay( const SVec& L, const SVec& V, const SVec& T, const SVec& base, double roughness, double specular, double scatter, double shift )
{
    const double r2 = fmax( roughness * roughness, 1.0e-3 );
    const double exponent = fmax( 2.0 / r2 - 2.0, 1.0 );
    const SVec N = Unit( Sub( V, Scale( T, Dot( V, T ) ) ) );
    const SVec H = Unit( Add( L, V ) );
    const SVec t1 = Unit( Add( T, Scale( N, shift ) ) );
    const SVec t2 = Unit( Sub( T, Scale( N, 2.0 * shift ) ) );
    const double primary = specular * KajiyaKayLobe( t1, H, exponent );
    const double secondary = specular * KajiyaKayLobe( t2, H, 0.5 * exponent );
    const double TdotL = Dot( T, L );
    const double diffuse = scatter * sqrt( fmax( 1.0 - TdotL * TdotL, 0.0 ) ) / 3.14159265358979323846;
    return Make( primary + base.x * ( secondary + diffuse ), primary + base.y * ( secondary + diffuse ), primary + base.z * ( secondary + diffuse ) );
}

// ---- rect (area) lights: the integral of the per direction function of the model over the rect, in double precision ----

SVec Cross( const SVec& a, const SVec& b ) { return Make( a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x ); }
double Length( const SVec& a ) { return sqrt( Dot( a, a ) ); }

/** The parameters of a hair material of a model and its base colour (linear) */
struct SHairParams
{
    bool isKajiyaKay;
    double roughness, specular, scatter, backlit, shift;
    SVec base;
};

/** The per direction function of the model: the light of the direction L on a fibre with the tangent T (root to tip) seen along V */
SVec
ReferenceDirection( const SHairParams& p, const SVec& L, const SVec& V, const SVec& T )
{
    if ( p.isKajiyaKay )
        return ReferenceKajiyaKay( L, V, T, p.base, p.roughness, p.specular, p.scatter, p.shift );
    return ReferenceMarschner( L, V, Scale( T, -1.0 ), p.base, p.roughness, p.specular, p.backlit, p.scatter, p.shift );
}

/** A rect light: the centre and the half width and half height vectors; it radiates against their cross product */
struct SRect
{
    SVec centre, halfWidth, halfHeight;
};

/**
 *  The integral of the function of the model over the solid angle of the rect for a radiance of 1 (the weight cos( theta_e ) dA / r^2 of the
 *  surface of the rect) at the point P, by the midpoint rule with countU x countV samples. Nothing for a point on the side that the rect does
 *  not radiate to. Without a model ('p' NULL) the function is 1: the solid angle of the rect.
 */
SVec
IntegrateRect( const SHairParams* p, const SRect& rect, const SVec& P, const SVec& V, const SVec& T, UInt32 countU, UInt32 countV )
{
    const SVec areaVector = Cross( rect.halfWidth, rect.halfHeight );
    const double areaLength = Length( areaVector );
    const SVec emitterNormal = Scale( areaVector, 1.0 / areaLength );
    SVec sum = Make( 0.0, 0.0, 0.0 );
    if ( Dot( Sub( P, rect.centre ), emitterNormal ) >= 0.0 )
        return sum;
    for ( UInt32 i=0; i<countU; ++i )
    {
        const SVec row = Add( rect.centre, Scale( rect.halfWidth, ( (double) i + 0.5 ) * 2.0 / (double) countU - 1.0 ) );
        for ( UInt32 j=0; j<countV; ++j )
        {
            const SVec toSample = Sub( Add( row, Scale( rect.halfHeight, ( (double) j + 0.5 ) * 2.0 / (double) countV - 1.0 ) ), P );
            const double distanceSquared = Dot( toSample, toSample );
            const SVec L = Scale( toSample, 1.0 / sqrt( distanceSquared ) );
            const double cosine = Dot( L, emitterNormal );
            if ( cosine > 0.0 )
                sum = Add( sum, Scale( GUCEF_NULL != p ? ReferenceDirection( *p, L, V, T ) : Make( 1.0, 1.0, 1.0 ), cosine / distanceSquared ) );
        }
    }
    return Scale( sum, 4.0 * areaLength / ( (double) countU * (double) countV ) );
}

/** The integral of the function of the model over the whole sphere of directions at a fibre: the scale of the whole lobes that the error of the rule of a rect is measured against. Midpoint rule on 360 x 720 cells. */
SVec
IntegrateSphere( const SHairParams& p, const SVec& V, const SVec& T )
{
    const UInt32 countTheta = 360, countPhi = 720;
    const double pi = 3.14159265358979323846;
    SVec sum = Make( 0.0, 0.0, 0.0 );
    for ( UInt32 i=0; i<countTheta; ++i )
    {
        const double theta = pi * ( (double) i + 0.5 ) / (double) countTheta;
        for ( UInt32 j=0; j<countPhi; ++j )
        {
            const double phi = 2.0 * pi * ( (double) j + 0.5 ) / (double) countPhi;
            const SVec L = Make( sin( theta ) * cos( phi ), cos( theta ), sin( theta ) * sin( phi ) );
            sum = Add( sum, Scale( ReferenceDirection( p, L, V, T ), sin( theta ) ) );
        }
    }
    return Scale( sum, ( pi / (double) countTheta ) * ( 2.0 * pi / (double) countPhi ) );
}

/** The width of the narrowest lobe of the model in radians of the angle of the light and the grid of the rule of GucefHairLighting.glsl: samples per edge and whether the cap of 32 was reached */
void
ShaderSampleCounts( const SHairParams& p, const SRect& rect, const SVec& P, UInt32& countU, UInt32& countV, bool& isCapped )
{
    double sigma;
    if ( p.isKajiyaKay )
    {
        const double r2 = fmax( p.roughness * p.roughness, 1.0e-3 );
        sigma = 2.0 / sqrt( fmax( 2.0 / r2 - 2.0, 1.0 ) );
    }
    else
    {
        const double r2 = p.roughness * p.roughness;
        sigma = p.backlit > 0.0 ? 0.5 * r2 : r2;
    }
    const SVec toPoint = Sub( P, rect.centre );
    const double widthSq = Dot( rect.halfWidth, rect.halfWidth ), heightSq = Dot( rect.halfHeight, rect.halfHeight );
    const double u = fmax( -1.0, fmin( 1.0, Dot( toPoint, rect.halfWidth ) / widthSq ) );
    const double v = fmax( -1.0, fmin( 1.0, Dot( toPoint, rect.halfHeight ) / heightSq ) );
    const SVec nearest = Add( Add( rect.centre, Scale( rect.halfWidth, u ) ), Scale( rect.halfHeight, v ) );
    const double spacing = 0.75 * sigma * fmax( Length( Sub( nearest, P ) ), 1.0e-4 );
    const double rawU = ceil( 2.0 * sqrt( widthSq ) / spacing ), rawV = ceil( 2.0 * sqrt( heightSq ) / spacing );
    isCapped = rawU > 32.0 || rawV > 32.0;
    countU = (UInt32) fmax( 2.0, fmin( 32.0, rawU ) );
    countV = (UInt32) fmax( 2.0, fmin( 32.0, rawV ) );
}

/** The value of a channel of the linear light written to the 8 bit target: gamma 2.2, clamped */
double
EncodeChannel( double linear )
{
    return 255.0 * pow( linear < 0.0 ? 0.0 : ( linear > 1.0 ? 1.0 : linear ), 1.0 / 2.2 );
}

/** The point of the plane z = 0 that the centre of the pixel ( px, py ) of a view along the z axis sees */
SVec
PixelOnPlane( const SView& view, UInt32 px, UInt32 py )
{
    const double ndcX = ( (double) px + 0.5 ) / (double) ViewSize * 2.0 - 1.0;
    const double ndcY = 1.0 - ( (double) py + 0.5 ) / (double) ViewSize * 2.0;
    const double scale = tan( 0.5 * (double) view.fovy );
    const SVec direction = Make( ndcX * scale, ndcY * scale, -1.0 );
    const double t = (double) view.position.z;
    return Make( (double) view.position.x + direction.x * t, (double) view.position.y + direction.y * t, 0.0 );
}

/** A rect light case: a model with its parameters and the rect */
struct SCase
{
    const char* name;
    SHairParams hair;
    Ogre::Vector3 position;
    Float32 width, height, power;
};

/** A light on a node of its own */
struct SLightNode
{
    Ogre::Light* light;
    Ogre::SceneNode* node;
};

/** A rect light of 'width' x 'height' metres at 'position' that radiates towards 'target' with the radiance 'power' */
SLightNode
AddRectLight( Ogre::SceneManager& sceneManager, const Ogre::Vector3& position, const Ogre::Vector3& target, Float32 width, Float32 height, Float32 power )
{
    SLightNode result;
    result.light = sceneManager.createLight( Ogre::Light::LT_RECTLIGHT );
    result.light->setDiffuseColour( Ogre::ColourValue::White );
    result.light->setSpecularColour( Ogre::ColourValue::Black );
    result.light->setSourceSize( width, height );
    result.light->setPowerScale( power );
    result.node = sceneManager.getRootSceneNode()->createChildSceneNode( position );
    result.node->attachObject( result.light );
    result.node->setDirection( ( target - position ).normalisedCopy(), Ogre::Node::TS_WORLD );
    return result;
}

/** A point light at 'position' with the intensity 'power' (the attenuation of the light is 1 at every distance) */
SLightNode
AddPointLight( Ogre::SceneManager& sceneManager, const Ogre::Vector3& position, Float32 power )
{
    SLightNode result;
    result.light = sceneManager.createLight( Ogre::Light::LT_POINT );
    result.light->setDiffuseColour( Ogre::ColourValue::White );
    result.light->setSpecularColour( Ogre::ColourValue::Black );
    result.light->setAttenuation( 100000.0f, 1.0f, 0.0f, 0.0f );
    result.light->setPowerScale( power );
    result.node = sceneManager.getRootSceneNode()->createChildSceneNode( position );
    result.node->attachObject( result.light );
    return result;
}

void
RemoveLight( Ogre::SceneManager& sceneManager, SLightNode& light )
{
    sceneManager.destroyLight( light.light );
    light.node->getParentSceneNode()->removeAndDestroyChild( light.node );
    light.light = GUCEF_NULL;
    light.node = GUCEF_NULL;
}

/** The rect of a rect light in the world as the light reports it */
SRect
GetRect( const SLightNode& light )
{
    const Ogre::Vector3 centre = light.light->getDerivedPosition();
    const Ogre::Vector3f halfWidth = light.light->getDerivedSourceHalfWidth();
    const Ogre::Vector3f halfHeight = light.light->getDerivedSourceHalfHeight();
    SRect rect = { Make( centre.x, centre.y, centre.z ), Make( halfWidth.x, halfWidth.y, halfWidth.z ), Make( halfHeight.x, halfHeight.y, halfHeight.z ) };
    return rect;
}

/** One picture of the scene with the lights that are in it now, from 'view' with the ambient light 'ambient' */
void
RenderLit( Ogre::SceneManager& sceneManager, const SView& view, const Ogre::ColourValue& ambient, const char* textureName, GUCEF::vector< UInt8 >& pixels )
{
    sceneManager.setAmbientLight( ambient );
    Ogre::Camera* camera = MakeCamera( sceneManager, view, ( Ogre::String( textureName ) + "Camera" ).c_str() );
    Ogre::SceneNode* cameraNode = camera->getParentSceneNode();
    RenderCamera( *camera, textureName, pixels );
    sceneManager.destroyCamera( camera );
    cameraNode->getParentSceneNode()->removeAndDestroyChild( cameraNode );
}

/** The linear base colour of a pass diffuse colour (the program linearises the colours of the pass) */
SVec
LinearBase( double r, double g, double b )
{
    return Make( pow( r, 2.2 ), pow( g, 2.2 ), pow( b, 2.2 ) );
}

/** The script text of the hair lighting state for the parameters */
Ogre::String
HairLightingScript( const SHairParams& p )
{
    return Ogre::String( "    gucef_hair_ribbon on\n    gucef_hair_lighting model " ) + ( p.isKajiyaKay ? "kajiyaKay" : "marschner" ) +
           " roughness " + Ogre::StringConverter::toString( (Ogre::Real) p.roughness ) + " specular " + Ogre::StringConverter::toString( (Ogre::Real) p.specular ) +
           " scatter " + Ogre::StringConverter::toString( (Ogre::Real) p.scatter ) + " backlit " + Ogre::StringConverter::toString( (Ogre::Real) p.backlit ) +
           " shift " + Ogre::StringConverter::toString( (Ogre::Real) p.shift ) + "\n";
}

const char* const ShadowGroundName = "HairShadowGround";

/** A lit material that receives the texture shadows of the scene, made with the sub render states of the shader generator */
bool
MakeShadowReceiverMaterial( const char* name, Ogre::SceneManager* sceneManager )
{
    using namespace Ogre::RTShader;

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( name, CreatureGroup );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setDiffuse( 0.8f, 0.8f, 0.8f, 1.0f );
    pass->setAmbient( 0.2f, 0.2f, 0.2f );
    pass->setSpecular( Ogre::ColourValue::Black );
    ShaderGenerator& generator = ShaderGenerator::getSingleton();
    generator._setActiveSceneManager( sceneManager );
    TargetRenderStatePtr state( new TargetRenderState() );
    state->setLightCount( 1 );
    state->link( { SRS_TRANSFORM, SRS_VERTEX_COLOUR, SRS_PER_PIXEL_LIGHTING }, pass, pass );
    RenderState shadow;
    shadow.addTemplateSubRenderState( generator.createSubRenderState( SRS_SHADOW_MAPPING ) );
    state->link( shadow, pass, pass );
    state->acquirePrograms( pass );
    pass->getUserObjectBindings().setUserAny( TargetRenderState::UserKey, state );
    material->load();
    return material->getNumSupportedTechniques() > 0;
}

/** Takes the scenes of a test and the materials that the hair of the test made or loaded out of the world again, before the run time shader system ends: a material that is left holds states of the generator */
void
ReleaseHairScenes( void )
{GUCEF_TRACE;

    try
    {
        Ogre::Root& root = Ogre::Root::getSingleton();
        GUCEF::vector< Ogre::SceneManager* > scenes;
        for ( Ogre::SceneManagerInstanceMap::const_iterator i = root.getSceneManagers().begin(); i != root.getSceneManagers().end(); ++i )
            scenes.push_back( i->second );
        for ( size_t i=0; i<scenes.size(); ++i )
            root.destroySceneManager( scenes[ i ] );

        GUCEF::vector< Ogre::String > names;
        GUCEF::vector< Ogre::String > groups;
        Ogre::MaterialManager::ResourceMapIterator materials = Ogre::MaterialManager::getSingleton().getResourceIterator();
        while ( materials.hasMoreElements() )
        {
            const Ogre::ResourcePtr material = materials.getNext();
            if ( 0 == material->getName().compare( 0, 4, "Hair" ) || 0 == material->getName().compare( 0, 9, "GucefHair" ) )
            {
                names.push_back( material->getName() );
                groups.push_back( material->getGroup() );
            }
        }
        for ( size_t i=0; i<names.size(); ++i )
        {
            Ogre::RTShader::ShaderGenerator::getSingleton().removeAllShaderBasedTechniques( names[ i ], groups[ i ] );
            // a material that carries a target render state of its own (the shadow receiver): it goes before the material
            Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( names[ i ], groups[ i ] );
            for ( unsigned short t=0; material && t<material->getNumTechniques(); ++t )
                for ( unsigned short p=0; p<material->getTechnique( t )->getNumPasses(); ++p )
                    material->getTechnique( t )->getPass( p )->getUserObjectBindings().eraseUserAny( Ogre::RTShader::TargetRenderState::UserKey );
            material.reset();
            Ogre::MaterialManager::getSingleton().remove( names[ i ], groups[ i ] );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestHairRenderer: the scenes of the test cannot be released: " << e.getFullDescription() );
    }
}

/** A groom of the groups on the host: the attacher bound to it and the renderer */
struct SGroomOnHost
{
    ANIMATION::CHairStrandsDefinition definition;
    COgreHairAttacher attacher;
    COgreHairRenderer renderer;
};

bool
MakeGroom( SGroomOnHost& groom, Ogre::Entity& host, const TContent& content, CORE::CString& problem )
{
    groom.definition.SetContent( content );
    return groom.definition.IsValid( problem ) && groom.attacher.Bind( host, groom.definition, problem ) && groom.renderer.Create( host, groom.attacher, problem );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHairRendererTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "HairRenderer: the ribbon geometry of known strands has the vertices, indices and box worked out by hand" )
    try
    {
        // strand 0: 3 points up the y axis, strand 1: one point, strand 2: two points on the same place
        COgreHairAttacher::SGroupStrands strands;
        const Float32 points[ 18 ] = { 0, 0, 0,  0, 1, 0,  0, 2, 0,   5, 5, 5,   1, 0, 0,  1, 0, 0 };
        strands.points.assign( points, points + 18 );
        const Float32 widths[ 6 ] = { 0.2f, 0.1f, 0.05f, 0.4f, 0.3f, 0.3f };
        strands.widths.assign( widths, widths + 6 );
        const Float32 colours[ 18 ] = { 1, 0, 0,  0, 1, 0,  0, 0, 1,   0.5f, 0.5f, 0.5f,   0.1f, 0.2f, 0.3f,  0.1f, 0.2f, 0.3f };
        strands.colours.assign( colours, colours + 18 );
        strands.strandFirstPoint.push_back( 0 ); strands.strandFirstPoint.push_back( 3 ); strands.strandFirstPoint.push_back( 4 );
        strands.strandPointCount.push_back( 3 ); strands.strandPointCount.push_back( 1 ); strands.strandPointCount.push_back( 2 );
        const Float32 roots[ 6 ] = { 0.25f, 0.75f,  0.5f, 0.5f,  0.9f, 0.1f };
        strands.rootUVs.assign( roots, roots + 6 );

        ASSERT_TRUE( 12 == COgreHairRibbonGeometry::GetVertexCount( strands ) );
        ASSERT_TRUE( 18 == COgreHairRibbonGeometry::GetIndexCount( strands ) );
        COgreHairRibbonGeometry::TFloat32Vector vertices;
        Float32 minimum[ 3 ] = { 1.0e30f, 1.0e30f, 1.0e30f }, maximum[ 3 ] = { -1.0e30f, -1.0e30f, -1.0e30f };
        COgreHairRibbonGeometry::BuildVertices( strands, vertices, minimum, maximum );
        ASSERT_TRUE( 12 * COgreHairRibbonGeometry::VertexFloats == vertices.size() );
        const UInt32 F = COgreHairRibbonGeometry::VertexFloats;

        // point 0 of strand 0, side -1: position, the direction to the next point, across 0, along 0, the root UV, side and half width, the colour
        const Float32* v0 = &vertices[ 0 * F ];
        ASSERT_TRUE( Near( v0[ 0 ], 0 ) && Near( v0[ 1 ], 0 ) && Near( v0[ 2 ], 0 ) );
        ASSERT_TRUE( Near( v0[ 3 ], 0 ) && Near( v0[ 4 ], 1 ) && Near( v0[ 5 ], 0 ) );
        ASSERT_TRUE( Near( v0[ 6 ], 0 ) && Near( v0[ 7 ], 0 ) && Near( v0[ 8 ], 0.25f ) && Near( v0[ 9 ], 0.75f ) );
        ASSERT_TRUE( Near( v0[ 10 ], -1 ) && Near( v0[ 11 ], 0.1f ) && Near( v0[ 12 ], 0 ) && Near( v0[ 13 ], 0 ) );
        ASSERT_TRUE( Near( v0[ 14 ], 1 ) && Near( v0[ 15 ], 0 ) && Near( v0[ 16 ], 0 ) && Near( v0[ 17 ], 1 ) );
        // point 1, side +1: along one half, half width 0.05, the tangent from the point before to the point after
        const Float32* v3 = &vertices[ 3 * F ];
        ASSERT_TRUE( Near( v3[ 1 ], 1 ) && Near( v3[ 4 ], 1 ) );
        ASSERT_TRUE( Near( v3[ 6 ], 1 ) && Near( v3[ 7 ], 0.5f ) && Near( v3[ 10 ], 1 ) && Near( v3[ 11 ], 0.05f ) );
        ASSERT_TRUE( Near( v3[ 14 ], 0 ) && Near( v3[ 15 ], 1 ) && Near( v3[ 16 ], 0 ) );
        // the tip: along 1, the tangent from the point before
        const Float32* v5 = &vertices[ 5 * F ];
        ASSERT_TRUE( Near( v5[ 1 ], 2 ) && Near( v5[ 7 ], 1.0f ) && Near( v5[ 4 ], 1 ) && Near( v5[ 11 ], 0.025f ) );
        // the strand of one point: the direction from the root to the tip of a strand that has no length is (0, 1, 0); one vertex per side
        const Float32* v6 = &vertices[ 6 * F ];
        const Float32* v7 = &vertices[ 7 * F ];
        ASSERT_TRUE( Near( v6[ 0 ], 5 ) && Near( v6[ 3 ], 0 ) && Near( v6[ 4 ], 1 ) && Near( v6[ 7 ], 0 ) && Near( v6[ 10 ], -1 ) && Near( v6[ 11 ], 0.2f ) );
        ASSERT_TRUE( Near( v7[ 10 ], 1 ) && Near( v7[ 8 ], 0.5f ) );
        // the strand of two coincident points: the same fallback
        const Float32* v8 = &vertices[ 8 * F ];
        const Float32* v11 = &vertices[ 11 * F ];
        ASSERT_TRUE( Near( v8[ 4 ], 1 ) && Near( v8[ 3 ], 0 ) && Near( v11[ 4 ], 1 ) && Near( v11[ 7 ], 1 ) && Near( v11[ 8 ], 0.9f ) && Near( v11[ 9 ], 0.1f ) );
        // the box of the points enlarged by the largest half width, 0.2
        ASSERT_TRUE( Near( minimum[ 0 ], -0.2f ) && Near( minimum[ 1 ], -0.2f ) && Near( minimum[ 2 ], -0.2f ) );
        ASSERT_TRUE( Near( maximum[ 0 ], 5.2f ) && Near( maximum[ 1 ], 5.2f ) && Near( maximum[ 2 ], 5.2f ) );

        // two triangles per segment: strand 0 has the vertices 0 .. 5, strand 2 the vertices 8 .. 11
        COgreHairRibbonGeometry::TUInt32Vector indices;
        COgreHairRibbonGeometry::BuildIndices( strands, indices );
        const UInt32 expected[ 18 ] = { 0, 1, 2,  1, 3, 2,  2, 3, 4,  3, 5, 4,   8, 9, 10,  9, 11, 10 };
        ASSERT_TRUE( 18 == indices.size() );
        for ( UInt32 i=0; i<18; ++i )
            ASSERT_TRUE( expected[ i ] == indices[ i ] );

        // no strands: no vertices, no indices
        COgreHairAttacher::SGroupStrands none;
        ASSERT_TRUE( 0 == COgreHairRibbonGeometry::GetVertexCount( none ) && 0 == COgreHairRibbonGeometry::GetIndexCount( none ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: a group gets a hair material with the ribbon and the lighting states and a shadow caster, a material script keeps its own parameters, a missing material falls back to the default" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostA", GUCEF_NULL, false );
        ParseMaterial( "HairTestScripted", "0 0 0", "0.4 0.25 0.12", "    gucef_hair_ribbon on\n    gucef_hair_lighting model kajiyaKay roughness 0.2 specular 0.7 shift 0.1\n" );
        ParseMaterial( "HairTestPlain", "0 0 0", "0.4 0.25 0.12", "" );

        TContent content;
        content.name = "states";
        content.groups.push_back( MakeVerticalGroup( "scripted", "HairTestScripted", 0.0f, 0.0f, 1.0f, 0.1f ) );
        content.groups.push_back( MakeVerticalGroup( "plain", "HairTestPlain", 0.5f, 0.0f, 1.0f, 0.1f ) );
        content.groups.push_back( MakeVerticalGroup( "unnamed", "", 1.0f, 0.0f, 1.0f, 0.1f ) );
        content.groups.push_back( MakeVerticalGroup( "missing", "HairTestNoSuchMaterial", -0.5f, 0.0f, 1.0f, 0.1f ) );
        SGroomOnHost groom;
        CORE::CString problem;
        ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
        ASSERT_TRUE( 4 == groom.renderer.GetGroupCount() );

        Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
        for ( UInt32 g=0; g<4; ++g )
        {
            Ogre::MaterialPtr material = groom.renderer.GetGroupMaterial( g );
            ASSERT_TRUE( material.get() != GUCEF_NULL );
            const Ogre::RTShader::RenderState* state = generator.getRenderState( Ogre::MSN_SHADERGEN, *material, 0 );
            ASSERT_TRUE( state != GUCEF_NULL );
            ASSERT_TRUE( state->getSubRenderState( TRibbon::GetTypeName() ) != GUCEF_NULL );
            ASSERT_TRUE( state->getSubRenderState( TLighting::GetTypeName() ) != GUCEF_NULL );
            // the caster material exists, is not the material itself and has the ribbon
            Ogre::MaterialPtr caster = Ogre::MaterialManager::getSingleton().getByName( material->getName() + TRibbon::GetShadowCasterSuffix(), material->getGroup() );
            ASSERT_TRUE( caster.get() != GUCEF_NULL );
            const Ogre::RTShader::RenderState* casterState = generator.getRenderState( Ogre::MSN_SHADERGEN, *caster, 0 );
            ASSERT_TRUE( casterState != GUCEF_NULL && casterState->getSubRenderState( TRibbon::GetTypeName() ) != GUCEF_NULL );
        }
        // the script of the first group: its parameters are kept
        const TLighting* scripted = static_cast< const TLighting* >( generator.getRenderState( Ogre::MSN_SHADERGEN, *groom.renderer.GetGroupMaterial( 0 ), 0 )->getSubRenderState( TLighting::GetTypeName() ) );
        ASSERT_TRUE( TLighting::HAIR_MODEL_KAJIYA_KAY == scripted->GetModel() && Near( scripted->GetRoughness(), 0.2f ) && Near( scripted->GetSpecular(), 0.7f ) && Near( scripted->GetShift(), 0.1f ) );
        // the material without a script of the second group: the states with their defaults
        const TLighting* plain = static_cast< const TLighting* >( generator.getRenderState( Ogre::MSN_SHADERGEN, *groom.renderer.GetGroupMaterial( 1 ), 0 )->getSubRenderState( TLighting::GetTypeName() ) );
        ASSERT_TRUE( "HairTestPlain" == groom.renderer.GetGroupMaterial( 1 )->getName() );
        ASSERT_TRUE( TLighting::HAIR_MODEL_MARSCHNER == plain->GetModel() && Near( plain->GetRoughness(), 0.3f ) && Near( plain->GetSpecular(), 0.5f ) );
        // no material, and a name that no material has: the default hair material of the group
        ASSERT_TRUE( "GucefHair/states/unnamed" == groom.renderer.GetGroupMaterial( 2 )->getName() );
        ASSERT_TRUE( "GucefHair/states/missing" == groom.renderer.GetGroupMaterial( 3 )->getName() );

        // the settings are checked: a value outside its range or a name that is no model is refused
        TLighting check;
        ASSERT_FALSE( check.setParameter( "roughness", "0" ) );
        ASSERT_FALSE( check.setParameter( "roughness", "1.5" ) );
        ASSERT_FALSE( check.setParameter( "model", "lambert" ) );
        ASSERT_FALSE( check.setParameter( "shift", "0.9" ) );
        ASSERT_FALSE( check.setParameter( "specular", "-1" ) );
        ASSERT_FALSE( check.setParameter( "gloss", "1" ) );
        ASSERT_TRUE( check.setParameter( "model", "kajiyaKay" ) && check.setParameter( "backlit", "2" ) && Near( check.GetBacklit(), 2.0f ) );
        groom.renderer.Destroy();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: the buffers are written when the revision of the attacher changes and not otherwise, the vertices follow the strand data" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostB", GUCEF_NULL, false );
        TContent content;
        content.name = "revision";
        content.nodeName = "Head";
        content.groups.push_back( MakeComb( "comb" ) );
        content.groups.push_back( MakeVerticalGroup( "single", "", 3.0f, 0.0f, 1.0f, 0.1f ) );
        SGroomOnHost groom;
        CORE::CString problem;
        // a groom on the node of a bone needs the skeleton of the entity: the host has none, the strands stay where they were authored
        ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
        ASSERT_TRUE( 2 == groom.renderer.GetGroupCount() );
        COgreHairGroupRenderable* comb = groom.renderer.GetGroupRenderable( 0 );
        ASSERT_TRUE( comb != GUCEF_NULL && 1 == comb->GetWriteCount() && 1 == groom.renderer.GetGroupRenderable( 1 )->GetWriteCount() );
        // 8 strands of 8 points: 128 vertices and 8 * 7 * 6 indices; the second group 2 points: 4 vertices and 6 indices
        ASSERT_TRUE( 128 == comb->GetVertexCount() && 336 == comb->GetIndexCount() );
        ASSERT_TRUE( 4 == groom.renderer.GetGroupRenderable( 1 )->GetVertexCount() && 6 == groom.renderer.GetGroupRenderable( 1 )->GetIndexCount() );
        const UInt32 writes = groom.renderer.GetWriteCount();
        ASSERT_TRUE( 2 == writes );

        // nothing changed: no write
        ASSERT_TRUE( groom.renderer.Update() );
        ASSERT_TRUE( groom.renderer.Update() );
        ASSERT_TRUE( writes == groom.renderer.GetWriteCount() );
        // the attacher moved the strands: the revision changed, both groups are written once, the vertex count is the same so the buffers are not made again
        const UInt32 rebuilds = comb->GetRebuildCount();
        ASSERT_TRUE( groom.attacher.Update() );
        ASSERT_TRUE( groom.renderer.Update() );
        ASSERT_TRUE( writes + 2 == groom.renderer.GetWriteCount() );
        ASSERT_TRUE( rebuilds == comb->GetRebuildCount() );
        ASSERT_TRUE( groom.renderer.Update() );
        ASSERT_TRUE( writes + 2 == groom.renderer.GetWriteCount() );

        // the vertices are the strand data of the attacher: strand 3 of the comb, point 5 (x = -0.1, y = 5/7), both sides
        const COgreHairAttacher::SGroupStrands& data = groom.attacher.GetGroup( 0 );
        const UInt32 point = data.strandFirstPoint[ 3 ] + 5;
        const COgreHairRibbonGeometry::TFloat32Vector& vertices = comb->GetVertices();
        for ( UInt32 side=0; side<2; ++side )
        {
            const Float32* v = &vertices[ ( point * 2 + side ) * COgreHairRibbonGeometry::VertexFloats ];
            ASSERT_TRUE( Near( v[ 0 ], -0.1f ) && Near( v[ 1 ], 5.0f / 7.0f ) && Near( v[ 2 ], 0.0f ) );
            ASSERT_TRUE( Near( v[ 0 ], data.points[ point * 3 ] ) && Near( v[ 1 ], data.points[ point * 3 + 1 ] ) );
            ASSERT_TRUE( Near( v[ 11 ], 0.025f ) );
        }
        groom.renderer.Destroy();
        ASSERT_FALSE( groom.renderer.IsCreated() );
        ASSERT_FALSE( groom.renderer.Update() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: the level of detail follows the camera that renders, a level without strands is left again, the strand count and vertex count of every level are those of the definition" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostC", GUCEF_NULL, false );
        TContent content;
        content.name = "levels";
        content.groups.push_back( MakeComb( "comb" ) );
        content.lods.push_back( MakeLod( 1.0f, 1.0f, 1.0f, true, 0 ) );
        content.lods.push_back( MakeLod( 0.25f, 0.5f, 0.5f, true, 1 ) );
        content.lods.push_back( MakeLod( 0.05f, 0.25f, 0.25f, true, 2 ) );
        content.lods.push_back( MakeLod( 0.01f, 1.0f, 1.0f, false, 3 ) );
        SGroomOnHost groom;
        CORE::CString problem;
        ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
        COgreHairGroupRenderable* comb = groom.renderer.GetGroupRenderable( 0 );
        ASSERT_TRUE( 128 == comb->GetVertexCount() );

        // the distance at which the bounding sphere of the host covers a fraction of the height of the picture
        const Float32 fovy = 0.8f;
        const Ogre::Sphere sphere = host->getWorldBoundingSphere();
        const Float32 sizes[ 5 ] = { 0.6f, 0.12f, 0.03f, 0.005f, 0.6f };
        // the vertices of the level: strands kept (8, 4, 2, 0, 8) x points kept (8, 4, 2, ..) x 2
        const UInt32 expectedVertices[ 5 ] = { 128, 32, 8, 0, 128 };
        const UInt32 expectedLevels[ 5 ] = { 0, 1, 2, 3, 0 };
        for ( UInt32 step=0; step<5; ++step )
        {
            const Float32 distance = sphere.getRadius() / ( sizes[ step ] * tanf( fovy * 0.5f ) );
            SView view = { Ogre::Vector3( 0.0f, 0.5f, distance ), Ogre::Vector3( 0.0f, 0.5f, 0.0f ), fovy };
            GUCEF::vector< UInt8 > pixels;
            RenderScene( *sceneManager, view, Ogre::Vector3( 0.0f, -0.3f, -1.0f ), Ogre::ColourValue( 0.5f, 0.5f, 0.5f ), "HairLodPicture", pixels );
            ASSERT_TRUE( expectedLevels[ step ] == groom.attacher.GetSelectedLod() );
            ASSERT_TRUE( expectedVertices[ step ] == comb->GetVertexCount() );
            if ( 0 == step )
                ASSERT_TRUE( CountLit( pixels, 20 ) > 50 );
            if ( 3 == step )
                ASSERT_TRUE( 0 == CountLit( pixels, 0 ) );
        }
        // the levels without the camera: the level chosen by the application stays
        groom.renderer.SetAutoLod( false );
        ASSERT_TRUE( groom.attacher.SelectLod( 1 ) && groom.renderer.Update() );
        // 4 strands of 4 points: 12 segments of 6 indices
        ASSERT_TRUE( 32 == comb->GetVertexCount() && 72 == comb->GetIndexCount() );
        const Float32 distance = sphere.getRadius() / ( 0.6f * tanf( fovy * 0.5f ) );
        SView nearView = { Ogre::Vector3( 0.0f, 0.5f, distance ), Ogre::Vector3( 0.0f, 0.5f, 0.0f ), fovy };
        GUCEF::vector< UInt8 > pixels;
        RenderScene( *sceneManager, nearView, Ogre::Vector3( 0.0f, -0.3f, -1.0f ), Ogre::ColourValue( 0.5f, 0.5f, 0.5f ), "HairLodPictureManual", pixels );
        ASSERT_TRUE( 1 == groom.attacher.GetSelectedLod() && 32 == comb->GetVertexCount() );
        groom.renderer.Destroy();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: the ribbon faces the camera, from the front and from the side it covers the pixels of the projected rectangle" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostD", GUCEF_NULL, false );
        TContent content;
        content.name = "facing";
        content.groups.push_back( MakeVerticalGroup( "ribbon", "", 0.0f, 0.0f, 2.0f, 0.4f ) );
        SGroomOnHost groom;
        CORE::CString problem;
        ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
        groom.renderer.SetAutoLod( false );

        // the rectangle is x -0.2 .. 0.2 at z = 0 seen from the front, and z -0.2 .. 0.2 at x = 0 seen from the side: both are the same rectangle of the picture
        const Float32 front[ 4 ][ 3 ] = { { -0.2f, 0.0f, 0.0f }, { 0.2f, 0.0f, 0.0f }, { 0.2f, 2.0f, 0.0f }, { -0.2f, 2.0f, 0.0f } };
        const Float32 side[ 4 ][ 3 ] = { { 0.0f, 0.0f, -0.2f }, { 0.0f, 0.0f, 0.2f }, { 0.0f, 2.0f, 0.2f }, { 0.0f, 2.0f, -0.2f } };
        const SView views[ 3 ] = { { Ogre::Vector3( 0.0f, 1.0f, 6.0f ), Ogre::Vector3( 0.0f, 1.0f, 0.0f ), 0.8f },
                                   { Ogre::Vector3( 6.0f, 1.0f, 0.0f ), Ogre::Vector3( 0.0f, 1.0f, 0.0f ), 0.8f },
                                   { Ogre::Vector3( 4.2f, 1.0f, 4.2f ), Ogre::Vector3( 0.0f, 1.0f, 0.0f ), 0.8f } };
        for ( UInt32 v=0; v<3; ++v )
        {
            GUCEF::vector< UInt8 > pixels;
            RenderScene( *sceneManager, views[ v ], Ogre::Vector3( -0.3f, -0.2f, -1.0f ), Ogre::ColourValue( 0.5f, 0.5f, 0.5f ), "HairFacingPicture", pixels );
            // the rectangle that faces the camera: the corners of the ribbon at the side that the view vector of the camera picks
            const Ogre::Vector3 toCamera = ( views[ v ].position - Ogre::Vector3( 0.0f, 1.0f, 0.0f ) ).normalisedCopy();
            const Ogre::Vector3 across = Ogre::Vector3::UNIT_Y.crossProduct( toCamera ).normalisedCopy() * 0.2f;
            const Float32 a[ 3 ] = { -across.x, 0.0f, -across.z }, b[ 3 ] = { across.x, 0.0f, across.z };
            const Float32 c[ 3 ] = { across.x, 2.0f, across.z }, d[ 3 ] = { -across.x, 2.0f, -across.z };
            const UInt32 expected = CoverageOfRectangle( views[ v ], a, b, c, d );
            const UInt32 covered = CountLit( pixels, 20 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer facing view " << v << ": " << covered << " pixels covered, " << expected << " expected" );
            ASSERT_TRUE( expected > 200 );
            ASSERT_TRUE( covered + expected / 8 + 16 >= expected && covered <= expected + expected / 8 + 16 );
        }
        // the front and the side are the same rectangle
        const UInt32 corners = CoverageOfRectangle( views[ 0 ], front[ 0 ], front[ 1 ], front[ 2 ], front[ 3 ] );
        ASSERT_TRUE( corners == CoverageOfRectangle( views[ 1 ], side[ 0 ], side[ 1 ], side[ 2 ], side[ 3 ] ) );
        groom.renderer.Destroy();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: the parameters of the lighting reach the shader: the lit pixel equals the published model of Marschner and of Kajiya and Kay, and differs between two parameter sets by the computed amount" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostE", GUCEF_NULL, false );
        const char* const names[ 4 ] = { "HairShadeMarschnerRough", "HairShadeMarschnerSmooth", "HairShadeKajiyaRough", "HairShadeKajiyaSmooth" };
        ParseMaterial( names[ 0 ], "0 0 0", "0.4 0.25 0.12", "    gucef_hair_ribbon on\n    gucef_hair_lighting model marschner roughness 0.6 specular 4\n" );
        ParseMaterial( names[ 1 ], "0 0 0", "0.4 0.25 0.12", "    gucef_hair_ribbon on\n    gucef_hair_lighting model marschner roughness 0.2 specular 4\n" );
        ParseMaterial( names[ 2 ], "0 0 0", "0.4 0.25 0.12", "    gucef_hair_ribbon on\n    gucef_hair_lighting model kajiyaKay roughness 0.5 specular 0.4 scatter 0.5\n" );
        ParseMaterial( names[ 3 ], "0 0 0", "0.4 0.25 0.12", "    gucef_hair_ribbon on\n    gucef_hair_lighting model kajiyaKay roughness 0.2 specular 0.4 scatter 0.5\n" );

        // one wide ribbon up the y axis, seen from the front: the centre pixel looks at the point (0, 1, 0) along the z axis, the tangent is +y
        // the shader works in linear colour: the colours of the pass (the diffuse 0.4 0.25 0.12) are gamma 2.2 encoded values that the program linearises, and the lit colour is encoded again on the way to the target
        const SVec V = Make( 0, 0, 1 ), T = Make( 0, 1, 0 ), base = Make( pow( 0.4, 2.2 ), pow( 0.25, 2.2 ), pow( 0.12, 2.2 ) );
        const SView view = { Ogre::Vector3( 0.0f, 1.0f, 6.0f ), Ogre::Vector3( 0.0f, 1.0f, 0.0f ), 0.8f };
        const SVec marschnerLight = Unit( Make( 0.3, 0.1, 0.9 ) );
        const SVec kajiyaLight = Unit( Make( 0.3, 0.5, 0.8 ) );
        double reference[ 4 ][ 3 ];
        for ( UInt32 m=0; m<4; ++m )
        {
            const SVec s = m < 2 ? ReferenceMarschner( marschnerLight, V, Scale( T, -1.0 ), base, 0 == m ? 0.6 : 0.2, 4.0, 0.0, 1.0, 0.035 )
                                 : ReferenceKajiyaKay( kajiyaLight, V, T, base, 2 == m ? 0.5 : 0.2, 0.4, 0.5, 0.035 );
            reference[ m ][ 0 ] = 255.0 * pow( s.x < 0.0 ? 0.0 : ( s.x > 1.0 ? 1.0 : s.x ), 1.0 / 2.2 );
            reference[ m ][ 1 ] = 255.0 * pow( s.y < 0.0 ? 0.0 : ( s.y > 1.0 ? 1.0 : s.y ), 1.0 / 2.2 );
            reference[ m ][ 2 ] = 255.0 * pow( s.z < 0.0 ? 0.0 : ( s.z > 1.0 ? 1.0 : s.z ), 1.0 / 2.2 );
        }
        UInt32 centre[ 4 ][ 3 ];
        for ( UInt32 m=0; m<4; ++m )
        {
            TContent content;
            content.name = "shade";
            content.groups.push_back( MakeVerticalGroup( "ribbon", names[ m ], 0.0f, -1.0f, 3.0f, 2.0f ) );
            SGroomOnHost groom;
            CORE::CString problem;
            ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
            groom.renderer.SetAutoLod( false );
            GUCEF::vector< UInt8 > pixels;
            const SVec light = m < 2 ? marschnerLight : kajiyaLight;
            RenderScene( *sceneManager, view, Ogre::Vector3( (Float32) -light.x, (Float32) -light.y, (Float32) -light.z ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f ), "HairShadePicture", pixels );
            for ( UInt32 c=0; c<3; ++c )
                centre[ m ][ c ] = Channel( pixels, ViewSize / 2, ViewSize / 2, c );
            groom.renderer.Destroy();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer shading " << names[ m ] << ": pixel " << centre[ m ][ 0 ] << " " << centre[ m ][ 1 ] << " " << centre[ m ][ 2 ]
                << ", model " << reference[ m ][ 0 ] << " " << reference[ m ][ 1 ] << " " << reference[ m ][ 2 ] );
            for ( UInt32 c=0; c<3; ++c )
            {
                const double want = reference[ m ][ c ] > 255.0 ? 255.0 : reference[ m ][ c ];
                ASSERT_TRUE( fabs( (double) centre[ m ][ c ] - want ) <= 4.0 + 0.04 * want );
            }
        }
        // the smoother hair has the stronger highlight, by the amount of the model
        for ( UInt32 pair=0; pair<2; ++pair )
        {
            const Int32 renderedGap = (Int32) centre[ 2 * pair + 1 ][ 0 ] - (Int32) centre[ 2 * pair ][ 0 ];
            const double modelGap = reference[ 2 * pair + 1 ][ 0 ] - reference[ 2 * pair ][ 0 ];
            if ( 0 == pair )
                ASSERT_TRUE( renderedGap > 40 && fabs( renderedGap - modelGap ) <= 8.0 );
        }
        // the Kajiya and Kay pair: the rougher highlight is the wider one, so with this light the rough hair is the brighter
        ASSERT_TRUE( centre[ 2 ][ 0 ] > centre[ 3 ][ 0 ] + 40 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: the baked texture replaces the colour of the head material from the level BakedTextureMinLod on and the material comes back for a lower level, whatever lighting the head has" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        // the baked groom texture: opaque red
        Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( "HairBakedRed", CreatureGroup, Ogre::TEX_TYPE_2D, 4, 4, 0, Ogre::PF_BYTE_RGBA );
        {
            Ogre::HardwarePixelBufferSharedPtr buffer = texture->getBuffer();
            buffer->lock( Ogre::HardwareBuffer::HBL_DISCARD );
            const Ogre::PixelBox& box = buffer->getCurrentLock();
            UInt8* texels = static_cast< UInt8* >( box.data );
            for ( UInt32 t=0; t<16; ++t )
            {
                texels[ t * 4 ] = 255; texels[ t * 4 + 1 ] = 0; texels[ t * 4 + 2 ] = 0; texels[ t * 4 + 3 ] = 255;
            }
            buffer->unlock();
        }
        // the heads: the material that the shader generator lights as the fixed function pipeline does, the lighting of the PBR state and
        // the PBR state unlit: the texture comes after whatever lights the pass
        const char* const heads[ 3 ] = { "HairHeadBlue", "HairHeadPbr", "HairHeadUnlit" };
        const char* const states[ 3 ] = { "", "    gucef_lighting defaultLit\n", "    gucef_lighting unlit\n" };
        for ( UInt32 h=0; h<3; ++h )
        {
            ParseMaterial( heads[ h ], "0 0 0", "0 0 1", states[ h ] );
            Ogre::Entity* host = MakeHost( *sceneManager, ( Ogre::String( "hairHostF" ) + heads[ h ] ).c_str(), heads[ h ], true );
            TContent content;
            content.name = "baked";
            content.bindSubMesh = 0;
            content.bakedTexture = "HairBakedRed";
            content.bakedTextureMinLod = 1;
            content.groups.push_back( MakeVerticalGroup( "strand", "", 3.0f, 0.0f, 1.0f, 0.05f ) );
            content.lods.push_back( MakeLod( 1.0f, 1.0f, 1.0f, true, 0 ) );
            content.lods.push_back( MakeLod( 0.25f, 1.0f, 1.0f, true, 1 ) );
            SGroomOnHost groom;
            CORE::CString problem;
            ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
            groom.renderer.SetAutoLod( false );
            ASSERT_FALSE( groom.renderer.IsBakedTextureShown() );

            const SView view = { Ogre::Vector3( 0.0f, 0.0f, 4.0f ), Ogre::Vector3( 0.0f, 0.0f, 0.0f ), 0.8f };
            const Ogre::Vector3 rays( 0.0f, 0.0f, -1.0f );
            GUCEF::vector< UInt8 > level0, level1, back;
            RenderScene( *sceneManager, view, rays, Ogre::ColourValue( 1.0f, 1.0f, 1.0f ), "HairBakedPicture0", level0 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer baked " << heads[ h ] << ": level 0 pixel " << Channel( level0, ViewSize / 2, ViewSize / 2, 0 ) << " " << Channel( level0, ViewSize / 2, ViewSize / 2, 1 ) << " " << Channel( level0, ViewSize / 2, ViewSize / 2, 2 ) );
            // the head of the PBR states is white (they take their colour from the graph, not from the diffuse of the pass): in every case there is blue light
            ASSERT_TRUE( Channel( level0, ViewSize / 2, ViewSize / 2, 2 ) > 200 );

            ASSERT_TRUE( groom.attacher.SelectLod( 1 ) && groom.renderer.Update() );
            ASSERT_TRUE( groom.renderer.IsBakedTextureShown() );
            RenderScene( *sceneManager, view, rays, Ogre::ColourValue( 1.0f, 1.0f, 1.0f ), "HairBakedPicture1", level1 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer baked " << heads[ h ] << ": level 1 pixel " << Channel( level1, ViewSize / 2, ViewSize / 2, 0 ) << " " << Channel( level1, ViewSize / 2, ViewSize / 2, 1 ) << " " << Channel( level1, ViewSize / 2, ViewSize / 2, 2 ) );
            ASSERT_TRUE( Channel( level1, ViewSize / 2, ViewSize / 2, 0 ) > 240 && Channel( level1, ViewSize / 2, ViewSize / 2, 1 ) < 12 && Channel( level1, ViewSize / 2, ViewSize / 2, 2 ) < 12 );

            ASSERT_TRUE( groom.attacher.SelectLod( 0 ) && groom.renderer.Update() );
            ASSERT_FALSE( groom.renderer.IsBakedTextureShown() );
            RenderScene( *sceneManager, view, rays, Ogre::ColourValue( 1.0f, 1.0f, 1.0f ), "HairBakedPicture2", back );
            ASSERT_TRUE( 0 == CountDifferent( level0, back, 2 ) );
            // the material of the host is the original one again
            ASSERT_TRUE( heads[ h ] == host->getSubEntity( 0 )->getMaterial()->getName() );

            // a texture that does not exist: refused, the material stays
            TContent missing = content;
            missing.name = "bakedMissing";
            missing.bakedTexture = "HairBakedNoSuchTexture";
            groom.renderer.Destroy();
            SGroomOnHost other;
            ASSERT_TRUE( MakeGroom( other, *host, missing, problem ) );
            other.renderer.SetAutoLod( false );
            ASSERT_TRUE( other.attacher.SelectLod( 1 ) && other.renderer.Update() );
            ASSERT_FALSE( other.renderer.IsBakedTextureShown() );
            ASSERT_TRUE( heads[ h ] == host->getSubEntity( 0 )->getMaterial()->getName() );
            other.renderer.Destroy();
            host->setVisible( false );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer baked: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: the ribbons cast a texture shadow on the ground that covers the projected strip of the light, a renderable that does not cast leaves it" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        sceneManager->setAmbientLight( Ogre::ColourValue( 0.2f, 0.2f, 0.2f, 1 ) );
        sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED );
        sceneManager->setShadowTextureSettings( 1024, 1, Ogre::PF_DEPTH16 );
        sceneManager->setShadowFarDistance( 60.0f );
        sceneManager->setShadowDirectionalLightExtrusionDistance( 40.0f );
        const SView view = { Ogre::Vector3( 3.6f, 8.0f, 5.0f ), Ogre::Vector3( 3.6f, -3.0f, 0.0f ), 0.35f };
        Ogre::Camera* camera = MakeCamera( *sceneManager, view, "hairShadowCamera" );
        Ogre::Light* light = sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
        light->setDiffuseColour( Ogre::ColourValue( 0.9f, 0.9f, 0.9f ) );
        light->setSpecularColour( Ogre::ColourValue::Black );
        light->setShadowNearClipDistance( 1.0f );
        light->setShadowFarClipDistance( 100.0f );
        Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        lightNode->attachObject( light );
        lightNode->setDirection( Ogre::Vector3( 0.9f, -1.0f, 0.0f ).normalisedCopy(), Ogre::Node::TS_WORLD );
        ASSERT_TRUE( MakeShadowReceiverMaterial( ShadowGroundName, sceneManager ) );
        Ogre::MeshManager::getSingleton().createPlane( "HairShadowGroundMesh", CreatureGroup, Ogre::Plane( Ogre::Vector3::UNIT_Y, 0 ), 30.0f, 30.0f, 1, 1, true, 1, 1.0f, 1.0f, Ogre::Vector3::UNIT_Z );
        Ogre::Entity* ground = sceneManager->createEntity( "hairGround", "HairShadowGroundMesh", CreatureGroup );
        ground->setMaterialName( ShadowGroundName, CreatureGroup );
        ground->setCastShadows( false );
        sceneManager->getRootSceneNode()->createChildSceneNode( Ogre::Vector3( 0, -3, 0 ) )->attachObject( ground );

        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostG", GUCEF_NULL, false );
        TContent content;
        content.name = "shadow";
        content.groups.push_back( MakeVerticalGroup( "ribbon", "", 0.0f, 0.0f, 2.0f, 0.4f ) );
        SGroomOnHost groom;
        CORE::CString problem;
        ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
        groom.renderer.SetAutoLod( false );

        GUCEF::vector< UInt8 > casting, notCasting;
        groom.renderer.GetGroupRenderable( 0 )->setCastShadows( false );
        RenderCamera( *camera, "HairShadowPictureOff", notCasting );
        groom.renderer.GetGroupRenderable( 0 )->setCastShadows( true );
        RenderCamera( *camera, "HairShadowPictureOn", casting );

        // the strip: the ribbon faces the light, the rectangle x = 0, y 0 .. 2, z -0.2 .. 0.2 goes along (0.9, -1, 0) to the ground at y = -3:
        // x = 0.9 ( y + 3 ), so the strip x 2.7 .. 4.5, z -0.2 .. 0.2. The filtering of the shadow map softens the edge by a fraction of a world
        // unit: the pixels that differ cover the strip shrunk by 0.1 on every side and lie inside the strip grown by 0.25
        const Float32 inner[ 4 ][ 3 ] = { { 2.8f, -3.0f, -0.1f }, { 2.8f, -3.0f, 0.1f }, { 4.4f, -3.0f, 0.1f }, { 4.4f, -3.0f, -0.1f } };
        const Float32 outer[ 4 ][ 3 ] = { { 2.45f, -3.0f, -0.45f }, { 2.45f, -3.0f, 0.45f }, { 4.75f, -3.0f, 0.45f }, { 4.75f, -3.0f, -0.45f } };
        Float32 innerBox[ 4 ] = { 1.0e9f, 1.0e9f, -1.0e9f, -1.0e9f }, outerBox[ 4 ] = { 1.0e9f, 1.0e9f, -1.0e9f, -1.0e9f };
        for ( UInt32 k=0; k<4; ++k )
        {
            Float32 px, py;
            ASSERT_TRUE( Project( view, inner[ k ], px, py ) );
            innerBox[ 0 ] = px < innerBox[ 0 ] ? px : innerBox[ 0 ]; innerBox[ 1 ] = py < innerBox[ 1 ] ? py : innerBox[ 1 ];
            innerBox[ 2 ] = px > innerBox[ 2 ] ? px : innerBox[ 2 ]; innerBox[ 3 ] = py > innerBox[ 3 ] ? py : innerBox[ 3 ];
            ASSERT_TRUE( Project( view, outer[ k ], px, py ) );
            outerBox[ 0 ] = px < outerBox[ 0 ] ? px : outerBox[ 0 ]; outerBox[ 1 ] = py < outerBox[ 1 ] ? py : outerBox[ 1 ];
            outerBox[ 2 ] = px > outerBox[ 2 ] ? px : outerBox[ 2 ]; outerBox[ 3 ] = py > outerBox[ 3 ] ? py : outerBox[ 3 ];
        }
        UInt32 x0 = ViewSize, x1 = 0, y0 = ViewSize, y1 = 0;
        for ( UInt32 y=0; y<ViewSize; ++y )
            for ( UInt32 x=0; x<ViewSize; ++x )
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Int32 d = (Int32) casting[ ( y * ViewSize + x ) * 4 + c ] - (Int32) notCasting[ ( y * ViewSize + x ) * 4 + c ];
                    if ( d > 24 || d < -24 )
                    {
                        x0 = x < x0 ? x : x0; x1 = x > x1 ? x : x1; y0 = y < y0 ? y : y0; y1 = y > y1 ? y : y1;
                        break;
                    }
                }
        const UInt32 least = CoverageOfRectangle( view, inner[ 0 ], inner[ 1 ], inner[ 2 ], inner[ 3 ] );
        const UInt32 most = CoverageOfRectangle( view, outer[ 0 ], outer[ 1 ], outer[ 2 ], outer[ 3 ] );
        const UInt32 shadowed = CountDifferent( casting, notCasting, 24 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer shadow: " << shadowed << " pixels differ, between " << least << " and " << most << " expected, box x " << x0 << ".." << x1 << " y " << y0 << ".." << y1
            << ", inside " << outerBox[ 0 ] << ".." << outerBox[ 2 ] << " " << outerBox[ 1 ] << ".." << outerBox[ 3 ] << ", around " << innerBox[ 0 ] << ".." << innerBox[ 2 ] << " " << innerBox[ 1 ] << ".." << innerBox[ 3 ] );
        ASSERT_TRUE( least > 100 && most > least );
        ASSERT_TRUE( shadowed >= least && shadowed <= most );
        ASSERT_TRUE( (Float32) x0 <= innerBox[ 0 ] + 1.0f && (Float32) x1 + 1.0f >= innerBox[ 2 ] - 1.0f && (Float32) y0 <= innerBox[ 1 ] + 1.0f && (Float32) y1 + 1.0f >= innerBox[ 3 ] - 1.0f );
        ASSERT_TRUE( (Float32) x0 >= outerBox[ 0 ] - 1.0f && (Float32) x1 <= outerBox[ 2 ] + 1.0f && (Float32) y0 >= outerBox[ 1 ] - 1.0f && (Float32) y1 <= outerBox[ 3 ] + 1.0f );

        // the shadow density of the group: the shadow map keeps the fraction of its texels that the density names, so the mean darkening of the
        // ground inside the strip is that fraction of the darkening of a solid group (the dither is in steps of 1/16, the edges of the
        // strip are left out)
        const UInt32 columnFrom = (UInt32) ( innerBox[ 0 ] + 3.0f ), columnTo = (UInt32) ( innerBox[ 2 ] - 3.0f );
        const UInt32 rowFrom = (UInt32) ( innerBox[ 1 ] + 1.0f ), rowTo = (UInt32) ( innerBox[ 3 ] - 1.0f );
        ASSERT_TRUE( columnTo > columnFrom + 10 && rowTo > rowFrom + 1 );
        COgreHairGroupRenderable* renderable = groom.renderer.GetGroupRenderable( 0 );
        const Float32 densities[ 3 ] = { 1.0f, 0.5f, 0.0f };
        double darkening[ 3 ] = { 0.0, 0.0, 0.0 };
        for ( UInt32 d=0; d<3; ++d )
        {
            renderable->SetShadowDensity( densities[ d ] );
            ASSERT_TRUE( Near( densities[ d ], renderable->GetShadowDensity() ) );
            GUCEF::vector< UInt8 > picture;
            RenderCamera( *camera, d == 0 ? "HairShadowDensityFull" : ( d == 1 ? "HairShadowDensityHalf" : "HairShadowDensityNone" ), picture );
            for ( UInt32 y=rowFrom; y<=rowTo; ++y )
                for ( UInt32 x=columnFrom; x<=columnTo; ++x )
                    for ( UInt32 c=0; c<3; ++c )
                        darkening[ d ] += (double) notCasting[ ( y * ViewSize + x ) * 4 + c ] - (double) picture[ ( y * ViewSize + x ) * 4 + c ];
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer shadow density: darkening of the strip " << darkening[ 0 ] << " solid, " << darkening[ 1 ] << " half, " << darkening[ 2 ] << " none" );
        ASSERT_TRUE( darkening[ 0 ] > 2000.0 );
        ASSERT_TRUE( fabs( darkening[ 1 ] / darkening[ 0 ] - 0.5 ) <= 0.1 );
        ASSERT_TRUE( fabs( darkening[ 2 ] ) <= 0.02 * darkening[ 0 ] );
        // a value outside the range is clamped
        renderable->SetShadowDensity( 3.0f );
        ASSERT_TRUE( Near( 1.0f, renderable->GetShadowDensity() ) );
        renderable->SetShadowDensity( -1.0f );
        ASSERT_TRUE( Near( 0.0f, renderable->GetShadowDensity() ) );

        groom.renderer.Destroy();
        sceneManager->destroyCamera( camera );
        Ogre::MeshManager::getSingleton().remove( "HairShadowGroundMesh", CreatureGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: the shadow density of a group is read from the definition and the shadow on the hair is lerp( 1, shadow, density ) of the lit colour" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        sceneManager->setAmbientLight( Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 1 ) );
        sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED );
        sceneManager->setShadowTextureSettings( 1024, 1, Ogre::PF_DEPTH16 );
        sceneManager->setShadowFarDistance( 60.0f );
        sceneManager->setShadowDirectionalLightExtrusionDistance( 40.0f );
        const SView view = { Ogre::Vector3( 0.0f, 0.8f, 6.0f ), Ogre::Vector3( 0.0f, 0.8f, 0.0f ), 0.8f };
        Ogre::Camera* camera = MakeCamera( *sceneManager, view, "hairReceiverCamera" );
        const Ogre::Vector3 rays = Ogre::Vector3( 0.5f, -0.5f, -0.7f ).normalisedCopy();
        Ogre::Light* light = sceneManager->createLight( Ogre::Light::LT_DIRECTIONAL );
        light->setDiffuseColour( Ogre::ColourValue( 1.0f, 1.0f, 1.0f ) );
        light->setSpecularColour( Ogre::ColourValue::Black );
        light->setShadowNearClipDistance( 1.0f );
        light->setShadowFarClipDistance( 100.0f );
        Ogre::SceneNode* lightNode = sceneManager->getRootSceneNode()->createChildSceneNode();
        lightNode->attachObject( light );
        lightNode->setDirection( rays, Ogre::Node::TS_WORLD );

        // a card between the light and the point (0, 0.8, 0) of the hair, two sided because the casters of the scene draw the back faces
        const Ogre::Vector3 cardCentre = Ogre::Vector3( 0.0f, 0.8f, 0.0f ) - rays * 1.5f;
        Ogre::MeshManager::getSingleton().createPlane( "HairReceiverCardFront", CreatureGroup, Ogre::Plane( Ogre::Vector3::UNIT_Z, 0 ), 0.8f, 0.8f, 1, 1, true, 1, 1.0f, 1.0f, Ogre::Vector3::UNIT_Y );
        Ogre::MeshManager::getSingleton().createPlane( "HairReceiverCardBack", CreatureGroup, Ogre::Plane( -Ogre::Vector3::UNIT_Z, 0 ), 0.8f, 0.8f, 1, 1, true, 1, 1.0f, 1.0f, Ogre::Vector3::UNIT_Y );
        Ogre::Entity* cards[ 2 ] = { sceneManager->createEntity( "hairCardFront", "HairReceiverCardFront", CreatureGroup ), sceneManager->createEntity( "hairCardBack", "HairReceiverCardBack", CreatureGroup ) };
        Ogre::SceneNode* cardNode = sceneManager->getRootSceneNode()->createChildSceneNode( cardCentre );
        cardNode->setDirection( rays, Ogre::Node::TS_WORLD );
        for ( UInt32 c=0; c<2; ++c )
        {
            cards[ c ]->setCastShadows( true );
            cardNode->attachObject( cards[ c ] );
        }

        ParseMaterial( "HairReceiverHair", "0 0 0", "0.4 0.25 0.12", "    gucef_hair_ribbon on\n    gucef_hair_lighting model kajiyaKay roughness 0.5 specular 0 scatter 1\n" );
        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostH", GUCEF_NULL, false );
        TContent content;
        content.name = "receiver";
        content.groups.push_back( MakeVerticalGroup( "ribbon", "HairReceiverHair", 0.0f, -1.0f, 3.0f, 2.0f ) );
        content.groups.push_back( MakeVerticalGroup( "over", "HairReceiverHair", 5.0f, 0.0f, 1.0f, 0.1f ) );
        content.groups.push_back( MakeVerticalGroup( "under", "HairReceiverHair", 6.0f, 0.0f, 1.0f, 0.1f ) );
        content.groups[ 0 ].shadowDensity = 1.0f;
        content.groups[ 1 ].shadowDensity = 7.0f;
        content.groups[ 2 ].shadowDensity = -2.0f;
        SGroomOnHost groom;
        CORE::CString problem;
        ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
        groom.renderer.SetAutoLod( false );
        // the density of the definition is on the renderable, a value outside 0 .. 1 is clamped
        ASSERT_TRUE( Near( 1.0f, groom.renderer.GetGroupRenderable( 0 )->GetShadowDensity() ) );
        ASSERT_TRUE( Near( 1.0f, groom.renderer.GetGroupRenderable( 1 )->GetShadowDensity() ) );
        ASSERT_TRUE( Near( 0.0f, groom.renderer.GetGroupRenderable( 2 )->GetShadowDensity() ) );
        // only the ribbon of the first group is under the card: the other groups are out of the picture
        groom.renderer.GetGroupRenderable( 0 )->setCastShadows( false );

        // the lit pixel without the card, then in its shadow with the density 1, 0.5 and 0
        GUCEF::vector< UInt8 > lit, solid, half, none;
        cards[ 0 ]->setCastShadows( false );
        cards[ 1 ]->setCastShadows( false );
        RenderCamera( *camera, "HairReceiverLit", lit );
        cards[ 0 ]->setCastShadows( true );
        cards[ 1 ]->setCastShadows( true );
        groom.renderer.GetGroupRenderable( 0 )->SetShadowDensity( 1.0f );
        RenderCamera( *camera, "HairReceiverSolid", solid );
        groom.renderer.GetGroupRenderable( 0 )->SetShadowDensity( 0.5f );
        RenderCamera( *camera, "HairReceiverHalf", half );
        groom.renderer.GetGroupRenderable( 0 )->SetShadowDensity( 0.0f );
        RenderCamera( *camera, "HairReceiverNone", none );

        // the pixel looks at the point (0, 0.8, 0), in the shadow of the card; the colour is linear in the shader and encoded by gamma 2.2 at the target
        const UInt32 centre = ViewSize / 2;
        double expectedHalf[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            const double linear = pow( (double) Channel( lit, centre, centre, c ) / 255.0, 2.2 );
            expectedHalf[ c ] = 255.0 * pow( 0.5 * linear, 1.0 / 2.2 );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer receiver: lit " << Channel( lit, centre, centre, 0 ) << " " << Channel( lit, centre, centre, 1 ) << " " << Channel( lit, centre, centre, 2 )
            << ", density 1: " << Channel( solid, centre, centre, 0 ) << ", density 0.5: " << Channel( half, centre, centre, 0 ) << " " << Channel( half, centre, centre, 1 ) << " " << Channel( half, centre, centre, 2 )
            << " (model " << expectedHalf[ 0 ] << " " << expectedHalf[ 1 ] << " " << expectedHalf[ 2 ] << "), density 0: " << Channel( none, centre, centre, 0 ) );
        ASSERT_TRUE( Channel( lit, centre, centre, 0 ) > 40 );
        for ( UInt32 c=0; c<3; ++c )
        {
            // full shadow: no light left (the ambient light is 0); half density: half of the light; no density: the light as if there was no card
            ASSERT_TRUE( Channel( solid, centre, centre, c ) <= 3 );
            ASSERT_TRUE( fabs( (double) Channel( half, centre, centre, c ) - expectedHalf[ c ] ) <= 4.0 + 0.04 * expectedHalf[ c ] );
            ASSERT_TRUE( abs( (Int32) Channel( none, centre, centre, c ) - (Int32) Channel( lit, centre, centre, c ) ) <= 3 );
        }
        groom.renderer.Destroy();
        sceneManager->destroyCamera( camera );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: rect lights: the lit pixel under a rect light equals a converged quadrature of the model over the rect (marschner and kajiyaKay) and differs from the point light at the centre of the rect" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostArea", GUCEF_NULL, false );
        const SCase cases[ 4 ] =
        {
            // the light behind the strand: the TT lobe, and the lobes cut by an edge of the rect
            { "HairAreaMarschnerBehind", { false, 0.3, 1.0, 0.5, 2.0, 0.035, LinearBase( 0.4, 0.25, 0.12 ) }, Ogre::Vector3( 0.8f, 1.3f, -2.5f ), 1.0f, 0.5f, 3.0f },
            { "HairAreaMarschnerFront", { false, 0.5, 4.0, 1.0, 0.0, -0.02, LinearBase( 0.4, 0.25, 0.12 ) }, Ogre::Vector3( 1.0f, 1.2f, 2.0f ), 2.4f, 2.4f, 0.7f },
            { "HairAreaKajiyaRough", { true, 0.5, 0.4, 0.5, 0.0, 0.035, LinearBase( 0.4, 0.25, 0.12 ) }, Ogre::Vector3( 0.6f, 1.8f, 1.5f ), 2.5f, 2.5f, 0.3f },
            { "HairAreaKajiyaSmooth", { true, 0.2, 0.6, 0.3, 0.0, 0.035, LinearBase( 0.4, 0.25, 0.12 ) }, Ogre::Vector3( -1.0f, 1.5f, 1.2f ), 1.4f, 1.4f, 0.6f }
        };
        const SView view = { Ogre::Vector3( 0.0f, 1.0f, 6.0f ), Ogre::Vector3( 0.0f, 1.0f, 0.0f ), 0.8f };
        const UInt32 pixelX = ViewSize / 2, pixelY = ViewSize / 2;
        for ( UInt32 c=0; c<4; ++c )
        {
            ParseMaterial( cases[ c ].name, "0 0 0", "0.4 0.25 0.12", HairLightingScript( cases[ c ].hair ) );
            TContent content;
            content.name = "area";
            content.groups.push_back( MakeVerticalGroup( "ribbon", cases[ c ].name, 0.0f, -1.0f, 3.0f, 2.0f ) );
            SGroomOnHost groom;
            CORE::CString problem;
            ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
            groom.renderer.SetAutoLod( false );
            SLightNode light = AddRectLight( *sceneManager, cases[ c ].position, Ogre::Vector3( 0.0f, 1.0f, 0.0f ), cases[ c ].width, cases[ c ].height, cases[ c ].power );
            GUCEF::vector< UInt8 > pixels;
            RenderLit( *sceneManager, view, Ogre::ColourValue( 0.0f, 0.0f, 0.0f ), "HairAreaPicture", pixels );

            // the point the pixel sees on the ribbon (the plane z = 0), the view vector and the tangent of the strand
            const SVec P = PixelOnPlane( view, pixelX, pixelY );
            const SVec V = Unit( Sub( Make( 0.0, 1.0, 6.0 ), P ) );
            const SVec T = Make( 0.0, 1.0, 0.0 );
            const SRect rect = GetRect( light );
            const SVec dense = IntegrateRect( &cases[ c ].hair, rect, P, V, T, 320, 320 );
            const SVec half = IntegrateRect( &cases[ c ].hair, rect, P, V, T, 160, 160 );
            // the reference is converged: half the samples per edge change it by less than 0.2 % of the largest channel
            const double largest = fmax( dense.x, fmax( dense.y, dense.z ) );
            ASSERT_TRUE( largest > 0.0 );
            ASSERT_TRUE( fabs( dense.x - half.x ) <= 0.002 * largest && fabs( dense.y - half.y ) <= 0.002 * largest && fabs( dense.z - half.z ) <= 0.002 * largest );
            // the point light of the centre of the rect with the solid angle of the rect as its intensity is not the same light
            const SVec solidAngle = IntegrateRect( GUCEF_NULL, rect, P, V, T, 320, 320 );
            const SVec atCentre = ReferenceDirection( cases[ c ].hair, Unit( Sub( rect.centre, P ) ), V, T );
            const double pointLargest = fmax( atCentre.x, fmax( atCentre.y, atCentre.z ) ) * solidAngle.x;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer area light " << cases[ c ].name << ": the rect " << largest << " the point light at the centre " << pointLargest );
            ASSERT_TRUE( fabs( pointLargest - largest ) > 0.03 * largest );

            double expected[ 3 ] = { EncodeChannel( dense.x * cases[ c ].power ), EncodeChannel( dense.y * cases[ c ].power ), EncodeChannel( dense.z * cases[ c ].power ) };
            UInt32 rendered[ 3 ];
            for ( UInt32 ch=0; ch<3; ++ch )
                rendered[ ch ] = Channel( pixels, pixelX, pixelY, ch );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer area light " << cases[ c ].name << ": pixel " << rendered[ 0 ] << " " << rendered[ 1 ] << " " << rendered[ 2 ]
                << ", quadrature " << expected[ 0 ] << " " << expected[ 1 ] << " " << expected[ 2 ] << ", linear " << dense.x * cases[ c ].power << " " << dense.y * cases[ c ].power << " " << dense.z * cases[ c ].power );
            // the picture is neither black nor saturated, or the comparison says nothing
            ASSERT_TRUE( expected[ 0 ] > 20.0 && expected[ 0 ] < 250.0 );
            for ( UInt32 ch=0; ch<3; ++ch )
                ASSERT_TRUE( fabs( (double) rendered[ ch ] - expected[ ch ] ) <= 3.0 + 0.02 * expected[ ch ] );
            RemoveLight( *sceneManager, light );
            groom.renderer.Destroy();
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: rect lights: the quadrature rule of the shader, run on the CPU, differs by at most 2 % of the integral of the model over the whole sphere from the converged integral for rects of many sizes, distances and tilts, where the cap of samples is not reached" )
    try
    {
        const SHairParams params[ 4 ] =
        {
            { false, 0.3, 1.0, 0.5, 2.0, 0.035, LinearBase( 0.4, 0.25, 0.12 ) },
            { false, 0.5, 4.0, 1.0, 0.0, -0.02, LinearBase( 0.4, 0.25, 0.12 ) },
            { true, 0.5, 0.4, 0.5, 0.0, 0.035, LinearBase( 0.4, 0.25, 0.12 ) },
            { true, 0.2, 0.6, 0.3, 0.0, 0.035, LinearBase( 0.4, 0.25, 0.12 ) }
        };
        const SVec P = Make( 0.0, 1.0, 0.0 ), V = Make( 0.0, 0.0, 1.0 ), T = Make( 0.0, 1.0, 0.0 );
        UInt32 seed = 12345;
        UInt32 uncapped = 0, capped = 0;
        double worst = 0.0;
        for ( UInt32 p=0; p<4; ++p )
        {
            const SVec whole = IntegrateSphere( params[ p ], V, T );
            const double wholeLargest = fmax( whole.x, fmax( whole.y, whole.z ) );
            for ( UInt32 r=0; r<48; ++r )
            {
                // a rect at a distance of 0.6 to 6 m in any direction, 0.1 to 2 m wide and high, turned to the point by up to about 45 degrees
                double u[ 8 ];
                for ( UInt32 k=0; k<8; ++k )
                {
                    seed = seed * 1664525u + 1013904223u;
                    u[ k ] = (double) ( seed >> 8 ) / (double) ( 1u << 24 );
                }
                const double distance = 0.6 + 5.4 * u[ 0 ];
                const double phi = 6.283185307179586 * u[ 1 ];
                const double z = 2.0 * u[ 2 ] - 1.0;
                const SVec direction = Make( sqrt( 1.0 - z * z ) * cos( phi ), sqrt( 1.0 - z * z ) * sin( phi ), z );
                const SVec centre = Add( P, Scale( direction, distance ) );
                SVec toPoint = Unit( Sub( P, centre ) );
                const SVec helper = fabs( toPoint.y ) < 0.9 ? Make( 0.0, 1.0, 0.0 ) : Make( 1.0, 0.0, 0.0 );
                const SVec a = Unit( Cross( toPoint, helper ) );
                const SVec b = Cross( toPoint, a );
                // the normal tilts: a rotation of the facing direction about a by up to 0.8 rad
                const double tilt = 0.8 * ( 2.0 * u[ 3 ] - 1.0 );
                const SVec facing = Add( Scale( toPoint, cos( tilt ) ), Scale( b, sin( tilt ) ) );
                const SVec bTilted = Cross( facing, a );
                SRect rect;
                rect.centre = centre;
                rect.halfWidth = Scale( a, 0.05 + 0.95 * u[ 4 ] );
                rect.halfHeight = Scale( bTilted, -( 0.05 + 0.95 * u[ 5 ] ) );
                const SVec dense = IntegrateRect( &params[ p ], rect, P, V, T, 256, 256 );
                UInt32 countU, countV;
                bool isCapped;
                ShaderSampleCounts( params[ p ], rect, P, countU, countV, isCapped );
                const SVec rule = IntegrateRect( &params[ p ], rect, P, V, T, countU, countV );
                const double largest = fmax( dense.x, fmax( dense.y, dense.z ) );
                if ( largest < 1.0e-6 )
                    continue;
                if ( isCapped )
                {
                    ++capped;
                    continue;
                }
                ++uncapped;
                const double error = fmax( fabs( rule.x - dense.x ), fmax( fabs( rule.y - dense.y ), fabs( rule.z - dense.z ) ) ) / wholeLargest;
                if ( error > worst )
                    worst = error;
                ASSERT_TRUE( error <= 0.02 );
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer area rule: " << uncapped << " rects within the cap, worst error " << worst << " of the integral of the model over the whole sphere, " << capped << " rects at the cap" );
        ASSERT_TRUE( uncapped > 80 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: rect lights: a small rect far away lights the hair as the point light of the same intensity (the solid angle of the rect times its radiance)" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostLimit", GUCEF_NULL, false );
        const SHairParams params[ 2 ] =
        {
            { false, 0.3, 1.0, 0.5, 2.0, 0.035, LinearBase( 0.4, 0.25, 0.12 ) },
            { true, 0.5, 0.4, 0.5, 0.0, 0.035, LinearBase( 0.4, 0.25, 0.12 ) }
        };
        const char* const names[ 2 ] = { "HairLimitMarschner", "HairLimitKajiya" };
        const Ogre::Vector3 positions[ 2 ] = { Ogre::Vector3( 0.4f, 1.1f, -5.0f ), Ogre::Vector3( 0.7f, 1.4f, 5.0f ) };
        const Float32 radiances[ 2 ] = { 1500.0f, 10000.0f };
        const SView view = { Ogre::Vector3( 0.0f, 1.0f, 6.0f ), Ogre::Vector3( 0.0f, 1.0f, 0.0f ), 0.8f };
        for ( UInt32 m=0; m<2; ++m )
        {
            ParseMaterial( names[ m ], "0 0 0", "0.4 0.25 0.12", HairLightingScript( params[ m ] ) );
            TContent content;
            content.name = "limit";
            content.groups.push_back( MakeVerticalGroup( "ribbon", names[ m ], 0.0f, -1.0f, 3.0f, 2.0f ) );
            SGroomOnHost groom;
            CORE::CString problem;
            ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
            groom.renderer.SetAutoLod( false );

            // a rect of 4 cm x 4 cm at 5 m of a radiance of thousands: about 0.1 to 0.6 of a light of intensity 1
            const Float32 radiance = radiances[ m ];
            SLightNode rectLight = AddRectLight( *sceneManager, positions[ m ], Ogre::Vector3( 0.0f, 1.0f, 0.0f ), 0.04f, 0.04f, radiance );
            GUCEF::vector< UInt8 > rectPixels, pointPixels;
            RenderLit( *sceneManager, view, Ogre::ColourValue( 0.0f, 0.0f, 0.0f ), "HairLimitRect", rectPixels );
            const SVec P = PixelOnPlane( view, ViewSize / 2, ViewSize / 2 );
            const SVec V = Unit( Sub( Make( 0.0, 1.0, 6.0 ), P ) );
            const SVec T = Make( 0.0, 1.0, 0.0 );
            const SRect rect = GetRect( rectLight );
            const double solidAngle = IntegrateRect( GUCEF_NULL, rect, P, V, T, 64, 64 ).x;
            RemoveLight( *sceneManager, rectLight );

            SLightNode pointLight = AddPointLight( *sceneManager, positions[ m ], (Float32) ( radiance * solidAngle ) );
            RenderLit( *sceneManager, view, Ogre::ColourValue( 0.0f, 0.0f, 0.0f ), "HairLimitPoint", pointPixels );
            RemoveLight( *sceneManager, pointLight );
            groom.renderer.Destroy();

            // the CPU: the same limit
            const SVec dense = IntegrateRect( &params[ m ], rect, P, V, T, 128, 128 );
            const SVec point = Scale( ReferenceDirection( params[ m ], Unit( Sub( rect.centre, P ) ), V, T ), solidAngle );
            for ( UInt32 ch=0; ch<3; ++ch )
            {
                const double a = ch == 0 ? dense.x : ( ch == 1 ? dense.y : dense.z );
                const double b = ch == 0 ? point.x : ( ch == 1 ? point.y : point.z );
                ASSERT_TRUE( fabs( a - b ) <= 0.002 * fmax( a, b ) + 1.0e-9 );
            }
            const double expected = EncodeChannel( point.x * radiance );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer area limit " << names[ m ] << ": rect pixel " << Channel( rectPixels, ViewSize / 2, ViewSize / 2, 0 ) << " point pixel " << Channel( pointPixels, ViewSize / 2, ViewSize / 2, 0 )
                << ", model " << expected << " solid angle " << solidAngle );
            ASSERT_TRUE( expected > 20.0 && expected < 250.0 );
            for ( UInt32 ch=0; ch<3; ++ch )
            {
                const Int32 difference = (Int32) Channel( rectPixels, ViewSize / 2, ViewSize / 2, ch ) - (Int32) Channel( pointPixels, ViewSize / 2, ViewSize / 2, ch );
                ASSERT_TRUE( abs( difference ) <= 2 );
            }
            ASSERT_TRUE( fabs( (double) Channel( rectPixels, ViewSize / 2, ViewSize / 2, 0 ) - expected ) <= 3.0 + 0.02 * expected );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: the graph shading model hair: a material graph with the model hair draws the same picture as the hair material with the same parameters, both models, with directional, point and rect lights and ambient light" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostGraph", GUCEF_NULL, false );
        PLUGINGLUE::OGRE::CMaterialGraphLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary();
        const SHairParams params[ 2 ] =
        {
            { false, 0.35, 1.5, 0.8, 1.2, 0.05, LinearBase( 0.4, 0.25, 0.12 ) },
            { true, 0.4, 0.5, 0.6, 0.0, -0.03, LinearBase( 0.4, 0.25, 0.12 ) }
        };
        const char* const modelNames[ 2 ] = { "marschner", "kajiyaKay" };
        const SView view = { Ogre::Vector3( 0.0f, 0.5f, 5.0f ), Ogre::Vector3( 0.0f, 0.5f, 0.0f ), 0.9f };
        for ( UInt32 m=0; m<2; ++m )
        {
            const Ogre::String named = Ogre::String( "HairGraphNamed" ) + modelNames[ m ];
            const Ogre::String graphed = Ogre::String( "HairGraphModel" ) + modelNames[ m ];
            ParseMaterial( named, "0.5 0.5 0.5", "0.4 0.25 0.12", HairLightingScript( params[ m ] ) );

            // the graph holds the outputs of the model hair: the base colour, the roughness, the specular, the metallic as the scatter and the customData0 as the backlit
            MATERIAL::CMaterialGraph graph;
            graph.name = graphed.c_str();
            graph.source = "template";
            graph.domain = "surface";
            graph.shadingModel = "hair";
            graph.blend = "opaque";
            const Float32 base[ 3 ] = { (Float32) params[ m ].base.x, (Float32) params[ m ].base.y, (Float32) params[ m ].base.z };
            const Float32 roughness = (Float32) params[ m ].roughness, specular = (Float32) params[ m ].specular, scatter = (Float32) params[ m ].scatter, backlit = (Float32) params[ m ].backlit;
            graph.outputs[ "baseColor" ] = graph.AddConstant( base, 3 );
            graph.outputs[ "roughness" ] = graph.AddConstant( &roughness, 1 );
            graph.outputs[ "specular" ] = graph.AddConstant( &specular, 1 );
            graph.outputs[ "metallic" ] = graph.AddConstant( &scatter, 1 );
            graph.outputs[ "customData0" ] = graph.AddConstant( &backlit, 1 );
            CORE::CString problem;
            library.Remove( graphed );
            ASSERT_TRUE( library.Add( graphed, graph, problem ) );
            ParseMaterial( graphed, "0.5 0.5 0.5", "1 1 1", Ogre::String( "    gucef_transform graph \"" ) + graphed + "\"\n    gucef_material_graph \"" + graphed + "\"\n" +
                           "    gucef_lighting hair hair_model " + modelNames[ m ] + " hair_shift " + Ogre::StringConverter::toString( (Ogre::Real) params[ m ].shift ) + "\n    gucef_hair_ribbon on\n" );

            GUCEF::vector< UInt8 > pictures[ 2 ][ 2 ];
            for ( UInt32 k=0; k<2; ++k )
            {
                TContent content;
                content.name = "graph";
                content.groups.push_back( MakeComb( "comb" ) );
                content.groups[ 0 ].material = 0 == k ? named.c_str() : graphed.c_str();
                SGroomOnHost groom;
                ASSERT_TRUE( MakeGroom( groom, *host, content, problem ) );
                groom.renderer.SetAutoLod( false );

                // a directional light and ambient light, then a point light and a rect light as well
                RenderScene( *sceneManager, view, Ogre::Vector3( -0.3f, -0.2f, -1.0f ), Ogre::ColourValue( 0.3f, 0.3f, 0.3f ), "HairGraphPicture0", pictures[ k ][ 0 ] );
                SLightNode point = AddPointLight( *sceneManager, Ogre::Vector3( 1.5f, 1.5f, 2.0f ), 2.0f );
                SLightNode rect = AddRectLight( *sceneManager, Ogre::Vector3( -1.2f, 1.0f, 2.5f ), Ogre::Vector3( 0.0f, 0.5f, 0.0f ), 1.0f, 1.0f, 1.5f );
                RenderLit( *sceneManager, view, Ogre::ColourValue( 0.3f, 0.3f, 0.3f ), "HairGraphPicture1", pictures[ k ][ 1 ] );
                RemoveLight( *sceneManager, point );
                RemoveLight( *sceneManager, rect );
                groom.renderer.Destroy();
            }
            for ( UInt32 s=0; s<2; ++s )
            {
                const UInt32 lit = CountLit( pictures[ 0 ][ s ], 40 );
                const UInt32 different = CountDifferent( pictures[ 0 ][ s ], pictures[ 1 ][ s ], 2 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "HairRenderer graph model " << modelNames[ m ] << " scene " << s << ": " << lit << " pixels lit, " << different << " differ by more than 2 between the graph and the named material" );
                ASSERT_TRUE( lit > 150 );
                ASSERT_TRUE( 0 == different );
            }
            // the rect light adds light: the two scenes differ
            ASSERT_TRUE( CountDifferent( pictures[ 0 ][ 0 ], pictures[ 0 ][ 1 ], 8 ) > 100 );
            library.Remove( graphed );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HairRenderer: the graph shading model hair: a groom on a material graph of another shading model is refused by name, the graph outputs scatter and backlit default to those of the hair material" )
    try
    {
        ASSERT_TRUE( UseOgreGroup( CreatureGroup, GetCreatureFolder(), true ) );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::Entity* host = MakeHost( *sceneManager, "hairHostGraphRefuse", GUCEF_NULL, false );
        PLUGINGLUE::OGRE::CMaterialGraphLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary();
        CORE::CString problem;

        // a graph of the model defaultLit: the groom cannot be lit by it
        MATERIAL::CMaterialGraph lit;
        lit.name = "HairGraphLit";
        lit.source = "template";
        lit.domain = "surface";
        lit.shadingModel = "defaultLit";
        lit.blend = "opaque";
        const Float32 base[ 3 ] = { 0.5f, 0.5f, 0.5f };
        lit.outputs[ "baseColor" ] = lit.AddConstant( base, 3 );
        library.Remove( "HairGraphLit" );
        ASSERT_TRUE( library.Add( "HairGraphLit", lit, problem ) );
        ParseMaterial( "HairGraphLit", "0 0 0", "1 1 1", "    gucef_transform graph \"HairGraphLit\"\n    gucef_material_graph \"HairGraphLit\"\n    gucef_lighting defaultLit\n" );
        TContent content;
        content.name = "refused";
        content.groups.push_back( MakeVerticalGroup( "ribbon", "HairGraphLit", 0.0f, -1.0f, 3.0f, 2.0f ) );
        SGroomOnHost groom;
        ASSERT_FALSE( MakeGroom( groom, *host, content, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "defaultLit" ) >= 0 && problem.HasSubstr( "hair" ) >= 0 );
        library.Remove( "HairGraphLit" );

        // a hair graph with only the base colour: the scatter and the backlit are those of the hair material (1 and 0), the roughness that of the graph (0.5)
        MATERIAL::CMaterialGraph minimal;
        minimal.name = "HairGraphMinimal";
        minimal.source = "template";
        minimal.domain = "surface";
        minimal.shadingModel = "hair";
        minimal.blend = "opaque";
        minimal.outputs[ "baseColor" ] = minimal.AddConstant( base, 3 );
        library.Remove( "HairGraphMinimal" );
        ASSERT_TRUE( library.Add( "HairGraphMinimal", minimal, problem ) );
        ParseMaterial( "HairGraphMinimal", "0 0 0", "1 1 1", "    gucef_transform graph \"HairGraphMinimal\"\n    gucef_material_graph \"HairGraphMinimal\"\n    gucef_lighting hair\n    gucef_hair_ribbon on\n" );
        SHairParams defaults = { false, 0.5, 0.5, 1.0, 0.0, 0.035, Make( base[ 0 ], base[ 1 ], base[ 2 ] ) };
        defaults.base = Make( 0.5, 0.5, 0.5 );
        ParseMaterial( "HairGraphMinimalNamed", "0 0 0", "0.7297400528 0.7297400528 0.7297400528", HairLightingScript( defaults ) );
        GUCEF::vector< UInt8 > pictures[ 2 ];
        const SView view = { Ogre::Vector3( 0.0f, 0.5f, 5.0f ), Ogre::Vector3( 0.0f, 0.5f, 0.0f ), 0.9f };
        for ( UInt32 k=0; k<2; ++k )
        {
            TContent hairContent;
            hairContent.name = "minimal";
            hairContent.groups.push_back( MakeComb( "comb" ) );
            hairContent.groups[ 0 ].material = 0 == k ? "HairGraphMinimal" : "HairGraphMinimalNamed";
            SGroomOnHost hairGroom;
            ASSERT_TRUE( MakeGroom( hairGroom, *host, hairContent, problem ) );
            hairGroom.renderer.SetAutoLod( false );
            RenderScene( *sceneManager, view, Ogre::Vector3( -0.3f, -0.2f, -1.0f ), Ogre::ColourValue( 0.0f, 0.0f, 0.0f ), "HairGraphMinimalPicture", pictures[ k ] );
            hairGroom.renderer.Destroy();
        }
        ASSERT_TRUE( CountLit( pictures[ 0 ], 40 ) > 100 );
        ASSERT_TRUE( 0 == CountDifferent( pictures[ 0 ], pictures[ 1 ], 2 ) );
        library.Remove( "HairGraphMinimal" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    ReleaseHairScenes();
    GUCEF_TESTFW_TESTCASE_END
}
