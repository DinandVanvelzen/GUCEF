/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#include "OgreRoot.h"
#include "OgreCamera.h"
#include "OgreDataStream.h"
#include "OgreEntity.h"
#include "OgreHlmsDiskCache.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreHlmsUnlitDatablock.h"
#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreMeshManager2.h"
#include "OgreLight.h"
#include "OgreRenderSystem.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubEntity.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"
#include "OgreTextureGpu.h"
#include "OgreTextureGpuManager.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexArrayObject.h"
#include "CommandBuffer/OgreCbTexture.h"
#include "CommandBuffer/OgreCommandBuffer.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H
#include "pluginglueOGRENEXT_COgreNextHlmsUnlit.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSUNLIT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H
#include "pluginglueOGRENEXT_COgreNextVectorBuffer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVECTORBUFFER_H ? */

#include "TestOgreNextAllocationCounter.h"
#include "TestOgreNextEffects.h"
#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextHlmsExtension.h"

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

typedef PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs             THlmsPbs;
typedef PLUGINGLUE::OGRENEXT::COgreNextHlmsPassFeature     TPassFeature;
typedef PLUGINGLUE::OGRENEXT::COgreNextMaterialExtension   TExtension;
typedef PLUGINGLUE::OGRENEXT::COgreNextObjectData          TObjectData;
typedef PLUGINGLUE::OGRENEXT::COgreNextObjectDataBuffer    TObjectDataBuffer;
typedef PLUGINGLUE::OGRENEXT::COgreNextVectorBuffer        TVectorBuffer;

const char* const PlainDatablock = "pluginglueOGRENEXT_TestApp/ExtensionPlain";
const char* const GroundDatablock = "pluginglueOGRENEXT_TestApp/ExtensionGround";
const char* const ObjectDatablock = "pluginglueOGRENEXT_TestApp/ExtensionObject";

/*-------------------------------------------------------------------------*/

/** A feature with a texture and a colour in the pass buffer. The property tells whether the pass has them */
class CTestPassFeature : public TPassFeature
{
    public:

    CTestPassFeature( Int32 order, const char* name, Ogre::TextureGpu* texture, Float32 red )
        : TPassFeature( order )
        , boundCount( 0 )
        , m_name( name )
        , m_texture( texture )
        , m_red( red )
    {GUCEF_TRACE;}

    virtual ~CTestPassFeature() {GUCEF_TRACE;}

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !casterPass )
            hlms._setProperty( m_name, 1 );
    }

    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return 0 != Ogre::Hlms::getProperty( properties, m_name ) ? 1 : 0;
    }

    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 0 != GetTextureCount( properties, casterPass ) )
            hlms._setTextureReg( Ogre::PixelShader, ( Ogre::String( m_name ) + "Tex" ).c_str(), firstSlot );
    }

    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool, UInt32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) firstSlot, m_texture );
        ++boundCount;
    }

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return casterPass ? 0 : 16;
    }

    virtual void WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager&, Float32* data ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        data[ 0 ] = m_red;
        data[ 1 ] = data[ 2 ] = data[ 3 ] = 0.0f;
    }

    UInt32 boundCount;

    private:

    const char* m_name;
    Ogre::TextureGpu* m_texture;
    Float32 m_red;
};

/*-------------------------------------------------------------------------*/

/** Objects with materials that use nothing of GUCEF, drawn with forward lights and with the light clusters */
void
DrawStockMaterials( CMaterialTestScene& scene )
{GUCEF_TRACE;

    static const char* const names[ 6 ] = { "ExtensionStock0", "ExtensionStock1", "ExtensionStock2", "ExtensionStock3", "ExtensionStock4", "ExtensionStock5" };
    Ogre::HlmsPbsDatablock* datablocks[ 6 ];
    for ( UInt32 i=0; i<6; ++i )
        datablocks[ i ] = MakeMaterialTestDatablock( names[ i ], Ogre::Vector3( 0.8f, 0.4f, 0.2f ) );
    Ogre::TextureGpu* texture = MakeMaterialTestTexture( "ExtensionStockTexture", 200, 100, 50, 128 );
    datablocks[ 1 ]->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
    datablocks[ 1 ]->setClearCoat( 1.0f );
    datablocks[ 2 ]->setTexture( Ogre::PBSM_DIFFUSE, texture );
    datablocks[ 3 ]->setTexture( Ogre::PBSM_DIFFUSE, texture );
    datablocks[ 3 ]->setAlphaTest( Ogre::CMPF_LESS );
    datablocks[ 4 ]->setTransparency( 0.5f );
    datablocks[ 5 ]->setTexture( Ogre::PBSM_DETAIL0, texture );
    datablocks[ 5 ]->setTwoSidedLighting( true );
    for ( UInt32 i=0; i<6; ++i )
    {
        scene.AddItem( names[ i ], Ogre::Vector3( -2.0f + 0.8f * (Ogre::Real) i, 0.5f, 0.5f ), 0.6f );
        scene.AddEntity( names[ i ], Ogre::Vector3( -2.0f + 0.8f * (Ogre::Real) i, -0.5f, 0.5f ), 0.6f );
    }
    scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 0.2f, 0.0f, -1.0f ), 3.0f );
    scene.AddLight( Ogre::Light::LT_SPOTLIGHT, Ogre::Vector3( 0.0f, 0.0f, 3.0f ), Ogre::Vector3( 0.0f, 0.0f, -1.0f ), 3.0f )->setCastShadows( false );
    scene.AddLight( Ogre::Light::LT_POINT, Ogre::Vector3( 1.0f, 1.0f, 3.0f ), Ogre::Vector3( 0.0f, 0.0f, -1.0f ), 3.0f )->setCastShadows( false );
    scene.Draw();
    scene.GetSceneManager()->setAmbientLight( Ogre::ColourValue( 0.1f, 0.1f, 0.1f ), Ogre::ColourValue( 0.2f, 0.2f, 0.2f ), Ogre::Vector3::UNIT_Y );
    scene.GetSceneManager()->setForwardClustered( true, 4, 4, 4, 16, 0, 0, 0.5f, 20.0f );
    scene.Draw();
}

/*-------------------------------------------------------------------------*/

/** A unit plane in x and y with a colour of the vertices for the left and one for the right half */
Ogre::MeshPtr
MakeColouredPlane( const char* name, const Ogre::ColourValue& left, const Ogre::ColourValue& right )
{GUCEF_TRACE;

    const Ogre::String& group = Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME;
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( name );
    if ( mesh )
        return mesh;
    mesh = Ogre::MeshManager::getSingleton().createManual( name, group );
    Ogre::SubMesh* subMesh = mesh->createSubMesh();
    Ogre::VertexElement2Vec elements;
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_NORMAL ) );
    elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT4, Ogre::VES_DIFFUSE ) );
    Float32 vertices[ 8 * 10 ];
    for ( UInt32 v=0; v<8; ++v )
    {
        const Ogre::ColourValue& colour = v < 4 ? left : right;
        const Float32 x = ( v < 4 ? -0.5f : 0.0f ) + ( 1 == v % 4 || 2 == v % 4 ? 0.5f : 0.0f );
        const Float32 y = v % 4 < 2 ? -0.5f : 0.5f;
        const Float32 vertex[ 10 ] = { x, y, 0.0f, 0.0f, 0.0f, 1.0f, colour.r, colour.g, colour.b, colour.a };
        memcpy( vertices + v * 10, vertex, sizeof( vertex ) );
    }
    UInt16 indices[ 12 ] = { 0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7 };
    Ogre::VaoManager* vaoManager = Ogre::Root::getSingleton().getRenderSystem()->getVaoManager();
    Ogre::VertexBufferPackedVec buffers;
    buffers.push_back( vaoManager->createVertexBuffer( elements, 8, Ogre::BT_IMMUTABLE, vertices, false ) );
    Ogre::IndexBufferPacked* indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, 12, Ogre::BT_IMMUTABLE, indices, false );
    Ogre::VertexArrayObject* vao = vaoManager->createVertexArrayObject( buffers, indexBuffer, Ogre::OT_TRIANGLE_LIST );
    subMesh->mVao[ Ogre::VpNormal ].push_back( vao );
    subMesh->mVao[ Ogre::VpShadow ].push_back( vao );
    mesh->_setBounds( Ogre::Aabb( Ogre::Vector3::ZERO, Ogre::Vector3( 0.5f, 0.5f, 0.01f ) ), false );
    mesh->_setBoundingSphereRadius( 0.8f );
    return mesh;
}

/*-------------------------------------------------------------------------*/

Ogre::Item*
AddColouredPlane( CMaterialTestScene& scene, const Ogre::MeshPtr& mesh, const char* datablock, const Ogre::Vector3& position, Ogre::Real size )
{GUCEF_TRACE;

    Ogre::Item* item = scene.GetSceneManager()->createItem( mesh );
    Ogre::SceneNode* node = scene.GetSceneManager()->getRootSceneNode()->createChildSceneNode();
    node->attachObject( item );
    node->setPosition( position );
    node->setScale( size, size, size );
    item->getSubItem( 0 )->setDatablock( datablock );
    return item;
}

/*-------------------------------------------------------------------------*/

/** An extension that draws an object in the colour of the first three user values of its record */
TExtension
MakeObjectColourExtension( void )
{GUCEF_TRACE;

    TExtension extension;
    extension.SetUsesObjectData( true );
    extension.SetPiece( Ogre::PixelShader, "GucefMaterial_ps_posExecution", "outPs_colour0.xyz = midf3_c( GucefObjectData3.xyz );\n", TExtension::PASS_COLOUR );
    return extension;
}

/*-------------------------------------------------------------------------*/

TObjectData
MakeColourRecord( Float32 r, Float32 g, Float32 b, Float32 w )
{GUCEF_TRACE;

    TObjectData data;
    data.SetUserValue( 0, r );
    data.SetUserValue( 1, g );
    data.SetUserValue( 2, b );
    data.SetUserValue( 3, w );
    return data;
}

/*-------------------------------------------------------------------------*/

bool
HasText( const CMaterialTestPbs::TTextVector& texts, const char* text, UInt32 stage )
{GUCEF_TRACE;

    for ( size_t t=stage; t<texts.size(); t+=2 )
    {
        if ( texts[ t ].HasSubstr( text ) >= 0 )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** All text files of a folder of the VFS behind each other */
CORE::CString
LoadFolderText( const CORE::CString& folder )
{GUCEF_TRACE;

    CORE::CString text;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, true, true, VFS::CString::Empty );
    for ( size_t f=0; f<files.size(); ++f )
    {
        CORE::CDynamicBuffer file;
        if ( vfs.LoadFile( file, files[ f ], "rb" ) )
            text += CORE::CString( file.AsConstTypePtr< char >(), file.GetDataSize() ) + "\n";
    }
    return text;
}

/*-------------------------------------------------------------------------*/

void
ReportException( const char* renderer, const Ogre::Exception& e )
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Extension tests on " << renderer << ": " << e.getFullDescription() );
}

/*-------------------------------------------------------------------------*/

void
TestStockTexts( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Library of GUCEF: the shaders of stock materials have the same text with and without it, in the language of the renderer, in HLSL and in Metal" )
        try
        {
            CMaterialTestPbs::TTextVector texts[ 2 ][ 3 ];
            for ( UInt32 withLibrary=0; withLibrary<2; ++withLibrary )
            {
                CMaterialTestPbs* hlms = CMaterialTestPbs::Register( 0 != withLibrary );
                {
                    CMaterialTestScene scene( true );
                    DrawStockMaterials( scene );
                    hlms->GetTexts( texts[ withLibrary ][ 0 ] );
                }
                hlms->MakeTextsOfLanguage( "hlsl", texts[ withLibrary ][ 1 ] );
                hlms->MakeTextsOfLanguage( "metal", texts[ withLibrary ][ 2 ] );
                CMaterialTestPbs::Register( 0 != withLibrary );
            }
            for ( UInt32 language=0; language<3; ++language )
            {
                ASSERT_TRUE( texts[ 0 ][ language ].size() > 20 && texts[ 0 ][ language ].size() == texts[ 1 ][ language ].size() );
                UInt32 different = 0;
                UInt32 without = 0;     // casters that write only depth have no pixel shader
                for ( size_t t=0; t<texts[ 0 ][ language ].size() && t<texts[ 1 ][ language ].size(); ++t )
                {
                    different += texts[ 0 ][ language ][ t ] == texts[ 1 ][ language ][ t ] ? 0 : 1;
                    without += texts[ 0 ][ language ][ t ].IsNULLOrEmpty() ? 1 : 0;
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Extension tests on " << renderer << ": language " << language << ": " << (UInt32) texts[ 0 ][ language ].size() << " shaders, " << different << " differ, " << without << " casters without a pixel shader" );
                ASSERT_TRUE( 0 == different && without * 4 < texts[ 0 ][ language ].size() );
                ASSERT_FALSE( HasText( texts[ 1 ][ language ], "gucef", 0 ) || HasText( texts[ 1 ][ language ], "Gucef", 0 ) || HasText( texts[ 1 ][ language ], "gucef", 1 ) || HasText( texts[ 1 ][ language ], "Gucef", 1 ) );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            ReportException( renderer, e );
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
TestObjectData( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Object data: the index of the record reaches the pixel shader of v2 and v1 objects and the vertex shader of casters, and an object without a record has the values of the record 0" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CMaterialTestPbs::TTextVector texts;
            {
                MakeMaterialTestDatablock( GroundDatablock, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
                Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( ObjectDatablock, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
                TExtension extension = MakeObjectColourExtension();
                extension.SetPiece( Ogre::VertexShader, "GucefMaterial_vs_preTransform", "worldPos.x += GucefObjectData3.w;\n", TExtension::PASS_CASTER );
                hlms->SetMaterialExtension( *datablock, extension );
                ASSERT_TRUE( GUCEF_NULL != hlms->GetMaterialExtension( *datablock ) );

                CMaterialTestScene scene( true );
                scene.AddItem( GroundDatablock, Ogre::Vector3::ZERO, 10.0f );
                Ogre::Item* red = scene.AddItem( ObjectDatablock, Ogre::Vector3( -1.5f, 1.0f, 0.5f ), 0.6f );
                Ogre::Item* green = scene.AddItem( ObjectDatablock, Ogre::Vector3( -1.5f, -1.0f, 0.5f ), 0.6f );
                Ogre::Item* none = scene.AddItem( ObjectDatablock, Ogre::Vector3( 0.0f, 1.8f, 0.0f ), 0.4f );
                Ogre::v1::Entity* blue = scene.AddEntity( ObjectDatablock, Ogre::Vector3( 0.0f, -1.8f, 0.01f ), 0.4f );
                none->setCastShadows( false );
                none->getParentNode()->setPosition( 0.0f, 1.8f, 0.01f );
                blue->setCastShadows( false );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 0.0f, 0.0f, -1.0f ), 3.0f );

                TObjectDataBuffer& records = hlms->GetObjectData();
                const UInt32 redIndex = records.Create( MakeColourRecord( 1.0f, 0.0f, 0.0f, 1.5f ) );
                const UInt32 greenIndex = records.Create( MakeColourRecord( 0.0f, 1.0f, 0.0f, 3.0f ) );
                const UInt32 blueIndex = records.Create( MakeColourRecord( 0.0f, 0.0f, 1.0f, 0.0f ) );
                ASSERT_TRUE( 0 != redIndex && 0 != greenIndex && 0 != blueIndex && 3 == records.GetCount() );
                TObjectDataBuffer::Assign( *red->getSubItem( 0 ), redIndex );
                TObjectDataBuffer::Assign( *green->getSubItem( 0 ), greenIndex );
                TObjectDataBuffer::Assign( *blue->getSubEntity( 0 ), blueIndex );
                scene.Draw();

                ASSERT_TRUE( scene.Is( -1.6f, 1.05f, 255, 0, 0 ) );
                ASSERT_TRUE( scene.Is( -1.6f, -1.05f, 0, 255, 0 ) );
                ASSERT_TRUE( scene.Is( 0.0f, 1.8f, 0, 0, 0 ) );
                ASSERT_TRUE( scene.Is( 0.0f, -1.8f, 0, 0, 255 ) );

                // the shadow of each object is where its record moves it: at 0 and at 1.5
                const Int32 lit = scene.Byte( 0.8f, 0.0f, 0 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Extension tests on " << renderer << ": the ground is " << lit << ", the shadows " << scene.Byte( 0.0f, 1.0f, 0 ) << " and " << scene.Byte( 1.5f, -1.0f, 0 ) );
                ASSERT_TRUE( lit > 100 );
                ASSERT_TRUE( scene.Byte( 0.0f, 1.0f, 0 ) < 10 && scene.Byte( 1.5f, 1.0f, 0 ) > 100 );
                ASSERT_TRUE( scene.Byte( 1.5f, -1.0f, 0 ) < 10 && scene.Byte( 0.0f, -1.0f, 0 ) > 100 );

                // a changed record shows in the next frame, a taken away one is the record 0
                ASSERT_TRUE( records.Update( redIndex, MakeColourRecord( 0.0f, 1.0f, 1.0f, 1.5f ) ) );
                TObjectDataBuffer::Assign( *green->getSubItem( 0 ), 0 );
                records.Release( greenIndex );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -1.6f, 1.05f, 0, 255, 255 ) );
                ASSERT_TRUE( scene.Is( -1.6f, -1.05f, 0, 0, 0 ) );

                // without the extension the object has the stock shader
                const UInt32 count = hlms->GetShaderCount();
                hlms->SetMaterialExtension( *datablock, TExtension() );
                scene.Draw();
                ASSERT_TRUE( GUCEF_NULL == hlms->GetMaterialExtension( *datablock ) && scene.Byte( -1.6f, 1.05f, 0 ) > 100 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Extension tests on " << renderer << ": " << count << " shaders with the extension, " << hlms->GetShaderCount() << " after it was taken away" );
                hlms->GetTexts( texts );
                ASSERT_TRUE( HasText( texts, "gucefObjectDataBuf", 0 ) && HasText( texts, "gucefObjectDataBuf", 1 ) );
            }
            hlms->MakeTextsOfLanguage( "hlsl", texts );
            ASSERT_TRUE( HasText( texts, "ReadOnlyBuffer( 1, float4, gucefObjectDataBuf )", 0 ) && HasText( texts, "ReadOnlyBuffer( 1, float4, gucefObjectDataBuf )", 1 ) );
            ASSERT_TRUE( HasText( texts, "outPs_colour0.xyz = midf3_c( GucefObjectData3.xyz )", 1 ) );
            hlms->MakeTextsOfLanguage( "metal", texts );
            ASSERT_TRUE( HasText( texts, "device const float4 *gucefObjectDataBuf [[buffer(TEX_SLOT_START+1)]]", 0 ) && HasText( texts, "device const float4 *gucefObjectDataBuf [[buffer(TEX_SLOT_START+1)]]", 1 ) );
            CMaterialTestPbs::Register( true );
        }
        catch ( const Ogre::Exception& e )
        {
            ReportException( renderer, e );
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
TestInstancing( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Object data: 1000 equal items keep the number of draws when each has its own record, and a warm frame with records allocates no more than one without" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
            renderSystem->setMetricsRecordingEnabled( true );
            {
                hlms->SetMaterialExtension( *MakeMaterialTestDatablock( ObjectDatablock, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ), MakeObjectColourExtension() );
                CMaterialTestScene scene( true );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 0.0f, 0.0f, -1.0f ), 3.0f );
                GUCEF::vector< Ogre::Item* > items;
                for ( UInt32 i=0; i<1000; ++i )
                    items.push_back( scene.AddItem( ObjectDatablock, Ogre::Vector3( -2.0f + 0.1f * (Ogre::Real) ( i % 40 ), -2.0f + 0.16f * (Ogre::Real) ( i / 40 ), 0.0f ), 0.09f ) );

                // without records, with a record for each item, and with a record that changes in each frame
                UInt64 draws[ 3 ] = { 0, 0, 0 };
                UInt64 instances[ 3 ] = { 0, 0, 0 };
                UInt32 allocations[ 3 ] = { 0, 0, 0 };
                UInt32 index = 0;
                for ( UInt32 run=0; run<3; ++run )
                {
                    if ( 1 == run )
                    {
                        for ( UInt32 i=0; i<items.size(); ++i )
                        {
                            index = hlms->GetObjectData().Create( MakeColourRecord( (Float32) i / 1000.0f, 1.0f, 0.0f, 0.0f ) );
                            ASSERT_TRUE( 0 != index );
                            TObjectDataBuffer::Assign( *items[ i ]->getSubItem( 0 ), index );
                        }
                    }
                    // the least of some rounds: a render system can enlarge a pool in any frame
                    for ( UInt32 round=0; round<6; ++round )
                    {
                        StartCountingAllocations();
                        for ( UInt32 f=0; f<20; ++f )
                        {
                            if ( 2 == run )
                                hlms->GetObjectData().Update( index, MakeColourRecord( (Float32) f / 100.0f, 1.0f, 0.0f, 0.0f ) );
                            Ogre::Root::getSingleton().renderOneFrame();
                        }
                        const UInt32 count = StopCountingAllocations();
                        allocations[ run ] = 0 == round || count < allocations[ run ] ? count : allocations[ run ];
                    }
                    draws[ run ] = renderSystem->getMetrics().mDrawCount;
                    instances[ run ] = renderSystem->getMetrics().mInstanceCount;
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Extension tests on " << renderer << ": draws " << draws[ 0 ] << " and with records " << draws[ 1 ] << ", instances " << instances[ 0 ] << " and " << instances[ 1 ]
                    << ", allocations in 20 frames " << allocations[ 0 ] << ", with records " << allocations[ 1 ] << ", with a changing record " << allocations[ 2 ] );
                ASSERT_TRUE( draws[ 0 ] > 0 && draws[ 0 ] < 20 && draws[ 1 ] == draws[ 0 ] && draws[ 2 ] == draws[ 0 ] );
                ASSERT_TRUE( instances[ 0 ] >= 1000 && instances[ 1 ] == instances[ 0 ] );
                // less than one more in a frame: a render system can have one in some rounds for its own pools
                ASSERT_TRUE( allocations[ 1 ] < allocations[ 0 ] + 20 );
                // the render system of Vulkan has a barrier for the copy of a changed buffer: up to two allocations in a frame
                ASSERT_TRUE( allocations[ 2 ] <= allocations[ 0 ] + 40 );
                scene.Draw();
                ASSERT_TRUE( scene.Is( -2.0f, -2.0f, 0, 255, 0 ) );
                ASSERT_TRUE( scene.Is( 0.0f, 1.84f, 255 * 980 / 1000, 255, 0, 4 ) );
            }
            renderSystem->setMetricsRecordingEnabled( false );
        }
        catch ( const Ogre::Exception& e )
        {
            ReportException( renderer, e );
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
TestPassFeatures( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Pass features: two features have their own texture and data in the pass, in the order they ask for, with forward lights and with the light clusters" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CTestPassFeature second( 20, "gucefTestB", MakeMaterialTestTexture( "ExtensionFeatureB", 0, 0, 255, 255 ), 0.25f );
            CTestPassFeature first( 10, "gucefTestA", MakeMaterialTestTexture( "ExtensionFeatureA", 0, 255, 0, 255 ), 0.5f );
            const UInt32 ownCount = (UInt32) hlms->GetListener().GetFeatureCount();
            hlms->GetListener().AddFeature( second );
            hlms->GetListener().AddFeature( first );
            ASSERT_TRUE( ownCount + 2 == hlms->GetListener().GetFeatureCount() );
            {
                TExtension extension;
                extension.SetPiece( Ogre::VertexShader, "GucefMaterial_passBuffer", "float4 gucefTestDataA; float4 gucefTestDataB;\n", TExtension::PASS_COLOUR );
                extension.SetPiece( Ogre::PixelShader, "GucefMaterial_passBuffer", "float4 gucefTestDataA; float4 gucefTestDataB;\n", TExtension::PASS_COLOUR );
                const bool isMetal = 0 == strcmp( renderer, "Metal" );
                extension.SetPiece( Ogre::PixelShader, "GucefMaterial_ps_uniformDeclaration",
                    isMetal ? ", texture2d_array<float> gucefTestATex [[texture(@value(gucefTestATex))]], texture2d_array<float> gucefTestBTex [[texture(@value(gucefTestBTex))]]\n" :
                    0 == strcmp( renderer, "Vulkan" ) ? "layout( ogre_t@value(gucefTestATex) ) uniform texture2DArray gucefTestATex; layout( ogre_t@value(gucefTestBTex) ) uniform texture2DArray gucefTestBTex;\n"
                                                      : "uniform sampler2DArray gucefTestATex; uniform sampler2DArray gucefTestBTex;\n", TExtension::PASS_COLOUR );
                extension.SetPiece( Ogre::PixelShader, "GucefMaterial_ps_posExecution", isMetal ?
                    "outPs_colour0.xyz = float3( passBuf.gucefTestDataA.x + passBuf.gucefTestDataB.x * 0.5, gucefTestATex.read( uint2( 1, 1 ), 0 ).y, gucefTestBTex.read( uint2( 1, 1 ), 0 ).z );\n" :
                    "outPs_colour0.xyz = float3( passBuf.gucefTestDataA.x + passBuf.gucefTestDataB.x * 0.5, texelFetch( gucefTestATex, int3( 1, 1, 0 ), 0 ).y, texelFetch( gucefTestBTex, int3( 1, 1, 0 ), 0 ).z );\n", TExtension::PASS_COLOUR );
                hlms->SetMaterialExtension( *MakeMaterialTestDatablock( ObjectDatablock, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ), extension );
                CMaterialTestScene scene( true );
                scene.AddItem( ObjectDatablock, Ogre::Vector3::ZERO, 2.0f );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 0.0f, 0.0f, -1.0f ), 3.0f );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 159, 255, 255 ) );
                scene.GetSceneManager()->setForwardClustered( true, 4, 4, 4, 16, 0, 0, 0.5f, 20.0f );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 159, 255, 255 ) );
                ASSERT_TRUE( first.boundCount > 0 && first.boundCount == second.boundCount );
            }
            hlms->GetListener().RemoveFeature( first );
            hlms->GetListener().RemoveFeature( second );
            ASSERT_TRUE( ownCount == hlms->GetListener().GetFeatureCount() );
            CMaterialTestPbs::Register( true );
        }
        catch ( const Ogre::Exception& e )
        {
            ReportException( renderer, e );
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
TestDiskCache( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shader cache: a cache of extended materials gives the same picture in a new HLMS and makes no shader that is not in it" )
        try
        {
            Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();
            Ogre::DataStreamPtr stream( OGRE_NEW Ogre::MemoryDataStream( 16 * 1024 * 1024 ) );
            UInt32 count = 0;
            for ( UInt32 run=0; run<2; ++run )
            {
                CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
                if ( 1 == run )
                {
                    Ogre::HlmsDiskCache cache( hlmsManager );
                    stream->seek( 0 );
                    cache.loadFrom( stream );
                    cache.applyTo( hlms );
                    ASSERT_TRUE( count > 0 && count == hlms->GetShaderCount() );
                }
                hlms->SetMaterialExtension( *MakeMaterialTestDatablock( ObjectDatablock, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ), MakeObjectColourExtension() );
                CMaterialTestScene scene( true );
                Ogre::Item* item = scene.AddItem( ObjectDatablock, Ogre::Vector3::ZERO, 2.0f );
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 0.0f, 0.0f, -1.0f ), 3.0f );
                TObjectDataBuffer::Assign( *item->getSubItem( 0 ), hlms->GetObjectData().Create( MakeColourRecord( 1.0f, 0.5f, 0.0f, 0.0f ) ) );
                scene.Draw();
                ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 255, 128, 0 ) );
                if ( 0 == run )
                {
                    Ogre::HlmsDiskCache cache( hlmsManager );
                    cache.copyFrom( hlms );
                    cache.saveTo( stream );
                    count = hlms->GetShaderCount();
                }
                else
                    ASSERT_TRUE( count == hlms->GetShaderCount() );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            ReportException( renderer, e );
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
TestVertexColours( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Vertex colours: they multiply the base colour, with and without an extension, and their opacity cuts holes in the surface and in its shadow with an alpha test" )
        try
        {
            CMaterialTestPbs* hlms = CMaterialTestPbs::Register( true );
            CMaterialTestPbs::TTextVector texts;
            {
                static const char* const plain = "pluginglueOGRENEXT_TestApp/ColourPlain";
                static const char* const tinted = "pluginglueOGRENEXT_TestApp/ColourTinted";
                static const char* const extended = "pluginglueOGRENEXT_TestApp/ColourExtended";
                static const char* const masked = "pluginglueOGRENEXT_TestApp/ColourMasked";
                MakeMaterialTestDatablock( GroundDatablock, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) );
                MakeMaterialTestDatablock( plain, Ogre::Vector3( 0.8f, 0.2f, 0.4f ) );
                MakeMaterialTestDatablock( tinted, Ogre::Vector3( 0.8f, 0.8f, 0.8f ) );
                Ogre::HlmsPbsDatablock* withExtension = MakeMaterialTestDatablock( extended, Ogre::Vector3( 0.8f, 0.8f, 0.8f ) );
                MakeMaterialTestDatablock( masked, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) )->setAlphaTest( Ogre::CMPF_GREATER_EQUAL );
                TExtension extension;
                extension.SetUsesObjectData( true );
                extension.SetPiece( Ogre::PixelShader, "GucefMaterial_ps_posExecution", "outPs_colour0.x += GucefObjectData3.x;\n", TExtension::PASS_COLOUR );
                hlms->SetMaterialExtension( *withExtension, extension );

                // red as it is, a quarter of the green, half of the blue
                const Ogre::MeshPtr tint = MakeColouredPlane( "pluginglueOGRENEXT_TestApp/TintPlane", Ogre::ColourValue( 1.0f, 0.25f, 0.5f, 1.0f ), Ogre::ColourValue( 1.0f, 0.25f, 0.5f, 1.0f ) );
                const Ogre::MeshPtr hole = MakeColouredPlane( "pluginglueOGRENEXT_TestApp/HolePlane", Ogre::ColourValue( 1.0f, 1.0f, 1.0f, 0.0f ), Ogre::ColourValue( 1.0f, 1.0f, 1.0f, 1.0f ) );

                CMaterialTestScene scene( true );
                scene.AddItem( GroundDatablock, Ogre::Vector3::ZERO, 10.0f );
                scene.AddItem( plain, Ogre::Vector3( -1.5f, 1.5f, 0.02f ), 0.8f );
                AddColouredPlane( scene, tint, tinted, Ogre::Vector3( 0.0f, 1.5f, 0.02f ), 0.8f );
                AddColouredPlane( scene, tint, extended, Ogre::Vector3( 1.5f, 1.5f, 0.02f ), 0.8f );
                AddColouredPlane( scene, hole, masked, Ogre::Vector3( -1.0f, -1.0f, 1.0f ), 1.0f );
                // the light moves a shadow by as much to the right as the object is above the ground
                scene.AddLight( Ogre::Light::LT_DIRECTIONAL, Ogre::Vector3::ZERO, Ogre::Vector3( 1.0f, 0.0f, -1.0f ), 3.0f );
                scene.Draw();

                const Int32 red = scene.Byte( -1.5f, 1.5f, 0 );
                const Int32 green = scene.Byte( -1.5f, 1.5f, 1 );
                const Int32 blue = scene.Byte( -1.5f, 1.5f, 2 );
                const Int32 lit = scene.Byte( 1.5f, 0.0f, 0 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Extension tests on " << renderer << ": the material of the colour is " << red << "," << green << "," << blue << ", the ground " << lit << ", behind the transparent half "
                    << scene.Byte( -1.4f, -1.0f, 0 ) << " with the shadow " << scene.Byte( -0.25f, -1.0f, 0 ) << ", of the opaque half " << scene.Byte( 0.25f, -1.0f, 0 ) );
                ASSERT_TRUE( red > 60 && green < red / 2 && blue < red && blue > green );
                ASSERT_TRUE( scene.Is( 0.0f, 1.5f, red, green, blue ) );
                ASSERT_TRUE( scene.Is( 1.5f, 1.5f, red, green, blue ) );
                ASSERT_TRUE( lit > 60 );
                ASSERT_TRUE( scene.Byte( -0.25f, -1.0f, 0 ) > lit - 10 && scene.Byte( 0.25f, -1.0f, 0 ) < lit / 4 );
                hlms->GetTexts( texts );
                ASSERT_TRUE( HasText( texts, "gucefVertexColour", 0 ) && HasText( texts, "gucefVertexColour", 1 ) );
            }
            hlms->MakeTextsOfLanguage( "hlsl", texts );
            ASSERT_TRUE( HasText( texts, "float4 colour : COLOR0;", 0 ) && HasText( texts, "outVs.gucefVertexColour = input.colour", 0 ) );
            hlms->MakeTextsOfLanguage( "metal", texts );
            ASSERT_TRUE( HasText( texts, "float4 colour [[attribute(VES_DIFFUSE)]];", 0 ) );
            Ogre::MeshManager::getSingleton().remove( "pluginglueOGRENEXT_TestApp/TintPlane" );
            Ogre::MeshManager::getSingleton().remove( "pluginglueOGRENEXT_TestApp/HolePlane" );
            CMaterialTestPbs::Register( true );
        }
        catch ( const Ogre::Exception& e )
        {
            ReportException( renderer, e );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Replaces the texture of a datablock by 'texture' and removes the one before, with no frame between the two */
template< class TDatablock >
void
ReplaceTexture( TDatablock& datablock, UInt32 slot, Ogre::TextureGpu*& shown, Ogre::TextureGpu* texture )
{GUCEF_TRACE;

    datablock.setTexture( slot, texture );
    if ( GUCEF_NULL != shown )
        Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->destroyTexture( shown );
    shown = texture;
}

/*-------------------------------------------------------------------------*/

/** Draws a texture, replaces it until a new one has the address of the one that was drawn, draws that one, and takes it away */
template< class TDatablock >
void
CheckReplacedTextures( CMaterialTestScene& scene, TDatablock& datablock, UInt32 slot, const char* name )
{GUCEF_TRACE;

    Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
    Ogre::TextureGpu* shown = GUCEF_NULL;
    const CORE::CString baseName = CORE::CString( "ExtensionTest/Replaced/" ) + name + "/";
    ReplaceTexture( datablock, slot, shown, MakeMaterialTestTexture( ( baseName + "first" ).C_String(), 255, 0, 0, 255 ) );
    scene.Draw();
    ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 255, 0, 0 ) );
    const Ogre::TextureGpu* drawn = shown;

    // the textures that do not have the address stay until it is found, so that the memory manager gives other ones
    ReplaceTexture( datablock, slot, shown, MakeMaterialTestTexture( ( baseName + "second" ).C_String(), 0, 255, 0, 255 ) );
    GUCEF::vector< Ogre::TextureGpu* > others;
    Ogre::TextureGpu* again = GUCEF_NULL;
    for ( UInt32 i=0; i<256 && GUCEF_NULL == again; ++i )
    {
        Ogre::TextureGpu* texture = MakeMaterialTestTexture( ( baseName + CORE::UInt32ToString( i ) ).C_String(), 0, 0, 255, 255 );
        if ( texture == drawn )
            again = texture;
        else
            others.push_back( texture );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Extension tests: " << name << " got a texture at the address of the one before after " << (UInt32) others.size() << " others: " << ( GUCEF_NULL != again ) );
    if ( GUCEF_NULL == again )
    {
        again = others.back();
        others.pop_back();
    }
    ReplaceTexture( datablock, slot, shown, again );
    scene.Draw();
    ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 0, 0, 255 ) );

    // without a texture the surface is white, also when the texture goes while the datablock has it
    ReplaceTexture( datablock, slot, shown, GUCEF_NULL );
    scene.Draw();
    ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 255, 255, 255 ) );
    datablock.setTexture( slot, MakeMaterialTestTexture( ( baseName + "last" ).C_String(), 0, 255, 0, 255 ) );
    scene.Draw();
    ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 0, 255, 0 ) );
    textures->destroyTexture( datablock.getTexture( slot ) );
    scene.Draw();
    ASSERT_TRUE( scene.Is( 0.0f, 0.0f, 255, 255, 255 ) );

    for ( size_t i=0; i<others.size(); ++i )
        textures->destroyTexture( others[ i ] );
}

/*-------------------------------------------------------------------------*/

void
TestReplacedTextures( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Datablocks: a texture that is replaced and removed without a frame between is not drawn when a new texture gets its address, and a surface whose texture goes is drawn without one, for the Unlit and the PBS" )
        try
        {
            const char* const unlitName = "ExtensionTest/ReplacedUnlit";
            const char* const pbsName = "ExtensionTest/ReplacedPbs";
            Ogre::Hlms* unlit = Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_UNLIT );
            Ogre::HlmsUnlitDatablock* unlitBlock = static_cast< Ogre::HlmsUnlitDatablock* >( unlit->createDatablock( unlitName, unlitName, Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec() ) );
            {
                CMaterialTestScene scene( false );
                scene.AddItem( unlitName, Ogre::Vector3::ZERO, 1.0f );
                CheckReplacedTextures( scene, *unlitBlock, 0, "Unlit" );
            }
            Ogre::HlmsPbsDatablock* pbsBlock = MakeMaterialTestDatablock( pbsName, Ogre::Vector3::ZERO );
            pbsBlock->setSpecular( Ogre::Vector3::ZERO );
            pbsBlock->setEmissive( Ogre::Vector3::UNIT_SCALE );
            {
                CMaterialTestScene scene( false );
                scene.AddItem( pbsName, Ogre::Vector3::ZERO, 1.0f );
                CheckReplacedTextures( scene, *pbsBlock, Ogre::PBSM_EMISSIVE, "Pbs" );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            ReportException( renderer, e );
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
TestExtensionOnRenderer( const char* renderer )
{GUCEF_TRACE;

    TestStockTexts( renderer );
    TestObjectData( renderer );
    TestInstancing( renderer );
    TestVertexColours( renderer );
    TestPassFeatures( renderer );
    TestDiskCache( renderer );
    TestReplacedTextures( renderer );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformOgreNextHlmsExtensionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.HlmsExtension" );

    GUCEF_TESTFW_TESTCASE( "Vector buffer: ranges are zero, do not overlap, come back after they were freed, and the values at offset 0 stay" )
        try
        {
            TVectorBuffer buffer( 2, 4 );
            const Float32 defaults[ 8 ] = { 1, 2, 3, 4, 5, 6, 7, 8 };
            buffer.SetDefaults( defaults );
            const UInt32 a = buffer.Allocate( 3 );
            const UInt32 b = buffer.Allocate( 5 );
            ASSERT_TRUE( 2 == a && 5 == b && 8 == buffer.GetUsedSize() && buffer.GetCapacity() >= 10 && buffer.HasChanges() );
            const Float32 values[ 4 ] = { 9, 9, 9, 9 };
            ASSERT_TRUE( buffer.Write( a + 2, values, 1 ) );
            ASSERT_FALSE( buffer.Write( b + 5, values, 1 ) );
            ASSERT_TRUE( 9.0f == buffer.GetValues( a )[ 8 ] && 0.0f == buffer.GetValues( b )[ 0 ] && 0 == memcmp( defaults, buffer.GetValues( 0 ), sizeof( defaults ) ) );
            buffer.Free( a, 3 );
            ASSERT_TRUE( 5 == buffer.GetUsedSize() );
            ASSERT_TRUE( a == buffer.Allocate( 3 ) && 0.0f == buffer.GetValues( a )[ 8 ] );
            ASSERT_TRUE( 0 == buffer.Allocate( 0 ) );
            buffer.Free( 0, 2 );
            ASSERT_TRUE( 8 == buffer.GetUsedSize() );
            buffer.Upload();
            ASSERT_TRUE( GUCEF_NULL == buffer.GetBuffer() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Library of GUCEF: each piece that it takes out and each hook that it fills is in the templates of the stock HLMS, for the PBS and the Unlit" )
        try
        {
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.MountModuleData( "OgreNextHlmsPbs" ) && vfs.MountModuleData( "OgreNextHlmsUnlit" ) && vfs.MountModuleData( "pluginglueOGRENEXT" ) );
            for ( UInt32 kind=0; kind<2; ++kind )
            {
                const bool isUnlit = 1 == kind;
                const CORE::CString stock = LoadFolderText( isUnlit ? "OgreNextHlmsUnlit/Hlms/Unlit" : "OgreNextHlmsPbs/Hlms/Pbs" );
                const CORE::CString own = LoadFolderText( CORE::CString( "pluginglueOGRENEXT/" ) + ( isUnlit ? PLUGINGLUE::OGRENEXT::COgreNextHlmsUnlit::LibraryFolder : THlmsPbs::LibraryFolder ) );
                ASSERT_TRUE( stock.Length() > ( isUnlit ? 10000u : 100000u ) && own.Length() > 1000 );
                UInt32 replaced = 0;
                UInt32 hooks = 0;
                const CORE::CString::StringVector lines = own.ParseElements( '\n', false );
                for ( size_t l=0; l<lines.size(); ++l )
                {
                    const CORE::CString line = lines[ l ].Trim( true ).Trim( false );
                    const bool isReplaced = 0 == line.HasSubstr( "@undefpiece(" );
                    const bool isHook = 0 == line.HasSubstr( "@piece( custom_" );
                    if ( !isReplaced && !isHook )
                        continue;
                    const CORE::CString name = line.ReplaceSubstr( isReplaced ? "@undefpiece(" : "@piece(", "" ).ReplaceSubstr( ")", "" ).Trim( true ).Trim( false );
                    const CORE::CString wanted = ( isReplaced ? CORE::CString( "@piece( " ) : CORE::CString( "@insertpiece( " ) ) + name + " )";
                    const bool found = stock.HasSubstr( wanted ) >= 0;
                    if ( !found )
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Extension tests: not in the stock templates: " << wanted );
                    ASSERT_TRUE( found );
                    replaced += isReplaced ? 1 : 0;
                    hooks += isHook ? 1 : 0;
                }
                ASSERT_TRUE( isUnlit ? 6 == hooks : replaced > 0 && hooks > 10 );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Setup: the setting gucefPbs chooses between the PBS of GUCEF and the stock one" )
        try
        {
            for ( UInt32 withGucef=0; withGucef<2; ++withGucef )
            {
                const bool isSetUp = SetUpEffectSystems( "OgreNextRenderSystem_NULL", "Null", 1 == withGucef );
                ASSERT_TRUE( isSetUp );
                if ( isSetUp )
                {
                    Ogre::HlmsManager* manager = Ogre::Root::getSingleton().getHlmsManager();
                    ASSERT_TRUE( GUCEF_NULL != manager->getHlms( Ogre::HLMS_PBS ) );
                    ASSERT_TRUE( ( 1 == withGucef ) == ( GUCEF_NULL != THlmsPbs::Get( manager ) ) );
                }
                TearDownEffectSystems();
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    RunOnMaterialTestRenderers( "Extension", TestExtensionOnRenderer );
}

/*-------------------------------------------------------------------------*/
