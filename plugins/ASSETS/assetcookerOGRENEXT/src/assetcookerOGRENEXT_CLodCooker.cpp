/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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
#include "OgreHardwareBufferManager.h"
#include "OgreSubMesh.h"
#include "OgreHardwareVertexBuffer.h"
#include "OgreHardwareIndexBuffer.h"
#include "OgrePixelCountLodStrategy.h"
#include "OgreLodConfig.h"
#include "OgreMeshLodGenerator.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#include "AssetConverterLib_CSurfaceDeviation.h"
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H
#include "assetcookerOGRECOMMON_CLodReductionPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#include "assetcookerOGRENEXT_CLodCooker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Generates the levels of the configuration in the place of those the mesh has; false, reported, when the generator refuses them */
bool
Generate( Ogre::LodConfig& config, const OGRECOMMON::CLodGeneratorSettings& settings, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    try
    {
        config.advanced.useBackgroundQueue = false;
        settings.ApplyTo( config.advanced );
        config.mesh->removeLodLevels();
        Ogre::MeshLodGenerator::getSingleton().generateLodLevels( config );
        // the import needs the buffers of the shadow pass; they are those of the normal pass
        config.mesh->prepareForShadowMapping( true );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        report.AddError( COgreNextCooker::TargetName, CORE::CString( config.mesh->getName() ), "the levels of detail cannot be generated: " + CORE::CString( e.getDescription() ) );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Generates the levels of a table in the place of those the mesh has; an empty table leaves the mesh without levels. False, reported, when the generator refuses them */
bool
GenerateTable( Ogre::v1::MeshPtr& mesh, const OGRECOMMON::CLodTable::TLevelVector& levels, Ogre::LodLevel::VertexReductionMethod reduction,
               const OGRECOMMON::CLodGeneratorSettings& settings, Float32 lodBias, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( levels.empty() )
    {
        mesh->removeLodLevels();
        mesh->prepareForShadowMapping( true );
        return true;
    }
    Ogre::LodConfig config( mesh, Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
    for ( size_t l=0; l<levels.size(); ++l )
        config.createGeneratedLodLevel( OGRECOMMON::CLodTable::ToStrategyValue( levels[ l ].GetScreenRelativeHeight(), lodBias ), levels[ l ].GetReduction(), reduction );
    return Generate( config, settings, report );
}

/*-------------------------------------------------------------------------*/

/** The v1 mesh whose levels a reduction plan makes */
class CReducibleMesh : public OGRECOMMON::CIReducibleMesh
{
    public:

    CReducibleMesh( Ogre::v1::MeshPtr& mesh, const OGRECOMMON::CLodGeneratorSettings& settings, ASSETCONVERTER::CConversionReport& report )
        : m_mesh( mesh )
        , m_settings( settings )
        , m_report( report )
    {GUCEF_TRACE;

    }

    virtual ~CReducibleMesh()
    {GUCEF_TRACE;

    }

    virtual bool GenerateLevels( const OGRECOMMON::CLodReductionPlan& plan ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Ogre::LodConfig config( m_mesh, Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
        for ( UInt32 l=0; l<plan.GetLevels().size(); ++l )
            config.createGeneratedLodLevel( plan.GetStrategyValue( l ), plan.GetReduction( l ), Ogre::LodLevel::VRM_PROPORTIONAL );
        return Generate( config, m_settings, m_report );
    }

    virtual void GetStrategyValues( TFloatVector& values ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        values.clear();
        for ( Ogre::ushort l=1; l<m_mesh->getNumLodLevels(); ++l )
            values.push_back( (Float32) m_mesh->getLodLevel( l ).userValue );
    }

    virtual bool CollectLevel( UInt32 level, TFloatVector& positions, TUInt32Vector& indices ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return CLodCooker::CollectLevel( *m_mesh, level, positions, indices );
    }

    private:

    Ogre::v1::MeshPtr& m_mesh;
    const OGRECOMMON::CLodGeneratorSettings& m_settings;
    ASSETCONVERTER::CConversionReport& m_report;
};

/*-------------------------------------------------------------------------*/

/** The positions of the vertices, 3 floats each; false when they have none */
bool
ReadPositions( const Ogre::v1::VertexData& data, GUCEF::vector< Float32 >& positions )
{GUCEF_TRACE;

    const Ogre::v1::VertexElement* element = data.vertexDeclaration->findElementBySemantic( Ogre::VES_POSITION );
    if ( GUCEF_NULL == element || 0 == data.vertexCount )
        return false;
    Ogre::v1::HardwareVertexBufferSharedPtr buffer = data.vertexBufferBinding->getBuffer( element->getSource() );
    const size_t stride = buffer->getVertexSize();
    GUCEF::vector< UInt8 > bytes( stride * data.vertexCount );
    buffer->readData( data.vertexStart * stride, bytes.size(), &bytes[ 0 ] );
    positions.resize( data.vertexCount * 3 );
    for ( size_t v=0; v<data.vertexCount; ++v )
        memcpy( &positions[ v * 3 ], &bytes[ v * stride + element->getOffset() ], 3 * sizeof( Float32 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
ReadIndices( const Ogre::v1::IndexData* data, GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    indices.clear();
    if ( GUCEF_NULL == data || !data->indexBuffer || data->indexCount < 3 )
        return;
    indices.resize( ( data->indexCount / 3 ) * 3 );
    const size_t indexSize = data->indexBuffer->getIndexSize();
    if ( sizeof( UInt32 ) == indexSize )
    {
        data->indexBuffer->readData( data->indexStart * indexSize, indices.size() * indexSize, &indices[ 0 ] );
        return;
    }
    GUCEF::vector< UInt16 > narrow( indices.size() );
    data->indexBuffer->readData( data->indexStart * indexSize, narrow.size() * indexSize, &narrow[ 0 ] );
    for ( size_t i=0; i<narrow.size(); ++i )
        indices[ i ] = narrow[ i ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CLodCooker::GenerateLevels( Ogre::v1::MeshPtr& mesh                                     ,
                            const OGRECOMMON::CLodTable::TLevelVector& sourceLevels     ,
                            const CORE::CString& method                                 ,
                            const OGRECOMMON::CLodGeneratorSettings& settings           ,
                            Float32 lodBias                                             ,
                            ASSETCONVERTER::CConversionReport& report                   )
{GUCEF_TRACE;

    if ( !mesh || sourceLevels.empty() )
        return 0;
    OGRECOMMON::CLodTable::TLevelVector levels( sourceLevels );
    OGRECOMMON::CLodTable::SortByHeight( levels );
    Ogre::LodLevel::VertexReductionMethod reduction = Ogre::LodLevel::VRM_PROPORTIONAL;
    if ( method.Equals( "constant", false ) )
        reduction = Ogre::LodLevel::VRM_CONSTANT;
    else
    if ( method.Equals( "collapseCost", false ) )
        reduction = Ogre::LodLevel::VRM_COLLAPSE_COST;
    else
    if ( !method.Equals( "proportional", false ) )
        report.AddWarning( COgreNextCooker::TargetName, CORE::CString( mesh->getName() ), "the LOD reduction method " + method + " is not known: proportional is used" );

    if ( !GenerateTable( mesh, levels, reduction, settings, lodBias, report ) )
        return 0;
    OGRECOMMON::CLodTable::TFloatVector values;
    for ( Ogre::ushort l=1; l<mesh->getNumLodLevels(); ++l )
        values.push_back( (Float32) mesh->getLodLevel( l ).userValue );
    OGRECOMMON::CLodTable::TLevelVector made, kept;
    OGRECOMMON::CLodTable::SelectLevels( levels, values, lodBias, made );
    if ( made.size() < levels.size() )
        report.AddInfo( COgreNextCooker::TargetName, CORE::CString( mesh->getName() ), CORE::UInt32ToString( (UInt32) ( levels.size() - made.size() ) ) + " generated level(s) skipped: they would not have fewer vertices" );
    OGRECOMMON::CLodTable::TUInt32Vector triangles( made.size() + 1, 0 );
    for ( size_t l=0; l<triangles.size(); ++l )
    {
        GUCEF::vector< Float32 > positions;
        GUCEF::vector< UInt32 > indices;
        if ( CollectLevel( *mesh, (UInt32) l, positions, indices ) )
            triangles[ l ] = (UInt32) ( indices.size() / 3 );
    }
    settings.SelectLevels( made, triangles, kept );
    if ( kept.size() < made.size() )
    {
        if ( !GenerateTable( mesh, kept, reduction, settings, lodBias, report ) )
            return 0;
        report.AddInfo( COgreNextCooker::TargetName, CORE::CString( mesh->getName() ), CORE::UInt32ToString( (UInt32) ( made.size() - kept.size() ) ) + " generated level(s) left out: they save less than " +
                                                                                       CORE::UInt32ToString( (UInt32) ( settings.GetMinimumSaving() * 100.0f + 0.5f ) ) + " percent of the triangles of the level before (minimumSaving)" );
    }
    return (UInt32) mesh->getNumLodLevels() - 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CLodCooker::GenerateFromSettings( Ogre::v1::MeshPtr& mesh                                                 ,
                                  const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated       ,
                                  const OGRECOMMON::CLodGeneratorSettings& settings                       ,
                                  Float32 unitsToCentimetres                                              ,
                                  Float32 lodBias                                                         ,
                                  ASSETCONVERTER::CConversionReport& report                               )
{GUCEF_TRACE;

    if ( !mesh || generated.empty() )
        return 0;
    const CORE::CString subject( mesh->getName() );
    CReducibleMesh reducible( mesh, settings, report );
    OGRECOMMON::CLodReductionPlan plan;
    if ( !plan.Build( generated, lodBias, COgreNextCooker::TargetName, subject, report ) ||
         !plan.Apply( reducible, unitsToCentimetres, (Float32) mesh->getBounds().getHalfSize().length(), COgreNextCooker::TargetName, subject, report ) )
        return 0;
    return (UInt32) mesh->getNumLodLevels() - 1;
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::OrderLevels( Ogre::v1::Mesh& mesh, UInt32 subMeshIndex )
{GUCEF_TRACE;

    Ogre::v1::SubMesh* subMesh = mesh.getSubMesh( subMeshIndex );
    const Ogre::v1::VertexData* vertexData = subMesh->useSharedVertices ? mesh.sharedVertexData[ Ogre::VpNormal ] : subMesh->vertexData[ Ogre::VpNormal ];
    if ( GUCEF_NULL == vertexData )
        return;
    // the shadow pass has the same index data. Two levels can share a buffer: an ordered one gets a buffer of its own
    Ogre::v1::SubMesh::LODFaceList& levels = subMesh->mLodFaceList[ Ogre::VpNormal ];
    for ( size_t l=0; l<levels.size(); ++l )
    {
        GUCEF::vector< UInt32 > indices;
        ReadIndices( levels[ l ], indices );
        if ( !ASSETCONVERTER::CIndexOrderOptimiser::OrderTriangles( indices, (UInt32) vertexData->vertexCount ) )
            continue;
        const Ogre::v1::HardwareIndexBuffer::IndexType type = levels[ l ]->indexBuffer->getType();
        levels[ l ]->indexBuffer = mesh.getHardwareBufferManager()->createIndexBuffer( type, indices.size(), Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY );
        levels[ l ]->indexStart = 0;
        levels[ l ]->indexCount = indices.size();
        if ( Ogre::v1::HardwareIndexBuffer::IT_32BIT == type )
        {
            levels[ l ]->indexBuffer->writeData( 0, indices.size() * sizeof( UInt32 ), &indices[ 0 ], true );
            continue;
        }
        const GUCEF::vector< UInt16 > narrow( indices.begin(), indices.end() );
        levels[ l ]->indexBuffer->writeData( 0, narrow.size() * sizeof( UInt16 ), &narrow[ 0 ], true );
    }
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::ReadLevelIndices( const Ogre::v1::Mesh& mesh, UInt32 subMeshIndex, UInt32 level, GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    const Ogre::v1::SubMesh* subMesh = mesh.getSubMesh( subMeshIndex );
    const Ogre::v1::SubMesh::LODFaceList& levels = subMesh->mLodFaceList[ Ogre::VpNormal ];
    ReadIndices( 0 == level ? subMesh->indexData[ Ogre::VpNormal ] : ( level - 1 < levels.size() ? levels[ level - 1 ] : GUCEF_NULL ), indices );
}

/*-------------------------------------------------------------------------*/

bool
CLodCooker::CollectLevel( const Ogre::v1::Mesh& mesh, UInt32 level, GUCEF::vector< Float32 >& positions, GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    positions.clear();
    indices.clear();
    if ( level >= mesh.getNumLodLevels() )
        return false;
    for ( unsigned s=0; s<mesh.getNumSubMeshes(); ++s )
    {
        const Ogre::v1::SubMesh* subMesh = mesh.getSubMesh( s );
        const Ogre::v1::VertexData* vertexData = subMesh->useSharedVertices ? mesh.sharedVertexData[ Ogre::VpNormal ] : subMesh->vertexData[ Ogre::VpNormal ];
        const Ogre::v1::SubMesh::LODFaceList& levels = subMesh->mLodFaceList[ Ogre::VpNormal ];
        GUCEF::vector< UInt32 > partIndices;
        ReadIndices( 0 == level ? subMesh->indexData[ Ogre::VpNormal ] : ( level - 1 < levels.size() ? levels[ level - 1 ] : GUCEF_NULL ), partIndices );
        GUCEF::vector< Float32 > partPositions;
        if ( partIndices.empty() || GUCEF_NULL == vertexData || !ReadPositions( *vertexData, partPositions ) )
            continue;
        ASSETCONVERTER::CSurfaceDeviation::AppendPart( partPositions, partIndices, positions, indices );
    }
    indices.resize( ( indices.size() / 3 ) * 3 );
    return !indices.empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
