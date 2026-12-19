/*
 *  assetcookerOGRE_TestApp: Test application for the Ogre 1.x cooker of the asset converter (assetcookerOGRE)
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

#include "Ogre.h"
#include "OgreLodStrategy.h"
#include "OgreCodec.h"

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#include "AssetConverterLib_CAuthoredClips.h"
#define ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDCLIPS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#include "AssetConverterLib_CAssetSkeletonBuilder.h"
#define ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#include "AssetConverterLib_CRigMappingLookup.h"
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODSETTINGSFACTS_H
#include "assetcookerOGRECOMMON_CLodSettingsFacts.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODSETTINGSFACTS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODSETTINGSFACTS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CLODCOOKER_H
#include "assetcookerOGRE_CLodCooker.h"
#define GUCEF_ASSETCOOKER_OGRE_CLODCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CLODCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMESHLODDOCUMENT_H
#include "assetcookerOGRECOMMON_CMeshLodDocument.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMESHLODDOCUMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMESHLODDOCUMENT_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCookerSupport.h"
#include "TestCookerScenes.h"
#include "TestCookerMeshes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRECOMMON;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const Ogre::String CharacterGroup = "CookerCharacter";
const Ogre::String LodGroup = "CookerLod";
const Ogre::String ManyBonesGroup = "CookerManyBones";
const Ogre::String NoNormalsGroup = "CookerNoNormals";
const Float32 QuarterPi = 0.78539816f;

const Ogre::String AuthoredGroup = "CookerAuthored";

/** A rotation of 'degrees' about the X axis */
MATH::TFloat32Quaternion
TurnX( Float32 degrees )
{
    const Float32 half = degrees * 0.0087266463f;
    return MATH::TFloat32Quaternion::FromXYZW( sinf( half ), 0.0f, 0.0f, cosf( half ) );
}

/** A skeleton space clip of one second that turns one bone from no turn to 'degrees' about X */
bool
MakeTurnClip( const CORE::CString& name, const CORE::CString& bone, Float32 degrees, ANIMATION::CAnimationClip& clip )
{
    clip.Clear();
    clip.GetInfo().name = name;
    clip.GetInfo().duration = 1.0f;
    clip.GetInfo().frameRate = 30.0f;
    clip.GetInfo().loop = true;
    const Float32 times[ 2 ] = { 0.0f, 1.0f };
    const MATH::TFloat32Quaternion keys[ 2 ] = { TurnX( 0.0f ), TurnX( degrees ) };
    ANIMATION::CRotationTrack track;
    return track.SetKeyedLinear( times, keys, 2 ) && clip.AddRotationTrack( bone, track );
}

bool
StoreClip( const CORE::CString& vfsPath, const ANIMATION::CAnimationClip& clip )
{
    CORE::CDynamicBuffer buffer( 1024, true );
    CORE::CString reason;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CVfsPaths::FolderOf( vfsPath ) );
    return ANIMATION::CGucAnimBinaryCodec().WriteClipToBuffer( clip, buffer, reason ) && vfs.StoreAsFile( vfsPath, buffer, 0, true );
}

/** The skeleton the cook of the folder "authored" wrote, loaded through its mesh; the group is made again */
Ogre::SkeletonPtr
LoadAuthoredSkeleton( void )
{
    DropOgreGroup( AuthoredGroup );
    if ( !UseOgreGroup( AuthoredGroup, GetProfileDir( "authored" ), false ) )
        return Ogre::SkeletonPtr();
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Characters/Hero/BodyMesh.mesh", AuthoredGroup );
    Ogre::SkeletonPtr skeleton = mesh && mesh->hasSkeleton() ? mesh->getSkeleton() : Ogre::SkeletonPtr();
    if ( skeleton )
        skeleton->load();
    return skeleton;
}

/** A clip of one second that turns the Head and whose root moves one unit along Z */
bool
MakeTravelClip( const CORE::CString& name, bool loop, ANIMATION::CAnimationClip& clip )
{
    if ( !MakeTurnClip( name, "Head", 10.0f, clip ) )
        return false;
    clip.GetInfo().loop = loop;
    const Float32 xz[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    return clip.GetRootMotion().Set( 1.0f, 2, xz, GUCEF_NULL, GUCEF_NULL, ANIMATION::CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ );
}

/** How far an animation moves a bone from its binding place along Z at a time */
Float32
MoveOfBone( const Ogre::SkeletonPtr& skeleton, const Ogre::String& animation, const Ogre::String& bone, Float32 time )
{
    if ( !skeleton || !skeleton->hasAnimation( animation ) || !skeleton->hasBone( bone ) )
        return -1000.0f;
    skeleton->reset( true );
    skeleton->getAnimation( animation )->apply( skeleton.get(), time );
    Ogre::Bone* found = skeleton->getBone( bone );
    const Float32 move = (Float32) ( found->getPosition().z - found->getInitialPosition().z );
    skeleton->reset( true );
    return move;
}

/** How far in degrees an animation turns a bone from its binding pose at a time */
Float32
TurnOfBone( const Ogre::SkeletonPtr& skeleton, const Ogre::String& animation, const Ogre::String& bone, Float32 time )
{
    if ( !skeleton || !skeleton->hasAnimation( animation ) || !skeleton->hasBone( bone ) )
        return -1.0f;
    skeleton->reset( true );
    skeleton->getAnimation( animation )->apply( skeleton.get(), time );
    Ogre::Bone* found = skeleton->getBone( bone );
    const Ogre::Quaternion turn = found->getInitialOrientation().Inverse() * found->getOrientation();
    const Float32 w = fabsf( (Float32) turn.w );
    const Float32 degrees = 2.0f * (Float32) Ogre::Math::ACos( w > 1.0f ? 1.0f : w ).valueDegrees();
    skeleton->reset( true );
    return degrees;
}

/** Cooks the character of BuildCharacterScene() as "Characters/Hero.fbx" into "work/character" */
bool
CookCharacter( CConversionReport& report )
{
    MakeWorkFolder( "character" );
    if ( !WriteTestPng( "work/character/src/tex/skin.png", 4, 4, 200, 150, 120, 255 ) || !WriteTestPng( "work/character/src/tex/normal.png", 4, 4, 128, 128, 255, 255 ) )
        return false;
    CAssetScene scene;
    BuildCharacterScene( scene, "work/character/src/tex" );
    CCookSettings settings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, "character", "Characters/Hero.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( "character", settings, report );
}

/** Cooks the LOD scene as "Props/Crate.fbx" into "work/<folder>" with the LOD policy */
bool
CookLods( const CORE::CString& folder, const CORE::CString& policy, const CORE::CDataNode* lodSettings, CConversionReport& report )
{
    MakeWorkFolder( folder );
    CAssetScene scene;
    BuildLodScene( scene );
    CCookSettings settings;
    settings.lodPolicy = policy;
    if ( GUCEF_NULL != lodSettings )
        settings.lodSettings = *lodSettings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, folder, "Props/Crate.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( folder, settings, report );
}

/** The LOD settings of an Unreal asset as the rig fact "lodSettings" holds them: MinLod with a value for the platform "Android", and groups for LOD 0 to 2 */
CORE::CDataNode
MakeLodSettingsFact( UInt32 minLodDefault, UInt32 minLodAndroid )
{
    CORE::CDataNode fact( "lodSettings", GUCEF_DATATYPE_OBJECT );
    fact.SetAttribute( "name", "LODS_Test" );
    CORE::CDataNode* minLod = fact.AddChild( "minLod", GUCEF_DATATYPE_OBJECT );
    minLod->SetAttribute( "default", minLodDefault );
    minLod->AddChild( "platforms", GUCEF_DATATYPE_OBJECT )->SetAttribute( "Android", minLodAndroid );
    CORE::CDataNode* groups = fact.AddChild( "groups", GUCEF_DATATYPE_ARRAY );
    const Float32 sizes[ 3 ] = { 1.0f, 0.5f, 0.2f };
    const Float32 hysteresis[ 3 ] = { 0.0f, 0.0f, 0.02f };
    const Float32 kept[ 3 ] = { 1.0f, 0.5f, 0.25f };
    for ( UInt32 g=0; g<3; ++g )
    {
        CORE::CDataNode* group = groups->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        group->AddChild( "screenSize", GUCEF_DATATYPE_OBJECT )->SetAttribute( "default", sizes[ g ] );
        group->SetAttribute( "hysteresis", hysteresis[ g ] );
        if ( g > 0 )
        {
            CORE::CDataNode* reduction = group->AddChild( "reduction", GUCEF_DATATYPE_OBJECT );
            reduction->SetAttribute( "terminationCriterion", "SkeletalMeshTerminationCriterion::SMTC_NumOfTriangles" );
            reduction->SetAttribute( "trianglesPercentage", kept[ g ] );
        }
    }
    return fact;
}

/** Cooks the LOD scene as "Props/Crate.fbx" with LOD settings in its rig facts for the profile into "work/<folder>" */
bool
CookLodsWithSettings( const CORE::CString& folder, const CORE::CString& policy, const CORE::CDataNode& fact, const CCookProfile& profile, CConversionReport& report )
{
    MakeWorkFolder( folder );
    CAssetScene scene;
    BuildLodScene( scene );
    CORE::CDataNode* rigFact = scene.rig.AddChild( "lodSettings", GUCEF_DATATYPE_OBJECT );
    *rigFact = fact;
    rigFact->SetName( "lodSettings" );
    CCookSettings settings;
    settings.lodPolicy = policy;
    settings.profile = profile;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, folder, "Props/Crate.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( folder, settings, report );
}

bool
HasElement( const Ogre::SubMesh* subMesh, Ogre::VertexElementSemantic semantic, unsigned short index = 0 )
{
    return GUCEF_NULL != subMesh->vertexData && GUCEF_NULL != subMesh->vertexData->vertexDeclaration->findElementBySemantic( semantic, index );
}

bool
NearVector( const Ogre::Vector3& v, Float32 x, Float32 y, Float32 z )
{
    return Near( (float) v.x, x ) && Near( (float) v.y, y ) && Near( (float) v.z, z );
}

const Ogre::String NormalMapGroup = "CookerNormalMap";

const Ogre::String PoseGroup = "CookerPoses";

void
AddVec3( GUCEF::vector< Float32 >& values, Float32 a, Float32 b, Float32 c )
{
    values.push_back( a ); values.push_back( b ); values.push_back( c );
}

/** A grid of n x n quads over [-size, size] in XY facing +Z, with the targets Smile and Blink (Smile moves vertex 3 up by 1, Blink vertex 0 forward by 0.5) */
CAssetSubMesh
MakePoseSubMesh( UInt32 n, Float32 size, Int32 material, Float32 smileDefault )
{
    CAssetSubMesh subMesh;
    subMesh.materialIndex = material;
    for ( UInt32 y=0; y<=n; ++y )
    {
        for ( UInt32 x=0; x<=n; ++x )
        {
            AddVec3( subMesh.positions, size * ( -1.0f + 2.0f * (Float32) x / (Float32) n ), size * ( -1.0f + 2.0f * (Float32) y / (Float32) n ), 0.0f );
            AddVec3( subMesh.normals, 0.0f, 0.0f, 1.0f );
            subMesh.uvSets[ 0 ].push_back( (Float32) x / (Float32) n );
            subMesh.uvSets[ 0 ].push_back( (Float32) y / (Float32) n );
        }
    }
    for ( UInt32 y=0; y<n; ++y )
    {
        for ( UInt32 x=0; x<n; ++x )
        {
            const UInt32 a = y * ( n + 1 ) + x;
            const UInt32 indices[ 6 ] = { a, a + 1, a + n + 2, a, a + n + 2, a + n + 1 };
            subMesh.indices.insert( subMesh.indices.end(), indices, indices + 6 );
        }
    }
    const UInt32 vertexCount = ( n + 1 ) * ( n + 1 );
    CAssetMorphTarget smile;
    smile.name = "Smile";
    smile.defaultWeight = smileDefault;
    CAssetMorphTarget blink;
    blink.name = "Blink";
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        AddVec3( smile.positionDeltas, 0.0f, 3 == v ? 1.0f : 0.0f, 0.0f );
        AddVec3( smile.normalDeltas, 0.0f, 0.0f, 0.0f );
        AddVec3( blink.positionDeltas, 0.0f, 0.0f, 0 == v ? 0.5f : 0.0f );
        AddVec3( blink.normalDeltas, 0.0f, 0.0f, 0.0f );
    }
    subMesh.morphTargets.push_back( smile );
    subMesh.morphTargets.push_back( blink );
    return subMesh;
}

void
ReadPositions( const Ogre::VertexData& data, GUCEF::vector< Ogre::Vector3 >& positions )
{
    const Ogre::VertexElement* element = data.vertexDeclaration->findElementBySemantic( Ogre::VES_POSITION );
    const Ogre::HardwareVertexBufferSharedPtr buffer = data.vertexBufferBinding->getBuffer( element->getSource() );
    positions.resize( data.vertexCount );
    for ( size_t v=0; v<data.vertexCount; ++v )
    {
        float position[ 3 ];
        buffer->readData( v * buffer->getVertexSize() + element->getOffset(), sizeof( position ), position );
        positions[ v ] = Ogre::Vector3( position[ 0 ], position[ 1 ], position[ 2 ] );
    }
}

void
ReadIndices( const Ogre::IndexData& data, GUCEF::vector< UInt32 >& indices )
{
    indices.assign( data.indexCount, 0 );
    const size_t size = data.indexBuffer->getIndexSize();
    for ( size_t i=0; i<data.indexCount; ++i )
        data.indexBuffer->readData( ( data.indexStart + i ) * size, size, &indices[ i ] );
}

/** A clip "name" of one weights channel on 'node' for the two targets; 'values' is per key: 2 values, or in tangent, value and out tangent (6) when cubic */
CAssetAnimation
MakeWeightsClip( const char* name, UInt32 node, TAnimationInterpolation interpolation, const Float32* times, UInt32 keyCount, const Float32* values )
{
    CAssetAnimation clip;
    clip.name = name;
    CAssetAnimationChannel channel;
    channel.targetNode = node;
    channel.path = ANIMATIONPATH_WEIGHTS;
    channel.interpolation = interpolation;
    const UInt32 perKey = ANIMATIONINTERPOLATION_CUBICSPLINE == interpolation ? 6 : 2;
    for ( UInt32 k=0; k<keyCount; ++k )
    {
        channel.times.push_back( times[ k ] );
        for ( UInt32 i=0; i<perKey; ++i )
            channel.values.push_back( values[ k * perKey + i ] );
    }
    clip.channels.push_back( channel );
    return clip;
}

/** Cooks the scene as "Props/Pose.fbx" into "work/<folder>"; the mesh PoseMesh is "pack/Props/Pose/PoseMesh.mesh" in the output */
bool
CookPoseScene( const CORE::CString& folder, const CAssetScene& scene, const CORE::CString& lodPolicy, const CORE::CDataNode* lodSettings, CConversionReport& report )
{
    MakeWorkFolder( folder );
    CCookSettings settings;
    settings.lodPolicy = lodPolicy;
    if ( GUCEF_NULL != lodSettings )
        settings.lodSettings = *lodSettings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, folder, "Props/Pose.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( folder, settings, report );
}

/** A scene of a node "Prop" that shows the mesh PoseMesh of 'subMeshCount' submeshes (grids of 'gridSize', materials M0, M1) */
void
BuildPoseScene( CAssetScene& scene, UInt32 subMeshCount, UInt32 gridSize, Float32 smileDefault )
{
    CAssetMaterial first;
    first.name = "M0";
    scene.materials.push_back( first );
    CAssetMaterial second;
    second.name = "M1";
    scene.materials.push_back( second );
    CAssetMesh mesh;
    mesh.name = "PoseMesh";
    for ( UInt32 s=0; s<subMeshCount; ++s )
        mesh.subMeshes.push_back( MakePoseSubMesh( gridSize, 0.5f, (Int32) s, smileDefault ) );
    scene.meshes.push_back( mesh );
    const UInt32 prop = scene.AddNode( "Prop" );
    scene.nodes[ prop ].mesh = 0;
}

/** The influence of the pose reference that has this pose index in a key frame, -1 without one */
float
InfluenceOfPose( const Ogre::VertexPoseKeyFrame* key, unsigned short poseIndex )
{
    const Ogre::VertexPoseKeyFrame::PoseRefList& references = key->getPoseReferences();
    for ( size_t r=0; r<references.size(); ++r )
        if ( references[ r ].poseIndex == poseIndex )
            return references[ r ].influence;
    return -1.0f;
}



/**
 *  A quad of the normal map test: in the XY plane facing +Z, the top of its texture at 'top' (+Y or +X) and the u axis
 *  of its UVs at +X, or mirrored at -X. The UVs follow glTF: v = 0 is the top of the texture. With 'tangent' the quad
 *  has the TANGENT of a glTF file (x, y, z, w) on every vertex
 */
CAssetMesh
MakeNormalMapQuad( const char* name, bool topAtX, bool mirroredU, const Float32* tangent )
{
    CAssetMesh mesh;
    mesh.name = name;
    CAssetSubMesh subMesh;
    const Float32 corners[ 4 ][ 2 ] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
    for ( UInt32 v=0; v<4; ++v )
    {
        const Float32 x = corners[ v ][ 0 ], y = corners[ v ][ 1 ];
        subMesh.positions.push_back( x ); subMesh.positions.push_back( y ); subMesh.positions.push_back( 0.0f );
        subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 1.0f );
        // top at +Y: u along +X (or -X); top at +X: u along +Y
        const Float32 along = topAtX ? y : ( mirroredU ? -x : x );
        const Float32 up = topAtX ? x : y;
        subMesh.uvSets[ 0 ].push_back( 0.5f + 0.5f * along );
        subMesh.uvSets[ 0 ].push_back( 0.5f - 0.5f * up );
        if ( GUCEF_NULL != tangent )
            subMesh.tangents.insert( subMesh.tangents.end(), tangent, tangent + 4 );
    }
    const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    subMesh.indices.assign( indices, indices + 6 );
    subMesh.materialIndex = 0;
    mesh.subMeshes.push_back( subMesh );
    return mesh;
}

/** Reads the floats of an element of one vertex of a sub mesh */
bool
ReadVertexFloats( const Ogre::SubMesh* subMesh, Ogre::VertexElementSemantic semantic, size_t vertex, float* values, size_t count )
{
    const Ogre::VertexElement* element = subMesh->vertexData->vertexDeclaration->findElementBySemantic( semantic );
    if ( GUCEF_NULL == element || Ogre::VertexElement::getTypeCount( element->getType() ) < count )
        return false;
    Ogre::HardwareVertexBufferSharedPtr buffer = subMesh->vertexData->vertexBufferBinding->getBuffer( element->getSource() );
    unsigned char* base = static_cast< unsigned char* >( buffer->lock( Ogre::HardwareBuffer::HBL_READ_ONLY ) );
    float* source = GUCEF_NULL;
    element->baseVertexPointerToElement( base + vertex * buffer->getVertexSize(), &source );
    memcpy( values, source, count * sizeof( float ) );
    buffer->unlock();
    return true;
}

/**
 *  Shades every vertex of the first submesh of the mesh as the NormalMap stage of the RTSS does (SGX_CalculateTBN:
 *  binormal = cross( normal, tangent.xyz ) * tangent.w, TBN = ( tangent, binormal, normal )) with a texel of a +Y
 *  (OpenGL, glTF) normal map tilted towards the top of the texture, towards its bottom, and towards +u. The result must
 *  be the normal of the same surface without a normal map whose geometry is tilted that way: towards 'top', away from
 *  it, and towards 'uAxis'. Returns the number of vertices that do not match, or -1 without the streams
 */
Int32
CountWrongShadedVertices( const Ogre::MeshPtr& mesh, const Ogre::Vector3& top, const Ogre::Vector3& uAxis )
{
    if ( !mesh || 0 == mesh->getNumSubMeshes() )
        return -1;
    const Ogre::SubMesh* subMesh = mesh->getSubMesh( 0 );
    const Ogre::Real s = 0.6f, c = 0.8f;
    const Ogre::Vector3 texels[ 3 ] = { Ogre::Vector3( 0, s, c ), Ogre::Vector3( 0, -s, c ), Ogre::Vector3( s, 0, c ) };
    Int32 wrong = 0;
    for ( size_t v=0; v<subMesh->vertexData->vertexCount; ++v )
    {
        float n[ 3 ], t[ 4 ];
        if ( !ReadVertexFloats( subMesh, Ogre::VES_NORMAL, v, n, 3 ) || !ReadVertexFloats( subMesh, Ogre::VES_TANGENT, v, t, 4 ) )
            return -1;
        const Ogre::Vector3 normal( n[ 0 ], n[ 1 ], n[ 2 ] );
        const Ogre::Vector3 tangent( t[ 0 ], t[ 1 ], t[ 2 ] );
        const Ogre::Vector3 binormal = normal.crossProduct( tangent ) * t[ 3 ];
        const Ogre::Vector3 geometry[ 3 ] = { top * s + normal * c, -top * s + normal * c, uAxis * s + normal * c };
        bool ok = true;
        for ( UInt32 i=0; i<3; ++i )
        {
            const Ogre::Vector3 shaded = tangent * texels[ i ].x + binormal * texels[ i ].y + normal * texels[ i ].z;
            ok = ok && shaded.positionEquals( geometry[ i ], 0.001f );
        }
        if ( !ok )
            ++wrong;
    }
    return wrong;
}

const Ogre::String PlaybackGroup = "CookerPlayback";

/** A turn of the playback tests: the keys of a channel as angles in degrees about one axis */
struct STurnKeys
{
    UInt32 count;
    Float32 times[ 3 ];
    Float32 degrees[ 3 ];
};

const STurnKeys GestureBoneTurn = { 3, { 0.5f, 1.0f, 1.25f }, { 10.0f, 30.0f, 20.0f } };
const STurnKeys GestureNodeTurn = { 2, { 0.5f, 1.2f, 0.0f }, { 10.0f, 30.0f, 0.0f } };
const STurnKeys SwingTurn = { 2, { 0.0f, 1.0f, 0.0f }, { 0.0f, 170.0f, 0.0f } };

/** The value at a time of keys as glTF plays them: linear between two keys, held before the first and after the last */
Float32
SampleAsGltf( const Float32* times, const Float32* values, UInt32 count, Float32 time )
{
    if ( time <= times[ 0 ] )
        return values[ 0 ];
    for ( UInt32 k=1; k<count; ++k )
        if ( time <= times[ k ] )
            return values[ k-1 ] + ( values[ k ] - values[ k-1 ] ) * ( time - times[ k-1 ] ) / ( times[ k ] - times[ k-1 ] );
    return values[ count-1 ];
}

/** The angle in degrees between two orientations; accurate for small angles too */
Float32
DegreesBetween( const Ogre::Quaternion& a, const Ogre::Quaternion& b )
{
    const Ogre::Quaternion d = a.Inverse() * b;
    return (Float32) ( 2.0 * atan2( sqrt( (double) d.x * d.x + (double) d.y * d.y + (double) d.z * d.z ), fabs( (double) d.w ) ) * 57.29577951308232 );
}

void
AddTurnChannel( CAssetAnimation& clip, UInt32 node, const STurnKeys& keys, const Ogre::Vector3& axis )
{
    CAssetAnimationChannel channel;
    channel.targetNode = node;
    channel.path = ANIMATIONPATH_ROTATION;
    for ( UInt32 k=0; k<keys.count; ++k )
    {
        const Ogre::Quaternion q( Ogre::Degree( keys.degrees[ k ] ), axis );
        channel.times.push_back( keys.times[ k ] );
        channel.values.push_back( (Float32) q.x ); channel.values.push_back( (Float32) q.y ); channel.values.push_back( (Float32) q.z ); channel.values.push_back( (Float32) q.w );
    }
    clip.channels.push_back( channel );
}

void
AddMoveChannel( CAssetAnimation& clip, UInt32 node, const Float32* times, const Float32 (*positions)[ 3 ], UInt32 count )
{
    CAssetAnimationChannel channel;
    channel.targetNode = node;
    channel.path = ANIMATIONPATH_TRANSLATION;
    for ( UInt32 k=0; k<count; ++k )
    {
        channel.times.push_back( times[ k ] );
        for ( UInt32 i=0; i<3; ++i )
            channel.values.push_back( positions[ k ][ i ] );
    }
    clip.channels.push_back( channel );
}

const Float32 RootMoveTimes[ 2 ] = { 0.0f, 2.0f };
const Float32 RootMoves[ 2 ][ 3 ] = { { 0.1f, 0.0f, 0.0f }, { 0.1f, 1.0f, 0.0f } };
const Float32 TipMoveTimes[ 2 ] = { 0.75f, 1.5f };
const Float32 TipMoves[ 2 ][ 3 ] = { { 0.1f, 0.0f, 0.2f }, { 0.1f, 0.0f, 0.6f } };

/**
 *  A rig of the joints J0 and J1 and the node Lever, that is no joint. The clip Gesture lasts the 2 s of the movement
 *  of J0, while the turn and the movement of J1 and the turn of Lever begin later and end earlier, each at their own
 *  times. The clip Swing turns J1 and Lever through 170 degrees with two keys
 */
bool
CookPlayback( CConversionReport& report )
{
    MakeWorkFolder( "playback" );
    CAssetScene scene;
    BuildManyBonesScene( scene, 2 );
    const UInt32 lever = scene.AddNode( "Lever", 0 );
    UInt32 joint[ 2 ] = { scene.skins[ 0 ].joints[ 0 ], scene.skins[ 0 ].joints[ 1 ] };

    CAssetAnimation gesture;
    gesture.name = "Gesture";
    AddMoveChannel( gesture, joint[ 0 ], RootMoveTimes, RootMoves, 2 );
    AddTurnChannel( gesture, joint[ 1 ], GestureBoneTurn, Ogre::Vector3::UNIT_Z );
    AddMoveChannel( gesture, joint[ 1 ], TipMoveTimes, TipMoves, 2 );
    AddTurnChannel( gesture, lever, GestureNodeTurn, Ogre::Vector3::UNIT_Y );
    scene.animations.push_back( gesture );

    CAssetAnimation swing;
    swing.name = "Swing";
    AddTurnChannel( swing, joint[ 1 ], SwingTurn, Ogre::Vector3::UNIT_Z );
    AddTurnChannel( swing, lever, SwingTurn, Ogre::Vector3::UNIT_Y );
    scene.animations.push_back( swing );

    CCookSettings settings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, "playback", "Characters/Chain.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( "playback", settings, report );
}

const Ogre::String SplineGroup = "CookerSpline";

/** A cubic spline channel of the playback tests: per key the incoming tangent, the value and the outgoing tangent */
struct SSplineKeys
{
    UInt32 components;
    UInt32 count;
    Float32 times[ 3 ];
    Float32 data[ 3 ][ 3 ][ 4 ];
};

/** Quaternions about Z: 0, 40 and 40 degrees, with tangents that swing past the last two keys */
const SSplineKeys CurveBoneTurn =
{
    4, 3, { 0.0f, 1.0f, 2.0f },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f },                 { 0.0f, 0.0f, 0.0f, 0.0f } },
      { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.34202014f, 0.93969262f },   { 0.0f, 0.0f, 1.0f, 0.0f } },
      { { 0.0f, 0.0f, -1.0f, 0.0f }, { 0.0f, 0.0f, 0.34202014f, 0.93969262f },  { 0.0f, 0.0f, 0.0f, 0.0f } } }
};

/** Quaternions about Y: 0 to 90 degrees, easing in and out */
const SSplineKeys CurveNodeTurn =
{
    4, 2, { 0.0f, 2.0f, 0.0f },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f },                 { 0.0f, 0.0f, 0.0f, 0.0f } },
      { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.70710678f, 0.0f, 0.70710678f },   { 0.0f, 0.0f, 0.0f, 0.0f } } }
};

/** Keys at times of their own: the turn of J1 has a key half way through the curve */
const SSplineKeys CurveBoneMove =
{
    3, 2, { 0.5f, 1.5f, 0.0f },
    { { { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.0f, 0.2f }, { 0.0f, 0.0f, 1.6f } },
      { { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.0f, 0.6f }, { 0.0f, 0.0f, 0.0f } } }
};

/** Both ends the same: only the tangents move the node */
const SSplineKeys CurveNodeMove =
{
    3, 2, { 0.0f, 2.0f, 0.0f },
    { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 2.0f, 0.0f } },
      { { 0.0f, -2.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }
};

/** A cubic spline that is a straight line: its tangents are the slope between its values */
const SSplineKeys StraightBoneMove =
{
    3, 2, { 0.0f, 2.0f, 0.0f },
    { { { 0.0f, 0.0f, 0.0f }, { 0.1f, 0.0f, 0.0f }, { 0.0f, 0.5f, 0.0f } },
      { { 0.0f, 0.5f, 0.0f }, { 0.1f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }
};

/** The value at a time of cubic spline keys as glTF defines it, rotations normalised; held outside the keys */
void
SampleSplineAsGltf( const SSplineKeys& keys, Float32 time, double* out )
{
    UInt32 k = 0;
    while ( k+2 < keys.count && time >= keys.times[ k+1 ] )
        ++k;
    const double span = (double) keys.times[ k+1 ] - (double) keys.times[ k ];
    double u = ( (double) time - (double) keys.times[ k ] ) / span;
    u = u < 0.0 ? 0.0 : ( u > 1.0 ? 1.0 : u );
    const double u2 = u * u;
    const double u3 = u2 * u;
    double squared = 0.0;
    for ( UInt32 i=0; i<keys.components; ++i )
    {
        out[ i ] = ( 2*u3 - 3*u2 + 1 ) * keys.data[ k ][ 1 ][ i ] + span * ( u3 - 2*u2 + u ) * keys.data[ k ][ 2 ][ i ] +
                   ( -2*u3 + 3*u2 ) * keys.data[ k+1 ][ 1 ][ i ] + span * ( u3 - u2 ) * keys.data[ k+1 ][ 0 ][ i ];
        squared += out[ i ] * out[ i ];
    }
    if ( 4 == keys.components )
        for ( UInt32 i=0; i<4; ++i )
            out[ i ] /= sqrt( squared );
}

Ogre::Quaternion
SplineTurnAsGltf( const SSplineKeys& keys, Float32 time )
{
    double q[ 4 ];
    SampleSplineAsGltf( keys, time, q );
    return Ogre::Quaternion( (Ogre::Real) q[ 3 ], (Ogre::Real) q[ 0 ], (Ogre::Real) q[ 1 ], (Ogre::Real) q[ 2 ] );
}

Float32
SplineDistance( const SSplineKeys& keys, Float32 time, const Ogre::Vector3& position )
{
    double v[ 3 ];
    SampleSplineAsGltf( keys, time, v );
    return (Float32) position.distance( Ogre::Vector3( (Ogre::Real) v[ 0 ], (Ogre::Real) v[ 1 ], (Ogre::Real) v[ 2 ] ) );
}

void
AddSplineChannel( CAssetAnimation& clip, UInt32 node, const SSplineKeys& keys )
{
    CAssetAnimationChannel channel;
    channel.targetNode = node;
    channel.path = 4 == keys.components ? ANIMATIONPATH_ROTATION : ANIMATIONPATH_TRANSLATION;
    channel.interpolation = ANIMATIONINTERPOLATION_CUBICSPLINE;
    for ( UInt32 k=0; k<keys.count; ++k )
    {
        channel.times.push_back( keys.times[ k ] );
        for ( UInt32 part=0; part<3; ++part )
            for ( UInt32 i=0; i<keys.components; ++i )
                channel.values.push_back( keys.data[ k ][ part ][ i ] );
    }
    clip.channels.push_back( channel );
}

/** The rig of CookPlayback() with the cubic spline clips Curve and Straight */
bool
CookSpline( CConversionReport& report )
{
    MakeWorkFolder( "spline" );
    CAssetScene scene;
    BuildManyBonesScene( scene, 2 );
    const UInt32 lever = scene.AddNode( "Lever", 0 );
    const UInt32 joint[ 2 ] = { scene.skins[ 0 ].joints[ 0 ], scene.skins[ 0 ].joints[ 1 ] };

    CAssetAnimation curve;
    curve.name = "Curve";
    AddSplineChannel( curve, joint[ 1 ], CurveBoneTurn );
    AddSplineChannel( curve, joint[ 1 ], CurveBoneMove );
    AddSplineChannel( curve, lever, CurveNodeTurn );
    AddSplineChannel( curve, lever, CurveNodeMove );
    scene.animations.push_back( curve );

    CAssetAnimation straight;
    straight.name = "Straight";
    AddSplineChannel( straight, joint[ 0 ], StraightBoneMove );
    scene.animations.push_back( straight );

    CCookSettings settings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, "spline", "Characters/Chain.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( "spline", settings, report );
}

/** Loads the cooked DotScene file of a rig of the playback tests into a new scene manager */
Ogre::SceneManager*
LoadPlaybackScene( const Ogre::String& group = PlaybackGroup )
{
    Ogre::ResourceGroupManager::getSingleton().setWorldResourceGroupName( group );
    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( "pack/Characters/Chain/Chain.scene", group );
    Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( sceneManager->getRootSceneNode() ) );
    return sceneManager;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestInMemoryBuild( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "In memory: a scene is built twice as v1 meshes with their skeleton, and nothing is left after the release" )
    try
    {
        TAssetCookerPtr cooker = GetOgreCooker();
        ASSERT_FALSE( cooker.IsNULL() );
        for ( UInt32 round=0; round<2 && !cooker.IsNULL(); ++round )
        {
            CAssetScene scene;
            BuildCharacterScene( scene, "none" );
            CORE::CDataNode options( "options" );
            options.SetAttribute( "name", CORE::CString( "edit1" ) );
            CORE::CDataNode built;
            CConversionReport report;
            ASSERT_TRUE( cooker->BuildInMemory( scene, options, built, report ) );
            const Ogre::String group = built.GetAttributeValue( "resourceGroup" ).AsString().STL_String();

            UInt32 meshCount = 0;
            UInt32 skinnedCount = 0;
            for ( const CORE::CDataNode* child = built.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
            {
                if ( "mesh" != child->GetName() )
                    continue;
                ++meshCount;
                ASSERT_TRUE( "v1" == child->GetAttributeValue( "meshApi" ).AsString() );
                const Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( child->GetAttributeValue( "name" ).AsString().STL_String(), group );
                ASSERT_TRUE( mesh && mesh->getNumSubMeshes() > 0 );
                const CORE::CString skeleton = child->GetAttributeValue( "skeleton" ).AsString();
                if ( !skeleton.IsNULLOrEmpty() )
                {
                    ++skinnedCount;
                    ASSERT_TRUE( Ogre::SkeletonManager::getSingleton().resourceExists( skeleton.STL_String(), group ) );
                }
            }
            ASSERT_TRUE( 2 == meshCount && 1 == skinnedCount );

            cooker->ReleaseInMemory( built );
            for ( const CORE::CDataNode* child = built.GetFirstChild(); GUCEF_NULL != child; child = child->GetNext() )
            {
                const Ogre::String name = child->GetAttributeValue( "name" ).AsString().STL_String();
                if ( "mesh" == child->GetName() )
                    ASSERT_FALSE( Ogre::MeshManager::getSingleton().resourceExists( name, group ) );
                if ( "skeleton" == child->GetName() )
                    ASSERT_FALSE( Ogre::SkeletonManager::getSingleton().resourceExists( name, group ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformCookerMeshesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Meshes" );

    CConversionReport characterReport;
    bool characterCooked = false;

    GUCEF_TESTFW_TESTCASE( "Mesh: the skinned mesh loads back with a submesh per material, its vertex and index counts, normals, UVs and generated tangents" )
    try
    {
        characterCooked = CookCharacter( characterReport );
        ASSERT_TRUE( characterCooked );
        ASSERT_FALSE( characterReport.HasFailures() );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "character" ) + "/pack/Characters/Hero/BodyMesh.mesh" ) );
        ASSERT_TRUE( UseOgreGroup( CharacterGroup, GetProfileDir( "character" ) ) );

        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Characters/Hero/BodyMesh.mesh", CharacterGroup );
        ASSERT_TRUE( (bool) mesh );
        if ( mesh )
        {
            // two submeshes of Skin with the same streams became one; Armour is the other
            ASSERT_TRUE( 2 == mesh->getNumSubMeshes() );
            if ( 2 == mesh->getNumSubMeshes() )
            {
                const Ogre::SubMesh* skin = mesh->getSubMesh( 0 );
                const Ogre::SubMesh* armour = mesh->getSubMesh( 1 );
                ASSERT_TRUE( "characters_hero_skin/hwskin=16x4" == skin->getMaterialName() );
                ASSERT_TRUE( 0 == armour->getMaterialName().find( "characters_hero_armour/hwskin=16x" ) );
                ASSERT_TRUE( !skin->useSharedVertices && 8 == skin->vertexData->vertexCount && 12 == skin->indexData->indexCount );
                ASSERT_TRUE( 3 == armour->vertexData->vertexCount && 3 == armour->indexData->indexCount );
                ASSERT_TRUE( Ogre::HardwareIndexBuffer::IT_16BIT == skin->indexData->indexBuffer->getType() );
                ASSERT_TRUE( HasElement( skin, Ogre::VES_POSITION ) && HasElement( skin, Ogre::VES_NORMAL ) && HasElement( skin, Ogre::VES_TEXTURE_COORDINATES ) );
                ASSERT_TRUE( HasElement( armour, Ogre::VES_NORMAL ) && HasElement( armour, Ogre::VES_TEXTURE_COORDINATES ) );
                // tangents only where a normal map needs them; the source had none, so they were generated
                ASSERT_FALSE( HasElement( skin, Ogre::VES_TANGENT ) );
                ASSERT_TRUE( HasElement( armour, Ogre::VES_TANGENT ) );
                if ( HasElement( armour, Ogre::VES_TANGENT ) )
                    ASSERT_TRUE( Ogre::VET_FLOAT4 == armour->vertexData->vertexDeclaration->findElementBySemantic( Ogre::VES_TANGENT )->getType() );
                ASSERT_TRUE( ReportHas( characterReport, REPORTITEM_INFO, "tangents of submesh" ) );
                // the masks of the vertices became the second colour (VES_SPECULAR), the first colour stays absent
                ASSERT_FALSE( HasElement( skin, Ogre::VES_SPECULAR ) || HasElement( armour, Ogre::VES_DIFFUSE ) );
                ASSERT_TRUE( HasElement( armour, Ogre::VES_SPECULAR ) );
                if ( HasElement( armour, Ogre::VES_SPECULAR ) )
                {
                    const Ogre::VertexElement* element = armour->vertexData->vertexDeclaration->findElementBySemantic( Ogre::VES_SPECULAR );
                    ASSERT_TRUE( Ogre::VET_UBYTE4_NORM == element->getType() );
                    Ogre::HardwareVertexBufferSharedPtr buffer = armour->vertexData->vertexBufferBinding->getBuffer( element->getSource() );
                    const UInt8* bytes = static_cast< const UInt8* >( buffer->lock( Ogre::HardwareBuffer::HBL_READ_ONLY ) );
                    UInt8 mask[ 3 ][ 4 ];
                    for ( UInt32 v=0; v<3; ++v )
                        memcpy( mask[ v ], bytes + v * buffer->getVertexSize() + element->getOffset(), 4 );
                    buffer->unlock();
                    ASSERT_TRUE( 0 == mask[ 0 ][ 0 ] && 128 == mask[ 1 ][ 0 ] && 255 == mask[ 2 ][ 0 ] && 64 == mask[ 0 ][ 1 ] && 0 == mask[ 0 ][ 2 ] && 255 == mask[ 2 ][ 3 ] );
                }
            }
            ASSERT_TRUE( NearVector( mesh->getBounds().getMinimum(), -1.0f, -1.0f, 0.0f ) && NearVector( mesh->getBounds().getMaximum(), 1.0f, 1.0f, 0.0f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: a vertex with four weights among six listed influences keeps all four, the others are not written, and nothing is reported as reduced" )
    try
    {
        ASSERT_TRUE( characterCooked );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Characters/Hero/BodyMesh.mesh", CharacterGroup );
        ASSERT_TRUE( mesh && mesh->getNumSubMeshes() > 0 );
        if ( mesh && mesh->getNumSubMeshes() > 0 )
        {
            const Ogre::SubMesh::VertexBoneAssignmentList& assignments = mesh->getSubMesh( 0 )->getBoneAssignments();
            UInt32 count = 0;
            Float32 total = 0.0f;
            Float32 weightOfBone[ 6 ] = { 0, 0, 0, 0, 0, 0 };
            Ogre::SubMesh::VertexBoneAssignmentList::const_iterator i = assignments.lower_bound( 0 );
            while ( i != assignments.upper_bound( 0 ) )
            {
                ++count;
                total += (Float32) (*i).second.weight;
                if ( (*i).second.boneIndex < 6 )
                    weightOfBone[ (*i).second.boneIndex ] = (Float32) (*i).second.weight;
                ++i;
            }
            ASSERT_TRUE( 4 == count );
            ASSERT_TRUE( Near( total, 1.0f ) );
            ASSERT_TRUE( Near( weightOfBone[ 0 ], 0.3f ) && Near( weightOfBone[ 1 ], 0.25f ) && Near( weightOfBone[ 2 ], 0.2f ) && Near( weightOfBone[ 3 ], 0.25f ) );
            ASSERT_TRUE( 0.0f == weightOfBone[ 4 ] && 0.0f == weightOfBone[ 5 ] );
            ASSERT_TRUE( 4 == assignments.count( 3 ) );
            // the vertices have no more than four influences: Ogre skins the mesh, the GUCEF skinning is not involved
            ASSERT_FALSE( HasElement( mesh->getSubMesh( 0 ), Ogre::VES_TEXTURE_COORDINATES, 1 ) );
        }
        ASSERT_FALSE( ReportHas( characterReport, REPORTITEM_APPROXIMATION, "influences; reduced to the strongest 4" ) );
        ASSERT_FALSE( ReportHas( characterReport, REPORTITEM_INFO, "skinned with" ) );
        ASSERT_TRUE( 0 == GetOgreCooker()->GetMaxBonesPerSubMesh() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: a rig of 400 bones splits the submesh by bone subsets, each part uses at most 256 bones and every vertex keeps its four bones and weights" )
    try
    {
        MakeWorkFolder( "manybones" );
        CAssetScene scene;
        BuildManyBonesScene( scene, 400 );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "manybones", "Characters/Chain.fbx", asset ) );
        settings.assets.push_back( asset );
        settings.profile.maxBonesPerSubMesh = CCookProfile::MaxBonesPerSubMesh;
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "manybones", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "1 submesh(es) use more than 256 bones: split by bone subsets into" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "the skeleton has 400 bones" ) );
        ASSERT_TRUE( UseOgreGroup( ManyBonesGroup, GetProfileDir( "manybones" ) ) );

        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Characters/Chain/RibbonMesh.mesh", ManyBonesGroup );
        ASSERT_TRUE( (bool) mesh );
        if ( mesh )
        {
            ASSERT_TRUE( mesh->hasSkeleton() && (bool) mesh->getSkeleton() && 400 == mesh->getSkeleton()->getNumBones() );
            mesh->_updateCompiledBoneAssignments();
            // 400 bones in 256 or less per part: at least two parts, and no vertex or triangle lost
            ASSERT_TRUE( mesh->getNumSubMeshes() >= 2 && mesh->getNumSubMeshes() <= 4 );
            UInt32 vertices = 0, indices = 0, wrong = 0, decoded = 0;
            for ( unsigned short s=0; s<mesh->getNumSubMeshes(); ++s )
            {
                Ogre::SubMesh* subMesh = mesh->getSubMesh( s );
                ASSERT_TRUE( !subMesh->blendIndexToBoneIndexMap.empty() && subMesh->blendIndexToBoneIndexMap.size() <= 256 );
                vertices += (UInt32) subMesh->vertexData->vertexCount;
                indices += (UInt32) subMesh->indexData->indexCount;

                // every vertex: the four bones its blend indices lead to, with their weights, are those of its quad
                Ogre::VertexData* data = subMesh->vertexData;
                const Ogre::VertexElement* position = data->vertexDeclaration->findElementBySemantic( Ogre::VES_POSITION );
                const Ogre::VertexElement* blendIndices = data->vertexDeclaration->findElementBySemantic( Ogre::VES_BLEND_INDICES );
                const Ogre::VertexElement* blendWeights = data->vertexDeclaration->findElementBySemantic( Ogre::VES_BLEND_WEIGHTS );
                ASSERT_TRUE( GUCEF_NULL != position && GUCEF_NULL != blendIndices && GUCEF_NULL != blendWeights );
                if ( GUCEF_NULL == position || GUCEF_NULL == blendIndices || GUCEF_NULL == blendWeights )
                    continue;
                Ogre::HardwareVertexBufferSharedPtr positionBuffer = data->vertexBufferBinding->getBuffer( position->getSource() );
                Ogre::HardwareVertexBufferSharedPtr blendBuffer = data->vertexBufferBinding->getBuffer( blendIndices->getSource() );
                const unsigned char* positionBase = static_cast< const unsigned char* >( positionBuffer->lock( Ogre::HardwareBuffer::HBL_READ_ONLY ) );
                const unsigned char* blendBase = positionBuffer == blendBuffer ? positionBase : static_cast< const unsigned char* >( blendBuffer->lock( Ogre::HardwareBuffer::HBL_READ_ONLY ) );
                for ( size_t v=0; v<data->vertexCount; ++v )
                {
                    float* p = GUCEF_NULL;
                    position->baseVertexPointerToElement( const_cast< unsigned char* >( positionBase ) + v * positionBuffer->getVertexSize(), &p );
                    unsigned char* indexPointer = GUCEF_NULL;
                    blendIndices->baseVertexPointerToElement( const_cast< unsigned char* >( blendBase ) + v * blendBuffer->getVertexSize(), &indexPointer );
                    // the weights are floats or bytes, as the mesh manager makes them
                    const unsigned char* weightBase = blendBase + v * blendBuffer->getVertexSize() + blendWeights->getOffset();
                    const bool hasByteWeights = Ogre::VET_UBYTE4_NORM == blendWeights->getType();
                    const UInt32 quad = (UInt32) ( p[ 0 ] / 0.1f + 0.5f );
                    const Float32 expected[ 4 ] = { 0.4f, 0.3f, 0.2f, 0.1f };
                    bool right = true;
                    for ( UInt32 i=0; i<4; ++i )
                    {
                        const UInt32 index = indexPointer[ i ];
                        const UInt32 bone = index < subMesh->blendIndexToBoneIndexMap.size() ? subMesh->blendIndexToBoneIndexMap[ index ] : 0xFFFFFFFF;
                        // the bones of the quad are quad, quad+1, quad+2 and quad+3, the weight of a bone that of its place in the list
                        UInt32 place = 4;
                        for ( UInt32 e=0; e<4; ++e )
                            if ( bone == ( quad + e ) % 400 )
                                place = e;
                        Float32 weight = 0.0f;
                        if ( hasByteWeights )
                            weight = weightBase[ i ] / 255.0f;
                        else
                            memcpy( &weight, weightBase + i * sizeof( Float32 ), sizeof( Float32 ) );
                        if ( 4 == place || fabsf( weight - expected[ place ] ) > 0.005f )
                            right = false;
                    }
                    if ( !right )
                        ++wrong;
                    ++decoded;
                }
                if ( positionBase != blendBase )
                    blendBuffer->unlock();
                positionBuffer->unlock();
            }
            // 400 quads of four vertices and two triangles; every vertex is in the part of its triangles only once
            ASSERT_TRUE( 1600 == vertices && 2400 == indices );
            ASSERT_TRUE( 1600 == decoded );
            ASSERT_TRUE( 0 == wrong );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: a mesh without normals is cooked with those of its faces: the vertices of an edge between faces at an angle are split, and the report says so" )
    try
    {
        MakeWorkFolder( "nonormals" );
        CAssetScene scene;
        scene.name = "Fold";
        CAssetMesh fold;
        fold.name = "FoldMesh";
        CAssetSubMesh subMesh;
        const Float32 corners[ 12 ] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f };
        subMesh.positions.assign( corners, corners + 12 );
        const UInt32 faces[ 6 ] = { 0, 1, 2, 0, 3, 1 };
        subMesh.indices.assign( faces, faces + 6 );
        fold.subMeshes.push_back( subMesh );
        scene.meshes.push_back( fold );
        CAssetNode node;
        node.name = "Fold";
        node.mesh = 0;
        scene.nodes.push_back( node );

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "nonormals", "Props/Fold.fbx", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "nonormals", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "no normals in the source" ) );
        ASSERT_TRUE( UseOgreGroup( NoNormalsGroup, GetProfileDir( "nonormals" ) ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Props/Fold/FoldMesh.mesh", NoNormalsGroup );
        ASSERT_TRUE( mesh && 1 == mesh->getNumSubMeshes() );
        if ( mesh && 1 == mesh->getNumSubMeshes() )
        {
            const Ogre::SubMesh* cooked = mesh->getSubMesh( 0 );
            ASSERT_TRUE( HasElement( cooked, Ogre::VES_NORMAL ) );
            ASSERT_TRUE( 6 == cooked->vertexData->vertexCount && 6 == cooked->indexData->indexCount );
        }
        DropOgreGroup( NoNormalsGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: a rig of 60 bones is not split: one submesh, the same bones" )
    try
    {
        MakeWorkFolder( "fewbones" );
        CAssetScene scene;
        BuildManyBonesScene( scene, 60 );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "fewbones", "Characters/Chain.fbx", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "fewbones", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_FALSE( ReportHas( report, REPORTITEM_INFO, "split by bone subsets" ) );
        ASSERT_TRUE( UseOgreGroup( ManyBonesGroup + "Few", GetProfileDir( "fewbones" ) ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Characters/Chain/RibbonMesh.mesh", ManyBonesGroup + "Few" );
        ASSERT_TRUE( mesh && 1 == mesh->getNumSubMeshes() );
        if ( mesh && 1 == mesh->getNumSubMeshes() )
            ASSERT_TRUE( 240 == mesh->getSubMesh( 0 )->vertexData->vertexCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Skeleton: the bones with the bind pose of the inverse bind matrices, and every clip that animates a joint with its length and keys" )
    try
    {
        ASSERT_TRUE( characterCooked );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "character" ) + "/pack/Characters/Hero/Rig.skeleton" ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Characters/Hero/BodyMesh.mesh", CharacterGroup );
        ASSERT_TRUE( mesh && mesh->hasSkeleton() && "pack/Characters/Hero/Rig.skeleton" == mesh->getSkeletonName() );
        Ogre::SkeletonPtr skeleton = mesh ? mesh->getSkeleton() : Ogre::SkeletonPtr();
        ASSERT_TRUE( (bool) skeleton );
        if ( skeleton )
        {
            skeleton->load();
            ASSERT_TRUE( 6 == skeleton->getNumBones() );
            const char* const names[ 6 ] = { "Hip", "Spine", "Head", "ArmL", "ArmR", "Tail" };
            for ( unsigned short b=0; b<6 && b<skeleton->getNumBones(); ++b )
                ASSERT_TRUE( names[ b ] == skeleton->getBone( b )->getName() );
            if ( 6 == skeleton->getNumBones() )
            {
                skeleton->reset( true );
                ASSERT_TRUE( GUCEF_NULL == skeleton->getBone( "Hip" )->getParent() );
                ASSERT_TRUE( skeleton->getBone( "Spine" ) == skeleton->getBone( "Head" )->getParent() );
                ASSERT_TRUE( skeleton->getBone( "Hip" ) == skeleton->getBone( "Tail" )->getParent() );
                ASSERT_TRUE( NearVector( skeleton->getBone( "Hip" )->getInitialPosition(), 0.0f, 1.0f, 0.0f ) );
                ASSERT_TRUE( NearVector( skeleton->getBone( "Spine" )->getInitialPosition(), 0.0f, 0.5f, 0.0f ) );
                ASSERT_TRUE( NearVector( skeleton->getBone( "ArmL" )->getInitialPosition(), 0.5f, 0.0f, 0.0f ) );
                ASSERT_TRUE( NearVector( skeleton->getBone( "Head" )->_getDerivedPosition(), 0.0f, 2.0f, 0.0f ) );
                ASSERT_TRUE( NearVector( skeleton->getBone( "Tail" )->_getDerivedPosition(), 0.0f, 1.0f, -0.3f ) );
            }

            // Walk and Wave animate joints; Blink (weights) and Spin (a node that is no joint) do not
            ASSERT_TRUE( 2 == skeleton->getNumAnimations() );
            ASSERT_TRUE( skeleton->hasAnimation( "Walk" ) && skeleton->hasAnimation( "Wave" ) );
            ASSERT_FALSE( skeleton->hasAnimation( "Blink" ) || skeleton->hasAnimation( "Spin" ) );
            if ( skeleton->hasAnimation( "Walk" ) )
            {
                Ogre::Animation* walk = skeleton->getAnimation( "Walk" );
                ASSERT_TRUE( Near( (float) walk->getLength(), 2.0f ) );
                ASSERT_TRUE( 3 == walk->getNumNodeTracks() );
                ASSERT_TRUE( walk->hasNodeTrack( 0 ) && walk->hasNodeTrack( 1 ) && walk->hasNodeTrack( 2 ) );
                if ( walk->hasNodeTrack( 0 ) )
                {
                    // the keys hold the offset from the binding pose: Hip rests at (0, 1, 0)
                    Ogre::NodeAnimationTrack* hip = walk->getNodeTrack( 0 );
                    ASSERT_TRUE( 3 == hip->getNumKeyFrames() );
                    if ( 3 == hip->getNumKeyFrames() )
                    {
                        ASSERT_TRUE( Near( (float) hip->getNodeKeyFrame( 1 )->getTime(), 0.5f ) );
                        ASSERT_TRUE( NearVector( hip->getNodeKeyFrame( 1 )->getTranslate(), 0.0f, 0.2f, 0.3f ) );
                        ASSERT_TRUE( NearVector( hip->getNodeKeyFrame( 2 )->getTranslate(), 0.0f, 0.0f, 0.6f ) );
                    }
                }
                // the Spine turns 45 degrees between its keys: a key half way through each turn is added
                ASSERT_TRUE( walk->hasNodeTrack( 1 ) && 5 == walk->getNodeTrack( 1 )->getNumKeyFrames() );
                if ( walk->hasNodeTrack( 1 ) && 5 == walk->getNodeTrack( 1 )->getNumKeyFrames() )
                {
                    ASSERT_TRUE( Near( (float) walk->getNodeTrack( 1 )->getNodeKeyFrame( 1 )->getTime(), 0.5f ) );
                    ASSERT_TRUE( Near( (float) walk->getNodeTrack( 1 )->getNodeKeyFrame( 2 )->getTime(), 1.0f ) );
                    const Ogre::Quaternion rotation = walk->getNodeTrack( 1 )->getNodeKeyFrame( 2 )->getRotation();
                    ASSERT_TRUE( Near( (float) rotation.y, 0.38268343f ) && Near( (float) rotation.w, 0.92387953f ) );
                }
                if ( walk->hasNodeTrack( 2 ) && 2 == walk->getNodeTrack( 2 )->getNumKeyFrames() )
                    ASSERT_TRUE( NearVector( walk->getNodeTrack( 2 )->getNodeKeyFrame( 1 )->getScale(), 2.0f, 2.0f, 2.0f ) );
            }
            if ( skeleton->hasAnimation( "Wave" ) )
            {
                Ogre::Animation* wave = skeleton->getAnimation( "Wave" );
                ASSERT_TRUE( Near( (float) wave->getLength(), 1.5f ) );
                ASSERT_TRUE( 1 == wave->getNumNodeTracks() && wave->hasNodeTrack( 3 ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Authored clips: the clips beside the intermediate of an asset are animations of its cooked skeleton, with their name and keys; removing them removes the animations" )
    try
    {
        MakeWorkFolder( "authored" );
        ASSERT_TRUE( WriteTestPng( "work/authored/src/tex/skin.png", 4, 4, 200, 150, 120, 255 ) && WriteTestPng( "work/authored/src/tex/normal.png", 4, 4, 128, 128, 255, 255 ) );
        CAssetScene scene;
        BuildCharacterScene( scene, "work/authored/src/tex" );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "authored", "Characters/Hero.fbx", asset ) );
        settings.assets.push_back( asset );

        const CORE::CString folder = CAuthoredClips::GetFolder( "work/authored/inter", "Characters/Hero.fbx" );
        ASSERT_TRUE( "work/authored/inter/Characters/Hero.authored-clips" == folder );
        ANIMATION::CAnimationClip clip;
        // a new clip, one whose name a ".clip.json" gives, one that takes the place of the Walk of the source
        ASSERT_TRUE( MakeTurnClip( "nod", "Head", 60.0f, clip ) && StoreClip( folder + "/nod.gucanim", clip ) );
        ASSERT_TRUE( MakeTurnClip( "swish", "Tail", 40.0f, clip ) && StoreClip( folder + "/swish.gucanim", clip ) );
        ASSERT_TRUE( WriteWorkText( "authored/inter/Characters/Hero.authored-clips/swish.clip.json",
                                    "{ \"name\": \"Tail Swish\", \"loop\": false, \"tags\": [ \"test/tail\" ], \"events\": [ { \"time\": 0.5, \"name\": \"whoosh\" } ] }" ) );
        ASSERT_TRUE( MakeTurnClip( "Walk", "Spine", 20.0f, clip ) && StoreClip( folder + "/Walk.gucanim", clip ) );
        // the root motion of a clip that plays once goes into the root bone, a looping clip stays in place
        ASSERT_TRUE( MakeTravelClip( "leap", false, clip ) && StoreClip( folder + "/leap.gucanim", clip ) );
        ASSERT_TRUE( MakeTravelClip( "stride", true, clip ) && StoreClip( folder + "/stride.gucanim", clip ) );
        // and two that cannot be used
        ASSERT_TRUE( MakeTurnClip( "elsewhere", "NoSuchBone", 20.0f, clip ) && StoreClip( folder + "/elsewhere.gucanim", clip ) );
        ASSERT_TRUE( WriteWorkText( "authored/inter/Characters/Hero.authored-clips/broken.gucanim", "not a clip" ) );

        CAuthoredClips::TClipVector loaded;
        CORE::CString::StringVector problems;
        CAuthoredClips::LoadFolder( folder, loaded, problems );
        ASSERT_TRUE( 6 == loaded.size() && 1 == problems.size() );
        for ( size_t c=0; c<loaded.size(); ++c )
        {
            const ANIMATION::CAnimationClipInfo& info = loaded[ c ].clip->GetInfo();
            if ( !loaded[ c ].path.EndsWith( "/swish.gucanim" ) )
                continue;
            ASSERT_TRUE( "Tail Swish" == info.name && !info.loop && 1 == info.tags.size() && "test/tail" == info.tags[ 0 ] );
            ASSERT_TRUE( 1 == loaded[ c ].clip->GetEvents().GetEventCount() && "whoosh" == loaded[ c ].clip->GetEvents().GetEventName( 0 ) );
        }

        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "authored", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "moves no bone" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "broken.gucanim" ) );
        Ogre::SkeletonPtr skeleton = LoadAuthoredSkeleton();
        ASSERT_TRUE( (bool) skeleton );
        if ( skeleton )
        {
            ASSERT_TRUE( 6 == skeleton->getNumAnimations() );
            ASSERT_TRUE( Near( MoveOfBone( skeleton, "leap", "Hip", 1.0f ), 1.0f, 0.001f ) );
            ASSERT_TRUE( Near( MoveOfBone( skeleton, "stride", "Hip", 1.0f ), 0.0f, 0.001f ) );
            ASSERT_TRUE( skeleton->hasAnimation( "nod" ) && skeleton->hasAnimation( "Tail Swish" ) && skeleton->hasAnimation( "Walk" ) && skeleton->hasAnimation( "Wave" ) );
            if ( skeleton->hasAnimation( "nod" ) )
                ASSERT_TRUE( Near( (float) skeleton->getAnimation( "nod" )->getLength(), 1.0f ) );
            ASSERT_TRUE( Near( TurnOfBone( skeleton, "nod", "Head", 0.0f ), 0.0f, 0.2f ) );
            ASSERT_TRUE( Near( TurnOfBone( skeleton, "nod", "Head", 0.5f ), 30.0f, 0.5f ) );
            ASSERT_TRUE( Near( TurnOfBone( skeleton, "nod", "Head", 1.0f ), 60.0f, 0.2f ) );
            ASSERT_TRUE( Near( TurnOfBone( skeleton, "nod", "Tail", 1.0f ), 0.0f, 0.2f ) );
            ASSERT_TRUE( Near( TurnOfBone( skeleton, "Tail Swish", "Tail", 1.0f ), 40.0f, 0.2f ) );
            // the authored Walk stands in for that of the source: the Spine turns as it says, the Hip and the Head the Walk of
            // the source moved are not moved any more
            ASSERT_TRUE( Near( TurnOfBone( skeleton, "Walk", "Spine", 1.0f ), 20.0f, 0.2f ) );
            ASSERT_TRUE( skeleton->hasAnimation( "Walk" ) && 1 == skeleton->getAnimation( "Walk" )->getNumNodeTracks() );
        }

        // without the files the animations are those of the source again
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.DeleteDir( folder, true ) );
        CConversionReport again;
        ASSERT_TRUE( CookIntermediate( "authored", settings, again ) );
        skeleton = LoadAuthoredSkeleton();
        ASSERT_TRUE( skeleton && 2 == skeleton->getNumAnimations() && skeleton->hasAnimation( "Walk" ) && !skeleton->hasAnimation( "nod" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Authored clips: a role space clip is cooked through the rig mapping beside the intermediate" )
    try
    {
        CAssetScene scene;
        BuildCharacterScene( scene, "work/authored/src/tex" );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "authored", "Characters/Hero.fbx", asset ) );
        settings.assets.push_back( asset );

        CAssetSkeletonBuilder::TSkinGroupVector groups;
        CAssetSkeletonBuilder::GroupSkins( scene, groups );
        ANIMATION::CSkeletonDefinition definition;
        CAssetSkeletonBuilder::TJointVector joints;
        ASSERT_TRUE( !groups.empty() && CAssetSkeletonBuilder::Build( scene, groups[ 0 ], "hero", definition, joints, GUCEF_NULL ) );
        ANIMATION::CRigMapping mapping;
        ANIMATION::CRigMapping::SBinding binding;
        binding.profileId = "humanoid";
        binding.partial = true;
        binding.roles[ "Head" ] = "Head";
        mapping.bindings.push_back( binding );
        mapping.SetSkeleton( definition );
        ANIMATION::CAnimationClip own;
        ANIMATION::CAnimationClip role;
        ASSERT_TRUE( MakeTurnClip( "role nod", "Head", 50.0f, own ) );
        const ANIMATION::CRetargeter retargeter( ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry() );
        ASSERT_TRUE( retargeter.ToRoleSpace( own, definition, mapping, "humanoid", role, 30.0f ) );
        role.GetInfo().name = "role nod";
        const CORE::CString folder = CAuthoredClips::GetFolder( "work/authored/inter", "Characters/Hero.fbx" );
        ASSERT_TRUE( StoreClip( folder + "/role nod.gucanim", role ) );
        CORE::CDynamicBuffer buffer( 1024, true );
        CORE::CDynamicBufferAccess access( buffer );
        ASSERT_TRUE( ANIMATION::CRigMappingJsonCodec().WriteRigMapping( mapping, access ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.StoreAsFile( CRigMappingLookup::GetMappingPath( "work/authored/inter", "Characters/Hero.fbx" ), buffer, 0, true ) );

        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "authored", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        Ogre::SkeletonPtr skeleton = LoadAuthoredSkeleton();
        ASSERT_TRUE( skeleton && skeleton->hasAnimation( "role nod" ) );
        ASSERT_TRUE( Near( TurnOfBone( skeleton, "role nod", "Head", 1.0f ), 50.0f, 1.0f ) );
        skeleton.reset();
        DropOgreGroup( AuthoredGroup );
        ASSERT_TRUE( vfs.DeleteDir( folder, true ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Poses: the morph targets are poses and the clip of their weights a pose animation" )
    try
    {
        ASSERT_TRUE( characterCooked );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Characters/Hero/PropMesh.mesh", CharacterGroup );
        ASSERT_TRUE( (bool) mesh );
        if ( mesh )
        {
            ASSERT_FALSE( mesh->hasSkeleton() );
            ASSERT_TRUE( 2 == mesh->getPoseCount() );
            if ( 2 == mesh->getPoseCount() )
            {
                ASSERT_TRUE( "Smile" == mesh->getPose( 0 )->getName() && "Blink" == mesh->getPose( 1 )->getName() );
                ASSERT_TRUE( 1 == mesh->getPose( 0 )->getTarget() );
                const Ogre::Pose::VertexOffsetMap& offsets = mesh->getPose( 0 )->getVertexOffsets();
                ASSERT_TRUE( offsets.find( 3 ) != offsets.end() );
                if ( offsets.find( 3 ) != offsets.end() )
                    ASSERT_TRUE( Near( offsets.find( 3 )->second.y, 0.3f ) );
            }
            ASSERT_TRUE( mesh->hasAnimation( "Blink" ) );
            ASSERT_FALSE( mesh->hasAnimation( "Spin" ) );
            if ( mesh->hasAnimation( "Blink" ) )
            {
                Ogre::Animation* blink = mesh->getAnimation( "Blink" );
                ASSERT_TRUE( Near( (float) blink->getLength(), 1.0f ) );
                ASSERT_TRUE( 1 == blink->getNumVertexTracks() && blink->hasVertexTrack( 1 ) );
                if ( blink->hasVertexTrack( 1 ) )
                {
                    Ogre::VertexAnimationTrack* track = blink->getVertexTrack( 1 );
                    ASSERT_TRUE( Ogre::VAT_POSE == track->getAnimationType() );
                    ASSERT_TRUE( 3 == track->getNumKeyFrames() );
                    if ( 3 == track->getNumKeyFrames() )
                    {
                        const Ogre::VertexPoseKeyFrame::PoseRefList& references = track->getVertexPoseKeyFrame( 1 )->getPoseReferences();
                        ASSERT_TRUE( 2 == references.size() );
                        if ( 2 == references.size() )
                        {
                            ASSERT_TRUE( 0 == references[ 0 ].poseIndex && Near( references[ 0 ].influence, 1.0f ) );
                            ASSERT_TRUE( 1 == references[ 1 ].poseIndex && Near( references[ 1 ].influence, 0.25f ) );
                        }
                    }
                }
            }
            // the bounds hold the morphed positions too
            ASSERT_TRUE( mesh->getBounds().getMaximum().y >= 0.8f - 1e-4f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    DropOgreGroup( CharacterGroup );

    GUCEF_TESTFW_TESTCASE( "Poses: two submeshes get a pose each per target, ordered by submesh, and a pose track per submesh" )
    try
    {
        CAssetScene scene;
        BuildPoseScene( scene, 2, 1, 0.0f );
        const Float32 times[ 2 ] = { 0.0f, 1.0f };
        const Float32 values[ 4 ] = { 0.0f, 0.0f, 1.0f, 0.5f };
        scene.animations.push_back( MakeWeightsClip( "Face", 0, ANIMATIONINTERPOLATION_LINEAR, times, 2, values ) );
        CConversionReport report;
        ASSERT_TRUE( CookPoseScene( "poses2", scene, "none", GUCEF_NULL, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( UseOgreGroup( PoseGroup, GetProfileDir( "poses2" ) ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Props/Pose/PoseMesh.mesh", PoseGroup );
        ASSERT_TRUE( (bool) mesh );
        if ( mesh )
        {
            ASSERT_TRUE( 2 == mesh->getNumSubMeshes() && 4 == mesh->getPoseCount() );
            if ( 4 == mesh->getPoseCount() )
            {
                ASSERT_TRUE( "Smile" == mesh->getPose( 0 )->getName() && "Blink" == mesh->getPose( 1 )->getName() );
                ASSERT_TRUE( "Smile" == mesh->getPose( 2 )->getName() && "Blink" == mesh->getPose( 3 )->getName() );
                ASSERT_TRUE( 1 == mesh->getPose( 0 )->getTarget() && 1 == mesh->getPose( 1 )->getTarget() );
                ASSERT_TRUE( 2 == mesh->getPose( 2 )->getTarget() && 2 == mesh->getPose( 3 )->getTarget() );
            }
            ASSERT_TRUE( mesh->hasAnimation( "Face" ) );
            if ( mesh->hasAnimation( "Face" ) )
            {
                Ogre::Animation* face = mesh->getAnimation( "Face" );
                ASSERT_TRUE( 2 == face->getNumVertexTracks() && face->hasVertexTrack( 1 ) && face->hasVertexTrack( 2 ) );
                if ( face->hasVertexTrack( 2 ) )
                {
                    Ogre::VertexAnimationTrack* track = face->getVertexTrack( 2 );
                    ASSERT_TRUE( 2 == track->getNumKeyFrames() );
                    if ( 2 == track->getNumKeyFrames() )
                    {
                        const Ogre::VertexPoseKeyFrame* last = track->getVertexPoseKeyFrame( 1 );
                        ASSERT_TRUE( 2 == last->getPoseReferences().size() );
                        ASSERT_TRUE( Near( InfluenceOfPose( last, 2 ), 1.0f ) && Near( InfluenceOfPose( last, 3 ), 0.5f ) );
                    }
                }
            }
        }
        mesh.reset();
        DropOgreGroup( PoseGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Poses: a skinned mesh gets the pose animation and the skeletal animation of one clip, of the same length" )
    try
    {
        CAssetScene scene;
        CAssetMaterial material;
        material.name = "M0";
        scene.materials.push_back( material );
        const UInt32 root = scene.AddNode( "Root" );
        const UInt32 boneA = scene.AddNode( "BoneA", (Int32) root );
        const UInt32 boneB = scene.AddNode( "BoneB", (Int32) boneA );
        scene.nodes[ boneB ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 1.0f, 0.0f );
        const UInt32 body = scene.AddNode( "Body", (Int32) root );
        CAssetSkin skin;
        skin.name = "Rig";
        skin.joints.push_back( boneA );
        skin.joints.push_back( boneB );
        MATH::TFloat32Matrix4D inverseA;
        MATH::TFloat32Matrix4D inverseB;
        inverseB.SetTranslation( MATH::TFloat32Matrix4D::TVector3( 0.0f, -1.0f, 0.0f ) );
        skin.inverseBindMatrices.push_back( inverseA );
        skin.inverseBindMatrices.push_back( inverseB );
        skin.skeletonRoot = (Int32) boneA;
        scene.skins.push_back( skin );
        CAssetMesh mesh;
        mesh.name = "PoseMesh";
        CAssetSubMesh subMesh = MakePoseSubMesh( 1, 0.5f, 0, 0.0f );
        subMesh.influencesPerVertex = 2;
        for ( UInt32 v=0; v<4; ++v )
        {
            subMesh.joints.push_back( 0 ); subMesh.joints.push_back( 1 );
            subMesh.weights.push_back( 0.5f ); subMesh.weights.push_back( 0.5f );
        }
        mesh.subMeshes.push_back( subMesh );
        scene.meshes.push_back( mesh );
        scene.nodes[ body ].mesh = 0;
        scene.nodes[ body ].skin = 0;

        const Float32 times[ 2 ] = { 0.0f, 1.5f };
        const Float32 values[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
        CAssetAnimation clip = MakeWeightsClip( "Talk", body, ANIMATIONINTERPOLATION_LINEAR, times, 2, values );
        CAssetAnimationChannel turn;
        turn.targetNode = boneB;
        turn.path = ANIMATIONPATH_ROTATION;
        turn.times.push_back( 0.0f ); turn.times.push_back( 1.5f );
        turn.values.push_back( 0.0f ); turn.values.push_back( 0.0f ); turn.values.push_back( 0.0f ); turn.values.push_back( 1.0f );
        turn.values.push_back( 0.0f ); turn.values.push_back( 0.0f ); turn.values.push_back( 0.70710678f ); turn.values.push_back( 0.70710678f );
        clip.channels.push_back( turn );
        scene.animations.push_back( clip );

        CConversionReport report;
        ASSERT_TRUE( CookPoseScene( "posesskinned", scene, "none", GUCEF_NULL, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( UseOgreGroup( PoseGroup, GetProfileDir( "posesskinned" ) ) );
        Ogre::MeshPtr cooked = Ogre::MeshManager::getSingleton().load( "pack/Props/Pose/PoseMesh.mesh", PoseGroup );
        ASSERT_TRUE( cooked && cooked->hasSkeleton() );
        if ( cooked && cooked->hasSkeleton() )
        {
            ASSERT_TRUE( 2 == cooked->getPoseCount() );
            ASSERT_TRUE( cooked->hasAnimation( "Talk" ) );
            Ogre::SkeletonPtr skeleton = cooked->getSkeleton();
            ASSERT_TRUE( (bool) skeleton && skeleton->hasAnimation( "Talk" ) );
            if ( cooked->hasAnimation( "Talk" ) && skeleton && skeleton->hasAnimation( "Talk" ) )
                ASSERT_TRUE( Near( (float) cooked->getAnimation( "Talk" )->getLength(), 1.5f ) && Near( (float) skeleton->getAnimation( "Talk" )->getLength(), 1.5f ) );
        }
        cooked.reset();
        DropOgreGroup( PoseGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Poses: step weights hold their value until just before the next key" )
    try
    {
        CAssetScene scene;
        BuildPoseScene( scene, 1, 1, 0.0f );
        const Float32 times[ 2 ] = { 0.0f, 1.0f };
        const Float32 values[ 4 ] = { 0.0f, 0.0f, 1.0f, 0.0f };
        scene.animations.push_back( MakeWeightsClip( "Pop", 0, ANIMATIONINTERPOLATION_STEP, times, 2, values ) );
        CConversionReport report;
        ASSERT_TRUE( CookPoseScene( "posesstep", scene, "none", GUCEF_NULL, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( UseOgreGroup( PoseGroup, GetProfileDir( "posesstep" ) ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Props/Pose/PoseMesh.mesh", PoseGroup );
        ASSERT_TRUE( mesh && mesh->hasAnimation( "Pop" ) && mesh->getAnimation( "Pop" )->hasVertexTrack( 1 ) );
        if ( mesh && mesh->hasAnimation( "Pop" ) && mesh->getAnimation( "Pop" )->hasVertexTrack( 1 ) )
        {
            Ogre::VertexAnimationTrack* track = mesh->getAnimation( "Pop" )->getVertexTrack( 1 );
            ASSERT_TRUE( 3 == track->getNumKeyFrames() );
            if ( 3 == track->getNumKeyFrames() )
            {
                ASSERT_TRUE( Near( (float) track->getKeyFrame( 0 )->getTime(), 0.0f ) );
                ASSERT_TRUE( Near( (float) track->getKeyFrame( 1 )->getTime(), 0.9999f ) );
                ASSERT_TRUE( Near( (float) track->getKeyFrame( 2 )->getTime(), 1.0f ) );
                ASSERT_TRUE( Near( InfluenceOfPose( track->getVertexPoseKeyFrame( 0 ), 0 ), 0.0f ) );
                ASSERT_TRUE( Near( InfluenceOfPose( track->getVertexPoseKeyFrame( 1 ), 0 ), 0.0f ) );
                ASSERT_TRUE( Near( InfluenceOfPose( track->getVertexPoseKeyFrame( 2 ), 0 ), 1.0f ) );
            }
        }
        ASSERT_FALSE( ReportHas( report, REPORTITEM_APPROXIMATION, "played back linearly" ) );
        mesh.reset();
        DropOgreGroup( PoseGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Poses: cubic spline weights get key frames where linear playback would leave the curve" )
    try
    {
        CAssetScene scene;
        BuildPoseScene( scene, 1, 1, 0.0f );
        const Float32 times[ 2 ] = { 0.0f, 1.0f };
        // per key: in tangent, value, out tangent; flat tangents make the ease curve 3t^2 - 2t^3
        const Float32 values[ 12 ] = { 0.0f, 0.0f,  0.0f, 0.0f,  0.0f, 0.0f,
                                       0.0f, 0.0f,  1.0f, 1.0f,  0.0f, 0.0f };
        scene.animations.push_back( MakeWeightsClip( "Ease", 0, ANIMATIONINTERPOLATION_CUBICSPLINE, times, 2, values ) );
        CConversionReport report;
        ASSERT_TRUE( CookPoseScene( "posescubic", scene, "none", GUCEF_NULL, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( UseOgreGroup( PoseGroup, GetProfileDir( "posescubic" ) ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Props/Pose/PoseMesh.mesh", PoseGroup );
        ASSERT_TRUE( mesh && mesh->hasAnimation( "Ease" ) && mesh->getAnimation( "Ease" )->hasVertexTrack( 1 ) );
        if ( mesh && mesh->hasAnimation( "Ease" ) && mesh->getAnimation( "Ease" )->hasVertexTrack( 1 ) )
        {
            Ogre::VertexAnimationTrack* track = mesh->getAnimation( "Ease" )->getVertexTrack( 1 );
            ASSERT_TRUE( track->getNumKeyFrames() > 2 );
            size_t nearest = 0;
            for ( size_t k=0; k<track->getNumKeyFrames(); ++k )
                if ( fabsf( (float) track->getKeyFrame( k )->getTime() - 0.5f ) < fabsf( (float) track->getKeyFrame( nearest )->getTime() - 0.5f ) )
                    nearest = k;
            const float t = (float) track->getKeyFrame( nearest )->getTime();
            ASSERT_TRUE( Near( InfluenceOfPose( track->getVertexPoseKeyFrame( nearest ), 0 ), 3.0f * t * t - 2.0f * t * t * t, 0.001f ) );
            ASSERT_TRUE( Near( t, 0.5f, 0.01f ) );
        }
        mesh.reset();
        DropOgreGroup( PoseGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Poses: default weights are baked into the rest shape when nothing animates them, else reported" )
    try
    {
        // vertex 3 of the grid is at y = 0.5; Smile moves it up by 1
        CAssetScene still;
        BuildPoseScene( still, 1, 1, 0.5f );
        CConversionReport stillReport;
        ASSERT_TRUE( CookPoseScene( "posesrest", still, "none", GUCEF_NULL, stillReport ) );
        ASSERT_FALSE( stillReport.HasFailures() );
        ASSERT_TRUE( ReportHas( stillReport, REPORTITEM_INFO, "default weights baked" ) );
        ASSERT_FALSE( ReportHas( stillReport, REPORTITEM_APPROXIMATION, "default weight other than 0" ) );
        ASSERT_TRUE( UseOgreGroup( PoseGroup, GetProfileDir( "posesrest" ) ) );
        Ogre::MeshPtr baked = Ogre::MeshManager::getSingleton().load( "pack/Props/Pose/PoseMesh.mesh", PoseGroup );
        ASSERT_TRUE( (bool) baked );
        if ( baked )
        {
            // the cook orders the vertices: the moved one is the highest
            float highest = 0.0f;
            for ( size_t v=0; v<baked->getSubMesh( 0 )->vertexData->vertexCount; ++v )
            {
                float position[ 3 ] = { 0.0f, 0.0f, 0.0f };
                ASSERT_TRUE( ReadVertexFloats( baked->getSubMesh( 0 ), Ogre::VES_POSITION, v, position, 3 ) );
                highest = position[ 1 ] > highest ? position[ 1 ] : highest;
            }
            ASSERT_TRUE( Near( highest, 1.0f ) );
            ASSERT_TRUE( 2 == baked->getPoseCount() );
        }
        baked.reset();
        DropOgreGroup( PoseGroup );

        CAssetScene animated;
        BuildPoseScene( animated, 1, 1, 0.5f );
        const Float32 times[ 2 ] = { 0.0f, 1.0f };
        const Float32 values[ 4 ] = { 0.0f, 0.0f, 1.0f, 0.0f };
        animated.animations.push_back( MakeWeightsClip( "Grin", 0, ANIMATIONINTERPOLATION_LINEAR, times, 2, values ) );
        CConversionReport animatedReport;
        ASSERT_TRUE( CookPoseScene( "posesrestanim", animated, "none", GUCEF_NULL, animatedReport ) );
        ASSERT_FALSE( animatedReport.HasFailures() );
        ASSERT_TRUE( ReportHas( animatedReport, REPORTITEM_APPROXIMATION, "default weight other than 0" ) );
        ASSERT_FALSE( ReportHas( animatedReport, REPORTITEM_INFO, "default weights baked" ) );
        ASSERT_TRUE( UseOgreGroup( PoseGroup, GetProfileDir( "posesrestanim" ) ) );
        Ogre::MeshPtr unbaked = Ogre::MeshManager::getSingleton().load( "pack/Props/Pose/PoseMesh.mesh", PoseGroup );
        ASSERT_TRUE( (bool) unbaked );
        if ( unbaked )
        {
            float position[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( ReadVertexFloats( unbaked->getSubMesh( 0 ), Ogre::VES_POSITION, 3, position, 3 ) );
            ASSERT_TRUE( Near( position[ 1 ], 0.5f ) );
        }
        unbaked.reset();
        DropOgreGroup( PoseGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Poses: a mesh with poses gets generated LOD levels and keeps its poses" )
    try
    {
        CAssetScene scene;
        BuildPoseScene( scene, 1, 8, 0.0f );
        CORE::CDataNode lod( "lod", GUCEF_DATATYPE_OBJECT );
        lod.SetAttribute( "policy", "generate" );
        CORE::CDataNode* levels = lod.AddChild( "levels", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* level = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        level->SetAttribute( "screenRelativeHeight", 0.5f );
        level->SetAttribute( "reduction", 0.5f );
        CConversionReport report;
        ASSERT_TRUE( CookPoseScene( "poseslod", scene, "generate", &lod, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( UseOgreGroup( PoseGroup, GetProfileDir( "poseslod" ) ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Props/Pose/PoseMesh.mesh", PoseGroup );
        ASSERT_TRUE( (bool) mesh );
        if ( mesh )
        {
            ASSERT_TRUE( 2 == mesh->getNumLodLevels() );
            ASSERT_TRUE( 2 == mesh->getPoseCount() );

            // without its full detail the mesh has the triangles of the level, and what belongs to a vertex goes with it
            Ogre::SubMesh* subMesh = mesh->getSubMesh( 0 );
            GUCEF::vector< Ogre::Vector3 > before, after;
            GUCEF::vector< UInt32 > levelIndices, indices;
            ReadPositions( *subMesh->vertexData, before );
            ReadIndices( *subMesh->mLodFaceList[ 0 ], levelIndices );
            const Ogre::Pose::VertexOffsetMap offsets = mesh->getPose( 0 )->getVertexOffsets();
            for ( size_t v=0; v<before.size(); ++v )
            {
                Ogre::VertexBoneAssignment assignment;
                assignment.vertexIndex = (unsigned int) v;
                assignment.boneIndex = (unsigned short) v;
                assignment.weight = 1.0f;
                subMesh->addBoneAssignment( assignment );
            }
            ASSERT_TRUE( 1 == ASSETCOOKER::OGRE::CLodCooker::DropFirstLevels( *mesh, 5 ) );
            ASSERT_TRUE( 1 == mesh->getNumLodLevels() && subMesh->mLodFaceList.empty() );
            ReadPositions( *subMesh->vertexData, after );
            ReadIndices( *subMesh->indexData, indices );
            ASSERT_TRUE( after.size() < before.size() && after.size() == subMesh->getBoneAssignments().size() );
            ASSERT_TRUE( indices.size() == levelIndices.size() );
            GUCEF::vector< UInt32 > oldIndex( after.size(), 0 );
            bool isSame = true;
            for ( size_t i=0; i<indices.size() && indices.size() == levelIndices.size(); ++i )
            {
                isSame = isSame && indices[ i ] < after.size() && before[ levelIndices[ i ] ] == after[ indices[ i ] ];
                if ( indices[ i ] < after.size() )
                    oldIndex[ indices[ i ] ] = levelIndices[ i ];
            }
            const Ogre::SubMesh::VertexBoneAssignmentList& assignments = subMesh->getBoneAssignments();
            for ( Ogre::SubMesh::VertexBoneAssignmentList::const_iterator a = assignments.begin(); a != assignments.end(); ++a )
                isSame = isSame && (*a).second.vertexIndex < after.size() && (*a).second.boneIndex == oldIndex[ (*a).second.vertexIndex ];
            const Ogre::Pose::VertexOffsetMap& moved = mesh->getPose( 0 )->getVertexOffsets();
            for ( size_t v=0; v<oldIndex.size(); ++v )
            {
                const Ogre::Pose::VertexOffsetMap::const_iterator was = offsets.find( oldIndex[ v ] ), is = moved.find( (Ogre::uint32) v );
                isSame = isSame && ( was == offsets.end() ) == ( is == moved.end() ) && ( is == moved.end() || (*is).second == (*was).second );
            }
            ASSERT_TRUE( isSame );
            ASSERT_TRUE( 0 == ASSETCOOKER::OGRE::CLodCooker::DropFirstLevels( *mesh, 1 ) );
        }
        mesh.reset();
        DropOgreGroup( PoseGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD: the levels of a LOD group become manual levels with the screen ratio pixel count strategy" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookLods( "lodsource", "source", GUCEF_NULL, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString folder = GetProfileDir( "lodsource" ) + "/pack/Props/Crate/";
        ASSERT_TRUE( VfsFileExists( folder + "CrateHigh.mesh" ) && VfsFileExists( folder + "CrateMid.mesh" ) && VfsFileExists( folder + "CrateLow.mesh" ) && VfsFileExists( folder + "GridMesh.mesh" ) );
        ASSERT_TRUE( UseOgreGroup( LodGroup, GetProfileDir( "lodsource" ) ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Props/Crate/CrateHigh.mesh", LodGroup );
        ASSERT_TRUE( mesh && 3 == mesh->getNumLodLevels() );
        if ( mesh && 3 == mesh->getNumLodLevels() )
        {
            ASSERT_TRUE( "screen_ratio_pixel_count" == mesh->getLodStrategy()->getName() );
            ASSERT_TRUE( mesh->hasManualLodLevel() );
            const Ogre::MeshLodUsage& middle = mesh->getLodLevel( 1 );
            ASSERT_TRUE( "pack/Props/Crate/CrateMid.mesh" == middle.manualName );
            ASSERT_TRUE( Near( (float) middle.userValue, QuarterPi * 0.3f * 0.3f ) );
            ASSERT_TRUE( middle.manualMesh && 16 == middle.manualMesh->getSubMesh( 0 )->vertexData->vertexCount );
            const Ogre::MeshLodUsage& low = mesh->getLodLevel( 2 );
            ASSERT_TRUE( "pack/Props/Crate/CrateLow.mesh" == low.manualName );
            ASSERT_TRUE( Near( (float) low.userValue, QuarterPi * 0.1f * 0.1f ) );
        }
        // a mesh without a LOD group gets no levels with the policy "source"
        Ogre::MeshPtr grid = Ogre::MeshManager::getSingleton().load( "pack/Props/Crate/GridMesh.mesh", LodGroup );
        ASSERT_TRUE( grid && 1 == grid->getNumLodLevels() );
        // the other levels are not nodes of the scene
        const CORE::CString scene = ReadVfsText( folder + "Crate.scene" );
        ASSERT_TRUE( scene.HasSubstr( "Crate_LOD0" ) >= 0 && scene.HasSubstr( "Crate_LOD1" ) < 0 && scene.HasSubstr( "Crate_LOD2" ) < 0 );
        DropOgreGroup( LodGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD: a level that saves too little is left out, unless the settings keep it" )
    try
    {
        for ( UInt32 run=0; run<2; ++run )
        {
            CORE::CDataNode lod( "lod", GUCEF_DATATYPE_OBJECT );
            lod.SetAttribute( "policy", "generate" );
            CORE::CDataNode* levels = lod.AddChild( "levels", GUCEF_DATATYPE_ARRAY );
            const Float32 heights[ 3 ] = { 0.5f, 0.4f, 0.2f }, reductions[ 3 ] = { 0.4f, 0.47f, 0.8f };
            for ( UInt32 l=0; l<3; ++l )
            {
                CORE::CDataNode* level = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                level->SetAttribute( "screenRelativeHeight", heights[ l ] );
                level->SetAttribute( "reduction", reductions[ l ] );
            }
            if ( 1 == run )
                lod.AddChild( "generator", GUCEF_DATATYPE_OBJECT )->SetAttribute( "minimumSaving", 0.0f );
            const CORE::CString folder = "lodsaving" + CORE::UInt32ToString( run );
            CConversionReport report;
            ASSERT_TRUE( CookLods( folder, "generate", &lod, report ) && !report.HasFailures() );
            ASSERT_TRUE( ( 0 == run ) == ReportHas( report, REPORTITEM_INFO, "1 generated level(s) left out: they save less than 20 percent" ) );
            ASSERT_TRUE( UseOgreGroup( LodGroup, GetProfileDir( folder ) ) );
            Ogre::MeshPtr grid = Ogre::MeshManager::getSingleton().load( "pack/Props/Crate/GridMesh.mesh", LodGroup );
            ASSERT_TRUE( grid && ( 0 == run ? 3 : 4 ) == grid->getNumLodLevels() );
            if ( 0 == run && grid && 3 == grid->getNumLodLevels() )
                ASSERT_TRUE( Near( (float) grid->getLodLevel( 1 ).userValue, QuarterPi * 0.25f ) && Near( (float) grid->getLodLevel( 2 ).userValue, QuarterPi * 0.04f ) );
            grid.reset();
            DropOgreGroup( LodGroup );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD: the policy generate runs MeshLodGenerator with the reduction table; the policy none keeps the first level only" )
    try
    {
        CORE::CDataNode lod( "lod", GUCEF_DATATYPE_OBJECT );
        lod.SetAttribute( "policy", "generate" );
        CORE::CDataNode* levels = lod.AddChild( "levels", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* first = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        first->SetAttribute( "screenRelativeHeight", 0.5f );
        first->SetAttribute( "reduction", 0.5f );
        CORE::CDataNode* second = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        second->SetAttribute( "screenRelativeHeight", 0.2f );
        second->SetAttribute( "reduction", 0.75f );
        CConversionReport report;
        ASSERT_TRUE( CookLods( "lodgenerate", "generate", &lod, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( UseOgreGroup( LodGroup, GetProfileDir( "lodgenerate" ) ) );
        Ogre::MeshPtr grid = Ogre::MeshManager::getSingleton().load( "pack/Props/Crate/GridMesh.mesh", LodGroup );
        ASSERT_TRUE( grid && 3 == grid->getNumLodLevels() );
        if ( grid && 3 == grid->getNumLodLevels() )
        {
            ASSERT_FALSE( grid->hasManualLodLevel() );
            ASSERT_TRUE( "screen_ratio_pixel_count" == grid->getLodStrategy()->getName() );
            ASSERT_TRUE( Near( (float) grid->getLodLevel( 1 ).userValue, QuarterPi * 0.25f ) );
            ASSERT_TRUE( Near( (float) grid->getLodLevel( 2 ).userValue, QuarterPi * 0.04f ) );
            // the reduced levels have fewer indices
            const Ogre::SubMesh* subMesh = grid->getSubMesh( 0 );
            ASSERT_TRUE( 2 == subMesh->mLodFaceList.size() );
            if ( 2 == subMesh->mLodFaceList.size() )
                ASSERT_TRUE( subMesh->mLodFaceList[ 0 ]->indexCount < subMesh->indexData->indexCount && subMesh->mLodFaceList[ 1 ]->indexCount < subMesh->mLodFaceList[ 0 ]->indexCount );
        }
        // the LOD group keeps its source levels
        Ogre::MeshPtr crate = Ogre::MeshManager::getSingleton().load( "pack/Props/Crate/CrateHigh.mesh", LodGroup );
        ASSERT_TRUE( crate && crate->hasManualLodLevel() && 3 == crate->getNumLodLevels() );
        DropOgreGroup( LodGroup );

        CConversionReport noneReport;
        ASSERT_TRUE( CookLods( "lodnone", "none", GUCEF_NULL, noneReport ) );
        ASSERT_TRUE( UseOgreGroup( LodGroup, GetProfileDir( "lodnone" ) ) );
        Ogre::MeshPtr only = Ogre::MeshManager::getSingleton().load( "pack/Props/Crate/CrateHigh.mesh", LodGroup );
        ASSERT_TRUE( only && 1 == only->getNumLodLevels() );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "lodnone" ) + "/pack/Props/Crate/CrateMid.mesh" ) );
        ASSERT_TRUE( ReportHas( noneReport, REPORTITEM_SKIPPED, "LOD policy none" ) );
        DropOgreGroup( LodGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD settings: the MinLod of the platform of the profile leaves out the first levels of a LOD group, the cooked mesh holds the first level that is used and its LOD document" )
    try
    {
        const CORE::CDataNode fact = MakeLodSettingsFact( 0, 1 );

        // the profile of another platform keeps every level; its LOD document has the MinLod 0 and the hysteresis of the LOD 2
        CCookProfile desktop( "desktop" );
        CConversionReport desktopReport;
        ASSERT_TRUE( CookLodsWithSettings( "lodminlod0", "source", fact, desktop, desktopReport ) );
        ASSERT_FALSE( desktopReport.HasFailures() );
        const CORE::CString desktopFolder = GetProfileDir( "lodminlod0" ) + "/pack/Props/Crate/";
        ASSERT_TRUE( VfsFileExists( desktopFolder + "CrateHigh.mesh" ) && VfsFileExists( desktopFolder + "CrateLow.mesh" ) );
        CORE::CDataNode desktopDocument;
        ASSERT_TRUE( CCanonicalJson::Load( desktopFolder + "CrateHigh.meshlod.json", desktopDocument ) );
        ASSERT_TRUE( 0 == desktopDocument.GetAttributeValueOrChildValueByName( "minLod" ).AsUInt32( 99 ) );
        const CORE::CDataNode* desktopLevels = desktopDocument.FindChild( "levels" );
        ASSERT_TRUE( GUCEF_NULL != desktopLevels && 2 == desktopLevels->GetNrOfDirectChildNodes() );

        // the platform of a profile is named by the profile (without case) or its "platform" setting: "Android" has a MinLod of 1
        CCookProfile android( "android" );
        CConversionReport report;
        ASSERT_TRUE( CookLodsWithSettings( "lodminlod1", "source", fact, android, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString folder = GetProfileDir( "lodminlod1", "android" ) + "/pack/Props/Crate/";
        ASSERT_FALSE( VfsFileExists( folder + "CrateHigh.mesh" ) );
        ASSERT_TRUE( VfsFileExists( folder + "CrateMid.mesh" ) && VfsFileExists( folder + "CrateLow.mesh" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "MinLod 1 of the LOD settings or the profile: the first 1 level(s) of the group are left out" ) );
        const CORE::CString scene = ReadVfsText( folder + "Crate.scene" );
        ASSERT_TRUE( scene.HasSubstr( "Crate_LOD1" ) >= 0 && scene.HasSubstr( "Crate_LOD0" ) < 0 && scene.HasSubstr( "Crate_LOD2" ) < 0 );
        ASSERT_TRUE( UseOgreGroup( LodGroup, GetProfileDir( "lodminlod1", "android" ) ) );
        Ogre::MeshPtr mid = Ogre::MeshManager::getSingleton().load( "pack/Props/Crate/CrateMid.mesh", LodGroup );
        ASSERT_TRUE( mid && 2 == mid->getNumLodLevels() );
        if ( mid && 2 == mid->getNumLodLevels() )
        {
            ASSERT_TRUE( "pack/Props/Crate/CrateLow.mesh" == mid->getLodLevel( 1 ).manualName );
            ASSERT_TRUE( Near( (float) mid->getLodLevel( 1 ).userValue, QuarterPi * 0.1f * 0.1f ) );
        }
        DropOgreGroup( LodGroup );

        // the LOD document of the mesh: the first source LOD it shows and the level with the hysteresis of its LOD group
        CORE::CDataNode document;
        ASSERT_TRUE( CCanonicalJson::Load( folder + "CrateMid.meshlod.json", document ) );
        ASSERT_TRUE( document.GetAttributeValueOrChildValueByName( "format" ).AsString() == "meshlod" );
        ASSERT_TRUE( 1 == document.GetAttributeValueOrChildValueByName( "minLod" ).AsUInt32( 99 ) );
        const CORE::CDataNode* levels = document.FindChild( "levels" );
        ASSERT_TRUE( GUCEF_NULL != levels && 1 == levels->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != levels && 1 == levels->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode* level = levels->GetFirstChild();
            ASSERT_TRUE( 1 == level->GetAttributeValueOrChildValueByName( "lod" ).AsUInt32( 0 ) );
            ASSERT_TRUE( Near( level->GetAttributeValueOrChildValueByName( "screenSize" ).AsFloat32( 0.0f ), 0.1f ) );
            // the LOD group at the position 2 of the settings has the hysteresis; the level at position 1 of the cooked mesh is the LOD 2 of the source
            ASSERT_TRUE( Near( level->GetAttributeValueOrChildValueByName( "hysteresis" ).AsFloat32( -1.0f ), CMeshLodDocument::ToValueFraction( 0.1f, 0.02f ) ) );
        }

        // a MinLod beyond the levels of the group keeps the last level
        const CORE::CDataNode beyond = MakeLodSettingsFact( 5, 5 );
        CConversionReport beyondReport;
        ASSERT_TRUE( CookLodsWithSettings( "lodminlod5", "source", beyond, desktop, beyondReport ) );
        ASSERT_FALSE( beyondReport.HasFailures() );
        const CORE::CString beyondFolder = GetProfileDir( "lodminlod5" ) + "/pack/Props/Crate/";
        ASSERT_TRUE( VfsFileExists( beyondFolder + "CrateLow.mesh" ) && !VfsFileExists( beyondFolder + "CrateHigh.mesh" ) && !VfsFileExists( beyondFolder + "CrateMid.mesh" ) );

        // the policy none keeps the first level that is used
        CConversionReport noneReport;
        ASSERT_TRUE( CookLodsWithSettings( "lodminlodnone", "none", fact, android, noneReport ) );
        const CORE::CString noneFolder = GetProfileDir( "lodminlodnone", "android" ) + "/pack/Props/Crate/";
        ASSERT_TRUE( VfsFileExists( noneFolder + "CrateMid.mesh" ) && !VfsFileExists( noneFolder + "CrateHigh.mesh" ) && !VfsFileExists( noneFolder + "CrateLow.mesh" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD settings: the reduction of the LOD groups generates the levels of a mesh without source levels, the platform setting of the profile selects its MinLod" )
    try
    {
        const CORE::CDataNode fact = MakeLodSettingsFact( 0, 1 );
        CCookProfile desktop( "desktop" );
        CConversionReport report;
        ASSERT_TRUE( CookLodsWithSettings( "lodreduce", "generate", fact, desktop, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "triangle count is applied as a reduction of the vertex count" ) );
        const CORE::CString folder = GetProfileDir( "lodreduce" ) + "/pack/Props/Crate/";
        ASSERT_TRUE( UseOgreGroup( LodGroup, GetProfileDir( "lodreduce" ) ) );
        Ogre::MeshPtr grid = Ogre::MeshManager::getSingleton().load( "pack/Props/Crate/GridMesh.mesh", LodGroup );
        ASSERT_TRUE( grid && 3 == grid->getNumLodLevels() );
        if ( grid && 3 == grid->getNumLodLevels() )
        {
            ASSERT_FALSE( grid->hasManualLodLevel() );
            ASSERT_TRUE( Near( (float) grid->getLodLevel( 1 ).userValue, QuarterPi * 0.5f * 0.5f ) );
            ASSERT_TRUE( Near( (float) grid->getLodLevel( 2 ).userValue, QuarterPi * 0.2f * 0.2f ) );
        }
        const size_t fullVertices = grid ? grid->getSubMesh( 0 )->vertexData->vertexCount : 0;
        const size_t reducedIndices = grid && 3 == grid->getNumLodLevels() ? grid->getSubMesh( 0 )->mLodFaceList[ 0 ]->indexCount : 0;
        grid.reset();
        DropOgreGroup( LodGroup );

        // the hysteresis of the LOD group of a level is in the document of the mesh, as a part of the LOD value
        CORE::CDataNode document;
        ASSERT_TRUE( CCanonicalJson::Load( folder + "GridMesh.meshlod.json", document ) );
        ASSERT_TRUE( 0 == document.GetAttributeValueOrChildValueByName( "minLod" ).AsUInt32( 99 ) );
        const CORE::CDataNode* levels = document.FindChild( "levels" );
        ASSERT_TRUE( GUCEF_NULL != levels && 2 == levels->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != levels && 2 == levels->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode* first = levels->GetFirstChild();
            const CORE::CDataNode* second = first->GetNext();
            ASSERT_TRUE( Near( first->GetAttributeValueOrChildValueByName( "hysteresis" ).AsFloat32( -1.0f ), 0.0f ) );
            ASSERT_TRUE( Near( second->GetAttributeValueOrChildValueByName( "screenSize" ).AsFloat32( 0.0f ), 0.2f ) );
            ASSERT_TRUE( Near( second->GetAttributeValueOrChildValueByName( "hysteresis" ).AsFloat32( -1.0f ), CMeshLodDocument::ToValueFraction( 0.2f, 0.02f ) ) );
        }

        // the profile with the platform "Android" has a MinLod of 1: the generated level of LOD 1 is the full detail of the mesh
        CCookProfile mobile( "mobile" );
        mobile.platform = "android";
        mobile.lodBias = 0.0f;
        CConversionReport mobileReport;
        ASSERT_TRUE( CookLodsWithSettings( "lodreducemobile", "generate", fact, mobile, mobileReport ) );
        ASSERT_FALSE( mobileReport.HasFailures() );
        ASSERT_TRUE( ReportHas( mobileReport, REPORTITEM_INFO, "MinLod 1 of the LOD settings or the profile: the first 1 level(s) are left out" ) );
        ASSERT_TRUE( UseOgreGroup( LodGroup, GetProfileDir( "lodreducemobile", "mobile" ) ) );
        Ogre::MeshPtr mobileGrid = Ogre::MeshManager::getSingleton().load( "pack/Props/Crate/GridMesh.mesh", LodGroup );
        ASSERT_TRUE( mobileGrid && 2 == mobileGrid->getNumLodLevels() );
        if ( mobileGrid && 2 == mobileGrid->getNumLodLevels() )
        {
            const Ogre::SubMesh* reduced = mobileGrid->getSubMesh( 0 );
            ASSERT_TRUE( Near( (float) mobileGrid->getLodLevel( 1 ).userValue, QuarterPi * 0.2f * 0.2f ) );
            ASSERT_TRUE( 0 < reducedIndices && reducedIndices == reduced->indexData->indexCount && 1 == reduced->mLodFaceList.size() && reduced->mLodFaceList[ 0 ]->indexCount < reducedIndices );
            ASSERT_TRUE( reduced->vertexData->vertexCount < fullVertices && reduced->vertexData->vertexCount * 3 >= fullVertices );
        }
        CORE::CDataNode mobileDocument;
        ASSERT_TRUE( CCanonicalJson::Load( GetProfileDir( "lodreducemobile", "mobile" ) + "/pack/Props/Crate/GridMesh.meshlod.json", mobileDocument ) );
        ASSERT_TRUE( 1 == mobileDocument.GetAttributeValueOrChildValueByName( "minLod" ).AsUInt32( 99 ) );
        mobileGrid.reset();
        DropOgreGroup( LodGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LOD settings: the reduction table of the termination criteria, the MinLod and the screen sizes by platform, the hysteresis as a part of the LOD value" )
    try
    {
        CORE::CDataNode sidecar( "sidecar", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* fact = sidecar.AddChild( "rig", GUCEF_DATATYPE_OBJECT )->AddChild( "lodSettings", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* minLod = fact->AddChild( "minLod", GUCEF_DATATYPE_OBJECT );
        minLod->SetAttribute( "default", (UInt32) 2 );
        minLod->AddChild( "platforms", GUCEF_DATATYPE_OBJECT )->SetAttribute( "Mobile", (UInt32) 3 );
        CORE::CDataNode* groups = fact->AddChild( "groups", GUCEF_DATATYPE_ARRAY );
        const char* const criteria[ 5 ] = { "SkeletalMeshTerminationCriterion::SMTC_NumOfTriangles", "SkeletalMeshTerminationCriterion::SMTC_NumOfVerts", "SkeletalMeshTerminationCriterion::SMTC_TriangleOrVert",
                                            "SkeletalMeshTerminationCriterion::SMTC_AbsNumOfVerts", "SkeletalMeshTerminationCriterion::SMTC_AbsNumOfTriangles" };
        groups->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT )->AddChild( "screenSize", GUCEF_DATATYPE_OBJECT )->SetAttribute( "default", 1.0f );
        for ( UInt32 c=0; c<5; ++c )
        {
            CORE::CDataNode* group = groups->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode* size = group->AddChild( "screenSize", GUCEF_DATATYPE_OBJECT );
            size->SetAttribute( "default", 0.9f - 0.1f * (Float32) c );
            size->AddChild( "platforms", GUCEF_DATATYPE_OBJECT )->SetAttribute( "MOBILE", 0.5f - 0.05f * (Float32) c );
            CORE::CDataNode* reduction = group->AddChild( "reduction", GUCEF_DATATYPE_OBJECT );
            reduction->SetAttribute( "terminationCriterion", criteria[ c ] );
            reduction->SetAttribute( "trianglesPercentage", 0.5f );
            reduction->SetAttribute( "verticesPercentage", 0.25f );
            reduction->SetAttribute( "maxVertices", (UInt32) 100 );
            reduction->SetAttribute( "maxTriangles", (UInt32) 300 );
        }

        CLodSettingsFacts facts;
        ASSERT_FALSE( facts.IsPresent() );
        ASSERT_TRUE( facts.Read( sidecar ) && facts.IsPresent() );
        ASSERT_TRUE( 6 == facts.GetGroupCount() );
        CCookProfile desktop( "desktop" );
        CCookProfile mobile( "Mobile" );
        CCookProfile other( "other" );
        other.platform = "mobile";
        ASSERT_TRUE( 2 == facts.GetMinLod( desktop ) && 3 == facts.GetMinLod( mobile ) && 3 == facts.GetMinLod( other ) );
        ASSERT_TRUE( Near( facts.GetScreenSize( 1, desktop ), 0.9f ) && Near( facts.GetScreenSize( 1, mobile ), 0.5f ) && Near( facts.GetScreenSize( 2, other ), 0.45f ) );
        ASSERT_TRUE( Near( facts.GetScreenSize( 9, desktop ), 0.0f ) );

        // the percentages that stay: triangles 0.5, vertices 0.25, the least reduction of both, and the maximums of a mesh of 1000 vertices and 1500 triangles
        CLodTable::TLevelVector levels;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( 5 == facts.BuildReductionTable( desktop, 1, 1000, 1500, levels, notes ) );
        if ( 5 == levels.size() )
        {
            ASSERT_TRUE( Near( levels[ 0 ].GetReduction(), 0.5f ) );
            ASSERT_TRUE( Near( levels[ 1 ].GetReduction(), 0.75f ) );
            ASSERT_TRUE( Near( levels[ 2 ].GetReduction(), 0.5f ) );
            ASSERT_TRUE( Near( levels[ 3 ].GetReduction(), 0.9f ) );
            ASSERT_TRUE( Near( levels[ 4 ].GetReduction(), 0.8f ) );
            ASSERT_TRUE( Near( levels[ 0 ].GetScreenRelativeHeight(), 0.9f ) && Near( levels[ 4 ].GetScreenRelativeHeight(), 0.5f ) );
        }
        ASSERT_FALSE( notes.empty() );

        // the groups before 'firstLod' make no level, the screen sizes are those of the platform
        levels.clear();
        notes.clear();
        ASSERT_TRUE( 2 == facts.BuildReductionTable( mobile, 4, 1000, 1500, levels, notes ) );
        if ( 2 == levels.size() )
            ASSERT_TRUE( Near( levels[ 0 ].GetScreenRelativeHeight(), 0.35f ) && Near( levels[ 1 ].GetScreenRelativeHeight(), 0.3f ) );

        // the hysteresis in screen height as a part of the LOD value, which grows with the square of the height
        ASSERT_TRUE( Near( CMeshLodDocument::ToValueFraction( 0.5f, 0.0f ), 0.0f ) );
        ASSERT_TRUE( Near( CMeshLodDocument::ToValueFraction( 0.5f, 0.1f ), 0.5625f ) );
        ASSERT_TRUE( CMeshLodDocument::ToValueFraction( 0.5f, 0.9f ) < 100.0f );
        CORE::CDataNode document;
        CLodTable::TLevelVector none;
        ASSERT_FALSE( CMeshLodDocument::Build( 0, none, document ) );
        ASSERT_TRUE( CMeshLodDocument::Build( 2, none, document ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: a +Y normal map shades a cooked quad like geometry tilted the same way, with generated tangents (also mirrored UVs) and with the tangents of the source" )
    try
    {
        MakeWorkFolder( "normalmap" );
        ASSERT_TRUE( WriteTestPng( "work/normalmap/src/tex/normal.png", 4, 4, 128, 128, 255, 255 ) );
        CAssetScene scene;
        CAssetTexture normalTexture;
        normalTexture.name = "normal.png";
        normalTexture.sources.push_back( "work/normalmap/src/tex/normal.png" );
        normalTexture.usage = TEXTUREUSAGE_NORMAL;
        scene.textures.push_back( normalTexture );
        const UInt32 normal = (UInt32) scene.textures.size() - 1;
        CAssetMaterial bumpy;
        bumpy.name = "Bumpy";
        bumpy.normalTexture = CAssetTextureReference( (Int32) normal );
        scene.materials.push_back( bumpy );
        // the tangent of a glTF file for a quad with the top of its texture at +X and u along +Y: cross( +Z, +Y ) * -1 = +X
        const Float32 fileTangent[ 4 ] = { 0.0f, 1.0f, 0.0f, -1.0f };
        scene.meshes.push_back( MakeNormalMapQuad( "Generated", false, false, GUCEF_NULL ) );
        scene.meshes.push_back( MakeNormalMapQuad( "Mirrored", false, true, GUCEF_NULL ) );
        scene.meshes.push_back( MakeNormalMapQuad( "Turned", true, false, GUCEF_NULL ) );
        scene.meshes.push_back( MakeNormalMapQuad( "FromSource", true, false, fileTangent ) );
        const char* const nodes[ 4 ] = { "GeneratedNode", "MirroredNode", "TurnedNode", "FromSourceNode" };
        for ( UInt32 m=0; m<4; ++m )
            scene.nodes[ scene.AddNode( nodes[ m ] ) ].mesh = (Int32) m;

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "normalmap", "Props/Tile.fbx", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "normalmap", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "tangents of submesh" ) );
        ASSERT_TRUE( UseOgreGroup( NormalMapGroup, GetProfileDir( "normalmap" ) ) );

        Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
        ASSERT_TRUE( 0 == CountWrongShadedVertices( meshes.load( "pack/Props/Tile/Generated.mesh", NormalMapGroup ), Ogre::Vector3::UNIT_Y, Ogre::Vector3::UNIT_X ) );
        ASSERT_TRUE( 0 == CountWrongShadedVertices( meshes.load( "pack/Props/Tile/Mirrored.mesh", NormalMapGroup ), Ogre::Vector3::UNIT_Y, Ogre::Vector3::NEGATIVE_UNIT_X ) );
        ASSERT_TRUE( 0 == CountWrongShadedVertices( meshes.load( "pack/Props/Tile/Turned.mesh", NormalMapGroup ), Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y ) );
        // the tangents of the source are kept as they are, w included
        Ogre::MeshPtr fromSource = meshes.load( "pack/Props/Tile/FromSource.mesh", NormalMapGroup );
        ASSERT_TRUE( 0 == CountWrongShadedVertices( fromSource, Ogre::Vector3::UNIT_X, Ogre::Vector3::UNIT_Y ) );
        float t[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( fromSource && ReadVertexFloats( fromSource->getSubMesh( 0 ), Ogre::VES_TANGENT, 0, t, 4 ) && Near( t[ 1 ], 1.0f ) && Near( t[ 3 ], -1.0f ) );
        DropOgreGroup( NormalMapGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: a +Y normal map shades a cooked quad like tilted geometry when the tangents come from the GenerateTangents post-processor of the import" )
    try
    {
        MakeWorkFolder( "normalmappost" );
        ASSERT_TRUE( WriteTestPng( "work/normalmappost/src/tex/normal.png", 4, 4, 128, 128, 255, 255 ) );
        CAssetScene scene;
        CAssetTexture normalTexture;
        normalTexture.name = "normal.png";
        normalTexture.sources.push_back( "work/normalmappost/src/tex/normal.png" );
        normalTexture.usage = TEXTUREUSAGE_NORMAL;
        scene.textures.push_back( normalTexture );
        CAssetMaterial bumpy;
        bumpy.name = "Bumpy";
        bumpy.normalTexture = CAssetTextureReference( 0 );
        scene.materials.push_back( bumpy );
        scene.meshes.push_back( MakeNormalMapQuad( "PostProcessed", false, false, GUCEF_NULL ) );
        scene.nodes[ scene.AddNode( "PostProcessedNode" ) ].mesh = 0;
        // what the pipeline does by default (CIAssetImporter::GetDefaultPostProcessors()) before the intermediate is written
        CGenerateTangentsPostProcessor processor;
        CConversionReport importReport;
        ASSERT_TRUE( processor.Process( scene, CORE::CDataNode(), importReport ) && scene.meshes[ 0 ].subMeshes[ 0 ].HasTangents() );

        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "normalmappost", "Props/Tile.fbx", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "normalmappost", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_FALSE( ReportHas( report, REPORTITEM_INFO, "tangents of submesh" ) );
        ASSERT_TRUE( UseOgreGroup( NormalMapGroup, GetProfileDir( "normalmappost" ) ) );
        ASSERT_TRUE( 0 == CountWrongShadedVertices( Ogre::MeshManager::getSingleton().load( "pack/Props/Tile/PostProcessed.mesh", NormalMapGroup ), Ogre::Vector3::UNIT_Y, Ogre::Vector3::UNIT_X ) );
        DropOgreGroup( NormalMapGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    CConversionReport playbackReport;
    bool playbackCooked = false;
    Ogre::SkeletonPtr playbackSkeleton;

    GUCEF_TESTFW_TESTCASE( "Animation: a bone and a node whose keys begin after the clip and end before it are held at their first and last key by Ogre's playback, as glTF plays them" )
    try
    {
        playbackCooked = CookPlayback( playbackReport );
        ASSERT_TRUE( playbackCooked );
        ASSERT_FALSE( playbackReport.HasFailures() );
        ASSERT_TRUE( UseOgreGroup( PlaybackGroup, GetProfileDir( "playback" ), false ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Characters/Chain/RibbonMesh.mesh", PlaybackGroup );
        playbackSkeleton = mesh ? mesh->getSkeleton() : Ogre::SkeletonPtr();
        ASSERT_TRUE( (bool) playbackSkeleton );
        if ( playbackSkeleton )
            playbackSkeleton->load();
        Ogre::SceneManager* sceneManager = LoadPlaybackScene();
        ASSERT_TRUE( playbackSkeleton && playbackSkeleton->hasAnimation( "Gesture" ) );
        ASSERT_TRUE( sceneManager->hasSceneNode( "Lever" ) && sceneManager->hasAnimation( "Gesture/Lever" ) );
        if ( playbackSkeleton && playbackSkeleton->hasAnimation( "Gesture" ) && sceneManager->hasSceneNode( "Lever" ) && sceneManager->hasAnimation( "Gesture/Lever" ) )
        {
            Ogre::Animation* gesture = playbackSkeleton->getAnimation( "Gesture" );
            Ogre::Animation* leverGesture = sceneManager->getAnimation( "Gesture/Lever" );
            Ogre::SceneNode* lever = sceneManager->getSceneNode( "Lever" );
            ASSERT_TRUE( Near( (float) gesture->getLength(), 2.0f ) && Near( (float) leverGesture->getLength(), 2.0f ) );
            const Float32 times[ 17 ] = { 0.0f, 0.1f, 0.25f, 0.49f, 0.5f, 0.6f, 0.75f, 0.9f, 1.0f, 1.1f, 1.25f, 1.4f, 1.5f, 1.6f, 1.8f, 1.99f, 2.0f };
            UInt32 wrongBone = 0, wrongNode = 0;
            Float32 worstBone = 0.0f, worstNode = 0.0f, worstMove = 0.0f;
            for ( UInt32 i=0; i<17; ++i )
            {
                playbackSkeleton->reset( true );
                gesture->apply( playbackSkeleton.get(), times[ i ] );
                const Ogre::Bone* tip = playbackSkeleton->getBone( "J1" );
                const Ogre::Quaternion expected( Ogre::Degree( SampleAsGltf( GestureBoneTurn.times, GestureBoneTurn.degrees, GestureBoneTurn.count, times[ i ] ) ), Ogre::Vector3::UNIT_Z );
                const Float32 turn = DegreesBetween( expected, tip->getOrientation() );
                const Float32 depths[ 2 ] = { TipMoves[ 0 ][ 2 ], TipMoves[ 1 ][ 2 ] };
                const Float32 move = fabsf( (Float32) tip->getPosition().z - SampleAsGltf( TipMoveTimes, depths, 2, times[ i ] ) );
                worstBone = turn > worstBone ? turn : worstBone;
                worstMove = move > worstMove ? move : worstMove;
                if ( turn > 0.1f || move > 1.0e-4f )
                    ++wrongBone;

                lever->resetToInitialState();
                leverGesture->apply( times[ i ] );
                const Ogre::Quaternion expectedLever( Ogre::Degree( SampleAsGltf( GestureNodeTurn.times, GestureNodeTurn.degrees, GestureNodeTurn.count, times[ i ] ) ), Ogre::Vector3::UNIT_Y );
                const Float32 leverTurn = DegreesBetween( expectedLever, lever->getOrientation() );
                worstNode = leverTurn > worstNode ? leverTurn : worstNode;
                if ( leverTurn > 0.1f )
                    ++wrongNode;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Playback test: partial key ranges: worst bone turn " << worstBone << " deg, bone move " << worstMove << ", node turn " << worstNode << " deg" );
            ASSERT_TRUE( 0 == wrongBone );
            ASSERT_TRUE( 0 == wrongNode );
            playbackSkeleton->reset( true );
        }
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Animation: a wide turn between two keys plays back within 0.1 degree of the spherical interpolation of glTF, for a bone and for a node" )
    try
    {
        ASSERT_TRUE( playbackCooked && (bool) playbackSkeleton );
        Ogre::SceneManager* sceneManager = LoadPlaybackScene();
        ASSERT_TRUE( playbackSkeleton && playbackSkeleton->hasAnimation( "Swing" ) );
        ASSERT_TRUE( sceneManager->hasSceneNode( "Lever" ) && sceneManager->hasAnimation( "Swing/Lever" ) );
        if ( playbackSkeleton && playbackSkeleton->hasAnimation( "Swing" ) && sceneManager->hasSceneNode( "Lever" ) && sceneManager->hasAnimation( "Swing/Lever" ) )
        {
            Ogre::Animation* swing = playbackSkeleton->getAnimation( "Swing" );
            Ogre::Animation* leverSwing = sceneManager->getAnimation( "Swing/Lever" );
            Ogre::SceneNode* lever = sceneManager->getSceneNode( "Lever" );
            // a .skeleton file keeps no interpolation mode, a .scene file does
            ASSERT_TRUE( Ogre::Animation::RIM_LINEAR == swing->getRotationInterpolationMode() );
            ASSERT_TRUE( Ogre::Animation::RIM_SPHERICAL == leverSwing->getRotationInterpolationMode() );
            Float32 worstBone = 0.0f, worstNode = 0.0f;
            for ( UInt32 i=0; i<=1000; ++i )
            {
                const Float32 time = (Float32) i * 0.001f;
                const Float32 angle = SampleAsGltf( SwingTurn.times, SwingTurn.degrees, SwingTurn.count, time );
                playbackSkeleton->reset( true );
                swing->apply( playbackSkeleton.get(), time );
                const Float32 turn = DegreesBetween( Ogre::Quaternion( Ogre::Degree( angle ), Ogre::Vector3::UNIT_Z ), playbackSkeleton->getBone( "J1" )->getOrientation() );
                worstBone = turn > worstBone ? turn : worstBone;
                lever->resetToInitialState();
                leverSwing->apply( time );
                const Float32 leverTurn = DegreesBetween( Ogre::Quaternion( Ogre::Degree( angle ), Ogre::Vector3::UNIT_Y ), lever->getOrientation() );
                worstNode = leverTurn > worstNode ? leverTurn : worstNode;
            }
            const unsigned short boneKeys = swing->getNodeTrack( 1 )->getNumKeyFrames();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Playback test: 170 degrees between two keys: worst bone error " << worstBone << " deg with " << boneKeys << " keys, node error " << worstNode << " deg" );
            ASSERT_TRUE( worstBone <= 0.1f );
            ASSERT_TRUE( worstNode <= 0.1f );
            // the cost: three keys on the arc of the bone, none in the scene file and none for the narrow turns of Gesture
            ASSERT_TRUE( 5 == boneKeys && 2 == leverSwing->getNodeTrack( 0 )->getNumKeyFrames() );
            ASSERT_TRUE( playbackSkeleton->hasAnimation( "Gesture" ) && 5 == playbackSkeleton->getAnimation( "Gesture" )->getNodeTrack( 1 )->getNumKeyFrames() );
            ASSERT_TRUE( ReportHas( playbackReport, REPORTITEM_INFO, "3 key(s) added between joint keys" ) );
            playbackSkeleton->reset( true );
        }
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    playbackSkeleton.reset();
    DropOgreGroup( PlaybackGroup );

    GUCEF_TESTFW_TESTCASE( "Animation: cubic spline keys play back as the glTF curves with their tangents, for a bone and for a node" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookSpline( report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( UseOgreGroup( SplineGroup, GetProfileDir( "spline" ), false ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Characters/Chain/RibbonMesh.mesh", SplineGroup );
        Ogre::SkeletonPtr skeleton = mesh ? mesh->getSkeleton() : Ogre::SkeletonPtr();
        ASSERT_TRUE( (bool) skeleton );
        if ( skeleton )
            skeleton->load();
        Ogre::SceneManager* sceneManager = LoadPlaybackScene( SplineGroup );
        ASSERT_TRUE( skeleton && skeleton->hasAnimation( "Curve" ) && skeleton->hasAnimation( "Straight" ) );
        ASSERT_TRUE( sceneManager->hasSceneNode( "Lever" ) && sceneManager->hasAnimation( "Curve/Lever" ) );
        if ( skeleton && skeleton->hasAnimation( "Curve" ) && skeleton->hasAnimation( "Straight" ) && sceneManager->hasSceneNode( "Lever" ) && sceneManager->hasAnimation( "Curve/Lever" ) )
        {
            Ogre::Animation* curve = skeleton->getAnimation( "Curve" );
            Ogre::Animation* leverCurve = sceneManager->getAnimation( "Curve/Lever" );
            Ogre::SceneNode* lever = sceneManager->getSceneNode( "Lever" );
            Float32 boneTurn = 0.0f, boneMove = 0.0f, nodeTurn = 0.0f, nodeMove = 0.0f;
            for ( UInt32 i=0; i<=2000; ++i )
            {
                const Float32 time = (Float32) i * 0.001f;
                skeleton->reset( true );
                curve->apply( skeleton.get(), time );
                const Ogre::Bone* tip = skeleton->getBone( "J1" );
                const Float32 turn = DegreesBetween( SplineTurnAsGltf( CurveBoneTurn, time ), tip->getOrientation() );
                const Float32 move = SplineDistance( CurveBoneMove, time, tip->getPosition() );
                lever->resetToInitialState();
                leverCurve->apply( time );
                const Float32 leverTurn = DegreesBetween( SplineTurnAsGltf( CurveNodeTurn, time ), lever->getOrientation() );
                const Float32 leverMove = SplineDistance( CurveNodeMove, time, lever->getPosition() );
                boneTurn = turn > boneTurn ? turn : boneTurn;
                boneMove = move > boneMove ? move : boneMove;
                nodeTurn = leverTurn > nodeTurn ? leverTurn : nodeTurn;
                nodeMove = leverMove > nodeMove ? leverMove : nodeMove;
            }
            const unsigned short boneKeys = curve->getNodeTrack( 1 )->getNumKeyFrames();
            const unsigned short nodeKeys = leverCurve->getNodeTrack( 0 )->getNumKeyFrames();
            const unsigned short straightKeys = skeleton->getAnimation( "Straight" )->getNodeTrack( 0 )->getNumKeyFrames();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Playback test: cubic splines: worst bone turn " << boneTurn << " deg, bone move " << boneMove << " m, node turn " << nodeTurn <<
                                              " deg, node move " << nodeMove << " m; keys: bone " << boneKeys << ", node " << nodeKeys << ", straight " << straightKeys );
            ASSERT_TRUE( boneTurn <= 0.1f );
            ASSERT_TRUE( nodeTurn <= 0.1f );
            ASSERT_TRUE( boneMove <= 2.0e-4f );
            ASSERT_TRUE( nodeMove <= 2.0e-4f );
            ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "added along the cubic splines of joint keys" ) );
            ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "added along the cubic splines of the node" ) );
            // keys are only added where the curve leaves the straight line
            ASSERT_TRUE( 2 == straightKeys );
            ASSERT_TRUE( boneKeys > 5 && boneKeys <= 200 && nodeKeys > 2 && nodeKeys <= 200 );
            skeleton->reset( true );
        }
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        skeleton.reset();
        mesh.reset();
        DropOgreGroup( SplineGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    TestInMemoryBuild();
}

/*-------------------------------------------------------------------------*/
