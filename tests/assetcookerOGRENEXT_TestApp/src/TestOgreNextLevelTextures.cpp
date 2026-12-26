/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#include "OgreOldBone.h"
#include "OgreMeshManager.h"
#include "OgreMesh.h"
#include "OgrePose.h"
#include "OgreSkeleton.h"
#include "OgreSubMesh.h"
#include "OgreSubMesh2.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#include "assetcookerOGRECOMMON_CLodGeneratorSettings.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#include "assetcookerOGRENEXT_CMeshCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#include "assetcookerOGRENEXT_CSkeletonCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H ? */

#include "TestLevelSurface.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextLevelTextures.h"
#include "TestOgreNextReadMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef CMeshCooker::TUInt32Vector TNodes;

const UInt32 QuadCount = CTestLevelSurface::QuadCount;
const UInt32 LevelCount = CTestLevelSurface::LevelCount;

/*-------------------------------------------------------------------------*/

/** Cooks the surface with a level of a half and one of a quarter of the vertices */
bool
CookSurface( const COgreNextCookEnvironment& environment, const CAssetScene& scene, bool isSkinned, const char* generator, const CORE::CString& path, CConversionReport& report, UInt32& secondBone )
{GUCEF_TRACE;

    CORE::CDataNode rules( "lod", GUCEF_DATATYPE_OBJECT );
    CTestLevelSurface::AddLevelRules( rules );
    ASSETCOOKER::OGRECOMMON::CLodTable::TLevelVector table;
    CORE::CString method;
    ASSETCOOKER::OGRECOMMON::CLodTable::ReadReductionTable( rules, table, method );

    const CMaterialPlanTable plans( scene, report );
    CSkeletonCooker skeleton( scene, report );
    if ( isSkinned && !skeleton.Build( 0, "rig/Surface.skeleton" ) )
        return false;
    if ( isSkinned )
        secondBone = skeleton.GetSkeleton()->getBone( "J1" )->getHandle();
    CMeshCooker cooker( environment, scene, plans, report );
    cooker.SetReductionTable( table, method, 1.0f );
    CORE::CDataNode* generatorRules = rules.FindChild( "generator" );
    if ( GUCEF_NULL == generatorRules )
        generatorRules = rules.AddChild( "generator", GUCEF_DATATYPE_OBJECT );
    generatorRules->SetAttribute( "method", generator );
    cooker.SetGeneratorSettings( ASSETCOOKER::OGRECOMMON::CLodGeneratorSettings( rules, scene, scene.meshes[ 0 ] ) );
    return cooker.Build( 0, "rig/Surface.mesh", CORE::CString::StringVector( 1, "pack/Bumpy" ), "pack/default", isSkinned ? skeleton.GetSkeleton() : PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr(), TNodes( 1, (UInt32) scene.FindNode( "Body" ) ) ) &&
           cooker.Save( path );
}

/*-------------------------------------------------------------------------*/

/** Whether the vertices of a level have the normal, the tangent frame and the bone weights of the place that they are at */
bool
HasSurfaceFrame( const CTestLevelSurface& surface, const CTestOgreNextReadMesh& mesh, UInt32 level, UInt32 secondBone )
{GUCEF_TRACE;

    const GUCEF::vector< UInt32 > indices = mesh.GetIndices( 0, level );
    const GUCEF::vector< Float32 > positions = mesh.GetFloats( 0, Ogre::VES_POSITION ), normals = mesh.GetFloats( 0, Ogre::VES_NORMAL );
    const GUCEF::vector< Float32 > tangents = mesh.GetFloats( 0, Ogre::VES_TANGENT ), uvs = mesh.GetFloats( 0, Ogre::VES_TEXTURE_COORDINATES );
    const GUCEF::vector< Float32 > weights = mesh.GetFloats( 0, Ogre::VES_BLEND_WEIGHTS );
    GUCEF::vector< UInt8 > bones;
    Ogre::VertexElementType type = Ogre::VET_FLOAT1;
    const size_t n = mesh.GetVertexCount( 0 );
    if ( n * 3 != positions.size() || n * 3 != normals.size() || n * 4 != tangents.size() || n * 2 != uvs.size() || weights.empty() || 0 != weights.size() % n ||
         !mesh.GetElement( 0, Ogre::VES_BLEND_INDICES, 0, type, bones ) || n * 4 != bones.size() )
        return false;
    const Ogre::SubMesh::IndexMap& map = mesh.Get()->getSubMesh( 0 )->mBlendIndexToBoneIndexMap;
    const size_t influences = weights.size() / n;
    for ( size_t i=0; i<indices.size(); ++i )
    {
        const size_t v = indices[ i ];
        if ( v >= n )
            return false;
        const Ogre::Vector3 place( &positions[ v * 3 ] ), normal( &normals[ v * 3 ] );
        Float32 weight = 0.0f, sum = 0.0f;
        for ( size_t j=0; j<influences; ++j )
        {
            sum += weights[ v * influences + j ];
            if ( bones[ v * 4 + j ] < map.size() && map[ bones[ v * 4 + j ] ] == secondBone )
                weight += weights[ v * influences + j ];
        }
        if ( !IsNearValue( sum, 1.0f ) || !surface.IsVertexOf( place, normal, &tangents[ v * 4 ], &uvs[ v * 2 ], weight ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Level textures: vertex " << (UInt32) v << " of level " << level << " does not fit the surface, weights " << sum );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Cooks and measures a skinned surface; false when it cannot be cooked or read with its levels */
bool
MeasureSurface( const COgreNextCookEnvironment& environment, const char* name, bool isRing, bool isInPieces, const char* generator, CConversionReport& report, GUCEF::vector< CTestLevelSurface::CMeasure >& measures, UInt32& vertexCount, bool& hasFrame )
{GUCEF_TRACE;

    const CTestLevelSurface surface( isRing, isInPieces );
    CAssetScene scene;
    surface.MakeScene( true, "work/mesh/bumps.png", scene );
    report.SelectAsset( name );
    const CORE::CString path = CORE::CString( "work/mesh/" ) + name + ".mesh";
    UInt32 secondBone = 0;
    if ( !CookSurface( environment, scene, true, generator, path, report, secondBone ) )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
    const CTestOgreNextReadMesh read( environment, path );
    if ( !read.Get() || 1 != read.Get()->getNumSubMeshes() || LevelCount + 1 != read.Get()->getNumLodLevels() )
        return false;
    vertexCount = read.GetVertexCount( 0 );
    const GUCEF::vector< Float32 > positions = read.GetFloats( 0, Ogre::VES_POSITION ), uvs = read.GetFloats( 0, Ogre::VES_TEXTURE_COORDINATES );
    if ( (size_t) vertexCount * 3 != positions.size() || (size_t) vertexCount * 2 != uvs.size() )
        return false;
    hasFrame = true;
    for ( UInt32 l=0; l<=LevelCount; ++l )
    {
        measures.push_back( surface.Measure( read.GetIndices( 0, l ), positions, uvs ) );
        hasFrame = HasSurfaceFrame( surface, read, l, secondBone ) && hasFrame;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Level textures: " << name << " level " << l << ": " << measures.back().triangles << " triangles, " << vertexCount << " vertices in the mesh, shows places " <<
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
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        for ( UInt32 r=0; r<4; ++r )
        {
            CConversionReport report;
            GUCEF::vector< CTestLevelSurface::CMeasure > measures;
            UInt32 vertexCount = 0;
            bool hasFrame = false;
            const bool isMeasured = MeasureSurface( environment, 0 == r % 2 ? "SheetInPieces" : "RingInPieces", 1 == r % 2, true, r > 1 ? "engine" : "auto", report, measures, vertexCount, hasFrame );
            ASSERT_TRUE( isMeasured );
            if ( !isMeasured )
                continue;
            ASSERT_TRUE( 0 == CountReportedErrors( report ) );
            ASSERT_TRUE( measures[ 0 ].triangles == QuadCount * QuadCount * 2 && measures[ 0 ].most < 0.02f );
            // the size of a triangle of the level is what its texture can be away at most
            ASSERT_TRUE( measures[ 1 ].triangles < measures[ 0 ].triangles * 3 / 5 && measures[ 1 ].mean < 0.02f && measures[ 1 ].most < 0.3f );
            ASSERT_TRUE( measures[ 2 ].triangles < measures[ 0 ].triangles * 7 / 20 && measures[ 2 ].mean < 0.04f && measures[ 2 ].most < 0.4f );
            ASSERT_TRUE( hasFrame );
            ASSERT_TRUE( vertexCount >= QuadCount * QuadCount * 4 && vertexCount < QuadCount * QuadCount * 4 * 3 / 2 );
            ASSERT_TRUE( ( r > 1 ) == ReportHasItem( report, REPORTITEM_INFO, "lay over seams of the texture coordinates" ) );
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
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        for ( UInt32 r=0; r<4; ++r )
        {
            CConversionReport report;
            GUCEF::vector< CTestLevelSurface::CMeasure > measures;
            UInt32 vertexCount = 0;
            bool hasFrame = false;
            const bool isMeasured = MeasureSurface( environment, 0 == r % 2 ? "SheetWhole" : "RingWhole", 1 == r % 2, false, r > 1 ? "engine" : "auto", report, measures, vertexCount, hasFrame );
            ASSERT_TRUE( isMeasured );
            if ( !isMeasured )
                continue;
            ASSERT_TRUE( hasFrame && 0 == CountReportedErrors( report ) );
            const UInt32 sourceCount = ( QuadCount + 1 ) * ( QuadCount + 1 );
            if ( 0 == r % 2 )
            {
                ASSERT_TRUE( sourceCount == vertexCount );
                ASSERT_FALSE( ReportHasItem( report, REPORTITEM_INFO, "lay over seams of the texture coordinates" ) );
            }
            ASSERT_TRUE( vertexCount >= sourceCount && vertexCount <= sourceCount + QuadCount );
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
TestMorphedPieces( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Level textures: the vertices that are added for the levels move with the morph targets as those at their place do" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        const CTestLevelSurface surface( false, true );
        CAssetScene scene;
        surface.MakeScene( false, "work/mesh/bumps.png", scene );
        CConversionReport report;
        report.SelectAsset( "MorphedPieces" );
        UInt32 secondBone = 0;
        ASSERT_TRUE( CookSurface( environment, scene, false, "auto", "work/mesh/MorphedPieces.mesh", report, secondBone ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        Ogre::v1::MeshPtr read = ReadTestV1Mesh( environment, "work/mesh/MorphedPieces.mesh" );
        ASSERT_TRUE( read && 1 == read->getNumSubMeshes() && 1 == read->getPoseCount() && LevelCount + 1 == read->getNumLodLevels() );
        if ( read && 1 == read->getNumSubMeshes() && 1 == read->getPoseCount() )
        {
            Ogre::v1::VertexData* const vertices = read->getSubMesh( 0 )->vertexData[ Ogre::VpNormal ];
            const Ogre::v1::VertexElement* const element = vertices->vertexDeclaration->findElementBySemantic( Ogre::VES_POSITION );
            const Ogre::v1::HardwareVertexBufferSharedPtr buffer = vertices->vertexBufferBinding->getBuffer( element->getSource() );
            const Ogre::v1::Pose::VertexOffsetMap& offsets = read->getPose( (Ogre::ushort) 0 )->getVertexOffsets();
            ASSERT_TRUE( vertices->vertexCount > QuadCount * QuadCount * 4 );
            const UInt8* const data = static_cast< const UInt8* >( buffer->lock( Ogre::v1::HardwareBuffer::HBL_READ_ONLY ) );
            bool isMoved = true;
            for ( size_t v=0; v<vertices->vertexCount && isMoved; ++v )
            {
                Float32 position[ 3 ];
                memcpy( position, data + v * buffer->getVertexSize() + element->getOffset(), sizeof( position ) );
                const Ogre::v1::Pose::VertexOffsetMap::const_iterator found = offsets.find( v );
                const Float32 offset = found == offsets.end() ? 0.0f : found->second.y;
                isMoved = IsNearValue( offset, 1.0f + position[ 0 ] );
            }
            buffer->unlock();
            ASSERT_TRUE( isMoved );
        }
        if ( read )
            Ogre::v1::MeshManager::getSingleton().remove( read->getHandle() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextLevelTextureTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.LevelTextures" );
    TestPieces();
    TestWholeTextures();
    TestMorphedPieces();
}

/*-------------------------------------------------------------------------*/
