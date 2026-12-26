/*
 *  assetcookerOGRE_TestApp: tests of the small types and the order of the vertices of cooked meshes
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
#include <algorithm>

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H
#include "assetcookerOGRE_CMeshCooker.h"
#define GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H ? */

#include "TestCookerScenes.h"
#include "TestCookerSupport.h"
#include "TestCookerVertices.h"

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

const Ogre::String VertexGroup = "CookerVertices";

/*-------------------------------------------------------------------------*/

/** A vertex declaration that COwnBuffers made */
class COwnDeclaration : public Ogre::VertexDeclaration
{
    public:

    COwnDeclaration( void ) {}
    virtual ~COwnDeclaration() {}
};

/*-------------------------------------------------------------------------*/

/** Buffers in memory whose vertex declarations can be told from those of other managers */
class COwnBuffers : public Ogre::DefaultHardwareBufferManagerBase
{
    protected:

    virtual Ogre::VertexDeclaration* createVertexDeclarationImpl( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return OGRE_NEW COwnDeclaration();
    }
};

/*-------------------------------------------------------------------------*/

/** Cooks the scene as Props/Ball.fbx in the folder and loads the mesh of the name through Ogre; null when that does not work */
Ogre::MeshPtr
CookAndLoad( const CAssetScene& scene, const CORE::CString& folder, const Ogre::String& meshName, CCookSettings settings, CConversionReport& report )
{GUCEF_TRACE;

    DropOgreGroup( VertexGroup );
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, folder, "Props/Ball.fbx", asset ) )
        return Ogre::MeshPtr();
    settings.assets.push_back( asset );
    if ( !CookIntermediate( folder, settings, report ) || !UseOgreGroup( VertexGroup, GetProfileDir( folder, settings.profile.name ), false ) )
        return Ogre::MeshPtr();
    return Ogre::MeshManager::getSingleton().load( "pack/Props/Ball/" + meshName + ".mesh", VertexGroup );
}

/*-------------------------------------------------------------------------*/

Ogre::VertexElementType
GetTypeOf( const Ogre::MeshPtr& mesh, Ogre::VertexElementSemantic semantic )
{GUCEF_TRACE;

    const Ogre::VertexElement* element = mesh->getSubMesh( 0 )->vertexData->vertexDeclaration->findElementBySemantic( semantic );
    return GUCEF_NULL != element ? element->getType() : Ogre::VET_FLOAT1;
}

/*-------------------------------------------------------------------------*/

/** The values of an element of the first submesh as floats, four per vertex */
bool
ReadElement( const Ogre::MeshPtr& mesh, Ogre::VertexElementSemantic semantic, GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    values.clear();
    const Ogre::VertexData* data = mesh->getSubMesh( 0 )->vertexData;
    const Ogre::VertexElement* element = data->vertexDeclaration->findElementBySemantic( semantic );
    if ( GUCEF_NULL == element )
        return false;
    const Ogre::HardwareVertexBufferSharedPtr buffer = data->vertexBufferBinding->getBuffer( element->getSource() );
    GUCEF::vector< UInt8 > bytes( buffer->getSizeInBytes() );
    buffer->readData( 0, bytes.size(), &bytes[ 0 ] );
    for ( size_t v=0; v<data->vertexCount; ++v )
    {
        const UInt8* const from = &bytes[ v * buffer->getVertexSize() + element->getOffset() ];
        Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        switch ( element->getType() )
        {
            case Ogre::VET_FLOAT2:
            case Ogre::VET_FLOAT3:
            case Ogre::VET_FLOAT4:
            {
                memcpy( value, from, Ogre::VertexElement::getTypeSize( element->getType() ) );
                break;
            }
            case Ogre::VET_USHORT2_NORM:
            {
                UInt16 packed[ 2 ];
                memcpy( packed, from, sizeof( packed ) );
                for ( UInt32 c=0; c<2; ++c )
                    value[ c ] = packed[ c ] / 65535.0f;
                break;
            }
            case Ogre::VET_SHORT2_NORM:
            {
                Int16 packed[ 2 ];
                memcpy( packed, from, sizeof( packed ) );
                for ( UInt32 c=0; c<2; ++c )
                    value[ c ] = std::max( packed[ c ] / 32767.0f, -1.0f );
                break;
            }
            case Ogre::VET_INT_10_10_10_2_NORM:
            {
                UInt32 packed = 0;
                memcpy( &packed, from, sizeof( packed ) );
                for ( UInt32 c=0; c<3; ++c )
                {
                    const Int32 bits = (Int32) ( ( packed >> ( 10 * c ) ) & 0x3FFu );
                    value[ c ] = std::max( ( bits > 511 ? bits - 1024 : bits ) / 511.0f, -1.0f );
                }
                value[ 3 ] = 0 != ( packed & 0x80000000u ) ? -1.0f : 1.0f;
                break;
            }
            default: return false;
        }
        values.insert( values.end(), value, value + 4 );
    }
    return !values.empty();
}

/*-------------------------------------------------------------------------*/

/** The largest angle in degrees between the directions of two lists of ReadElement() */
Float32
GetLargestAngle( const GUCEF::vector< Float32 >& a, const GUCEF::vector< Float32 >& b )
{GUCEF_TRACE;

    if ( a.size() != b.size() || a.empty() )
        return 180.0f;
    Float32 largest = 0.0f;
    for ( size_t v=0; v+3<a.size(); v+=4 )
    {
        const Ogre::Vector3 first = Ogre::Vector3( a[ v ], a[ v+1 ], a[ v+2 ] ).normalisedCopy();
        const Ogre::Vector3 second = Ogre::Vector3( b[ v ], b[ v+1 ], b[ v+2 ] ).normalisedCopy();
        largest = std::max( largest, first.dotProduct( second ) < 0.0f ? 180.0f : (Float32) first.crossProduct( second ).length() * 57.29578f );
    }
    return largest;
}

/*-------------------------------------------------------------------------*/

GUCEF::vector< UInt32 >
ReadIndices( const Ogre::IndexData& data )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > indices;
    const bool wide = Ogre::HardwareIndexBuffer::IT_32BIT == data.indexBuffer->getType();
    const size_t size = data.indexBuffer->getIndexSize();
    GUCEF::vector< UInt8 > bytes( data.indexCount * size );
    data.indexBuffer->readData( data.indexStart * size, bytes.size(), &bytes[ 0 ] );
    for ( size_t i=0; i<data.indexCount; ++i )
        indices.push_back( wide ? reinterpret_cast< const UInt32* >( &bytes[ 0 ] )[ i ] : reinterpret_cast< const UInt16* >( &bytes[ 0 ] )[ i ] );
    return indices;
}

/*-------------------------------------------------------------------------*/

/** Vertices that the hardware transforms per triangle */
Float32
GetMissRatio( const GUCEF::vector< UInt32 >& indices, size_t vertexCount )
{GUCEF_TRACE;

    return indices.empty() ? 1000.0f : (Float32) CIndexOrderOptimiser::GetCacheMisses( indices, (UInt32) vertexCount ) * 3.0f / (Float32) indices.size();
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformCookerVerticesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Vertices" );

    GUCEF_TESTFW_TESTCASE( "Vertices: normals and tangents have 10 bits and texture coordinates 16, and mean what the floats of the unpacked mesh mean" )
    try
    {
        MakeWorkFolder( "vertices" );
        MakeWorkFolder( "verticesplain" );
        ASSERT_TRUE( WriteTestPng( "work/vertices/src/bumps.png", 4, 4, 128, 128, 255, 255 ) );
        CAssetScene scene;
        BuildBumpyScene( scene, "work/vertices/src/bumps.png", 12, -0.5f, 1.0f );
        CCookSettings settings;
        ASSERT_TRUE( settings.profile.packVertices && settings.profile.optimiseIndices );
        settings.profile.optimiseIndices = false;
        CCookSettings plainSettings( settings );
        plainSettings.profile.packVertices = false;

        CConversionReport plainReport;
        Ogre::MeshPtr mesh = CookAndLoad( scene, "verticesplain", "Ball", plainSettings, plainReport );
        ASSERT_TRUE( mesh && !ReportHas( plainReport, REPORTITEM_INFO, "vertices packed" ) );
        GUCEF::vector< Float32 > positions, normals, tangents, uvs;
        GUCEF::vector< UInt32 > indices;
        if ( mesh )
        {
            ASSERT_TRUE( Ogre::VET_FLOAT3 == GetTypeOf( mesh, Ogre::VES_NORMAL ) && Ogre::VET_FLOAT4 == GetTypeOf( mesh, Ogre::VES_TANGENT ) && Ogre::VET_FLOAT2 == GetTypeOf( mesh, Ogre::VES_TEXTURE_COORDINATES ) );
            ASSERT_TRUE( ReadElement( mesh, Ogre::VES_POSITION, positions ) && ReadElement( mesh, Ogre::VES_NORMAL, normals ) );
            ASSERT_TRUE( ReadElement( mesh, Ogre::VES_TANGENT, tangents ) && ReadElement( mesh, Ogre::VES_TEXTURE_COORDINATES, uvs ) );
            indices = ReadIndices( *mesh->getSubMesh( 0 )->indexData );
            mesh.reset();
        }

        CConversionReport report;
        mesh = CookAndLoad( scene, "vertices", "Ball", settings, report );
        ASSERT_TRUE( mesh && ReportHas( report, REPORTITEM_INFO, "vertices packed" ) );
        if ( mesh )
        {
            // Ogre makes floats of the type when the render system does not have it: the report tells that it is in the file
            const Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
            if ( GUCEF_NULL != renderSystem && renderSystem->getCapabilities()->hasCapability( Ogre::RSC_VERTEX_FORMAT_INT_10_10_10_2 ) )
                ASSERT_TRUE( Ogre::VET_INT_10_10_10_2_NORM == GetTypeOf( mesh, Ogre::VES_NORMAL ) && Ogre::VET_INT_10_10_10_2_NORM == GetTypeOf( mesh, Ogre::VES_TANGENT ) );
            // 24 bytes per vertex for 48
            ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "from " + CORE::UInt32ToString( 576 * 48 ) + " to " + CORE::UInt32ToString( 576 * 24 ) + " bytes" ) );
            ASSERT_TRUE( Ogre::VET_SHORT2_NORM == GetTypeOf( mesh, Ogre::VES_TEXTURE_COORDINATES ) );
            GUCEF::vector< Float32 > packedPositions, packedNormals, packedTangents, packedUvs;
            ASSERT_TRUE( ReadElement( mesh, Ogre::VES_POSITION, packedPositions ) && positions == packedPositions );
            ASSERT_TRUE( ReadElement( mesh, Ogre::VES_NORMAL, packedNormals ) && GetLargestAngle( normals, packedNormals ) < 0.12f );
            ASSERT_TRUE( ReadElement( mesh, Ogre::VES_TANGENT, packedTangents ) && GetLargestAngle( tangents, packedTangents ) < 0.12f );
            ASSERT_TRUE( ReadElement( mesh, Ogre::VES_TEXTURE_COORDINATES, packedUvs ) && uvs.size() == packedUvs.size() );
            UInt32 left = 0, wrongHands = 0;
            for ( size_t v=3; v<tangents.size() && tangents.size() == packedTangents.size(); v+=4 )
            {
                left += tangents[ v ] < 0.0f ? 1 : 0;
                wrongHands += ( tangents[ v ] < 0.0f ) != ( packedTangents[ v ] < 0.0f ) ? 1 : 0;
            }
            ASSERT_TRUE( left > 0 && left * 4 < tangents.size() && 0 == wrongHands );
            Float32 uvError = 0.0f;
            for ( size_t i=0; i<uvs.size() && uvs.size() == packedUvs.size(); ++i )
                uvError = std::max( uvError, fabsf( uvs[ i ] - packedUvs[ i ] ) );
            ASSERT_TRUE( uvError <= 0.51f / 32767.0f );
            ASSERT_TRUE( indices == ReadIndices( *mesh->getSubMesh( 0 )->indexData ) );
            mesh.reset();
        }
        DropOgreGroup( VertexGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked vertices: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Vertices: equal vertices are one, and the triangles of the mesh and of its generated level are ordered for the vertex cache" )
    try
    {
        MakeWorkFolder( "vertices" );
        ASSERT_TRUE( WriteTestPng( "work/vertices/src/bumps.png", 4, 4, 128, 128, 255, 255 ) );
        const UInt32 n = 24;
        CAssetScene scene;
        BuildBumpyScene( scene, "work/vertices/src/bumps.png", n, 0.0f, 1.0f );
        CCookSettings settings;
        settings.lodPolicy = "generate";
        CORE::CDataNode* level = settings.lodSettings.AddChild( "levels", GUCEF_DATATYPE_ARRAY )->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        level->SetAttribute( "screenRelativeHeight", 0.5f );
        level->SetAttribute( "reduction", 0.5f );
        CConversionReport report;
        Ogre::MeshPtr mesh = CookAndLoad( scene, "vertices", "Ball", settings, report );
        ASSERT_TRUE( mesh && ReportHas( report, REPORTITEM_INFO, "ordered for the vertex cache" ) );
        if ( mesh )
        {
            const Ogre::SubMesh* const subMesh = mesh->getSubMesh( 0 );
            const size_t vertexCount = subMesh->vertexData->vertexCount;
            // the vertices of the line where the texture is mirrored are there twice
            ASSERT_TRUE( ( n + 2 ) * ( n + 1 ) == vertexCount && n * n * 6 == subMesh->indexData->indexCount );
            ASSERT_TRUE( GetMissRatio( ReadIndices( *subMesh->indexData ), vertexCount ) < 0.8f );
            ASSERT_TRUE( 2 == mesh->getNumLodLevels() && 1 == subMesh->mLodFaceList.size() );
            if ( 1 == subMesh->mLodFaceList.size() )
            {
                const GUCEF::vector< UInt32 > second = ReadIndices( *subMesh->mLodFaceList[ 0 ] );
                ASSERT_TRUE( !second.empty() && second.size() < n * n * 6 && GetMissRatio( second, vertexCount ) < 1.0f );
            }
            mesh.reset();
        }
        DropOgreGroup( VertexGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked vertices: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Vertices: the vertex declaration of a mesh belongs to the buffer manager that destroys it with the mesh" )
    try
    {
        CAssetScene scene;
        BuildBumpyScene( scene, "work/vertices/src/bumps.png", 2, 0.0f, 1.0f );
        CConversionReport report;
        COwnBuffers buffers;
        {
            ASSETCOOKER::OGRE::CMeshCooker cooker( scene, report );
            cooker.SetBufferManager( &buffers );
            const bool isBuilt = cooker.Build( 0, "OwnDeclaration.mesh", CORE::CString::StringVector( 1, "Bumpy" ), "Default", -1, Ogre::SkeletonPtr(), ASSETCOOKER::OGRE::CMeshCooker::TUInt32Vector() );
            ASSERT_TRUE( isBuilt );
            if ( isBuilt )
                ASSERT_TRUE( GUCEF_NULL != dynamic_cast< const COwnDeclaration* >( cooker.GetMesh()->getSubMesh( 0 )->vertexData->vertexDeclaration ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Vertices: a skinned mesh keeps the floats of its normals, which the CPU reads when it skins" )
    try
    {
        MakeWorkFolder( "verticesskin" );
        ASSERT_TRUE( WriteTestPng( "work/verticesskin/src/skin.png", 4, 4, 200, 150, 120, 255 ) && WriteTestPng( "work/verticesskin/src/normal.png", 4, 4, 128, 128, 255, 255 ) );
        CAssetScene scene;
        BuildCharacterScene( scene, "work/verticesskin/src" );
        CConversionReport report;
        Ogre::MeshPtr mesh = CookAndLoad( scene, "verticesskin", "BodyMesh", CCookSettings(), report );
        ASSERT_TRUE( (bool) mesh );
        if ( mesh )
        {
            ASSERT_TRUE( mesh->hasSkeleton() && Ogre::VET_FLOAT3 == GetTypeOf( mesh, Ogre::VES_NORMAL ) );
            mesh.reset();
        }
        DropOgreGroup( VertexGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Cooked vertices: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
