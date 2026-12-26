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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestLevelSurface.h"
#include "TestCookerSupport.h"
#include "TestCookLevelTextures.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const Group = "LevelTextures";
const char* const FittedMessage = "lay over seams of the texture coordinates";
const UInt32 QuadCount = CTestLevelSurface::QuadCount;
const UInt32 LevelCount = CTestLevelSurface::LevelCount;

typedef CTestLevelSurface::TFloatVector TFloatVector;
typedef CTestLevelSurface::TUInt32Vector TUInt32Vector;

/*-------------------------------------------------------------------------*/

/** What the tests read of the first submesh of a cooked mesh */
class CReadSurface
{
    public:

    UInt32 vertexCount;
    TFloatVector positions, normals, tangents, uvs, weights;
    GUCEF::vector< TUInt32Vector > levels;

    CReadSurface( void ) : vertexCount( 0 ) {}
};

/*-------------------------------------------------------------------------*/

/** The floats of an element, all vertices behind each other; none when the submesh does not have it or has it packed */
void
ReadFloats( const Ogre::VertexData& data, Ogre::VertexElementSemantic semantic, Ogre::VertexElementType type, TFloatVector& values )
{GUCEF_TRACE;

    values.clear();
    const Ogre::VertexElement* const element = data.vertexDeclaration->findElementBySemantic( semantic );
    if ( GUCEF_NULL == element || type != element->getType() )
        return;
    const Ogre::HardwareVertexBufferSharedPtr buffer = data.vertexBufferBinding->getBuffer( element->getSource() );
    GUCEF::vector< UInt8 > bytes( buffer->getSizeInBytes() );
    buffer->readData( 0, bytes.size(), &bytes[ 0 ] );
    const size_t count = Ogre::VertexElement::getTypeCount( type );
    values.resize( data.vertexCount * count );
    for ( size_t v=0; v<data.vertexCount; ++v )
        memcpy( &values[ v * count ], &bytes[ ( data.vertexStart + v ) * buffer->getVertexSize() + element->getOffset() ], count * sizeof( Float32 ) );
}

/*-------------------------------------------------------------------------*/

void
ReadIndices( const Ogre::IndexData& data, TUInt32Vector& indices )
{GUCEF_TRACE;

    const size_t size = data.indexBuffer->getIndexSize();
    GUCEF::vector< UInt8 > bytes( data.indexCount * size );
    data.indexBuffer->readData( data.indexStart * size, bytes.size(), &bytes[ 0 ] );
    for ( size_t i=0; i<data.indexCount; ++i )
        indices.push_back( Ogre::HardwareIndexBuffer::IT_32BIT == data.indexBuffer->getType() ? reinterpret_cast< const UInt32* >( &bytes[ 0 ] )[ i ] : reinterpret_cast< const UInt16* >( &bytes[ 0 ] )[ i ] );
}

/*-------------------------------------------------------------------------*/

/** Cooks the scene in a folder with a level of a half and one of a quarter of the vertices and loads the mesh through Ogre; null when that does not work */
Ogre::MeshPtr
CookSurface( const CORE::CString& folder, const CAssetScene& scene, UInt32 minLod, const char* method, CConversionReport& report )
{GUCEF_TRACE;

    DropOgreGroup( Group );
    CCookSettings settings;
    settings.lodPolicy = "generate";
    settings.profile.packVertices = false;
    settings.profile.minLod = minLod;
    CTestLevelSurface::AddLevelRules( settings.lodSettings );
    CORE::CDataNode* generator = settings.lodSettings.FindChild( "generator" );
    if ( GUCEF_NULL == generator )
        generator = settings.lodSettings.AddChild( "generator", GUCEF_DATATYPE_OBJECT );
    generator->SetAttribute( "method", method );
    CCookSettings::SAsset asset;
    if ( !WriteTestPng( "work/" + folder + "/src/bumps.png", 4, 4, 128, 128, 255, 255 ) || !MakeIntermediate( scene, folder, "Props/Surface.fbx", asset ) )
        return Ogre::MeshPtr();
    settings.assets.push_back( asset );
    if ( !CookIntermediate( folder, settings, report ) || report.HasFailures() || !UseOgreGroup( Group, GetProfileDir( folder, settings.profile.name ), false ) )
        return Ogre::MeshPtr();
    return Ogre::MeshManager::getSingleton().load( "pack/Props/Surface/RibbonMesh.mesh", Group );
}

/*-------------------------------------------------------------------------*/

/** Reads the first submesh with its levels; false when an index is not that of a vertex or the streams are not complete */
bool
ReadSurface( const Ogre::MeshPtr& mesh, CReadSurface& read )
{GUCEF_TRACE;

    if ( !mesh || 1 != mesh->getNumSubMeshes() )
        return false;
    const Ogre::SubMesh* const subMesh = mesh->getSubMesh( 0 );
    const Ogre::VertexData& data = *subMesh->vertexData;
    read.vertexCount = (UInt32) data.vertexCount;
    ReadFloats( data, Ogre::VES_POSITION, Ogre::VET_FLOAT3, read.positions );
    ReadFloats( data, Ogre::VES_NORMAL, Ogre::VET_FLOAT3, read.normals );
    ReadFloats( data, Ogre::VES_TANGENT, Ogre::VET_FLOAT4, read.tangents );
    ReadFloats( data, Ogre::VES_TEXTURE_COORDINATES, Ogre::VET_FLOAT2, read.uvs );
    read.levels.assign( 1 + subMesh->mLodFaceList.size(), TUInt32Vector() );
    for ( size_t l=0; l<read.levels.size(); ++l )
        ReadIndices( 0 == l ? *subMesh->indexData : *subMesh->mLodFaceList[ l - 1 ], read.levels[ l ] );

    // the weight of the second bone, negative for a vertex whose weights do not add up to one
    read.weights.assign( read.vertexCount, 0.0f );
    if ( mesh->hasSkeleton() )
    {
        const unsigned short secondBone = mesh->getSkeleton()->getBone( "J1" )->getHandle();
        TFloatVector sums( read.vertexCount, 0.0f );
        const Ogre::SubMesh::VertexBoneAssignmentList& assignments = subMesh->getBoneAssignments();
        for ( Ogre::SubMesh::VertexBoneAssignmentList::const_iterator a = assignments.begin(); a != assignments.end(); ++a )
        {
            const Ogre::VertexBoneAssignment& assignment = (*a).second;
            if ( assignment.vertexIndex >= read.vertexCount )
                return false;
            sums[ assignment.vertexIndex ] += assignment.weight;
            read.weights[ assignment.vertexIndex ] += secondBone == assignment.boneIndex ? assignment.weight : 0.0f;
        }
        for ( UInt32 v=0; v<read.vertexCount; ++v )
            if ( !Near( sums[ v ], 1.0f ) )
                read.weights[ v ] = -1.0f;
    }
    for ( size_t l=0; l<read.levels.size(); ++l )
        for ( size_t i=0; i<read.levels[ l ].size(); ++i )
            if ( read.levels[ l ][ i ] >= read.vertexCount )
                return false;
    const size_t n = read.vertexCount;
    return n * 3 == read.positions.size() && n * 3 == read.normals.size() && n * 4 == read.tangents.size() && n * 2 == read.uvs.size();
}

/*-------------------------------------------------------------------------*/

/** Whether the vertices of all levels have the normal, the tangent frame and the bone weights of the place that they are at */
bool
HasSurfaceFrame( const CTestLevelSurface& surface, const CReadSurface& read )
{GUCEF_TRACE;

    for ( size_t l=0; l<read.levels.size(); ++l )
        for ( size_t i=0; i<read.levels[ l ].size(); ++i )
        {
            const size_t v = read.levels[ l ][ i ];
            if ( !surface.IsVertexOf( Ogre::Vector3( &read.positions[ v * 3 ] ), Ogre::Vector3( &read.normals[ v * 3 ] ), &read.tangents[ v * 4 ], &read.uvs[ v * 2 ], read.weights[ v ] ) )
                return false;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Cooks, reads and measures a skinned surface; false when it cannot be cooked or read */
bool
MeasureSurface( const char* folder, const CTestLevelSurface& surface, UInt32 minLod, const char* method, CConversionReport& report, CReadSurface& read, GUCEF::vector< CTestLevelSurface::CMeasure >& measures )
{GUCEF_TRACE;

    MakeWorkFolder( folder );
    CAssetScene scene;
    surface.MakeScene( true, CORE::CString( "work/" ) + folder + "/src/bumps.png", scene );
    Ogre::MeshPtr mesh = CookSurface( folder, scene, minLod, method, report );
    const bool isRead = ReadSurface( mesh, read );
    mesh.reset();
    DropOgreGroup( Group );
    if ( !isRead )
        return false;
    for ( size_t l=0; l<read.levels.size(); ++l )
    {
        measures.push_back( surface.Measure( read.levels[ l ], read.positions, read.uvs ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Level textures: " << folder << " level " << (UInt32) l << ": " << measures.back().triangles << " triangles, " << read.vertexCount << " vertices in the mesh, shows places " <<
                   measures.back().mean << " away on average, " << measures.back().most << " at most" );
    }
    return true;
}

} // namespace

/*-------------------------------------------------------------------------*/

static void
TestPieces( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level textures: the levels of a surface whose quads are spread over the texture show the places that they are at, with the normals, tangents and weights of the surface" )
    try
    {
        for ( UInt32 r=0; r<4; ++r )
        {
            // the levels of the mesh simplifier and those of the generator of the engine
            const bool byEngine = r > 1;
            const CTestLevelSurface surface( 1 == r % 2, true );
            CConversionReport report;
            CReadSurface read;
            GUCEF::vector< CTestLevelSurface::CMeasure > measures;
            const bool isMeasured = MeasureSurface( 0 == r % 2 ? "levelsheetpieces" : "levelringpieces", surface, 0, byEngine ? "engine" : "auto", report, read, measures );
            ASSERT_TRUE( isMeasured && LevelCount + 1 == measures.size() );
            if ( !isMeasured || LevelCount + 1 != measures.size() )
                continue;
            ASSERT_TRUE( measures[ 0 ].triangles == QuadCount * QuadCount * 2 && measures[ 0 ].most < 0.02f );
            // the size of a triangle of the level is what its texture can be away at most
            ASSERT_TRUE( measures[ 1 ].triangles < measures[ 0 ].triangles * 3 / 5 && measures[ 1 ].mean < 0.02f && measures[ 1 ].most < 0.3f );
            ASSERT_TRUE( measures[ 2 ].triangles < measures[ 0 ].triangles * 7 / 20 && measures[ 2 ].mean < 0.04f && measures[ 2 ].most < 0.4f );
            ASSERT_TRUE( HasSurfaceFrame( surface, read ) );
            ASSERT_TRUE( read.vertexCount >= QuadCount * QuadCount * 4 && read.vertexCount < QuadCount * QuadCount * 4 * 3 / 2 );
            ASSERT_TRUE( byEngine == ReportHas( report, REPORTITEM_INFO, FittedMessage ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestWholeTextures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level textures: the levels of a surface without seams use its vertices only, and those of a ring with one seam do not show the texture across it" )
    try
    {
        for ( UInt32 r=0; r<4; ++r )
        {
            const CTestLevelSurface surface( 1 == r % 2, false );
            CConversionReport report;
            CReadSurface read;
            GUCEF::vector< CTestLevelSurface::CMeasure > measures;
            const bool isMeasured = MeasureSurface( 0 == r % 2 ? "levelsheetwhole" : "levelringwhole", surface, 0, r > 1 ? "engine" : "auto", report, read, measures );
            ASSERT_TRUE( isMeasured && LevelCount + 1 == measures.size() );
            if ( !isMeasured || LevelCount + 1 != measures.size() )
                continue;
            ASSERT_TRUE( HasSurfaceFrame( surface, read ) );
            const UInt32 sourceCount = ( QuadCount + 1 ) * ( QuadCount + 1 );
            if ( 0 == r % 2 )
            {
                ASSERT_TRUE( sourceCount == read.vertexCount );
                ASSERT_FALSE( ReportHas( report, REPORTITEM_INFO, FittedMessage ) );
            }
            ASSERT_TRUE( read.vertexCount >= sourceCount && read.vertexCount <= sourceCount + QuadCount );
            ASSERT_TRUE( measures[ 1 ].most < 0.1f && measures[ 2 ].most < 0.2f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestFirstLevelLeftOut( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level textures: a mesh without its full detail shows the places that it is at, with only the vertices that its levels use" )
    try
    {
        const CTestLevelSurface surface( false, true );
        CConversionReport report;
        CReadSurface read;
        GUCEF::vector< CTestLevelSurface::CMeasure > measures;
        const bool isMeasured = MeasureSurface( "levelsheetreduced", surface, 1, "auto", report, read, measures );
        ASSERT_TRUE( isMeasured && LevelCount == measures.size() );
        if ( isMeasured && LevelCount == measures.size() )
        {
            ASSERT_TRUE( measures[ 0 ].triangles < QuadCount * QuadCount * 2 * 3 / 5 && measures[ 0 ].mean < 0.02f && measures[ 0 ].most < 0.3f );
            ASSERT_TRUE( measures[ 1 ].triangles < QuadCount * QuadCount * 2 * 7 / 20 && measures[ 1 ].mean < 0.04f && measures[ 1 ].most < 0.4f );
            ASSERT_TRUE( HasSurfaceFrame( surface, read ) );
            GUCEF::vector< bool > isUsed( read.vertexCount, false );
            for ( size_t l=0; l<read.levels.size(); ++l )
                for ( size_t i=0; i<read.levels[ l ].size(); ++i )
                    isUsed[ read.levels[ l ][ i ] ] = true;
            UInt32 used = 0;
            for ( size_t v=0; v<isUsed.size(); ++v )
                used += isUsed[ v ] ? 1 : 0;
            ASSERT_TRUE( used == read.vertexCount );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMorphedPieces( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level textures: the vertices that are added for the levels move with the morph targets as those at their place do" )
    try
    {
        for ( UInt32 r=0; r<2; ++r )
        {
            const bool byEngine = 1 == r;
            const CTestLevelSurface surface( false, true );
            MakeWorkFolder( "levelsheetmorph" );
            CAssetScene scene;
            surface.MakeScene( false, "work/levelsheetmorph/src/bumps.png", scene );
            CConversionReport report;
            Ogre::MeshPtr mesh = CookSurface( "levelsheetmorph", scene, 0, byEngine ? "engine" : "auto", report );
            CReadSurface read;
            const bool isRead = ReadSurface( mesh, read );
            ASSERT_TRUE( isRead && LevelCount + 1 == read.levels.size() && 1 == mesh->getPoseCount() );
            if ( isRead && 1 == mesh->getPoseCount() )
            {
                ASSERT_TRUE( read.vertexCount >= QuadCount * QuadCount * 4 && ( !byEngine || read.vertexCount > QuadCount * QuadCount * 4 ) );
                const Ogre::Pose::VertexOffsetMap& offsets = mesh->getPose( 0 )->getVertexOffsets();
                bool isMoved = true;
                for ( UInt32 v=0; v<read.vertexCount && isMoved; ++v )
                {
                    const Ogre::Pose::VertexOffsetMap::const_iterator found = offsets.find( v );
                    isMoved = Near( found == offsets.end() ? 0.0f : (Float32) (*found).second[ 1 ], 1.0f + read.positions[ (size_t) v * 3 ] );
                }
                ASSERT_TRUE( isMoved );
            }
            mesh.reset();
            DropOgreGroup( Group );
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
PerformCookLevelTextureTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.LevelTextures" );
    TestPieces();
    TestWholeTextures();
    TestFirstLevelLeftOut();
    TestMorphedPieces();
}

/*-------------------------------------------------------------------------*/
