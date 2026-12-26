/*
 *  animpluginOGRENEXT_TestApp: tests of the GUCEF plugin joining gucefANIMATION and Ogre-Next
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
#include <string.h>

#include "OgreBitwise.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbs.h"
#include "OgreImage2.h"
#include "OgreMatrix3.h"
#include "OgreMeshManager2.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSubMesh2.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "Vao/OgreVaoManager.h"


#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#include "animpluginOGRE_COgreClipImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLIPIMPORTER_H ? */

#include "TestOgreNextAnimRigFixture.h"
#include "TestOgreNextCrowdArticle.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ANIMATION;
using namespace GUCEF::ANIMPLUGINOGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 Pi = 3.14159265f;
const char* const ClipNames[ CCrowdArticle::ClipCount ] = { "Rest", "Stride", "Reach" };
const Float32 ClipDurations[ CCrowdArticle::ClipCount ] = { 2.0f, 1.0f, 0.8f };
const UInt32 KeyIntervals = 12;

/** The bones of the body; four chains of three follow for each hand */
enum EBone
{
    BONE_HIP = 0,
    BONE_SPINE,
    BONE_CHEST,
    BONE_HEAD,
    BONE_LEG_L,
    BONE_SHIN_L,
    BONE_FOOT_L,
    BONE_LEG_R,
    BONE_SHIN_R,
    BONE_FOOT_R,
    BONE_ARM_L,
    BONE_FOREARM_L,
    BONE_HAND_L,
    BONE_ARM_R,
    BONE_FOREARM_R,
    BONE_HAND_R,
    BONE_FINGERS
};

const Int32 BodyParents[ BONE_FINGERS ] = { -1, BONE_HIP, BONE_SPINE, BONE_CHEST, BONE_HIP, BONE_LEG_L, BONE_SHIN_L, BONE_HIP, BONE_LEG_R, BONE_SHIN_R,
                                            BONE_CHEST, BONE_ARM_L, BONE_FOREARM_L, BONE_CHEST, BONE_ARM_R, BONE_FOREARM_R };

/** Joint x, y, z, end x, y, z, radius at the joint and at the end */
const Float32 Body[ BONE_FINGERS ][ 8 ] = {
    { 0.0f, 0.95f, 0.0f, 0.0f, 1.12f, 0.0f, 0.16f, 0.15f },
    { 0.0f, 1.08f, 0.0f, 0.0f, 1.28f, 0.0f, 0.14f, 0.16f },
    { 0.0f, 1.22f, 0.0f, 0.0f, 1.50f, 0.0f, 0.17f, 0.17f },
    { 0.0f, 1.50f, 0.0f, 0.0f, 1.80f, 0.02f, 0.09f, 0.13f },
    { 0.10f, 0.95f, 0.0f, 0.11f, 0.50f, 0.01f, 0.10f, 0.07f },
    { 0.11f, 0.50f, 0.01f, 0.12f, 0.08f, -0.02f, 0.075f, 0.05f },
    { 0.12f, 0.08f, -0.04f, 0.13f, 0.05f, 0.18f, 0.05f, 0.045f },
    { -0.10f, 0.95f, 0.0f, -0.11f, 0.50f, 0.01f, 0.10f, 0.07f },
    { -0.11f, 0.50f, 0.01f, -0.12f, 0.08f, -0.02f, 0.075f, 0.05f },
    { -0.12f, 0.08f, -0.04f, -0.13f, 0.05f, 0.18f, 0.05f, 0.045f },
    { 0.19f, 1.42f, 0.0f, 0.36f, 1.18f, 0.0f, 0.07f, 0.055f },
    { 0.36f, 1.18f, 0.0f, 0.50f, 0.95f, 0.05f, 0.055f, 0.04f },
    { 0.50f, 0.95f, 0.05f, 0.55f, 0.87f, 0.07f, 0.045f, 0.045f },
    { -0.19f, 1.42f, 0.0f, -0.36f, 1.18f, 0.0f, 0.07f, 0.055f },
    { -0.36f, 1.18f, 0.0f, -0.50f, 0.95f, 0.05f, 0.055f, 0.04f },
    { -0.50f, 0.95f, 0.05f, -0.55f, 0.87f, 0.07f, 0.045f, 0.045f } };

/** Rings and segments of the tubes of the body and of the fingers; no fingers without any */
const UInt32 Tubes[ CCrowdArticle::LevelCount ][ 4 ] = { { 18, 16, 5, 4 }, { 9, 9, 2, 3 }, { 5, 6, 0, 0 }, { 4, 4, 0, 0 } };

/*-------------------------------------------------------------------------*/

Int32
GetParent( UInt32 bone )
{GUCEF_TRACE;

    if ( bone < BONE_FINGERS )
        return BodyParents[ bone ];
    const UInt32 finger = bone - BONE_FINGERS;
    return 0 != finger % 3 ? (Int32) bone - 1 : ( finger < 12 ? BONE_HAND_L : BONE_HAND_R );
}

/*-------------------------------------------------------------------------*/

/** The orientation of a bone in the space of the model when bound: the arms have one of their own */
Ogre::Quaternion
GetBindOrientation( UInt32 bone )
{GUCEF_TRACE;

    const Int32 parent = GetParent( bone );
    if ( BONE_ARM_L == bone )
        return Ogre::Quaternion( Ogre::Degree( 35.0f ), Ogre::Vector3::UNIT_Z );
    if ( BONE_ARM_R == bone )
        return Ogre::Quaternion( Ogre::Degree( -35.0f ), Ogre::Vector3::UNIT_Z );
    return parent < 0 ? Ogre::Quaternion::IDENTITY : GetBindOrientation( (UInt32) parent );
}

/*-------------------------------------------------------------------------*/

/** The rotation of a bone from its bound one, about axes of the model */
Ogre::Quaternion
GetClipRotation( UInt32 clip, UInt32 bone, Float32 part )
{GUCEF_TRACE;

    const Float32 wave = sinf( part * 2.0f * Pi );
    Float32 pitch = 0.0f, yaw = 0.0f;
    if ( 0 == clip )
    {
        if ( BONE_SPINE == bone || BONE_CHEST == bone )
            pitch = 3.0f * wave;
        else if ( BONE_HEAD == bone )
            yaw = 12.0f * wave;
        else if ( bone >= BONE_FINGERS )
            pitch = -10.0f - 6.0f * wave;
    }
    else if ( 1 == clip )
    {
        const Float32 lagging = sinf( part * 2.0f * Pi - 0.9f );
        switch ( bone )
        {
            case BONE_LEG_L: { pitch = -32.0f * wave; break; }
            case BONE_LEG_R: { pitch = 32.0f * wave; break; }
            case BONE_SHIN_L: { pitch = 28.0f + 26.0f * lagging; break; }
            case BONE_SHIN_R: { pitch = 28.0f - 26.0f * lagging; break; }
            case BONE_ARM_L: { pitch = 30.0f * wave; break; }
            case BONE_ARM_R: { pitch = -30.0f * wave; break; }
            case BONE_FOREARM_L:
            case BONE_FOREARM_R: { pitch = -35.0f; break; }
            case BONE_CHEST: { yaw = 8.0f * wave; pitch = 5.0f; break; }
            default: { pitch = bone >= BONE_FINGERS ? -20.0f : 0.0f; break; }
        }
    }
    else
    {
        const Float32 reach = sinf( part * Pi );
        if ( BONE_ARM_L == bone || BONE_ARM_R == bone )
            pitch = -110.0f * reach;
        else if ( BONE_CHEST == bone )
            pitch = 20.0f * reach;
    }
    return Ogre::Quaternion( Ogre::Degree( yaw ), Ogre::Vector3::UNIT_Y ) * Ogre::Quaternion( Ogre::Degree( pitch ), Ogre::Vector3::UNIT_X );
}

/*-------------------------------------------------------------------------*/

/** A vertex with the elements of a cooked mesh */
struct SVertex      // a memory layout
{
    Float32 position[ 3 ];
    Ogre::int16 axes[ 4 ];
    UInt8 bones[ 4 ];
    UInt8 weights[ 4 ];
    Float32 uv[ 2 ];
};

/*-------------------------------------------------------------------------*/

void
SetAxes( const Ogre::Vector3& normal, const Ogre::Vector3& tangent, Ogre::int16* target )
{GUCEF_TRACE;

    Ogre::Matrix3 axes;
    axes.SetColumn( 0, normal );
    axes.SetColumn( 1, tangent );
    axes.SetColumn( 2, normal.crossProduct( tangent ) );
    Ogre::Quaternion rotation( axes );
    rotation.normalise();
    if ( rotation.w < 0.0f )
        rotation = -rotation;
    if ( rotation.w < 1.0f / 32767.0f )
        rotation.w = 1.0f / 32767.0f;
    target[ 0 ] = Ogre::Bitwise::floatToSnorm16( rotation.x );
    target[ 1 ] = Ogre::Bitwise::floatToSnorm16( rotation.y );
    target[ 2 ] = Ogre::Bitwise::floatToSnorm16( rotation.z );
    target[ 3 ] = Ogre::Bitwise::floatToSnorm16( rotation.w );
}

/*-------------------------------------------------------------------------*/

/** A closed tube whose joint end follows the parent bone in part */
void
AddTube( UInt32 bone, const Ogre::Vector3& joint, const Ogre::Vector3& end, Float32 radius0, Float32 radius1, UInt32 rings, UInt32 segments,
         GUCEF::vector< SVertex >& vertices, GUCEF::vector< UInt16 >& indices )
{GUCEF_TRACE;

    const UInt32 first = (UInt32) vertices.size();
    const Ogre::Vector3 along = end - joint;
    const Float32 length = along.length();
    const Ogre::Vector3 axis = along / length;
    const Ogre::Vector3 side = fabsf( axis.z ) < 0.9f ? axis.crossProduct( Ogre::Vector3::UNIT_Z ).normalisedCopy() : axis.crossProduct( Ogre::Vector3::UNIT_Y ).normalisedCopy();
    const Ogre::Vector3 other = axis.crossProduct( side );
    // the area of a cross section is the same with fewer segments
    const Float32 angle = 2.0f * Pi / (Float32) segments;
    const Float32 wider = sqrtf( angle / sinf( angle ) );
    const Int32 parent = GetParent( bone );
    for ( UInt32 r=0; r<=rings; ++r )
    {
        const Float32 turn = Pi * (Float32) r / (Float32) rings;
        const Float32 place = 0.5f - 0.5f * cosf( turn );
        const Float32 bulge = sqrtf( fabsf( sinf( turn ) ) );
        const Float32 widest = radius0 + ( radius1 - radius0 ) * place;
        const Float32 radius = widest * bulge * wider;
        // the slope of the profile between two close places
        const Float32 step = 0.02f;
        const Float32 turnA = turn > step ? turn - step : 0.0f, turnB = turn < Pi - step ? turn + step : Pi;
        const Float32 rise = widest * ( sqrtf( fabsf( sinf( turnB ) ) ) - sqrtf( fabsf( sinf( turnA ) ) ) );
        const Float32 run = ( length + radius0 + radius1 ) * 0.5f * ( cosf( turnA ) - cosf( turnB ) );
        const Ogre::Vector3 centre = joint - axis * radius0 * 0.5f + axis * ( length + ( radius0 + radius1 ) * 0.5f ) * place;
        const Float32 inPart = place * 4.0f < 1.0f ? place * 4.0f : 1.0f;
        const UInt8 parentWeight = parent < 0 ? 0 : (UInt8) ( 127.0f * ( 1.0f - inPart ) );
        for ( UInt32 s=0; s<=segments; ++s )
        {
            const Float32 around = angle * (Float32) s;
            const Ogre::Vector3 out = side * cosf( around ) + other * sinf( around );
            Ogre::Vector3 normal = out * run - axis * rise;
            if ( 0 == r )
                normal = -axis;
            else if ( rings == r )
                normal = axis;
            normal.normalise();
            Ogre::Vector3 tangent = other * cosf( around ) - side * sinf( around );
            SVertex vertex;
            memset( &vertex, 0, sizeof( vertex ) );
            const Ogre::Vector3 position = centre + out * radius;
            vertex.position[ 0 ] = position.x;
            vertex.position[ 1 ] = position.y;
            vertex.position[ 2 ] = position.z;
            SetAxes( normal, tangent, vertex.axes );
            vertex.bones[ 0 ] = (UInt8) bone;
            vertex.bones[ 1 ] = (UInt8) ( parent < 0 ? 0 : parent );
            vertex.weights[ 0 ] = (UInt8) ( 255 - parentWeight );
            vertex.weights[ 1 ] = parentWeight;
            vertex.uv[ 0 ] = (Float32) s / (Float32) segments;
            vertex.uv[ 1 ] = place;
            vertices.push_back( vertex );
        }
    }
    for ( UInt32 r=0; r<rings; ++r )
        for ( UInt32 s=0; s<segments; ++s )
        {
            const UInt16 a = (UInt16) ( first + r * ( segments + 1 ) + s ), b = (UInt16) ( a + 1 );
            const UInt16 c = (UInt16) ( a + segments + 1 ), d = (UInt16) ( c + 1 );
            const UInt16 corners[ 6 ] = { a, b, c, b, d, c };
            // the first and the last ring are points
            for ( UInt32 i=0 == r ? 3 : 0; i<( rings - 1 == r ? 3u : 6u ); ++i )
                indices.push_back( corners[ i ] );
        }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCrowdArticle::CCrowdArticle( void )
    : m_kind( 0 )
    , m_skeleton()
    , m_definition()
    , m_mesh()
    , m_datablock( GUCEF_NULL )
{GUCEF_TRACE;

    m_textures[ 0 ] = m_textures[ 1 ] = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CCrowdArticle::~CCrowdArticle()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

const char*
CCrowdArticle::GetClipName( UInt32 clip )
{GUCEF_TRACE;

    return ClipNames[ clip ];
}

/*-------------------------------------------------------------------------*/

Float32
CCrowdArticle::GetClipDuration( UInt32 clip )
{GUCEF_TRACE;

    return ClipDurations[ clip ];
}

/*-------------------------------------------------------------------------*/

Float32
CCrowdArticle::GetScreenShare( UInt32 level )
{GUCEF_TRACE;

    static const Float32 shares[ LevelCount ] = { 1.0f, 0.02f, 0.004f, 0.0003f };
    return shares[ level ];
}

/*-------------------------------------------------------------------------*/

UInt32
CCrowdArticle::GetTriangleCount( const Ogre::MeshPtr& mesh, UInt32 level )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( unsigned s=0; s<mesh->getNumSubMeshes(); ++s )
        count += (UInt32) mesh->getSubMesh( s )->mVao[ Ogre::VpNormal ][ level ]->getPrimitiveCount() / 3;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CCrowdArticle::Create( UInt32 kind, UInt32 firstLevel, UInt32 lastLevel )
{GUCEF_TRACE;

    Destroy();
    static UInt32 counter = 0;
    const CORE::CString name = "animpluginOGRENEXT_TestApp/crowd/" + CORE::ToString( ++counter );
    const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
    m_kind = kind;

    const Float32 taller = 0.85f + 0.3f * fmodf( (Float32) kind * 0.618f, 1.0f );
    const Float32 wider = 0.8f + 0.6f * fmodf( (Float32) kind * 0.382f, 1.0f );
    for ( UInt32 b=0; b<BoneCount; ++b )
    {
        if ( b < BONE_FINGERS )
        {
            m_joints[ b ] = Ogre::Vector3( Body[ b ][ 0 ] * wider, Body[ b ][ 1 ] * taller, Body[ b ][ 2 ] );
            m_ends[ b ] = Ogre::Vector3( Body[ b ][ 3 ] * wider, Body[ b ][ 4 ] * taller, Body[ b ][ 5 ] );
            continue;
        }
        const UInt32 finger = b - BONE_FINGERS;
        const Ogre::Vector3 palm = m_ends[ finger < 12 ? BONE_HAND_L : BONE_HAND_R ];
        const Ogre::Vector3 down( finger < 12 ? 0.012f : -0.012f, -0.03f, 0.0f );
        m_joints[ b ] = 0 == finger % 3 ? palm + Ogre::Vector3( 0.0f, 0.0f, -0.03f + 0.02f * (Float32) ( finger % 12 / 3 ) ) : m_ends[ b - 1 ];
        m_ends[ b ] = m_joints[ b ] + down;
    }

    MakeSkeleton( name );
    CSkeletonDefinition* imported = GUCEF_NEW CSkeletonDefinition();
    m_definition = ShareConst( imported );
    if ( !COgreSkeletonImporter::Import( *m_skeleton, *imported ) )
        return false;
    MakeDatablock( name );

    m_mesh = Ogre::MeshManager::getSingleton().createManual( ( name + "/mesh" ).STL_String(), group );
    Ogre::SubMesh* part = m_mesh->createSubMesh();
    part->setMaterialName( ( name + "/material" ).STL_String() );
    Ogre::Mesh::LodValueArray& values = const_cast< Ogre::Mesh::LodValueArray& >( *m_mesh->_getLodValueArray() );
    const Float32 baseValue = values.empty() ? -1.0e30f : values[ 0 ];
    values.clear();
    for ( UInt32 l=firstLevel; l<=lastLevel; ++l )
    {
        part->mVao[ Ogre::VpNormal ].push_back( MakeLevel( l ) );
        values.push_back( l == firstLevel ? baseValue : -GetScreenShare( l ) );
    }
    part->_prepareForShadowMapping( false );
    for ( UInt32 b=0; b<BoneCount; ++b )
        part->mBlendIndexToBoneIndexMap.push_back( (unsigned short) b );
    m_mesh->_setBounds( Ogre::Aabb( Ogre::Vector3( 0.0f, 0.95f, 0.0f ), Ogre::Vector3( 1.0f, 1.1f, 1.0f ) ), false );
    m_mesh->_setBoundingSphereRadius( 1.2f );
    m_mesh->setToLoaded();
    m_mesh->_notifySkeleton( m_skeleton );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCrowdArticle::Destroy( void )
{GUCEF_TRACE;

    if ( m_mesh )
        Ogre::MeshManager::getSingleton().remove( m_mesh );
    m_mesh.reset();
    if ( GUCEF_NULL != m_datablock )
        m_datablock->getCreator()->destroyDatablock( m_datablock->getName() );
    m_datablock = GUCEF_NULL;
    for ( UInt32 t=0; t<2; ++t )
    {
        if ( GUCEF_NULL != m_textures[ t ] )
            Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->destroyTexture( m_textures[ t ] );
        m_textures[ t ] = GUCEF_NULL;
    }
    m_definition = TSkeletonDefinitionPtr();
    if ( m_skeleton )
        OgreV1Names::TOgreV1SkeletonManager::getSingletonPtr()->remove( m_skeleton );
    m_skeleton.reset();
}

/*-------------------------------------------------------------------------*/

void
CCrowdArticle::MakeSkeleton( const CORE::CString& name )
{GUCEF_TRACE;

    m_skeleton = OgreV1Names::TOgreV1SkeletonManager::getSingletonPtr()->create( ( name + "/skeleton" ).STL_String(), PLUGINGLUE::OGRENEXTCOMMON::GetOgreV1InternalResourceGroupName(), true );
    OgreV1Names::TOgreV1Bone* bones[ BoneCount ];
    for ( UInt32 b=0; b<BoneCount; ++b )
    {
        const Int32 parent = GetParent( b );
        bones[ b ] = m_skeleton->createBone( ( "bone" + CORE::ToString( b ) ).STL_String(), (unsigned short) b );
        const Ogre::Quaternion parentOrientation = parent < 0 ? Ogre::Quaternion::IDENTITY : GetBindOrientation( (UInt32) parent );
        const Ogre::Vector3 parentJoint = parent < 0 ? Ogre::Vector3::ZERO : m_joints[ parent ];
        bones[ b ]->setPosition( parentOrientation.Inverse() * ( m_joints[ b ] - parentJoint ) );
        bones[ b ]->setOrientation( parentOrientation.Inverse() * GetBindOrientation( b ) );
        if ( parent >= 0 )
            bones[ parent ]->addChild( bones[ b ] );
    }
    m_skeleton->setBindingPose();

    for ( UInt32 c=0; c<ClipCount; ++c )
    {
        OgreV1Names::TOgreV1Animation* animation = m_skeleton->createAnimation( ClipNames[ c ], ClipDurations[ c ] );
        animation->setInterpolationMode( OgreV1Names::TOgreV1Animation::IM_LINEAR );
        animation->setRotationInterpolationMode( OgreV1Names::TOgreV1Animation::RIM_LINEAR );
        for ( UInt32 b=0; b<BoneCount; ++b )
        {
            OgreV1Names::TOgreV1NodeAnimationTrack* track = animation->createOldNodeTrack( (unsigned short) b );
            const Ogre::Quaternion bound = GetBindOrientation( b );
            for ( UInt32 k=0; k<=KeyIntervals; ++k )
            {
                const Float32 part = (Float32) k / (Float32) KeyIntervals;
                OgreV1Names::TOgreV1TransformKeyFrame* key = track->createNodeKeyFrame( part * ClipDurations[ c ] );
                key->setRotation( bound.Inverse() * GetClipRotation( c, b, part ) * bound );
                if ( BONE_HIP == b && 1 == c )
                    key->setTranslate( Ogre::Vector3( 0.0f, 0.03f * cosf( part * 4.0f * Pi ), 0.0f ) );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

Ogre::VertexArrayObject*
CCrowdArticle::MakeLevel( UInt32 level )
{GUCEF_TRACE;

    GUCEF::vector< SVertex > vertices;
    GUCEF::vector< UInt16 > indices;
    const Float32 wider = 0.85f + 0.4f * fmodf( (Float32) m_kind * 0.27f, 1.0f );
    for ( UInt32 b=0; b<BoneCount; ++b )
    {
        if ( b < BONE_FINGERS )
            AddTube( b, m_joints[ b ], m_ends[ b ], Body[ b ][ 6 ] * wider, Body[ b ][ 7 ] * wider, Tubes[ level ][ 0 ], Tubes[ level ][ 1 ], vertices, indices );
        else if ( 0 != Tubes[ level ][ 2 ] )
            AddTube( b, m_joints[ b ], m_ends[ b ], 0.009f, 0.008f, Tubes[ level ][ 2 ], Tubes[ level ][ 3 ], vertices, indices );
    }

    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_SHORT4_SNORM, Ogre::VES_NORMAL ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4, Ogre::VES_BLEND_INDICES ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4_NORM, Ogre::VES_BLEND_WEIGHTS ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
    Ogre::VaoManager* vaoManager = Ogre::Root::getSingleton().getRenderSystem()->getVaoManager();
    Ogre::VertexBufferPackedVec buffers;
    buffers.push_back( vaoManager->createVertexBuffer( elements, vertices.size(), Ogre::BT_IMMUTABLE, &vertices[ 0 ], false ) );
    Ogre::IndexBufferPacked* indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, indices.size(), Ogre::BT_IMMUTABLE, &indices[ 0 ], false );
    return vaoManager->createVertexArrayObject( buffers, indexBuffer, Ogre::OT_TRIANGLE_LIST );
}

/*-------------------------------------------------------------------------*/

void
CCrowdArticle::MakeDatablock( const CORE::CString& name )
{GUCEF_TRACE;

    const UInt32 size = 256;
    const Ogre::ColourValue base( 0.9f - 0.5f * fmodf( (Float32) m_kind * 0.618f, 1.0f ), 0.75f - 0.5f * fmodf( (Float32) m_kind * 0.31f, 1.0f ), 0.6f - 0.4f * fmodf( (Float32) m_kind * 0.17f, 1.0f ) );
    Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    for ( UInt32 t=0; t<2; ++t )
    {
        Ogre::Image2* image = OGRE_NEW Ogre::Image2();
        image->createEmptyImage( size, size, 1, Ogre::TextureTypes::Type2D, 0 == t ? Ogre::PFG_RGBA8_UNORM_SRGB : Ogre::PFG_RG8_SNORM, 9 );
        for ( UInt32 m=0; m<9; ++m )
        {
            Ogre::TextureBox box = image->getData( (Ogre::uint8) m );
            for ( UInt32 y=0; y<box.height; ++y )
                for ( UInt32 x=0; x<box.width; ++x )
                {
                    const Float32 u = ( (Float32) x + 0.5f ) / (Float32) box.width, v = ( (Float32) y + 0.5f ) / (Float32) box.height;
                    // the pattern fades where the texels of the smaller images do not show it
                    const Float32 fade = m < 4 ? 1.0f - 0.25f * (Float32) m : 0.0f;
                    if ( 0 == t )
                    {
                        const Float32 shade = 1.0f - 0.25f * fade * ( ( ( (UInt32) ( u * 8.0f ) + (UInt32) ( v * 8.0f ) ) & 1 ) != 0 ? 1.0f : 0.5f );
                        UInt8* texel = static_cast< UInt8* >( box.at( x, y, 0 ) );
                        for ( UInt32 c=0; c<3; ++c )
                            texel[ c ] = (UInt8) ( 255.0f * base[ c ] * shade );
                        texel[ 3 ] = 255;
                    }
                    else
                    {
                        Int8* texel = static_cast< Int8* >( box.at( x, y, 0 ) );
                        texel[ 0 ] = (Int8) ( 25.0f * fade * sinf( u * 32.0f * Pi ) );
                        texel[ 1 ] = (Int8) ( 25.0f * fade * sinf( v * 32.0f * Pi ) );
                    }
                }
        }
        // textures of a pool share a texture array, so that kinds do not need a draw of their own
        m_textures[ t ] = textures->createTexture( ( name + ( 0 == t ? "/colour" : "/normal" ) ).STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::AutomaticBatching, Ogre::TextureTypes::Type2D );
        m_textures[ t ]->setResolution( size, size );
        m_textures[ t ]->setPixelFormat( image->getPixelFormat() );
        m_textures[ t ]->setNumMipmaps( 9 );
        m_textures[ t ]->scheduleTransitionTo( Ogre::GpuResidency::Resident, image, true );
    }
    textures->waitForStreamingCompletion();

    Ogre::Hlms* hlms = Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS );
    const Ogre::String datablockName = ( name + "/material" ).STL_String();
    m_datablock = static_cast< Ogre::HlmsPbsDatablock* >( hlms->createDatablock( datablockName, datablockName, Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
    m_datablock->setTexture( Ogre::PBSM_DIFFUSE, m_textures[ 0 ] );
    m_datablock->setTexture( Ogre::PBSM_NORMAL, m_textures[ 1 ] );
    m_datablock->setRoughness( 0.8f );
}

/*-------------------------------------------------------------------------*/

bool
CCrowdArticle::AddClips( CCrowdClipBaker& baker ) const
{GUCEF_TRACE;

    for ( UInt32 c=0; c<ClipCount; ++c )
    {
        CAnimationClip* clip = GUCEF_NEW CAnimationClip();
        const TAnimationClipPtr clipPtr( ShareConst( clip ) );
        COgreClipImporter::SImportInfo info;
        CClipBinding binding;
        CORE::CString problem;
        if ( !COgreClipImporter::Import( *m_skeleton->getAnimation( ClipNames[ c ] ), *m_skeleton, *clip, m_definition.GetPointerAlways(), &info ) || !binding.Bind( clipPtr, m_definition ) ||
             !baker.AddClip( ClipNames[ c ], binding, c < 2, problem ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/
