/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#include "OgreCamera.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbs.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreHlmsUnlit.h"
#include "OgreHlmsUnlitDatablock.h"
#include "OgreImage2.h"
#include "OgreItem.h"
#include "OgreManualObject2.h"
#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubMesh2.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_AUDIO_CAUDIOCLIP_H
#include "gucefAUDIO_CAudioClip.h"
#define GUCEF_AUDIO_CAUDIOCLIP_H
#endif /* GUCEF_AUDIO_CAUDIOCLIP_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "TestPackEngine.h"
#include "TestPackLogListener.h"
#include "TestPackObject.h"
#include "TestPackShots.h"
#include "TestPackStage.h"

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

static const Int32 PictureTolerance = 6;            // of 255
static const Float32 LeastChangedShare = 0.004f;    // of the pixels of a picture

/*-------------------------------------------------------------------------*/

static Float32
ReadNumber( const CORE::CDataNode& node, const char* name, Float32 defaultValue )
{GUCEF_TRACE;

    const CORE::CString text = CPackProject::ReadText( node, name );
    return text.IsNULLOrEmpty() ? defaultValue : CORE::StringToFloat( text, defaultValue );
}

/*-------------------------------------------------------------------------*/

static Ogre::TextureGpu*
LoadPackTexture( const CORE::CString& name, Ogre::CommonTextureTypes::CommonTextureTypes type )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* texture = textures->createOrRetrieveTexture( name.STL_String(), Ogre::GpuPageOutStrategy::Discard, type, CPackEngine::GroupName );
    texture->scheduleTransitionTo( Ogre::GpuResidency::Resident );
    texture->waitForMetadata();
    return texture;
}

/*-------------------------------------------------------------------------*/

/** The textures of the pack that are on the renderer */
static void
DescribeTextures( CORE::CDataNode& result )
{GUCEF_TRACE;

    const Ogre::TextureGpuManager::ResourceEntryMap& entries = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->getEntries();
    Ogre::TextureGpuManager::ResourceEntryMap::const_iterator e = entries.begin();
    while ( e != entries.end() )
    {
        const Ogre::TextureGpu* texture = (*e).second.texture;
        if ( (*e).second.resourceGroup == CPackEngine::GroupName && !texture->isRenderToTexture() && Ogre::GpuResidency::Resident == texture->getResidencyStatus() )
        {
            CORE::CDataNode* node = result.AddChild( "texture", GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "name", CORE::ToString( (*e).second.name ) );
            node->SetAttribute( "width", (UInt32) texture->getWidth() );
            node->SetAttribute( "height", (UInt32) texture->getHeight() );
            node->SetAttribute( "mipmaps", (UInt32) texture->getNumMipmaps() );
            node->SetAttribute( "format", CORE::CString( Ogre::PixelFormatGpuUtils::toString( texture->getPixelFormat() ) ) );
            node->SetAttribute( "bytes", (UInt64) texture->getSizeBytes() );
        }
        ++e;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackShots::CPackShots( const CORE::CString& folder )
    : m_folder( folder )
    , m_pictures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackShots::~CPackShots()
{GUCEF_TRACE;

    TImageMap::iterator p = m_pictures.begin();
    while ( p != m_pictures.end() )
    {
        GUCEF_DELETE (*p).second;
        ++p;
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackShots::Run( const CORE::CDataNode& list, CORE::CDataNode& results )
{GUCEF_TRACE;

    bool isGood = true;
    results = CORE::CDataNode( "results", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* pictures = results.AddChild( "pictures", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* sounds = results.AddChild( "sounds", GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNode* shots = list.FindChild( "pictures" );
    if ( GUCEF_NULL != shots )
    {
        CPackLogListener log;
        CORE::CDataNode::const_iterator s = shots->ConstBegin();
        while ( s != shots->ConstEnd() )
        {
            isGood = DrawPicture( *(*s), log, *pictures->AddChild( "picture", GUCEF_DATATYPE_OBJECT ) ) && isGood;
            ++s;
        }
    }
    const CORE::CDataNode* files = list.FindChild( "sounds" );
    if ( GUCEF_NULL != files )
    {
        CORE::CDataNode::const_iterator f = files->ConstBegin();
        while ( f != files->ConstEnd() )
        {
            isGood = DecodeSound( *(*f), *sounds->AddChild( "sound", GUCEF_DATATYPE_OBJECT ) ) && isGood;
            ++f;
        }
    }
    return isGood;
}

/*-------------------------------------------------------------------------*/

void
CPackShots::AddGround( CPackStage& stage, const CORE::CDataNode& ground, const CORE::CString& name )
{GUCEF_TRACE;

    AddLitPlane( stage, name, CPackProject::ReadText( ground, "colour" ), CPackProject::ReadText( ground, "normal" ), Ogre::Vector3::UNIT_Y, Ogre::Vector3::UNIT_Z,
                 ReadNumber( ground, "size", 40.0f ), ReadNumber( ground, "tiles", 10.0f ), Ogre::Vector3( 0.0f, ReadNumber( ground, "y", 0.0f ), 0.0f ) );
}

/*-------------------------------------------------------------------------*/

void
CPackShots::AddLitPlane( CPackStage& stage, const CORE::CString& name, const CORE::CString& colour, const CORE::CString& normal, const Ogre::Vector3& facing, const Ogre::Vector3& up,
                         Float32 size, Float32 tiles, const Ogre::Vector3& position )
{GUCEF_TRACE;

    Ogre::HlmsPbsDatablock* datablock = static_cast< Ogre::HlmsPbsDatablock* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS )->createDatablock( name.STL_String(), name.STL_String(),
                Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
    Ogre::HlmsSamplerblock sampler;
    sampler.setAddressingMode( Ogre::TAM_WRAP );
    sampler.setFiltering( Ogre::TFO_ANISOTROPIC );
    sampler.mMaxAnisotropy = 8.0f;
    datablock->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
    datablock->setMetalness( 0.0f );
    datablock->setRoughness( 0.9f );
    if ( !colour.IsNULLOrEmpty() )
        datablock->setTexture( Ogre::PBSM_DIFFUSE, LoadPackTexture( colour, Ogre::CommonTextureTypes::Diffuse ), &sampler );
    else
        datablock->setDiffuse( Ogre::Vector3( 0.3f, 0.31f, 0.33f ) );
    if ( !normal.IsNULLOrEmpty() )
        datablock->setTexture( Ogre::PBSM_NORMAL, LoadPackTexture( normal, Ogre::CommonTextureTypes::NormalMap ), &sampler );

    const Ogre::String group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
    Ogre::v1::MeshPtr oldMesh = Ogre::v1::MeshManager::getSingleton().createPlane( ( name + "/v1" ).STL_String(), group, Ogre::Plane( facing, 0.0f ), size, size, 16, 16, true, 1, tiles, tiles, up );
    oldMesh->buildTangentVectors();
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createByImportingV1( name.STL_String(), group, oldMesh.get(), true, true, true );
    mesh->load();
    mesh->getSubMesh( 0 )->setMaterialName( name.STL_String() );
    Ogre::v1::MeshManager::getSingleton().remove( oldMesh );
    Ogre::SceneNode* node = stage.GetSceneManager().getRootSceneNode()->createChildSceneNode();
    node->setPosition( position );
    node->attachObject( stage.GetSceneManager().createItem( mesh ) );
}

/*-------------------------------------------------------------------------*/

void
CPackShots::AddQuad( CPackStage& stage, const CORE::CDataNode& quad, const CORE::CString& name )
{GUCEF_TRACE;

    // the numbers of a normal map are no colours, and two of the three are stored: it shows as the relief of a lit surface
    if ( "normal" == CPackProject::ReadText( quad, "kind" ) )
    {
        AddLitPlane( stage, name, CORE::CString::Empty, CPackProject::ReadText( quad, "texture" ), Ogre::Vector3::UNIT_Z, Ogre::Vector3::UNIT_Y, ReadNumber( quad, "size", 1.0f ), 1.0f,
                     Ogre::Vector3( ReadNumber( quad, "x", 0.0f ), ReadNumber( quad, "y", 0.0f ), ReadNumber( quad, "z", 0.0f ) ) );
        return;
    }
    Ogre::HlmsMacroblock macroblock;
    macroblock.mCullMode = Ogre::CULL_NONE;
    Ogre::HlmsBlendblock blendblock;
    if ( "true" == CPackProject::ReadText( quad, "blend" ).Lowercase() )
    {
        macroblock.mDepthWrite = false;
        blendblock.setBlendType( Ogre::SBT_TRANSPARENT_ALPHA );
    }
    Ogre::HlmsUnlitDatablock* datablock = static_cast< Ogre::HlmsUnlitDatablock* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_UNLIT )->createDatablock( name.STL_String(), name.STL_String(),
                macroblock, blendblock, Ogre::HlmsParamVec() ) );
    datablock->setTexture( 0, LoadPackTexture( CPackProject::ReadText( quad, "texture" ), Ogre::CommonTextureTypes::Diffuse ) );

    const UInt32 columns = (UInt32) ReadNumber( quad, "columns", 1.0f );
    const UInt32 rows = (UInt32) ReadNumber( quad, "rows", 1.0f );
    const UInt32 frame = (UInt32) ReadNumber( quad, "frame", 0.0f );
    const Float32 half = 0.5f * ReadNumber( quad, "size", 1.0f );
    const Float32 left = (Float32) ( frame % columns ) / columns, right = left + 1.0f / columns;
    const Float32 top = (Float32) ( frame / columns ) / rows, bottom = top + 1.0f / rows;
    Ogre::ManualObject* object = stage.GetSceneManager().createManualObject( Ogre::SCENE_DYNAMIC );
    object->begin( name.STL_String(), Ogre::OT_TRIANGLE_LIST );
    const Float32 corners[ 4 ][ 4 ] = { { -half, -half, left, bottom }, { half, -half, right, bottom }, { half, half, right, top }, { -half, half, left, top } };
    for ( UInt32 c=0; c<4; ++c )
    {
        object->position( corners[ c ][ 0 ], corners[ c ][ 1 ], 0.0f );
        object->textureCoord( corners[ c ][ 2 ], corners[ c ][ 3 ] );
    }
    object->quad( 0, 1, 2, 3 );
    object->end();
    Ogre::SceneNode* node = stage.GetSceneManager().getRootSceneNode()->createChildSceneNode();
    node->setPosition( ReadNumber( quad, "x", 0.0f ), ReadNumber( quad, "y", 0.0f ), ReadNumber( quad, "z", 0.0f ) );
    node->attachObject( object );
}

/*-------------------------------------------------------------------------*/

bool
CPackShots::DrawPicture( const CORE::CDataNode& shot, CPackLogListener& log, CORE::CDataNode& result )
{GUCEF_TRACE;

    const CORE::CString name = CPackProject::ReadText( shot, "name" );
    const UInt32 width = (UInt32) ReadNumber( shot, "width", 960.0f );
    const UInt32 height = (UInt32) ReadNumber( shot, "height", 640.0f );
    CORE::CString::StringVector problems;
    GUCEF::vector< CPackObject* > objects;
    CORE::CDataNode* described = result.AddChild( "objects", GUCEF_DATATYPE_ARRAY );
    UInt32 changed = 0;
    result.SetAttribute( "name", name );
    CPackStage stage( width, height );
    try
    {
        // the stage without the content, as the measure of what the content draws
        stage.Draw();
        const Ogre::Image2 empty = stage.GetPicture();
        const UInt64 started = MT::PrecisionTickCount();
        Ogre::AxisAlignedBox bounds;
        const CORE::CDataNode* list = shot.FindChild( "objects" );
        if ( GUCEF_NULL != list )
            for ( CORE::CDataNode::const_iterator i=list->ConstBegin(); i!=list->ConstEnd(); ++i )
            {
                CPackObject* object = GUCEF_NEW CPackObject();
                objects.push_back( object );
                if ( object->Create( stage, *(*i), problems ) )
                    bounds.merge( object->GetBounds() );
            }
        list = shot.FindChild( "quads" );
        UInt32 count = 0;
        if ( GUCEF_NULL != list )
            for ( CORE::CDataNode::const_iterator i=list->ConstBegin(); i!=list->ConstEnd(); ++i )
            {
                AddQuad( stage, *(*i), "OgreNextPackRender/" + name + "/quad" + CORE::ToString( count++ ) );
                const Float32 half = 0.5f * ReadNumber( *(*i), "size", 1.0f );
                const Ogre::Vector3 at( ReadNumber( *(*i), "x", 0.0f ), ReadNumber( *(*i), "y", 0.0f ), ReadNumber( *(*i), "z", 0.0f ) );
                if ( objects.empty() )
                    bounds.merge( Ogre::AxisAlignedBox( at - Ogre::Vector3( half, half, 0.0f ), at + Ogre::Vector3( half, half, 0.0f ) ) );
            }
        const CORE::CDataNode* ground = shot.FindChild( "ground" );
        if ( GUCEF_NULL != ground )
            AddGround( stage, *ground, "OgreNextPackRender/" + name + "/ground" );
        if ( !bounds.isFinite() )
            bounds = Ogre::AxisAlignedBox( -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f );
        stage.Look( bounds, ReadNumber( shot, "yaw", 30.0f ), ReadNumber( shot, "pitch", 20.0f ), ReadNumber( shot, "fill", 1.0f ) );
        for ( size_t o=0; o<objects.size(); ++o )
            objects[ o ]->Update( stage );
        stage.Draw();
        result.SetAttribute( "loadAndDrawMilliseconds", (UInt32) ( ( MT::PrecisionTickCount() - started ) * 1000 / MT::PrecisionTimerResolution() ) );
        changed = stage.CountDifferent( empty, PictureTolerance );
        for ( size_t o=0; o<objects.size(); ++o )
            objects[ o ]->Describe( *described->AddChild( "object", GUCEF_DATATYPE_OBJECT ) );
        DescribeTextures( *result.AddChild( "textures", GUCEF_DATATYPE_ARRAY ) );
        result.SetAttribute( "radius", (Float32) bounds.getHalfSize().length() );
        if ( !m_folder.IsNULLOrEmpty() && !stage.Save( CORE::CombinePath( m_folder, name + ".ppm" ) ) )
            problems.push_back( "The picture cannot be written" );
        const CORE::CString other = CPackProject::ReadText( shot, "differsFrom" );
        const TImageMap::const_iterator known = m_pictures.find( other );
        if ( !other.IsNULLOrEmpty() )
        {
            const UInt32 difference = known == m_pictures.end() ? 0 : stage.CountDifferent( *(*known).second, PictureTolerance );
            result.SetAttribute( "pixelsDifferentFromOther", difference );
            if ( (Float32) difference < LeastChangedShare * width * height )
                problems.push_back( "The picture does not differ from " + other );
        }
        GUCEF_DELETE m_pictures[ name ];
        m_pictures[ name ] = GUCEF_NEW Ogre::Image2( stage.GetPicture() );
    }
    catch ( const Ogre::Exception& e )
    {
        problems.push_back( CORE::ToString( e.getFullDescription() ) );
    }
    for ( size_t o=0; o<objects.size(); ++o )
        GUCEF_DELETE objects[ o ];
    log.Take( problems );
    result.SetAttribute( "pixels", width * height );
    result.SetAttribute( "pixelsChanged", changed );
    result.SetAttribute( "mean", stage.GetMean() );
    if ( (Float32) changed < LeastChangedShare * width * height )
        problems.push_back( "The picture shows nothing" );
    CORE::CDataNode* list = result.AddChild( "problems", GUCEF_DATATYPE_ARRAY );
    for ( size_t p=0; p<problems.size(); ++p )
    {
        list->AddValueAsChild( problems[ p ] );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackShots: " << name << ": " << problems[ p ] );
    }
    result.SetAttribute( "isGood", problems.empty() );
    return problems.empty();
}

/*-------------------------------------------------------------------------*/

bool
CPackShots::DecodeSound( const CORE::CDataNode& sound, CORE::CDataNode& result )
{GUCEF_TRACE;

    const CORE::CString file = CPackProject::ReadText( sound, "file" );
    CORE::CDynamicBuffer bytes( true );
    AUDIO::TAudioClipPtr clip;
    bool isDecoded = false;
    if ( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, file ) )
    {
        CORE::CDynamicBufferAccess access( bytes );
        isDecoded = AUDIO::CAudioClip::Decode( CORE::ExtractFileExtention( file ).Lowercase(), access, clip ) && !clip.IsNULL();
    }
    Float32 peak = 0.0f;
    if ( isDecoded )
    {
        for ( UInt32 f=0; f<clip->GetFrameCount(); ++f )
            for ( UInt32 c=0; c<clip->GetFormat().GetChannelCount(); ++c )
            {
                const Float32 sample = clip->GetBuffer().GetSampleAsFloat( f, c );
                peak = sample > peak ? sample : ( -sample > peak ? -sample : peak );
            }
        result.SetAttribute( "seconds", (Float32) clip->GetDurationInSeconds() );
        result.SetAttribute( "sampleRate", clip->GetFormat().GetSampleRate() );
        result.SetAttribute( "channels", (UInt32) clip->GetFormat().GetChannelCount() );
        result.SetAttribute( "peak", peak );
    }
    result.SetAttribute( "name", CPackProject::ReadText( sound, "name" ) );
    result.SetAttribute( "file", file );
    result.SetAttribute( "bytes", bytes.GetDataSize() );
    result.SetAttribute( "isGood", isDecoded && peak > 0.01f );
    return isDecoded && peak > 0.01f;
}

/*-------------------------------------------------------------------------*/
