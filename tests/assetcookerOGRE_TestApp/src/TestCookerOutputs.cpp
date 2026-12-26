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

#include <string.h>

#include "Ogre.h"
#include "OgreCodec.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCookerSupport.h"
#include "TestCookerScenes.h"
#include "AssetConverterLib_CContentHash.h"
#include "AssetConverterLib_CDdsImageWriter.h"
#include "AssetConverterLib_CAssetTexture.h"
#include "TestCookerOutputs.h"

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#include "gucefIMAGE_CDdsFile.h"
#include "gucefMATH_CFloat16.h"
#include "gucefVFS_CVFS.h"
#include "gucefVFS_CVfsGlobal.h"
#include "CDynamicBuffer.h"
#include <math.h>
#include <string.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const Ogre::String HouseGroup = "CookerHouse";
const CORE::CString HouseFolder = "pack/Models/House/";

/** Cooks the house of BuildHouseScene() as "Models/House.fbx" into "work/<folder>" with the profile */
bool
CookHouse( const CORE::CString& folder, const CCookProfile& profile, CConversionReport& report )
{
    MakeWorkFolder( folder );
    const CORE::CString root = "work/" + folder;
    if ( !WriteTestPng( root + "/src/tex/wood.png", 8, 8, 120, 80, 40, 255 ) || !WriteTestPng( root + "/inter/textures/paint.png", 4, 2, 10, 20, 200, 255 ) )
        return false;
    CAssetScene scene;
    BuildHouseScene( scene, root + "/src/tex/wood.png", root + "/inter/textures/paint.png" );
    CCookSettings settings;
    settings.profile = profile;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, folder, "Models/House.fbx", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( folder, settings, report );
}

/** The files below a folder of the VFS, relative to it, sorted */
void
ListFiles( const CORE::CString& folder, CORE::CString::StringVector& files )
{
    VFS::CVFS::TStringVector listed;
    VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( listed, folder, true, true, CORE::CString::Empty, GUCEF_UINT32MAX );
    files.clear();
    for ( size_t i=0; i<listed.size(); ++i )
    {
        CORE::CString relative;
        if ( CVfsPaths::MakeRelative( folder, CVfsPaths::Normalize( listed[ i ] ), relative ) )
            files.push_back( relative );
    }
    std::sort( files.begin(), files.end() );
}

bool
SameBytes( const CORE::CString& a, const CORE::CString& b )
{
    CORE::CDynamicBuffer first;
    CORE::CDynamicBuffer second;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.LoadFile( first, a, "rb" ) || !vfs.LoadFile( second, b, "rb" ) )
        return false;
    return first.GetDataSize() == second.GetDataSize() && 0 == memcmp( first.GetConstBufferPtr(), second.GetConstBufferPtr(), first.GetDataSize() );
}

/** Loads a DotScene file of the group into a new scene manager */
Ogre::SceneManager*
LoadScene( const Ogre::String& file )
{
    Ogre::ResourceGroupManager::getSingleton().setWorldResourceGroupName( HouseGroup );
    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
    Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( file, HouseGroup );
    Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( sceneManager->getRootSceneNode() ) );
    return sceneManager;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
PutLe32( GUCEF::vector< UInt8 >& out, UInt32 v )
{
    for ( UInt32 i=0; i<4; ++i )
        out.push_back( (UInt8) ( ( v >> ( 8 * i ) ) & 0xff ) );
}

void
PutText( GUCEF::vector< UInt8 >& out, const char* text )
{
    for ( const char* c = text; *c != '\0'; ++c )
        out.push_back( (UInt8) *c );
    out.push_back( 0 );
}

void
PutAttribute( GUCEF::vector< UInt8 >& out, const char* name, const char* type, const GUCEF::vector< UInt8 >& value )
{
    PutText( out, name );
    PutText( out, type );
    PutLe32( out, (UInt32) value.size() );
    out.insert( out.end(), value.begin(), value.end() );
}

bool
StoreBytes( const CORE::CString& vfsPath, const GUCEF::vector< UInt8 >& bytes )
{
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CORE::StripFilename( vfsPath ) );
    return vfs.StoreAsFile( vfsPath, buffer, 0, true );
}

/** An OpenEXR file without compression, one scanline per block, with the channels B, G, R of 32 bit floats; 'rgb' has 3 floats per pixel */
bool
WriteTestExr( const CORE::CString& vfsPath, UInt32 width, UInt32 height, const Float32* rgb )
{
    GUCEF::vector< UInt8 > file;
    const UInt8 magic[ 8 ] = { 0x76, 0x2f, 0x31, 0x01, 2, 0, 0, 0 };
    file.insert( file.end(), magic, magic + 8 );
    GUCEF::vector< UInt8 > channels;
    const char* const names[ 3 ] = { "B", "G", "R" };
    for ( UInt32 c=0; c<3; ++c )
    {
        PutText( channels, names[ c ] );
        PutLe32( channels, 2 );     // 32 bit float
        PutLe32( channels, 0 );     // pLinear and the reserved bytes
        PutLe32( channels, 1 );
        PutLe32( channels, 1 );
    }
    channels.push_back( 0 );
    PutAttribute( file, "channels", "chlist", channels );
    GUCEF::vector< UInt8 > value( 1, 0 );
    PutAttribute( file, "compression", "compression", value );
    GUCEF::vector< UInt8 > box;
    PutLe32( box, 0 ); PutLe32( box, 0 ); PutLe32( box, width - 1 ); PutLe32( box, height - 1 );
    PutAttribute( file, "dataWindow", "box2i", box );
    PutAttribute( file, "displayWindow", "box2i", box );
    PutAttribute( file, "lineOrder", "lineOrder", value );
    GUCEF::vector< UInt8 > one;
    const Float32 oneValue = 1.0f;
    UInt32 oneBits = 0;
    memcpy( &oneBits, &oneValue, 4 );
    PutLe32( one, oneBits );
    PutAttribute( file, "pixelAspectRatio", "float", one );
    GUCEF::vector< UInt8 > centre;
    PutLe32( centre, 0 ); PutLe32( centre, 0 );
    PutAttribute( file, "screenWindowCenter", "v2f", centre );
    PutAttribute( file, "screenWindowWidth", "float", one );
    file.push_back( 0 );
    const UInt32 lineBytes = 8 + width * 3 * 4;
    const UInt64 tableStart = file.size();
    UInt64 offset = tableStart + 8ULL * height;
    for ( UInt32 y=0; y<height; ++y )
    {
        PutLe32( file, (UInt32) ( offset & 0xffffffffULL ) );
        PutLe32( file, (UInt32) ( offset >> 32 ) );
        offset += lineBytes;
    }
    for ( UInt32 y=0; y<height; ++y )
    {
        PutLe32( file, y );
        PutLe32( file, width * 3 * 4 );
        for ( UInt32 c=0; c<3; ++c )
            for ( UInt32 x=0; x<width; ++x )
            {
                UInt32 bits = 0;
                memcpy( &bits, &rgb[ ( y * width + x ) * 3 + ( 2 - c ) ], 4 );
                PutLe32( file, bits );
            }
    }
    return StoreBytes( vfsPath, file );
}

/** A Radiance file with flat (not run length encoded) RGBE texels; 'rgb' has 3 floats per pixel */
bool
WriteTestHdr( const CORE::CString& vfsPath, UInt32 width, UInt32 height, const Float32* rgb )
{
    GUCEF::vector< UInt8 > file;
    const CORE::CString header = "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y " + CORE::UInt32ToString( height ) + " +X " + CORE::UInt32ToString( width ) + "\n";
    file.insert( file.end(), header.C_String(), header.C_String() + header.ByteSize() - 1 );
    for ( UInt32 i=0; i<width*height; ++i )
    {
        const Float32 m = rgb[ i*3 ] > rgb[ i*3+1 ] ? ( rgb[ i*3 ] > rgb[ i*3+2 ] ? rgb[ i*3 ] : rgb[ i*3+2 ] ) : ( rgb[ i*3+1 ] > rgb[ i*3+2 ] ? rgb[ i*3+1 ] : rgb[ i*3+2 ] );
        int e = 0;
        const Float32 f = m > 1e-32f ? frexpf( m, &e ) : 0.0f;
        const Float32 scale = m > 1e-32f ? f * 256.0f / m : 0.0f;
        file.push_back( (UInt8) ( rgb[ i*3 ] * scale ) );
        file.push_back( (UInt8) ( rgb[ i*3+1 ] * scale ) );
        file.push_back( (UInt8) ( rgb[ i*3+2 ] * scale ) );
        file.push_back( m > 1e-32f ? (UInt8) ( e + 128 ) : 0 );
    }
    return StoreBytes( vfsPath, file );
}

/** The half float texel as a float */
Float32
HalfAt( const IMAGE::CDdsFile& dds, UInt32 texel, UInt32 channel )
{
    const UInt16* texels = reinterpret_cast< const UInt16* >( dds.GetLevelData( 0, 0 ) );
    if ( GUCEF_NULL == texels )
        return -1.0f;
    return MATH::CFloat16::FromBits( texels[ texel * 4 + channel ] ).ToFloat32();
}

}

/*-------------------------------------------------------------------------*/

void
PerformCookerOutputsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Outputs" );

    CConversionReport report;
    bool cooked = false;

    GUCEF_TESTFW_TESTCASE( "DotScene: the scene of the asset loads with OgrePlugin_DotScene: nodes, entities with the cooked meshes, the light, user data and a node animation" )
    try
    {
        cooked = CookHouse( "house", CCookProfile(), report );
        ASSERT_TRUE( cooked );
        ASSERT_FALSE( report.HasFailures() );
        // Verify canonical .gupscene.json is emitted alongside DotScene .scene
        const CORE::CString gupSceneText = ReadVfsText( GetProfileDir( "house" ) + "/" + HouseFolder + "House.gupscene.json" );
        ASSERT_FALSE( gupSceneText.IsNULLOrEmpty() );
        ASSERT_TRUE( gupSceneText.HasSubstr( "\"gupscene\"" ) >= 0 );
        ASSERT_TRUE( gupSceneText.HasSubstr( "\"House\"" ) >= 0 );
        ASSERT_TRUE( gupSceneText.HasSubstr( "\"Door\"" ) >= 0 );
        ASSERT_TRUE( gupSceneText.HasSubstr( "\"Lamp\"" ) >= 0 );
        ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "scene" ) );
        ASSERT_TRUE( UseOgreGroup( HouseGroup, GetProfileDir( "house" ), false ) );
        Ogre::SceneManager* sceneManager = LoadScene( ( HouseFolder + "House.scene" ).STL_String() );
        ASSERT_TRUE( GUCEF_NULL != sceneManager );
        if ( GUCEF_NULL != sceneManager )
        {
            const char* const nodes[ 5 ] = { "House", "Door", "Lamp", "Sign", "Fan" };
            for ( UInt32 n=0; n<5; ++n )
                ASSERT_TRUE( sceneManager->hasSceneNode( nodes[ n ] ) );
            if ( sceneManager->hasSceneNode( "House" ) && sceneManager->hasSceneNode( "Door" ) )
            {
                Ogre::SceneNode* house = sceneManager->getSceneNode( "House" );
                ASSERT_TRUE( sceneManager->getRootSceneNode() == house->getParent() );
                ASSERT_TRUE( Near( (float) house->getPosition().x, 1.0f ) && Near( (float) house->getPosition().z, 2.0f ) );
                ASSERT_TRUE( house == sceneManager->getSceneNode( "Door" )->getParent() );
            }
            ASSERT_TRUE( sceneManager->hasEntity( "House" ) && sceneManager->hasEntity( "Door" ) && sceneManager->hasEntity( "Sign" ) && sceneManager->hasEntity( "Fan" ) );
            if ( sceneManager->hasEntity( "House" ) && sceneManager->hasEntity( "Sign" ) )
            {
                ASSERT_TRUE( ( HouseFolder + "HouseMesh.mesh" ).STL_String() == sceneManager->getEntity( "House" )->getMesh()->getName() );
                ASSERT_TRUE( sceneManager->getEntity( "House" )->getMesh() == sceneManager->getEntity( "Sign" )->getMesh() );
                const Ogre::Any tag = sceneManager->getSceneNode( "Sign" )->getUserObjectBindings().getUserAny( "tag" );
                ASSERT_TRUE( tag.has_value() && "sign" == Ogre::any_cast< Ogre::String >( tag ) );
            }
            // the materials come with the meshes; the scene of the asset overrides none
            ASSERT_TRUE( ReadVfsText( GetProfileDir( "house" ) + "/" + HouseFolder + "House.scene" ).HasSubstr( "material=" ) < 0 );
            ASSERT_TRUE( sceneManager->hasLight( "Lamp" ) );
            if ( sceneManager->hasLight( "Lamp" ) )
            {
                Ogre::Light* light = sceneManager->getLight( "Lamp" );
                ASSERT_TRUE( Ogre::Light::LT_POINT == light->getType() );
                ASSERT_TRUE( Near( light->getDiffuseColour().g, 0.9f ) && Near( (float) light->getPowerScale(), 5.0f ) && Near( (float) light->getAttenuationRange(), 10.0f ) );
            }
            ASSERT_TRUE( sceneManager->hasAnimation( "Spin/Fan" ) );
            if ( sceneManager->hasAnimation( "Spin/Fan" ) )
                ASSERT_TRUE( Near( (float) sceneManager->getAnimation( "Spin/Fan" )->getLength(), 2.0f ) && 3 == sceneManager->getAnimation( "Spin/Fan" )->getNodeTrack( 0 )->getNumKeyFrames() );
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DotScene: a prefab becomes a scene of its own, with the material override of its instance" )
    try
    {
        ASSERT_TRUE( cooked );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "house" ) + "/" + HouseFolder + "Doorway.scene" ) );
        Ogre::SceneManager* sceneManager = LoadScene( ( HouseFolder + "Doorway.scene" ).STL_String() );
        if ( GUCEF_NULL != sceneManager )
        {
            ASSERT_TRUE( sceneManager->hasSceneNode( "Door" ) && !sceneManager->hasSceneNode( "House" ) && !sceneManager->hasSceneNode( "Lamp" ) );
            ASSERT_TRUE( sceneManager->hasEntity( "Door" ) );
            if ( sceneManager->hasEntity( "Door" ) )
            {
                ASSERT_TRUE( ( HouseFolder + "DoorMesh.mesh" ).STL_String() == sceneManager->getEntity( "Door" )->getMesh()->getName() );
            }
            // the override of the instance: the entity of the door takes Wood in place of Paint (the materials are not
            // made here: without a render system an entity cannot compile them)
            const CORE::CString text = ReadVfsText( GetProfileDir( "house" ) + "/" + HouseFolder + "Doorway.scene" );
            ASSERT_TRUE( text.HasSubstr( "<entity name=\"Door\" meshFile=\"pack/Models/House/DoorMesh.mesh\" material=\"models_house_wood\" />" ) >= 0 );
            const Ogre::Any instance = sceneManager->getSceneNode( "Door" )->getUserObjectBindings().getUserAny( "prefabInstance" );
            ASSERT_TRUE( instance.has_value() && "Prefabs/Door.prefab" == Ogre::any_cast< Ogre::String >( instance ) );
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        }
        else
        {
            ERRORHERE;
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DotScene: a skinned mesh is drawn in the space of the scene, the clip of a node that is no joint is a node animation" )
    try
    {
        MakeWorkFolder( "skinscene" );
        ASSERT_TRUE( WriteTestPng( "work/skinscene/src/tex/skin.png", 4, 4, 200, 150, 120, 255 ) && WriteTestPng( "work/skinscene/src/tex/normal.png", 4, 4, 128, 128, 255, 255 ) );
        CAssetScene scene;
        BuildCharacterScene( scene, "work/skinscene/src/tex" );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "skinscene", "Hero.fbx", asset ) );
        settings.assets.push_back( asset );
        CConversionReport skinReport;
        ASSERT_TRUE( CookIntermediate( "skinscene", settings, skinReport ) );
        ASSERT_TRUE( UseOgreGroup( HouseGroup, GetProfileDir( "skinscene" ), false ) );
        Ogre::SceneManager* sceneManager = LoadScene( "pack/Hero/Hero.scene" );
        if ( GUCEF_NULL != sceneManager )
        {
            ASSERT_TRUE( sceneManager->hasSceneNode( "Body.skin" ) && sceneManager->hasEntity( "Body" ) );
            if ( sceneManager->hasSceneNode( "Body.skin" ) && sceneManager->hasEntity( "Body" ) )
            {
                ASSERT_TRUE( sceneManager->getRootSceneNode() == sceneManager->getSceneNode( "Body.skin" )->getParent() );
                Ogre::Entity* body = sceneManager->getEntity( "Body" );
                ASSERT_TRUE( body->hasSkeleton() && body->getParentSceneNode() == sceneManager->getSceneNode( "Body.skin" ) );
                ASSERT_TRUE( body->getAllAnimationStates()->hasAnimationState( "Walk" ) );
            }
            ASSERT_TRUE( sceneManager->hasEntity( "Prop" ) && sceneManager->hasAnimation( "Spin/Prop" ) );
            if ( sceneManager->hasEntity( "Prop" ) )
                ASSERT_TRUE( sceneManager->getEntity( "Prop" )->getAllAnimationStates()->hasAnimationState( "Blink" ) );
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        }
        else
        {
            ERRORHERE;
        }
        DropOgreGroup( HouseGroup );
        UseOgreGroup( HouseGroup, GetProfileDir( "house" ), false );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Colliders: <asset>.collision.json holds the shapes in node space; <asset>.collision.bin holds each mesh of the convex and trimesh shapes once, repeated positions welded" )
    try
    {
        ASSERT_TRUE( cooked );
        const CORE::CString path = GetProfileDir( "house" ) + "/" + HouseFolder + "House.collision.json";
        CORE::CDataNode document;
        ASSERT_TRUE( CCanonicalJson::Load( path, document ) );
        ASSERT_TRUE( "Models/House.fbx" == document.GetAttributeValueOrChildValueByName( "asset" ).AsString() );
        ASSERT_TRUE( ( HouseFolder + "House.scene" ) == document.GetAttributeValueOrChildValueByName( "scene" ).AsString() );
        ASSERT_TRUE( ( HouseFolder + "House.collision.bin" ) == document.GetAttributeValueOrChildValueByName( "meshFile" ).AsString() );
        const CORE::CDataNode* meshes = document.FindChild( "meshes" );
        ASSERT_TRUE( GUCEF_NULL != meshes && 2 == meshes->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != meshes && 2 == meshes->GetNrOfDirectChildNodes() )
        {
            CORE::CDataNode::const_iterator m = meshes->ConstBegin();
            const CORE::CDataNode& door = *(*m);
            ++m;
            const CORE::CDataNode& welded = *(*m);
            ASSERT_TRUE( "DoorMesh" == door.GetAttributeValueOrChildValueByName( "name" ).AsString() );
            ASSERT_TRUE( 12 == door.GetAttributeValueOrChildValueByName( "offset" ).AsUInt32() );
            ASSERT_TRUE( 4 == door.GetAttributeValueOrChildValueByName( "vertexCount" ).AsUInt32() );
            ASSERT_TRUE( 6 == door.GetAttributeValueOrChildValueByName( "indexCount" ).AsUInt32() );
            // the corners the two submeshes repeat are one vertex each
            ASSERT_TRUE( "DoorCollision" == welded.GetAttributeValueOrChildValueByName( "name" ).AsString() );
            ASSERT_TRUE( 12 + 8 + 48 + 24 == welded.GetAttributeValueOrChildValueByName( "offset" ).AsUInt32() );
            ASSERT_TRUE( 4 == welded.GetAttributeValueOrChildValueByName( "vertexCount" ).AsUInt32() );
            ASSERT_TRUE( 12 == welded.GetAttributeValueOrChildValueByName( "indexCount" ).AsUInt32() );
        }

        // header, the door mesh (4 vertices, 6 indices), the welded mesh (4 vertices, 12 indices), little endian
        CORE::CDynamicBuffer meshData;
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.LoadFile( meshData, GetProfileDir( "house" ) + "/" + HouseFolder + "House.collision.bin", "rb" ) );
        const UInt32 expectedSize = 12 + ( 8 + 48 + 24 ) + ( 8 + 48 + 48 );
        ASSERT_TRUE( expectedSize == meshData.GetDataSize() );
        if ( expectedSize == meshData.GetDataSize() )
        {
            const UInt8* bytes = static_cast< const UInt8* >( meshData.GetConstBufferPtr() );
            ASSERT_TRUE( 0 == memcmp( bytes, "GCOL", 4 ) );
            ASSERT_TRUE( 1 == bytes[ 4 ] && 0 == bytes[ 5 ] && 2 == bytes[ 8 ] && 0 == bytes[ 9 ] );
            ASSERT_TRUE( 4 == bytes[ 12 ] && 6 == bytes[ 16 ] );
            const UInt32 second = 12 + 8 + 48 + 24;
            ASSERT_TRUE( 4 == bytes[ second ] && 12 == bytes[ second + 4 ] );
            UInt32 maxIndex = 0;
            for ( UInt32 i=0; i<12; ++i )
            {
                const UInt32 at = second + 8 + 48 + 4 * i;
                const UInt32 index = bytes[ at ] | ( bytes[ at + 1 ] << 8 ) | ( bytes[ at + 2 ] << 16 ) | ( (UInt32) bytes[ at + 3 ] << 24 );
                maxIndex = index > maxIndex ? index : maxIndex;
            }
            ASSERT_TRUE( 3 == maxIndex );
        }

        const CORE::CDataNode* colliders = document.FindChild( "colliders" );
        ASSERT_TRUE( GUCEF_NULL != colliders && 3 == colliders->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != colliders && 3 == colliders->GetNrOfDirectChildNodes() )
        {
            CORE::CDataNode::const_iterator i = colliders->ConstBegin();
            const CORE::CDataNode& box = *(*i);
            ++i;
            const CORE::CDataNode& hull = *(*i);
            ++i;
            const CORE::CDataNode& soup = *(*i);
            ASSERT_TRUE( "House" == box.GetAttributeValueOrChildValueByName( "node" ).AsString() && "box" == box.GetAttributeValueOrChildValueByName( "shape" ).AsString() );
            CORE::CString::StringVector values;
            box.GetValuesOfChildByName( "halfExtents", values );
            ASSERT_TRUE( 3 == values.size() && Near( CORE::StringToFloat( values[ 0 ] ), 1.0f ) && Near( CORE::StringToFloat( values[ 2 ] ), 3.0f ) );
            box.GetValuesOfChildByName( "translation", values );
            ASSERT_TRUE( 3 == values.size() && Near( CORE::StringToFloat( values[ 1 ] ), 2.0f ) );
            ASSERT_FALSE( box.GetAttributeValueOrChildValueByName( "trigger" ).AsBool() );
            ASSERT_TRUE( box.GetAttributeValueOrChildValueByName( "mesh" ).IsNULLOrEmpty() );
            ASSERT_TRUE( "Door" == hull.GetAttributeValueOrChildValueByName( "node" ).AsString() && "House/Door" == hull.GetAttributeValueOrChildValueByName( "nodePath" ).AsString() );
            ASSERT_TRUE( "convex" == hull.GetAttributeValueOrChildValueByName( "shape" ).AsString() && hull.GetAttributeValueOrChildValueByName( "trigger" ).AsBool() );
            ASSERT_TRUE( 0 == hull.GetAttributeValueOrChildValueByName( "mesh" ).AsInt32( -1 ) );
            ASSERT_TRUE( "trimesh" == soup.GetAttributeValueOrChildValueByName( "shape" ).AsString() );
            ASSERT_TRUE( 1 == soup.GetAttributeValueOrChildValueByName( "mesh" ).AsInt32( -1 ) );

            // the materials the colliders name by index; a collider without one has no member
            ASSERT_TRUE( 0 == box.GetAttributeValueOrChildValueByName( "physicalMaterial" ).AsInt32( -1 ) );
            ASSERT_TRUE( 1 == hull.GetAttributeValueOrChildValueByName( "physicalMaterial" ).AsInt32( -1 ) );
            ASSERT_FALSE( soup.IsAttribute( "physicalMaterial" ) );
        }
        const CORE::CDataNode* materials = document.FindChild( "physicalMaterials" );
        ASSERT_TRUE( GUCEF_NULL != materials && 2 == materials->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != materials && 2 == materials->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode& brick = *materials->GetFirstChild();
            const CORE::CDataNode& wood = *materials->GetLastChild();
            ASSERT_TRUE( "gupphysmat" == brick.GetAttributeValueOrChildValueByName( "format" ).AsString() && "Brick" == brick.GetAttributeValueOrChildValueByName( "name" ).AsString() );
            ASSERT_TRUE( Near( 0.8f, brick.GetAttributeValueOrChildValueByName( "staticFriction" ).AsFloat32() ) && Near( 1800.0f, brick.GetAttributeValueOrChildValueByName( "density" ).AsFloat32() ) );
            ASSERT_TRUE( "minimum" == wood.GetAttributeValueOrChildValueByName( "frictionCombine" ).AsString() && "SurfaceType1" == wood.GetAttributeValueOrChildValueByName( "surfaceType" ).AsString() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Names: the files of an asset have stable names below <resource path>/<asset path>, are reported with their references and are the same bytes for the same input" )
    try
    {
        ASSERT_TRUE( cooked );
        CORE::CString::StringVector files;
        ListFiles( GetProfileDir( "house" ), files );
        CORE::CString::StringVector expected;
        expected.push_back( "pack/Models/House/DoorMesh.mesh" );
        expected.push_back( "pack/Models/House/Doorway.scene" );
        expected.push_back( "pack/Models/House/House.collision.bin" );
        expected.push_back( "pack/Models/House/House.collision.json" );
        expected.push_back( "pack/Models/House/House.material" );
        expected.push_back( "pack/Models/House/House.scene" );
        expected.push_back( "pack/Models/House/HouseMesh.mesh" );
        expected.push_back( "pack/material-names.json" );
        expected.push_back( "pack/tex/wood.png" );
        expected.push_back( "pack/textures/paint.png" );
        ASSERT_TRUE( expected == files );

        // every file is reported, with what it references
        const CORE::CString profile = GetProfileDir( "house" ) + "/";
        for ( size_t f=0; f<expected.size(); ++f )
            if ( !expected[ f ].EndsWith( "material-names.json" ) )
                ASSERT_TRUE( ReportHasFile( report, profile + expected[ f ] ) );
        const CConversionReportEntry* entry = report.FindEntry( "Models/House.fbx" );
        ASSERT_TRUE( GUCEF_NULL != entry );
        if ( GUCEF_NULL != entry )
        {
            for ( size_t f=0; f<entry->files.size(); ++f )
            {
                const CConversionReportFile& file = entry->files[ f ];
                ASSERT_TRUE( "desktop" == file.profile );
                if ( file.path == profile + "pack/Models/House/HouseMesh.mesh" )
                    ASSERT_TRUE( 1 == file.references.size() && profile + "pack/Models/House/House.material" == file.references[ 0 ] );
                if ( file.path == profile + "pack/Models/House/House.material" )
                    ASSERT_TRUE( 2 == file.references.size() );
                if ( file.path == profile + "pack/Models/House/House.scene" )
                    ASSERT_TRUE( 2 == file.references.size() );
            }
        }

        // the same input again: the same bytes
        CConversionReport again;
        ASSERT_TRUE( CookHouse( "house2", CCookProfile(), again ) );
        for ( size_t f=0; f<expected.size(); ++f )
            ASSERT_TRUE( SameBytes( profile + expected[ f ], GetProfileDir( "house2" ) + "/" + expected[ f ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Script names: the path of the definition as identifiers; two sources with one name get a stable suffix that later cooks keep; Ogre parses both" )
    try
    {
        // two assets whose paths give one script name: a/b_c and a_b/c
        const CORE::CString folder = "scriptnames";
        MakeWorkFolder( folder );
        const CORE::CString root = "work/" + folder;
        ASSERT_TRUE( WriteTestPng( root + "/src/tex/wood.png", 8, 8, 120, 80, 40, 255 ) && WriteTestPng( root + "/inter/textures/paint.png", 4, 2, 10, 20, 200, 255 ) );
        CAssetScene scene;
        BuildHouseScene( scene, root + "/src/tex/wood.png", root + "/inter/textures/paint.png" );
        size_t wood = scene.materials.size();
        for ( size_t m=0; m<scene.materials.size(); ++m )
            if ( "Wood" == scene.materials[ m ].name )
                wood = m;
        ASSERT_TRUE( wood < scene.materials.size() );
        CCookSettings settings;
        CCookSettings::SAsset first, second;
        ASSERT_TRUE( MakeIntermediate( scene, folder, "a/b_c.fbx", first ) && MakeIntermediate( scene, folder, "a_b/c.fbx", second ) );
        settings.assets.push_back( first );
        settings.assets.push_back( second );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( folder, settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString suffix = "_" + CContentHash::HashText( "a_b/c.fbx#material:" + CORE::UInt32ToString( (UInt32) wood ) ).SubstrToIndex( 6, true ).Lowercase();
        const CORE::CString firstScript = ReadVfsText( GetProfileDir( folder ) + "/pack/a/b_c/b_c.material" );
        const CORE::CString secondScript = ReadVfsText( GetProfileDir( folder ) + "/pack/a_b/c/c.material" );
        ASSERT_TRUE( firstScript.HasSubstr( "material \"a_b_c_wood\"" ) >= 0 );
        ASSERT_TRUE( secondScript.HasSubstr( "material \"a_b_c_wood" + suffix + "\"" ) >= 0 && secondScript.HasSubstr( "material \"a_b_c_wood\"" ) < 0 );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( folder ) + "/pack/material-names.json" ) );

        // the second asset cooked on its own later keeps its name: the registry of the pack holds the first
        CCookSettings again;
        again.assets.push_back( second );
        CConversionReport againReport;
        ASSERT_TRUE( CookIntermediate( folder, again, againReport ) );
        ASSERT_TRUE( ReadVfsText( GetProfileDir( folder ) + "/pack/a_b/c/c.material" ) == secondScript );

        // Ogre parses both scripts in one group (no name is defined twice) and the meshes name the materials with the suffix
        const Ogre::String group = "CookerScriptNames";
        ASSERT_TRUE( UseOgreGroup( group, GetProfileDir( folder ) ) );
        ASSERT_TRUE( Ogre::MaterialManager::getSingleton().getByName( "a_b_c_wood", group ) && Ogre::MaterialManager::getSingleton().getByName( ( "a_b_c_wood" + suffix ).STL_String(), group ) );
        DropOgreGroup( group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Textures: copied as they are, or written as PNG within the largest size of the profile; mips and formats of the profile" )
    try
    {
        ASSERT_TRUE( cooked );
        // as they are
        ASSERT_TRUE( SameBytes( "work/house/src/tex/wood.png", GetProfileDir( "house" ) + "/pack/tex/wood.png" ) );
        ASSERT_TRUE( SameBytes( "work/house/inter/textures/paint.png", GetProfileDir( "house" ) + "/pack/textures/paint.png" ) );

        // a profile with a largest size of 2, no mips and BC7 for colour
        CCookProfile small( "small" );
        small.maxTextureSize = 2;
        small.generateMips = false;
        small.textureFormats[ TEXTUREUSAGE_COLOUR ] = "BC7";
        CConversionReport smallReport;
        ASSERT_TRUE( CookHouse( "housesmall", small, smallReport ) );
        UInt32 width = 0, height = 0;
        UInt8 texel[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( ReadTestPicture( GetProfileDir( "housesmall", "small" ) + "/pack/tex/wood.png", width, height, texel ) );
        ASSERT_TRUE( 2 == width && 2 == height );
        ASSERT_TRUE( abs( (int) texel[ 0 ] - 120 ) <= 1 && abs( (int) texel[ 1 ] - 80 ) <= 1 );
        ASSERT_TRUE( ReadTestPicture( GetProfileDir( "housesmall", "small" ) + "/pack/textures/paint.png", width, height, texel ) );
        ASSERT_TRUE( 2 == width && 1 == height );
        const CORE::CString script = ReadVfsText( GetProfileDir( "housesmall", "small" ) + "/" + HouseFolder + "House.material" );
        ASSERT_TRUE( script.HasSubstr( "texture \"pack/tex/wood.png\" 0 gamma" ) >= 0 );
        ASSERT_TRUE( ReportHas( smallReport, REPORTITEM_INFO, "asks for BC7, for which no image compressor is loaded (plugin imgcompresspluginBC7ENC)" ) );
        DropOgreGroup( HouseGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Hidden faces: the triangles a worn outfit hides stay in the mesh as a named submesh whose material variant draws nothing; another choice of outfits shows them" )
    try
    {
        // a body of two quads in one material: the right quad is hidden by the outfit "Coat"
        CAssetScene scene;
        scene.name = "Dressed";
        CAssetMaterial skin;
        skin.name = "Skin";
        scene.materials.push_back( skin );
        CAssetMesh body;
        body.name = "BodyMesh";
        for ( UInt32 q=0; q<2; ++q )
        {
            CAssetSubMesh quad;
            quad.materialIndex = 0;
            const Float32 corners[ 4 ][ 2 ] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
            for ( UInt32 c=0; c<4; ++c )
            {
                quad.positions.push_back( corners[ c ][ 0 ] + (Float32) q ); quad.positions.push_back( corners[ c ][ 1 ] ); quad.positions.push_back( 0.0f );
                quad.normals.push_back( 0.0f ); quad.normals.push_back( 0.0f ); quad.normals.push_back( 1.0f );
            }
            const UInt32 indices[] = { 0, 1, 2,  0, 2, 3 };
            quad.indices.assign( indices, indices + 6 );
            quad.hiddenBy = q;
            body.subMeshes.push_back( quad );
        }
        scene.meshes.push_back( body );
        const UInt32 node = scene.AddNode( "Body" );
        scene.nodes[ node ].mesh = 0;
        CAssetHiddenFaceSet coat;
        coat.name = "Coat";
        coat.active = true;
        coat.hiddenTriangles = 2;
        scene.hiddenFaceSets.push_back( coat );

        const CORE::CString folder = "hiddenfaces";
        MakeWorkFolder( folder );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, folder, "Models/Dressed.fbx", asset ) );
        settings.assets.push_back( asset );
        CConversionReport cookReport;
        ASSERT_TRUE( CookIntermediate( folder, settings, cookReport ) );
        ASSERT_FALSE( cookReport.HasFailures() );
        ASSERT_TRUE( ReportHas( cookReport, REPORTITEM_INFO, "worn (their faces of the body are not drawn): Coat" ) );

        const CORE::CString base = "models_dressed_skin";
        const CORE::CString variant = base + "/hiddenBy=Coat";
        const CORE::CString script = ReadVfsText( GetProfileDir( folder ) + "/pack/Models/Dressed/Dressed.material" );
        ASSERT_TRUE( script.HasSubstr( "material \"" + variant + "\"\n{\n    technique\n    {\n    }\n}" ) >= 0 );
        const CORE::CString sceneText = ReadVfsText( GetProfileDir( folder ) + "/pack/Models/Dressed/Dressed.scene" );
        ASSERT_TRUE( sceneText.HasSubstr( "name=\"gucefActiveHiddenFaceSets\" data=\"Coat\"" ) >= 0 && sceneText.HasSubstr( "name=\"gucefHiddenFaceSets\" data=\"Coat\"" ) >= 0 );

        const Ogre::String group = "CookerHiddenFaces";
        ASSERT_TRUE( UseOgreGroup( group, GetProfileDir( folder ) ) );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Models/Dressed/BodyMesh.mesh", group );
        ASSERT_TRUE( (bool) mesh && 2 == mesh->getNumSubMeshes() );
        if ( mesh && 2 == mesh->getNumSubMeshes() )
        {
            // the mesh keeps both quads; the hidden one is named and uses the variant
            ASSERT_TRUE( base.STL_String() == mesh->getSubMesh( 0 )->getMaterialName() && variant.STL_String() == mesh->getSubMesh( 1 )->getMaterialName() );
            ASSERT_TRUE( 4 == mesh->getSubMesh( 1 )->vertexData->vertexCount && 6 == mesh->getSubMesh( 1 )->indexData->indexCount );
            const Ogre::Mesh::SubMeshNameMap& names = mesh->getSubMeshNameMap();
            Ogre::Mesh::SubMeshNameMap::const_iterator named = names.find( "hiddenBy=Coat#1" );
            ASSERT_TRUE( named != names.end() && 1 == named->second );
        }
        // the variant of the worn outfit: one technique without a pass
        Ogre::MaterialPtr hidden = Ogre::MaterialManager::getSingleton().getByName( variant.STL_String(), group );
        ASSERT_TRUE( (bool) hidden && 1 == hidden->getNumTechniques() && 0 == hidden->getTechnique( 0 )->getNumPasses() );
        Ogre::MaterialPtr shownBase = Ogre::MaterialManager::getSingleton().getByName( base.STL_String(), group );
        ASSERT_TRUE( (bool) shownBase && 1 == shownBase->getTechnique( 0 )->getNumPasses() );
        DropOgreGroup( group );

        // the pack setting chooses no outfit: the variant is a copy of the material, the mesh is the same
        CCookSettings bare;
        bare.settings.SetAttribute( "hiddenFaceSets", "none" );
        bare.force = true;
        bare.assets.push_back( asset );
        CConversionReport bareReport;
        ASSERT_TRUE( CookIntermediate( folder, bare, bareReport ) );
        ASSERT_TRUE( ReportHas( bareReport, REPORTITEM_INFO, "worn (their faces of the body are not drawn): none" ) );
        const CORE::CString bareScript = ReadVfsText( GetProfileDir( folder ) + "/pack/Models/Dressed/Dressed.material" );
        const Int32 at = bareScript.HasSubstr( "material \"" + variant + "\"" );
        ASSERT_TRUE( at >= 0 && bareScript.SubstrFromRange( (UInt32) at, bareScript.Length() ).HasSubstr( "pass" ) >= 0 );
        ASSERT_TRUE( ReadVfsText( GetProfileDir( folder ) + "/pack/Models/Dressed/Dressed.scene" ).HasSubstr( "name=\"gucefActiveHiddenFaceSets\" data=\"\"" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture cooker: an EXR and a HDR picture are written as DDS of half floats with their values kept beyond 1, and their size read from the file" )
    try
    {
        const CORE::CString folder = MakeWorkFolder( "floatpic" );
        ASSERT_TRUE( !folder.IsNULLOrEmpty() );
        // 3 x 2 pixels: values above 1, a value that a half float cannot hold, a not representable bright value limited to the range
        const Float32 rgb[ 18 ] = { 1.0f, 0.5f, 0.25f,   4.0f, 100.0f, 0.0f,   0.0f, 0.0f, 2.0f,
                                    8.0f, 8.0f, 8.0f,     70000.0f, 1.0f, 1.0f,  0.125f, 0.5f, 1000.0f };
        ASSERT_TRUE( WriteTestExr( "/work/floatpic/src/Lightmap-0_comp_light.exr", 3, 2, rgb ) );
        ASSERT_TRUE( WriteTestHdr( "/work/floatpic/src/Sky.hdr", 3, 2, rgb ) );
        GUCEF::ASSETCONVERTER::CTextureCooker cooker( "work/floatpic/out", "pack", "", "/work/floatpic/src", CCookProfile(), "ogre" );
        CConversionReport floatReport;
        CORE::CString name;
        UInt32 width = 0, height = 0;
        ASSERT_TRUE( cooker.CookFloatPicture( "/work/floatpic/src/Lightmap-0_comp_light.exr", "page 0", name, width, height, floatReport ) );
        ASSERT_TRUE( 3 == width && 2 == height );
        ASSERT_TRUE( "pack/Lightmap-0_comp_light_exr.dds" == name );
        ASSERT_TRUE( ReportHas( floatReport, REPORTITEM_APPROXIMATION, "limited to 65504" ) );
        IMAGE::CDdsFile dds;
        ASSERT_TRUE( dds.Load( CORE::CombinePath( folder, "out/Lightmap-0_comp_light_exr.dds" ) ) );
        ASSERT_TRUE( IMAGE::CDdsFile::FORMAT_RGBA16F == dds.GetFormat() && 3 == dds.GetWidth() && 2 == dds.GetHeight() && 1 == dds.GetMipCount() && !dds.IsCube() );
        ASSERT_TRUE( Near( 1.0f, HalfAt( dds, 0, 0 ), 1e-6f ) && Near( 0.5f, HalfAt( dds, 0, 1 ), 1e-6f ) && Near( 0.25f, HalfAt( dds, 0, 2 ), 1e-6f ) && Near( 1.0f, HalfAt( dds, 0, 3 ), 1e-6f ) );
        ASSERT_TRUE( Near( 4.0f, HalfAt( dds, 1, 0 ), 1e-6f ) && Near( 100.0f, HalfAt( dds, 1, 1 ), 1e-6f ) && Near( 2.0f, HalfAt( dds, 2, 2 ), 1e-6f ) );
        ASSERT_TRUE( Near( 65504.0f, HalfAt( dds, 4, 0 ), 1e-3f ) && Near( 1000.0f, HalfAt( dds, 5, 2 ), 1.0f ) );

        // the same file again is not written again, a HDR file is read as well (its texels carry the 8 bit mantissa of the format)
        const UInt32 written = cooker.GetWrittenCount();
        ASSERT_TRUE( cooker.CookFloatPicture( "/work/floatpic/src/Lightmap-0_comp_light.exr", "page 0", name, width, height, floatReport ) && written == cooker.GetWrittenCount() );
        CORE::CString hdrName;
        ASSERT_TRUE( cooker.CookFloatPicture( "/work/floatpic/src/Sky.hdr", "sky", hdrName, width, height, floatReport ) );
        ASSERT_TRUE( "pack/Sky_hdr.dds" == hdrName && 3 == width && 2 == height );
        IMAGE::CDdsFile hdr;
        ASSERT_TRUE( hdr.Load( CORE::CombinePath( folder, "out/Sky_hdr.dds" ) ) );
        ASSERT_TRUE( Near( 1.0f, HalfAt( hdr, 0, 0 ), 0.02f ) && Near( 8.0f, HalfAt( hdr, 3, 1 ), 0.2f ) && Near( 4.0f, HalfAt( hdr, 1, 0 ), 0.1f ) );

        // a picture with 8 bit channels, and a file that is not there, are refused with a report
        ASSERT_TRUE( WriteTestPng( "/work/floatpic/src/Plain.png", 2, 2, 10, 20, 30, 255 ) );
        CConversionReport refused;
        CORE::CString none;
        ASSERT_FALSE( cooker.CookFloatPicture( "/work/floatpic/src/Plain.png", "plain", none, width, height, refused ) );
        ASSERT_TRUE( ReportHas( refused, REPORTITEM_ERROR, "floating point channels" ) );
        ASSERT_FALSE( cooker.CookFloatPicture( "/work/floatpic/src/Missing.exr", "missing", none, width, height, refused ) );
        ASSERT_TRUE( ReportHas( refused, REPORTITEM_WARNING, "is not there" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Texture cooker: a graph texture whose source is a half float DDS or an EXR keeps its values: the DDS is copied as it is, also beyond the largest size of the profile" )
    try
    {
        const CORE::CString folder = MakeWorkFolder( "floatgraph" );
        ASSERT_TRUE( !folder.IsNULLOrEmpty() );
        // a 4 x 2 curve atlas style texture with values above 1 and below 0
        const Float32 rgba[ 32 ] = { 0.0f, 0.5f, 1.0f, 1.0f,   2.5f, -2.0f, 10.0f, 1.0f,   0.001f, 0.25f, 0.75f, 0.0f,   65504.0f, 3.0f, 0.0f, 1.0f,
                                     1.0f, 1.0f, 1.0f, 1.0f,    0.125f, 0.0f, 100.0f, 0.5f,  7.0f, 6.0f, 5.0f, 4.0f,     0.0f, 0.0f, 0.0f, 0.0f };
        ASSERT_TRUE( ASSETCONVERTER::CDdsImageWriter::Store( "/work/floatgraph/src/Atlas.dds", 4, 2, rgba ) );
        const Float32 exr[ 12 ] = { 4.0f, 0.5f, 0.25f,  8.0f, 100.0f, 0.0f,  0.0f, 0.0f, 2.0f,  1.0f, 1.0f, 1.0f };
        ASSERT_TRUE( WriteTestExr( "/work/floatgraph/src/Hdr.exr", 2, 2, exr ) );

        CCookProfile small;
        small.maxTextureSize = 2;
        GUCEF::ASSETCONVERTER::CTextureCooker cooker( "work/floatgraph/out", "pack", "", "/work/floatgraph/src", small, "ogre" );
        CConversionReport cookReport;
        ASSETCONVERTER::CAssetTexture atlas;
        atlas.name = "Atlas";
        atlas.sources.push_back( "/work/floatgraph/src/Atlas.dds" );
        atlas.usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
        CORE::CString name;
        ASSERT_TRUE( cooker.Cook( atlas, name, cookReport ) );
        ASSERT_TRUE( "pack/Atlas.dds" == name );
        IMAGE::CDdsFile dds;
        ASSERT_TRUE( dds.Load( CORE::CombinePath( folder, "out/Atlas.dds" ) ) );
        ASSERT_TRUE( IMAGE::CDdsFile::FORMAT_RGBA16F == dds.GetFormat() && 4 == dds.GetWidth() && 2 == dds.GetHeight() );
        ASSERT_TRUE( Near( 2.5f, HalfAt( dds, 1, 0 ), 1e-6f ) && Near( -2.0f, HalfAt( dds, 1, 1 ), 1e-6f ) && Near( 10.0f, HalfAt( dds, 1, 2 ), 1e-6f ) );
        ASSERT_TRUE( Near( 65504.0f, HalfAt( dds, 3, 0 ), 1e-3f ) && Near( 100.0f, HalfAt( dds, 5, 2 ), 1e-3f ) && Near( 7.0f, HalfAt( dds, 6, 0 ), 1e-6f ) );
        ASSERT_TRUE( ReportHas( cookReport, REPORTITEM_INFO, "half float texture copied as it is" ) );

        // an EXR source is cooked to a half float DDS with the values kept
        ASSETCONVERTER::CAssetTexture hdr;
        hdr.name = "Hdr";
        hdr.sources.push_back( "/work/floatgraph/src/Hdr.exr" );
        hdr.usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
        CORE::CString hdrName;
        ASSERT_TRUE( cooker.Cook( hdr, hdrName, cookReport ) );
        ASSERT_TRUE( "pack/Hdr_exr.dds" == hdrName );
        IMAGE::CDdsFile hdrDds;
        ASSERT_TRUE( hdrDds.Load( CORE::CombinePath( folder, "out/Hdr_exr.dds" ) ) );
        ASSERT_TRUE( Near( 4.0f, HalfAt( hdrDds, 0, 0 ), 1e-6f ) && Near( 100.0f, HalfAt( hdrDds, 1, 1 ), 1e-6f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
