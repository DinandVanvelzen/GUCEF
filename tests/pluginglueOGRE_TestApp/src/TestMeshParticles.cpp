/*
 *  pluginglueOGRE_TestApp: the mesh particle renderer gucef_mesh of OgrePlugin_GucefParticleFX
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
#include <exception>
#include <vector>

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreMovableObject.h"
#include "OgreCamera.h"
#include "OgreMeshManager.h"
#include "OgreMesh.h"
#include "OgreSubMesh.h"
#include "OgreMaterialManager.h"
#include "OgreHardwareBufferManager.h"
#include "OgreParticle.h"
#include "OgreRenderQueue.h"
#include "OgreDataStream.h"
#include "OgreException.h"
#include "OgreMeshSerializer.h"
#include "OgreArchiveManager.h"
#include "OgreResourceGroupManager.h"

#include "gucef_test_framework.h"
#include "gucefCORE.h"

#include "pluginglueOGRECOMMON_COgreIOAccessArchive.h"
#include "gucefSFX_CEffectLibrary.h"
#include "pluginglueOGRE_CEffectPlayer.h"
#include "OgrePlugin_GucefParticleFX_CMeshParticleRenderer.h"
#include "OgrePlugin_GucefParticleFX_CMeshParticleTransform.h"

#include "TestRenderScene.h"
#include "TestMeshParticles.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PLUGINGLUE::OGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const CubeName = "pluginglueOGRE_TestApp/MeshParticleCube.mesh";
const char* const WhiteMaterial = "pluginglueOGRE_TestApp/MeshParticleWhite";

bool
Near( float expected, float actual, float tolerance = 1e-4f )
{
    return fabsf( expected - actual ) <= tolerance;
}

/** The three rows of a result against 12 numbers */
bool
RowsAre( const SMeshParticleResult& result, const float expected[ 12 ] )
{
    for ( unsigned int i=0; i<12; ++i )
        if ( !Near( expected[ i ], result.rows[ i ] ) )
            return false;
    return true;
}

SMeshParticleSettings
MakeSettings( void )
{
    SMeshParticleSettings settings;
    settings.entries.push_back( SMeshParticleEntry() );
    settings.entries[ 0 ].mesh = "cube.mesh";
    settings.referenceSize = 1.0f;
    return settings;
}

SMeshParticleInput
MakeInput( void )
{
    SMeshParticleInput input;
    input.position = Ogre::Vector3( 1.0f, 2.0f, 3.0f );
    input.width = 2.0f;
    return input;
}

/** A unit cube of eight vertices (positions only) and twelve triangles, with buffers that can be read back */
Ogre::MeshPtr
MakeCubeMesh( const char* name = CubeName )
{
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name, RenderTestGroup );
    Ogre::SubMesh* sub = mesh->createSubMesh();
    sub->useSharedVertices = false;
    sub->vertexData = OGRE_NEW Ogre::VertexData();
    sub->vertexData->vertexCount = 8;
    sub->vertexData->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    float vertices[ 24 ];
    for ( unsigned int i=0; i<8; ++i )
    {
        vertices[ i * 3 + 0 ] = ( i & 1 ) ? 0.5f : -0.5f;
        vertices[ i * 3 + 1 ] = ( i & 2 ) ? 0.5f : -0.5f;
        vertices[ i * 3 + 2 ] = ( i & 4 ) ? 0.5f : -0.5f;
    }
    Ogre::HardwareVertexBufferSharedPtr vertexBuffer = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( 12, 8, Ogre::HBU_CPU_TO_GPU );
    vertexBuffer->writeData( 0, sizeof( vertices ), vertices, true );
    sub->vertexData->vertexBufferBinding->setBinding( 0, vertexBuffer );
    const unsigned short indices[ 36 ] = {
        0, 2, 1,  1, 2, 3,   4, 5, 6,  5, 7, 6,   0, 1, 4,  1, 5, 4,
        2, 6, 3,  3, 6, 7,   0, 4, 2,  2, 4, 6,   1, 3, 5,  3, 7, 5 };
    sub->indexData->indexBuffer = Ogre::HardwareBufferManager::getSingleton().createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, 36, Ogre::HBU_CPU_TO_GPU );
    sub->indexData->indexBuffer->writeData( 0, sizeof( indices ), indices, true );
    sub->indexData->indexCount = 36;
    sub->indexData->indexStart = 0;
    mesh->_setBounds( Ogre::AxisAlignedBox( -0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f ) );
    mesh->_setBoundingSphereRadius( 0.87f );
    mesh->load();
    return mesh;
}

/** An unlit white material with the instanced transform of the shader generator on the texture coordinate 1 */
void
MakeWhiteMaterial( void )
{
    const char* script =
        "material pluginglueOGRE_TestApp/MeshParticleWhite\n{\n  technique\n  {\n    pass\n    {\n      lighting off\n      cull_hardware none\n"
        "      diffuse 1 1 1 1\n      ambient 1 1 1 1\n      rtshader_system\n      {\n        transform_stage instanced 1\n      }\n    }\n  }\n}\n";
    Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( (void*) script, strlen( script ), false, true ) );
    Ogre::MaterialManager::getSingleton().parseScript( stream, RenderTestGroup );
}

/** What a scene node holds: the renderer with its particles, drawn when the scene is */
class CHost : public Ogre::MovableObject
{
    public:

    CHost( CMeshParticleRenderer& renderer, std::vector< Ogre::Particle* >& particles )
        : Ogre::MovableObject( "MeshParticleHost" ), m_renderer( renderer ), m_particles( particles ), m_box( -100, -100, -100, 100, 100, 100 )
    {
    }

    virtual const Ogre::String& getMovableType( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const Ogre::String type( "MeshParticleHost" );
        return type;
    }
    virtual const Ogre::AxisAlignedBox& getBoundingBox( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_box; }
    virtual Ogre::Real getBoundingRadius( void ) const GUCEF_VIRTUAL_OVERRIDE { return 200.0f; }
    virtual void _notifyCurrentCamera( Ogre::Camera* camera ) GUCEF_VIRTUAL_OVERRIDE
    {
        Ogre::MovableObject::_notifyCurrentCamera( camera );
        m_renderer._notifyCurrentCamera( camera );
    }
    virtual void _updateRenderQueue( Ogre::RenderQueue* queue ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_renderer._updateRenderQueue( queue, m_particles, false );
    }
    virtual void visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables = false ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_renderer.visitRenderables( visitor, debugRenderables );
    }

    private:

    CMeshParticleRenderer& m_renderer;
    std::vector< Ogre::Particle* >& m_particles;
    Ogre::AxisAlignedBox m_box;
};

Ogre::Particle*
MakeParticle( float x, float y, float z, float width, float age, float life )
{
    Ogre::Particle* particle = new Ogre::Particle();
    particle->mPosition = Ogre::Vector3( x, y, z );
    particle->mWidth = width;
    particle->mHeight = width;
    particle->mTotalTimeToLive = life;
    particle->mTimeToLive = life - age;
    return particle;
}

/** The pixel (x right, y down) of a world point seen by the camera of CLookTestScene */
void
Project( const Ogre::Vector3& point, float& x, float& y )
{
    const float depth = 5.0f - point.z;
    const float scale = 32.0f / ( depth * tanf( RenderFieldOfView * 0.5f ) );
    x = 32.0f + point.x * scale;
    y = 32.0f - point.y * scale;
}

/** The convex hull of the projected corners of the cube drawn with 'rows' and the signed distance of a point to it (positive inside) */
float
HullDistance( const GUCEF::vector< float >& hullX, const GUCEF::vector< float >& hullY, float px, float py )
{
    float distance = 1e9f;
    const size_t n = hullX.size();
    // the sign of the area tells which side of an edge is inside
    float area = 0.0f;
    for ( size_t i=0; i<n; ++i )
    {
        const size_t j = ( i + 1 ) % n;
        area += hullX[ i ] * hullY[ j ] - hullX[ j ] * hullY[ i ];
    }
    const float orientation = area >= 0.0f ? 1.0f : -1.0f;
    for ( size_t i=0; i<n; ++i )
    {
        const size_t j = ( i + 1 ) % n;
        const float ex = hullX[ j ] - hullX[ i ], ey = hullY[ j ] - hullY[ i ];
        const float length = sqrtf( ex * ex + ey * ey );
        if ( length <= 0.0f )
            continue;
        // the inside is on the left of the edges of a hull with a positive area
        const float d = orientation * ( ex * ( py - hullY[ i ] ) - ey * ( px - hullX[ i ] ) ) / length;
        distance = std::min( distance, d );
    }
    return distance;
}

/** The hull of the points (gift wrapping) counter clockwise in a y up system; in a y down system it runs the other way and HullDistance uses the sign accordingly */
void
MakeHull( GUCEF::vector< float >& xs, GUCEF::vector< float >& ys, GUCEF::vector< float >& hullX, GUCEF::vector< float >& hullY )
{
    const size_t n = xs.size();
    size_t start = 0;
    for ( size_t i=1; i<n; ++i )
        if ( xs[ i ] < xs[ start ] || ( xs[ i ] == xs[ start ] && ys[ i ] < ys[ start ] ) )
            start = i;
    size_t current = start;
    do
    {
        hullX.push_back( xs[ current ] );
        hullY.push_back( ys[ current ] );
        size_t next = ( current + 1 ) % n;
        for ( size_t i=0; i<n; ++i )
        {
            const float cross = ( xs[ next ] - xs[ current ] ) * ( ys[ i ] - ys[ current ] ) - ( ys[ next ] - ys[ current ] ) * ( xs[ i ] - xs[ current ] );
            if ( cross < 0.0f )
                next = i;
        }
        current = next;
    }
    while ( current != start && hullX.size() <= n );
}

/** A particle input at rest at 'position' */
void
CompareWithReference( const GUCEF::vector< SMeshParticleResult >& results, const CLookTestScene& scene, bool& matches, GUCEF::UInt32& checked )
{
    matches = true;
    checked = 0;
    // the hull of the corners of every particle
    GUCEF::vector< GUCEF::vector< float > > hullsX, hullsY;
    for ( size_t r=0; r<results.size(); ++r )
    {
        GUCEF::vector< float > xs, ys;
        for ( unsigned int c=0; c<8; ++c )
        {
            const float v[ 3 ] = { ( c & 1 ) ? 0.5f : -0.5f, ( c & 2 ) ? 0.5f : -0.5f, ( c & 4 ) ? 0.5f : -0.5f };
            Ogre::Vector3 world;
            for ( unsigned int row=0; row<3; ++row )
                world[ row ] = results[ r ].rows[ row * 4 ] * v[ 0 ] + results[ r ].rows[ row * 4 + 1 ] * v[ 1 ] + results[ r ].rows[ row * 4 + 2 ] * v[ 2 ] + results[ r ].rows[ row * 4 + 3 ];
            float x, y;
            Project( world, x, y );
            xs.push_back( x );
            ys.push_back( y );
        }
        GUCEF::vector< float > hx, hy;
        MakeHull( xs, ys, hx, hy );
        hullsX.push_back( hx );
        hullsY.push_back( hy );
    }
    for ( UInt32 y=0; y<RenderTargetSize; ++y )
    {
        for ( UInt32 x=0; x<RenderTargetSize; ++x )
        {
            // the pixel is white inside a hull, black outside all of them; the pixels at the edge (within 1 pixel) are not judged
            float best = -1e9f;
            for ( size_t r=0; r<hullsX.size(); ++r )
                best = std::max( best, HullDistance( hullsX[ r ], hullsY[ r ], (float) x + 0.5f, (float) y + 0.5f ) );
            const bool isWhite = scene.Byte( x, y, 0 ) > 200;
            const bool isBlack = scene.Byte( x, y, 0 ) < 55;
            if ( best > 1.0f )
            {
                ++checked;
                if ( !isWhite )
                    matches = false;
            }
            else if ( best < -1.0f )
            {
                ++checked;
                if ( !isBlack )
                    matches = false;
            }
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMeshParticleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.MeshParticles" );

    GUCEF_TESTFW_TESTCASE( "Mesh particle transform: scale, rotation rate, facing, locked axis, pivot, entries and the sub image frame follow the documented formulas" )
    try
    {
        SMeshParticleSettings settings = MakeSettings();
        SMeshParticleInput input = MakeInput();
        SMeshParticleResult result;

        // no rotation, default facing: the size factor width / reference size on the diagonal, the position in the last column
        CMeshParticleTransform::Compute( settings, input, result );
        const float plain[ 12 ] = { 2, 0, 0, 1,   0, 2, 0, 2,   0, 0, 2, 3 };
        ASSERT_TRUE( RowsAre( result, plain ) && !result.isMirrored );

        // 90 degrees per second about Z for one second
        settings.rotationRateMin = settings.rotationRateMax = Ogre::Vector3( 0.0f, 0.0f, 90.0f );
        input.age = 1.0f;
        CMeshParticleTransform::Compute( settings, input, result );
        const float turned[ 12 ] = { 0, -2, 0, 1,   2, 0, 0, 2,   0, 0, 2, 3 };
        ASSERT_TRUE( RowsAre( result, turned ) );
        settings.rotationRateMin = settings.rotationRateMax = Ogre::Vector3::ZERO;
        input.age = 0.0f;

        // facing the velocity: the facing axis X goes to +Z
        settings.facing = MESHFACING_VELOCITY;
        input.direction = Ogre::Vector3( 0.0f, 0.0f, 5.0f );
        CMeshParticleTransform::Compute( settings, input, result );
        const float velocity[ 12 ] = { 0, 0, -2, 1,   0, 2, 0, 2,   2, 0, 0, 3 };
        ASSERT_TRUE( RowsAre( result, velocity ) );
        // a particle at rest keeps the mesh as it is
        input.direction = Ogre::Vector3::ZERO;
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( RowsAre( result, plain ) );
        input.direction = Ogre::Vector3( 0.0f, 0.0f, 5.0f );

        // facing the camera position, the particle at the origin and the camera on +X: the facing axis already points there
        settings.facing = MESHFACING_CAMERA_POSITION;
        input.position = Ogre::Vector3::ZERO;
        input.cameraPosition = Ogre::Vector3( 10.0f, 0.0f, 0.0f );
        CMeshParticleTransform::Compute( settings, input, result );
        const float identity[ 12 ] = { 2, 0, 0, 0,   0, 2, 0, 0,   0, 0, 2, 0 };
        ASSERT_TRUE( RowsAre( result, identity ) );

        // the camera plane: facing the opposite of the camera forward; forward -X gives +X
        settings.facing = MESHFACING_CAMERA_PLANE;
        input.cameraForward = Ogre::Vector3( -1.0f, 0.0f, 0.0f );
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( RowsAre( result, identity ) );

        // locked axis Y, camera position facing from (0,5,10): the direction is flattened to +Z, like the velocity case
        settings.facing = MESHFACING_CAMERA_POSITION;
        settings.lockedAxisEnabled = true;
        settings.lockedAxis = Ogre::Vector3::UNIT_Y;
        input.cameraPosition = Ogre::Vector3( 0.0f, 5.0f, 10.0f );
        CMeshParticleTransform::Compute( settings, input, result );
        const float locked[ 12 ] = { 0, 0, -2, 0,   0, 2, 0, 0,   2, 0, 0, 0 };
        ASSERT_TRUE( RowsAre( result, locked ) );
        // the up axis is spun to the locked axis: a mesh whose up is Z and that faces along X, locked to Y, ends with Z on Y
        settings.upAxis = Ogre::Vector3::UNIT_Z;
        input.cameraPosition = Ogre::Vector3( 10.0f, 0.0f, 0.0f );
        CMeshParticleTransform::Compute( settings, input, result );
        // the columns of the linear part: X -> (2,0,0), Y -> (0,0,-2), Z -> (0,2,0): the rows [2 0 0 | 0 0 2 | 0 -2 0]
        const float spun[ 12 ] = { 2, 0, 0, 0,   0, 0, 2, 0,   0, -2, 0, 0 };
        ASSERT_TRUE( RowsAre( result, spun ) );
        settings.lockedAxisEnabled = false;
        settings.upAxis = Ogre::Vector3::UNIT_Y;
        settings.facing = MESHFACING_DEFAULT;

        // the entry pivot is scaled and rotated with the particle
        input.position = Ogre::Vector3::ZERO;
        settings.entries[ 0 ].pivot = Ogre::Vector3( 0.0f, 0.0f, 1.0f );
        settings.rotationRateMin = settings.rotationRateMax = Ogre::Vector3( 90.0f, 0.0f, 0.0f );
        input.age = 1.0f;
        CMeshParticleTransform::Compute( settings, input, result );
        // rotation of 90 degrees about X takes +Z to -Y: the pivot (0,0,1) * 2 ends at (0,-2,0)
        ASSERT_TRUE( Near( 0.0f, result.rows[ 3 ] ) && Near( -2.0f, result.rows[ 7 ] ) && Near( 0.0f, result.rows[ 11 ] ) );
        settings.entries[ 0 ].pivot = Ogre::Vector3::ZERO;
        settings.rotationRateMin = settings.rotationRateMax = Ogre::Vector3::ZERO;
        input.age = 0.0f;

        // the order of the rotations: 90 about X and 90 about Z. Z first (X goes to Y, then X turns Y to Z): X goes to Z; X first: X stays, then Z: X goes to Y
        settings.startRotationMin = settings.startRotationMax = Ogre::Vector3( 90.0f, 0.0f, 90.0f );
        settings.rotationOrder = MESHEULER_ZXY;
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( Near( 0.0f, result.rows[ 0 ] ) && Near( 0.0f, result.rows[ 4 ] ) && Near( 2.0f, result.rows[ 8 ] ) );
        settings.rotationOrder = MESHEULER_XYZ;
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( Near( 0.0f, result.rows[ 0 ] ) && Near( 2.0f, result.rows[ 4 ] ) && Near( 0.0f, result.rows[ 8 ] ) );
        settings.startRotationMin = settings.startRotationMax = Ogre::Vector3::ZERO;

        // random scale per axis between min and max: the random value picks the point
        settings.scaleMin = Ogre::Vector3( 1.0f, 1.0f, 1.0f );
        settings.scaleMax = Ogre::Vector3( 2.0f, 3.0f, 5.0f );
        settings.scaleUniform = false;
        input.scaleRandom[ 0 ] = 0.5f; input.scaleRandom[ 1 ] = 1.0f; input.scaleRandom[ 2 ] = 0.0f;
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( Near( 3.0f, result.rows[ 0 ] ) && Near( 6.0f, result.rows[ 5 ] ) && Near( 2.0f, result.rows[ 10 ] ) );
        settings.scaleUniform = true;
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( Near( 3.0f, result.rows[ 0 ] ) && Near( 4.0f, result.rows[ 5 ] ) && Near( 6.0f, result.rows[ 10 ] ) );
        settings.scaleMin = settings.scaleMax = Ogre::Vector3( 1.0f, 1.0f, 1.0f );

        // a mirrored entry (scale -1 on X) is reported
        settings.entries[ 0 ].scale = Ogre::Vector3( -1.0f, 1.0f, 1.0f );
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( result.isMirrored && Near( -2.0f, result.rows[ 0 ] ) );
        settings.entries[ 0 ].scale = Ogre::Vector3( 1.0f, 1.0f, 1.0f );

        // the entry rotation and entry scale are in mesh space: 40 40 80 and 90 degrees about Z take the mesh Y extent 80 to the X axis
        settings.entries[ 0 ].scale = Ogre::Vector3( 40.0f, 40.0f, 80.0f );
        settings.entries[ 0 ].rotation = Ogre::Quaternion( Ogre::Degree( 90.0f ), Ogre::Vector3::UNIT_Z );
        input.width = 1.0f;
        CMeshParticleTransform::Compute( settings, input, result );
        // columns of the linear part: X -> (0,40,0), Y -> (-40,0,0), Z -> (0,0,80)
        ASSERT_TRUE( Near( 0.0f, result.rows[ 0 ] ) && Near( -40.0f, result.rows[ 1 ] ) && Near( 40.0f, result.rows[ 4 ] ) && Near( 80.0f, result.rows[ 10 ] ) );
        settings.entries[ 0 ].scale = Ogre::Vector3( 1.0f, 1.0f, 1.0f );
        settings.entries[ 0 ].rotation = Ogre::Quaternion::IDENTITY;
        input.width = 2.0f;

        // weights 1 and 3
        settings.entries.push_back( SMeshParticleEntry() );
        settings.entries[ 1 ].weight = 3.0f;
        ASSERT_TRUE( 0 == CMeshParticleTransform::ChooseEntry( settings, 0.2f ) && 1 == CMeshParticleTransform::ChooseEntry( settings, 0.3f ) );
        ASSERT_TRUE( 1 == CMeshParticleTransform::ChooseEntry( settings, 0.999f ) && 0 == CMeshParticleTransform::ChooseEntry( settings, 0.0f ) );

        // the sub image frame: 4 columns, 2 rows, frame 5 is column 1 of row 1
        settings.subUvColumns = 4;
        settings.subUvRows = 2;
        input.texcoordIndex = 5;
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( Near( 0.25f, result.uvRect[ 0 ] ) && Near( 0.5f, result.uvRect[ 1 ] ) && Near( 0.25f, result.uvRect[ 2 ] ) && Near( 0.5f, result.uvRect[ 3 ] ) );
        input.texcoordIndex = 200;
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( Near( 0.75f, result.uvRect[ 0 ] ) && Near( 0.5f, result.uvRect[ 1 ] ) );     // clamped to the last frame
        // animated over the life: 8 frames over the life, a particle at 40 percent of its life is at frame position 3.2
        settings.subUvFramesPerLife = 8.0f;
        settings.subUvBlend = true;
        input.age = 0.4f;
        input.totalLife = 1.0f;
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( Near( 0.75f, result.uvRect[ 0 ] ) && Near( 0.0f, result.uvRect[ 1 ] ) && Near( 0.0f, result.blend[ 0 ] ) && Near( 0.5f, result.blend[ 1 ] ) && Near( 0.2f, result.blend[ 2 ], 1e-3f ) );
        // an animation of the first four frames loops over them: position 7.2 is frame 3 with frame 0 next
        settings.subUvFrameCount = 4;
        input.age = 0.9f;
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( Near( 0.75f, result.uvRect[ 0 ] ) && Near( 0.0f, result.uvRect[ 1 ] ) && Near( 0.0f, result.blend[ 0 ] ) && Near( 0.0f, result.blend[ 1 ] ) && Near( 0.2f, result.blend[ 2 ], 1e-3f ) );
        // starting at frame 4 the loop is over the second row
        settings.subUvStart = 4.0f;
        CMeshParticleTransform::Compute( settings, input, result );
        ASSERT_TRUE( Near( 0.75f, result.uvRect[ 0 ] ) && Near( 0.5f, result.uvRect[ 1 ] ) && Near( 0.0f, result.blend[ 0 ] ) && Near( 0.5f, result.blend[ 1 ] ) );
        ASSERT_TRUE( 6 == settings.GetInstanceTexCoordCount() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MeshParticles: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh particle transform: the random values of a particle are stable for its life and differ between particles" )
    try
    {
        Ogre::Particle a, b;
        SMeshParticleInput first, again, other;
        first.SetRandomsOf( &a );
        again.SetRandomsOf( &a );
        other.SetRandomsOf( &b );
        ASSERT_TRUE( first.entryRandom == again.entryRandom && first.scaleRandom[ 1 ] == again.scaleRandom[ 1 ] && first.startRotationRandom[ 2 ] == again.startRotationRandom[ 2 ] );
        ASSERT_TRUE( first.entryRandom != other.entryRandom && first.scaleRandom[ 0 ] != other.scaleRandom[ 0 ] );
        ASSERT_TRUE( first.entryRandom >= 0.0f && first.entryRandom <= 1.0f && first.rotationRateRandom[ 0 ] != first.rotationRateRandom[ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh particle renderer: the script parameters fill the settings and read back; a bad entry is refused" )
    try
    {
        CMeshParticleRenderer renderer( "script" );
        ASSERT_TRUE( renderer.setParameter( "reference_size", "1.732" ) );
        ASSERT_TRUE( renderer.setParameter( "mesh", "rock.mesh 1 scale 40 40 80 rotation 0.7071068 0 0 0.7071068 pivot 0 0 3.7" ) );
        ASSERT_TRUE( renderer.setParameter( "mesh", "stone.mesh 3 materials m0 - m2" ) );
        ASSERT_TRUE( renderer.setParameter( "facing", "velocity" ) );
        ASSERT_TRUE( renderer.setParameter( "facing_axis", "0 0 1" ) );
        ASSERT_TRUE( renderer.setParameter( "locked_axis", "0 1 0 world" ) );
        ASSERT_TRUE( renderer.setParameter( "scale_min", "0.5 0.5 0.5" ) );
        ASSERT_TRUE( renderer.setParameter( "scale_max", "2 2 2" ) );
        ASSERT_TRUE( renderer.setParameter( "scale_uniform", "false" ) );
        ASSERT_TRUE( renderer.setParameter( "rotation_rate_min", "0 0 90" ) );
        ASSERT_TRUE( renderer.setParameter( "rotation_order", "yxz" ) );
        ASSERT_TRUE( renderer.setParameter( "sub_uv", "4 2 blend" ) );
        ASSERT_TRUE( renderer.setParameter( "sub_uv_frames_per_life", "8" ) );
        ASSERT_TRUE( renderer.setParameter( "sort", "view_depth" ) );
        ASSERT_TRUE( renderer.setParameter( "max_camera_distance", "80" ) );
        ASSERT_TRUE( renderer.setParameter( "lod_level", "2" ) );
        ASSERT_TRUE( renderer.setParameter( "material_override_per_submesh", "a - c" ) );
        const SMeshParticleSettings& s = static_cast< const CMeshParticleRenderer& >( renderer ).GetSettings();
        ASSERT_TRUE( Near( 1.732f, s.referenceSize, 1e-3f ) && 2 == s.entries.size() && "rock.mesh" == s.entries[ 0 ].mesh && Near( 1.0f, s.entries[ 0 ].weight ) && Near( 3.0f, s.entries[ 1 ].weight ) );
        ASSERT_TRUE( Near( 80.0f, s.entries[ 0 ].scale.z ) && Near( 3.7f, s.entries[ 0 ].pivot.z ) && Near( 0.7071068f, s.entries[ 0 ].rotation.w, 1e-5f ) && Near( 0.0f, s.entries[ 0 ].rotation.x, 1e-5f ) && Near( 0.7071068f, s.entries[ 0 ].rotation.z, 1e-5f ) );
        ASSERT_TRUE( 3 == s.entries[ 1 ].materials.size() && "m0" == s.entries[ 1 ].materials[ 0 ] && s.entries[ 1 ].materials[ 1 ].empty() && "m2" == s.entries[ 1 ].materials[ 2 ] && s.entries[ 0 ].materials.empty() );
        ASSERT_TRUE( MESHFACING_VELOCITY == s.facing && Near( 1.0f, s.facingAxis.z ) && s.lockedAxisEnabled && s.lockedAxisWorld && Near( 1.0f, s.lockedAxis.y ) );
        ASSERT_TRUE( !s.scaleUniform && Near( 2.0f, s.scaleMax.y ) && Near( 90.0f, s.rotationRateMin.z ) && MESHEULER_YXZ == s.rotationOrder );
        ASSERT_TRUE( 4 == s.subUvColumns && 2 == s.subUvRows && s.subUvBlend && Near( 8.0f, s.subUvFramesPerLife ) && MESHSORT_VIEW_DEPTH == s.sort );
        ASSERT_TRUE( Near( 80.0f, s.maxCameraDistance ) && 2 == s.lodLevel && 3 == s.overrideMaterials.size() && "a" == s.overrideMaterials[ 0 ] && s.overrideMaterials[ 1 ].empty() && "c" == s.overrideMaterials[ 2 ] );
        ASSERT_TRUE( "velocity" == renderer.getParameter( "facing" ) && "yxz" == renderer.getParameter( "rotation_order" ) && "rock.mesh" == renderer.getParameter( "mesh" ) );
        // entries that do not parse are not added
        ASSERT_FALSE( renderer.AddMeshEntry( "" ) );
        ASSERT_FALSE( renderer.AddMeshEntry( "x.mesh scale 1 2" ) );
        ASSERT_FALSE( renderer.AddMeshEntry( "x.mesh bogus" ) );
        ASSERT_TRUE( 2 == static_cast< const CMeshParticleRenderer& >( renderer ).GetSettings().entries.size() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MeshParticles: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "Mesh particle renderer: the Ogre systems with the OpenGL 3+ render system, a headless window and the shader generator" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpRenderOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "MeshParticles tests: " << e.getFullDescription() );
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
    {
        GUCEF_TESTFW_TESTCASE( "Mesh particle renderer: one draw call per submesh with the instances of all particles; without instance data one copy of the mesh per particle; the pixels match the CPU projection" )
        try
        {
            MakeCubeMesh();
            MakeWhiteMaterial();
            Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( WhiteMaterial, RenderTestGroup );
            ASSERT_TRUE( !!material );

            // three particles: a big one at the centre turned 45 degrees about Z, a small one on each side
            std::vector< Ogre::Particle* > particles;
            particles.push_back( MakeParticle( 0.0f, 0.0f, 0.0f, 2.0f, 1.0f, 2.0f ) );
            particles.push_back( MakeParticle( -2.5f, 1.5f, 0.0f, 1.0f, 0.0f, 2.0f ) );
            particles.push_back( MakeParticle( 2.5f, -1.5f, 0.0f, 1.0f, 0.0f, 2.0f ) );

            for ( unsigned int pass=0; pass<2; ++pass )
            {
                const bool isCpu = 1 == pass;
                CLookTestScene scene( isCpu ? "MeshParticlesCpu" : "MeshParticlesInstanced" );
                CMeshParticleRenderer renderer( "particles" );
                renderer.SetForceCpuExpansion( isCpu );
                renderer.SetResourceGroup( RenderTestGroup );
                renderer.setParameter( "reference_size", "1" );
                renderer.setParameter( "mesh", CubeName );
                renderer.setParameter( "material_override", WhiteMaterial );
                // the first particle turns 45 degrees about Z over its age of 1 second; the others are turned by their rate times 0 seconds
                renderer.setParameter( "rotation_rate_min", "0 0 45" );
                renderer.setParameter( "rotation_rate_max", "0 0 45" );
                renderer.setKeepParticlesInLocalSpace( false );
                CHost host( renderer, particles );
                Ogre::SceneNode* node = scene.sceneManager->getRootSceneNode()->createChildSceneNode();
                node->attachObject( &host );
                renderer._notifyAttached( node );
                scene.Draw( GUCEF_NULL );

                ASSERT_TRUE( 1 == renderer.GetBatchCount() );
                const CMeshParticleBatch* batch = renderer.GetBatch( 0 );
                ASSERT_TRUE( GUCEF_NULL != batch && 3 == batch->GetInstanceCount() && 3 == renderer.GetDrawnCount() && 0 == renderer.GetRefusedEntryCount() );
                if ( GUCEF_NULL != batch )
                {
                    ASSERT_TRUE( batch->IsCpuExpanded() == isCpu );
                    Ogre::RenderOperation op;
                    const_cast< CMeshParticleBatch* >( batch )->getRenderOperation( op );
                    if ( isCpu )
                        ASSERT_TRUE( 24 == op.vertexData->vertexCount && 108 == op.indexData->indexCount && 1 == op.numberOfInstances );
                    else
                        ASSERT_TRUE( 8 == op.vertexData->vertexCount && 36 == op.indexData->indexCount && 3 == op.numberOfInstances );
                }

                // the CPU reference: the transform of every particle, the corners projected, the pixels inside and outside the hull
                SMeshParticleSettings settings = renderer.GetSettings();
                GUCEF::vector< SMeshParticleResult > results;
                for ( size_t i=0; i<particles.size(); ++i )
                {
                    SMeshParticleInput input;
                    input.position = particles[ i ]->mPosition;
                    input.width = particles[ i ]->mWidth;
                    input.age = particles[ i ]->mTotalTimeToLive - particles[ i ]->mTimeToLive;
                    input.totalLife = particles[ i ]->mTotalTimeToLive;
                    input.SetRandomsOf( particles[ i ] );
                    SMeshParticleResult result;
                    CMeshParticleTransform::Compute( settings, input, result );
                    results.push_back( result );
                }
                bool matches = false;
                UInt32 checked = 0;
                CompareWithReference( results, scene, matches, checked );
                ASSERT_TRUE( matches && checked > 3000 );
                // the turned centre particle: the corner of the diamond reaches the pixel (49,32); the square would not
                ASSERT_TRUE( scene.Byte( 49, 32, 0 ) > 200 && scene.Byte( 32, 45, 0 ) > 200 && scene.Byte( 43, 43, 0 ) < 55 );
                // the left small particle sits at pixel x 32 - 2.5 * 32 / ( 5 tan 30 ): about 4.4 off the centre in the image
                ASSERT_TRUE( scene.Byte( 4, 4, 0 ) < 55 && scene.Byte( 60, 60, 0 ) < 55 );

                node->detachObject( &host );
            }
            for ( size_t i=0; i<particles.size(); ++i )
                delete particles[ i ];
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MeshParticles: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "Mesh particle renderer: camera distances cull, the sort orders the instances, a mesh without room for the instance data is refused" )
        try
        {
            std::vector< Ogre::Particle* > particles;
            particles.push_back( MakeParticle( 0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 2.0f ) );      // 5 metres from the camera
            particles.push_back( MakeParticle( 0.0f, 0.0f, -50.0f, 1.0f, 1.5f, 2.0f ) );    // 55 metres
            CLookTestScene scene( "MeshParticlesCulling" );
            CMeshParticleRenderer renderer( "culling" );
            renderer.SetResourceGroup( RenderTestGroup );
            renderer.setParameter( "mesh", CubeName );
            renderer.setParameter( "material_override", WhiteMaterial );
            renderer.setParameter( "max_camera_distance", "30" );
            CHost host( renderer, particles );
            Ogre::SceneNode* node = scene.sceneManager->getRootSceneNode()->createChildSceneNode();
            node->attachObject( &host );
            renderer._notifyAttached( node );
            scene.Draw( GUCEF_NULL );
            ASSERT_TRUE( 1 == renderer.GetDrawnCount() && 1 == renderer.GetCulledCount() );
            renderer.setParameter( "max_camera_distance", "0" );
            renderer.setParameter( "min_camera_distance", "10" );
            scene.Draw( GUCEF_NULL );
            ASSERT_TRUE( 1 == renderer.GetDrawnCount() && 1 == renderer.GetCulledCount() );
            renderer.setParameter( "min_camera_distance", "0" );
            scene.Draw( GUCEF_NULL );
            ASSERT_TRUE( 2 == renderer.GetDrawnCount() && 0 == renderer.GetCulledCount() );

            // a mesh that is not there is refused and counted, nothing is drawn
            CMeshParticleRenderer missing( "missing" );
            missing.SetResourceGroup( RenderTestGroup );
            missing.setParameter( "mesh", "pluginglueOGRE_TestApp/NoSuchMesh.mesh" );
            Ogre::RenderQueue queue;
            missing._updateRenderQueue( &queue, particles, false );
            ASSERT_TRUE( 0 == missing.GetBatchCount() && 1 <= missing.GetRefusedEntryCount() );
            node->detachObject( &host );
            for ( size_t i=0; i<particles.size(); ++i )
                delete particles[ i ];
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MeshParticles: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
        GUCEF_TESTFW_TESTCASE( "Mesh particle layers: the player loads the meshes a particle layer lists, from the resource group that holds the file, when it preloads an effect, and names a mesh that is not there" )
        try
        {
            // a cooked style mesh file in a directory of its own, in a group of its own
            const char* const folder = "p11_preload_meshes";
            const char* const group = "pluginglueOGRE_TestApp/PreloadMeshes";
            const char* const meshName = "preload_debris.mesh";
            ASSERT_TRUE( CORE::CreateDirs( folder ) );
            Ogre::MeshPtr cube = MakeCubeMesh( meshName );
            {
                Ogre::MeshSerializer serializer;
                serializer.exportMesh( cube.get(), CORE::CString( folder ) + "/" + meshName );
            }
            Ogre::MeshManager::getSingleton().remove( cube->getHandle() );
            cube.reset();
            // the group reads the file through the archive of the application that holds files in memory
            CORE::CDynamicBuffer* content = GUCEF_NEW CORE::CDynamicBuffer( true );
            ASSERT_TRUE( content->LoadContentFromFile( CORE::CString( folder ) + "/" + meshName ) && content->GetDataSize() > 100 );
            CORE::IOAccessPtr resource( GUCEF_NEW CORE::CDynamicBufferAccess( content, true ) );
            Ogre::Archive* archive = Ogre::ArchiveManager::getSingleton().load( "cookedmeshes", "GucefIOAccess", true );
            PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive* memory = PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive::FromArchive( archive, "GucefIOAccess" );
            ASSERT_TRUE( GUCEF_NULL != memory && memory->AddResource( meshName, resource ) );
            Ogre::ResourceGroupManager::getSingleton().createResourceGroup( group );
            Ogre::ResourceGroupManager::getSingleton().addResourceLocation( "cookedmeshes", "GucefIOAccess", group, true );

            SFX::CEffectDefinition definition;
            definition.m_id = "fx/debris";
            definition.m_duration = 1.0f;
            SFX::SEffectLayer layer;
            layer.name = "debris";
            layer.kind = SFX::EFFECTLAYERKIND_PARTICLE;
            layer.particleTemplate = "pluginglueOGRE_TestApp/NoSuchTemplate";
            layer.meshes.push_back( meshName );
            definition.m_layers.push_back( layer );
            SFX::CEffectDefinition gone = definition;
            gone.m_id = "fx/gone";
            gone.m_layers[ 0 ].meshes.push_back( "preload_missing.mesh" );

            CLookTestScene scene( "PreloadMeshes" );
            SFX::CEffectLibrary library;
            ASSERT_TRUE( library.Add( definition ) && library.Add( gone ) );
            CEffectPlayer player;
            ASSERT_TRUE( player.Initialize( scene.sceneManager, &library ) );

            CORE::CString::StringVector missing;
            ASSERT_TRUE( player.PreloadMeshes( "fx/debris", &missing ) && missing.empty() );
            Ogre::MeshPtr loaded = Ogre::MeshManager::getSingleton().getByName( meshName, group );
            ASSERT_TRUE( !!loaded && loaded->isLoaded() && 1 == loaded->getNumSubMeshes() && 8 == loaded->getSubMesh( 0 )->vertexData->vertexCount );

            // a mesh that is not in any group is named, the one that is there loads
            ASSERT_FALSE( player.PreloadMeshes( "fx/gone", &missing ) );
            ASSERT_TRUE( 1 == missing.size() && "preload_missing.mesh" == missing[ 0 ] );
            ASSERT_FALSE( player.PreloadMeshes( "fx/unknown", &missing ) );
            ASSERT_TRUE( 1 == missing.size() );
            loaded.reset();
            player.Shutdown();

            // without a preload the renderer loads the file from the group that holds it, not from the group of its material
            Ogre::MeshManager::getSingleton().remove( meshName, group );
            ASSERT_TRUE( Ogre::MeshManager::getSingleton().getByName( meshName, group ).isNull() );
            std::vector< Ogre::Particle* > particles;
            particles.push_back( MakeParticle( 0.0f, 0.0f, 0.0f, 2.0f, 0.0f, 2.0f ) );
            {
                CMeshParticleRenderer renderer( "particles" );
                renderer.SetResourceGroup( RenderTestGroup );
                renderer.setParameter( "reference_size", "1" );
                renderer.setParameter( "mesh", meshName );
                renderer.setParameter( "material_override", WhiteMaterial );
                renderer.setKeepParticlesInLocalSpace( false );
                CHost host( renderer, particles );
                Ogre::SceneNode* node = scene.sceneManager->getRootSceneNode()->createChildSceneNode();
                node->attachObject( &host );
                renderer._notifyAttached( node );
                scene.Draw( GUCEF_NULL );
                ASSERT_TRUE( 1 == renderer.GetBatchCount() && 1 == renderer.GetDrawnCount() && 0 == renderer.GetRefusedEntryCount() );
                node->detachObject( &host );
            }
            delete particles[ 0 ];
            Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( group );
            CORE::DeleteFile( CORE::CString( folder ) + "/" + meshName );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "MeshParticles: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }
    TearDownRenderOgre();
}
