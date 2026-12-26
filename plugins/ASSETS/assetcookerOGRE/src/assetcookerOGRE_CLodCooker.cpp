/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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
#include "OgreRenderOperation.h"
#include "OgrePixelCountLodStrategy.h"
#include "OgreMeshLodGenerator.h"
#include "OgreLodConfig.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H
#include "assetcookerOGRECOMMON_CLodReductionPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#include "assetcookerOGRE_CLodCooker.h"
#include "assetcookerOGRE_CMeshDeviation.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The strategy values of the levels of a mesh without manual levels, from level 1 */
static void
GetStrategyValues( const Ogre::Mesh& mesh, OGRECOMMON::CLodTable::TFloatVector& values )
{GUCEF_TRACE;

    values.clear();
    for ( Ogre::ushort l=1; l<mesh.getNumLodLevels(); ++l )
        values.push_back( (Float32) mesh.getLodLevel( l ).userValue );
}

/*-------------------------------------------------------------------------*/

/** Generates the levels of a table in the place of those the mesh has */
static void
GenerateTable( Ogre::MeshPtr& mesh, const OGRECOMMON::CLodTable::TLevelVector& levels, Ogre::LodLevel::VertexReductionMethod reduction, const OGRECOMMON::CLodGeneratorSettings& settings, Float32 lodBias )
{GUCEF_TRACE;

    mesh->removeLodLevels();
    if ( levels.empty() )
        return;
    Ogre::LodConfig config( mesh, Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
    config.advanced.useBackgroundQueue = false;
    settings.ApplyTo( config.advanced );
    config.advanced.preventPunchingHoles = settings.PreventsHoles();
    config.advanced.preventBreakingLines = settings.PreventsBreakingLines();
    for ( size_t l=0; l<levels.size(); ++l )
        config.createGeneratedLodLevel( OGRECOMMON::CLodTable::ToStrategyValue( levels[ l ].GetScreenRelativeHeight(), lodBias ), levels[ l ].GetReduction(), reduction );
    Ogre::MeshLodGenerator::getSingleton().generateLodLevels( config );
}

/*-------------------------------------------------------------------------*/

namespace {

/** An Ogre mesh whose levels are generated */
class CReducibleMesh : public OGRECOMMON::CIReducibleMesh
{
    public:

    CReducibleMesh( Ogre::MeshPtr& mesh, const OGRECOMMON::CLodGeneratorSettings& settings, ASSETCONVERTER::CConversionReport& report )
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

        try
        {
            m_mesh->removeLodLevels();
            Ogre::LodConfig config( m_mesh, Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
            config.advanced.useBackgroundQueue = false;
            m_settings.ApplyTo( config.advanced );
            config.advanced.preventPunchingHoles = m_settings.PreventsHoles();
            config.advanced.preventBreakingLines = m_settings.PreventsBreakingLines();
            for ( UInt32 l=0; l<plan.GetLevels().size(); ++l )
                config.createGeneratedLodLevel( plan.GetStrategyValue( l ), plan.GetReduction( l ), Ogre::LodLevel::VRM_PROPORTIONAL );
            Ogre::MeshLodGenerator::getSingleton().generateLodLevels( config );
            return true;
        }
        catch ( const Ogre::Exception& e )
        {
            m_report.AddError( SourceName, CORE::CString( m_mesh->getName() ), "the levels of detail cannot be generated: " + CORE::CString( e.getDescription() ) );
        }
        return false;
    }

    virtual void GetStrategyValues( TFloatVector& values ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        OGRE::GetStrategyValues( *m_mesh, values );
    }

    virtual bool CollectLevel( UInt32 level, TFloatVector& positions, TUInt32Vector& indices ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return CMeshDeviation::CollectLevel( *m_mesh, level, positions, indices );
    }

    private:

    Ogre::MeshPtr& m_mesh;
    const OGRECOMMON::CLodGeneratorSettings& m_settings;
    ASSETCONVERTER::CConversionReport& m_report;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Float32
CLodCooker::GetSizeFactor( const Ogre::Mesh& mesh )
{GUCEF_TRACE;

    const Ogre::AxisAlignedBox& box = mesh.getBounds();
    const Float32 own = box.isFinite() ? (Float32) box.getHalfSize().length() : 0.0f;
    const Float32 radius = (Float32) mesh.getBoundingSphereRadius();
    return own > 0.0f && radius > own ? ( radius * radius ) / ( own * own ) : 1.0f;
}

/*-------------------------------------------------------------------------*/

UInt32
CLodCooker::ApplyManualLevels( Ogre::MeshPtr& mesh, const OGRECOMMON::CLodTable::TLevelVector& sourceLevels, Float32 lodBias, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !mesh || sourceLevels.empty() )
        return 0;
    OGRECOMMON::CLodTable::TLevelVector levels( sourceLevels );
    OGRECOMMON::CLodTable::SortByHeight( levels );
    try
    {
        Ogre::LodConfig config( mesh, Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
        const Float32 size = GetSizeFactor( *mesh );
        for ( size_t l=0; l<levels.size(); ++l )
            config.createManualLodLevel( size * OGRECOMMON::CLodTable::ToStrategyValue( levels[ l ].GetScreenRelativeHeight(), lodBias ), levels[ l ].GetManualMeshName().STL_String() );
        Ogre::MeshLodGenerator::getSingleton().generateLodLevels( config );
        return (UInt32) mesh->getNumLodLevels() - 1;
    }
    catch ( const Ogre::Exception& e )
    {
        report.AddError( SourceName, CORE::CString( mesh->getName() ), "the manual levels of detail cannot be set: " + CORE::CString( e.getDescription() ) );
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CLodCooker::AppendManualLevel( Ogre::MeshPtr& mesh, const OGRECOMMON::CLodLevel& level, Float32 lastLevelHeight, Float32 lodBias, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !mesh || level.GetManualMeshName().IsNULLOrEmpty() )
        return false;
    const Ogre::ushort count = mesh->getNumLodLevels();
    if ( count <= 1 )
    {
        OGRECOMMON::CLodTable::TLevelVector only( 1, level );
        return 1 == ApplyManualLevels( mesh, only, lodBias, report );
    }
    if ( !( OGRECOMMON::CLodTable::ToStrategyValue( level.GetScreenRelativeHeight(), lodBias ) < OGRECOMMON::CLodTable::ToStrategyValue( lastLevelHeight, lodBias ) ) )
    {
        report.AddError( SourceName, CORE::CString( mesh->getName() ), "the manual level " + level.GetManualMeshName() + " does not switch in below the level before it" );
        return false;
    }
    try
    {
        // the usage of a manual level holds its name, the submeshes hold an empty face list in its place (as MeshLodGenerator makes them)
        mesh->_setLodInfo( (Ogre::ushort) ( count + 1 ) );
        Ogre::MeshLodUsage usage;
        usage.userValue = GetSizeFactor( *mesh ) * OGRECOMMON::CLodTable::ToStrategyValue( level.GetScreenRelativeHeight(), lodBias );
        // generated levels go by the sphere of Ogre as it is: the level stays behind the last of them. Asking for a manual level loads its mesh, so only generated ones are asked
        if ( !mesh->hasManualLodLevel() )
        {
            const Float32 limit = 0.8f * (Float32) mesh->getLodLevel( (Ogre::ushort) ( count - 1 ) ).userValue;
            if ( usage.userValue > limit )
                usage.userValue = limit;
        }
        usage.value = mesh->getLodStrategy()->transformUserValue( usage.userValue );
        usage.edgeData = GUCEF_NULL;
        usage.manualName = level.GetManualMeshName().STL_String();
        mesh->_setLodUsage( count, usage );
        for ( Ogre::ushort s=0; s<mesh->getNumSubMeshes(); ++s )
            mesh->getSubMesh( s )->mLodFaceList[ count - 1 ] = OGRE_NEW Ogre::IndexData();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        report.AddError( SourceName, CORE::CString( mesh->getName() ), "the manual level " + level.GetManualMeshName() + " cannot be set: " + CORE::CString( e.getDescription() ) );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CLodCooker::GenerateLevels( Ogre::MeshPtr& mesh, const OGRECOMMON::CLodTable::TLevelVector& sourceLevels, const CORE::CString& method, const OGRECOMMON::CLodGeneratorSettings& settings, Float32 lodBias, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !mesh )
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
        report.AddWarning( SourceName, CORE::CString( mesh->getName() ), "the LOD reduction method " + method + " is not known: proportional is used" );

    try
    {
        GenerateTable( mesh, levels, reduction, settings, lodBias );
        OGRECOMMON::CLodTable::TLevelVector made, kept;
        SelectAppliedLevels( mesh, levels, lodBias, made );
        if ( made.size() < levels.size() )
            report.AddInfo( SourceName, CORE::CString( mesh->getName() ), CORE::UInt32ToString( (UInt32) ( levels.size() - made.size() ) ) + " generated level(s) skipped: they would not have fewer vertices" );
        OGRECOMMON::CLodTable::TUInt32Vector triangles( made.size() + 1, 0 );
        UInt32 vertices = 0;
        for ( size_t l=0; l<triangles.size(); ++l )
            CountLevel( mesh, (UInt32) l, vertices, triangles[ l ] );
        settings.SelectLevels( made, triangles, kept );
        if ( kept.size() < made.size() )
        {
            GenerateTable( mesh, kept, reduction, settings, lodBias );
            report.AddInfo( SourceName, CORE::CString( mesh->getName() ), CORE::UInt32ToString( (UInt32) ( made.size() - kept.size() ) ) + " generated level(s) left out: they save less than " +
                                                                          CORE::UInt32ToString( (UInt32) ( settings.GetMinimumSaving() * 100.0f + 0.5f ) ) + " percent of the triangles of the level before (minimumSaving)" );
        }
        return (UInt32) mesh->getNumLodLevels() - 1;
    }
    catch ( const Ogre::Exception& e )
    {
        report.AddError( SourceName, CORE::CString( mesh->getName() ), "the levels of detail cannot be generated: " + CORE::CString( e.getDescription() ) );
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::CountLevel( const Ogre::MeshPtr& mesh, UInt32 lod, UInt32& vertices, UInt32& triangles )
{GUCEF_TRACE;

    vertices = 0;
    triangles = 0;
    if ( !mesh )
        return;
    GUCEF::vector< Float32 > positions;
    GUCEF::vector< UInt32 > indices;
    if ( !CMeshDeviation::CollectLevel( *mesh, lod, positions, indices ) )
        return;
    vertices = (UInt32) ( positions.size() / 3 );
    triangles = (UInt32) ( indices.size() / 3 );
}

/*-------------------------------------------------------------------------*/

UInt32
CLodCooker::GenerateFromSettings( Ogre::MeshPtr& mesh, const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, const OGRECOMMON::CLodGeneratorSettings& settings, Float32 unitsToCentimetres, Float32 lodBias, OGRECOMMON::CLodTable::TLevelVector& levels, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    levels.clear();
    if ( !mesh || generated.empty() )
        return 0;
    const CORE::CString subject( mesh->getName() );
    CReducibleMesh reducible( mesh, settings, report );
    OGRECOMMON::CLodReductionPlan plan;
    if ( !plan.Build( generated, lodBias, SourceName, subject, report ) ||
         !plan.Apply( reducible, unitsToCentimetres, (Float32) mesh->getBounds().getHalfSize().length(), SourceName, subject, report ) )
        return 0;
    plan.GetTable( levels );
    return (UInt32) mesh->getNumLodLevels() - 1;
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::SelectAppliedLevels( const Ogre::MeshPtr& mesh, const OGRECOMMON::CLodTable::TLevelVector& sourceLevels, Float32 lodBias, OGRECOMMON::CLodTable::TLevelVector& applied )
{GUCEF_TRACE;

    applied.clear();
    if ( !mesh )
        return;
    // manual levels are all applied; reading their usage would load the manual meshes into the mesh manager
    if ( mesh->hasManualLodLevel() )
    {
        applied = sourceLevels;
        OGRECOMMON::CLodTable::SortByHeight( applied );
        return;
    }
    OGRECOMMON::CLodTable::TFloatVector values;
    GetStrategyValues( *mesh, values );
    OGRECOMMON::CLodTable::SelectLevels( sourceLevels, values, lodBias, applied );
}

/*-------------------------------------------------------------------------*/

bool
CLodCooker::ReadLevelIndices( const Ogre::Mesh& mesh, UInt32 subMeshIndex, UInt32 level, TUInt32Vector& indices )
{GUCEF_TRACE;

    indices.clear();
    const Ogre::SubMesh* subMesh = mesh.getSubMesh( subMeshIndex );
    const Ogre::IndexData* data = 0 == level ? subMesh->indexData : ( level - 1 < subMesh->mLodFaceList.size() ? subMesh->mLodFaceList[ level - 1 ] : GUCEF_NULL );
    if ( GUCEF_NULL == data || !data->indexBuffer || data->indexCount < 3 )
        return false;
    const size_t indexSize = data->indexBuffer->getIndexSize();
    indices.resize( ( data->indexCount / 3 ) * 3 );
    if ( Ogre::HardwareIndexBuffer::IT_32BIT == data->indexBuffer->getType() )
    {
        data->indexBuffer->readData( data->indexStart * indexSize, indices.size() * indexSize, &indices[ 0 ] );
        return true;
    }
    GUCEF::vector< UInt16 > narrow( indices.size() );
    data->indexBuffer->readData( data->indexStart * indexSize, narrow.size() * indexSize, &narrow[ 0 ] );
    for ( size_t i=0; i<narrow.size(); ++i )
        indices[ i ] = narrow[ i ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLodCooker::SetLevels( Ogre::Mesh& mesh, const GUCEF::vector< Float32 >& values, const GUCEF::vector< GUCEF::vector< TUInt32Vector > >& levels, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    bool fits = levels.size() == mesh.getNumSubMeshes();
    for ( size_t s=0; s<levels.size() && fits; ++s )
        fits = levels[ s ].size() == values.size();
    if ( !fits )
    {
        report.AddError( SourceName, CORE::CString( mesh.getName() ), "the levels of detail are not those of the submeshes" );
        return false;
    }
    try
    {
        mesh.removeLodLevels();
        if ( values.empty() )
            return true;
        mesh.setLodStrategy( Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
        mesh._setLodInfo( (Ogre::ushort) ( values.size() + 1 ) );
        for ( size_t l=0; l<values.size(); ++l )
        {
            Ogre::MeshLodUsage usage;
            usage.userValue = values[ l ];
            usage.value = mesh.getLodStrategy()->transformUserValue( usage.userValue );
            usage.edgeData = GUCEF_NULL;
            mesh._setLodUsage( (Ogre::ushort) ( l + 1 ), usage );
            for ( size_t s=0; s<levels.size(); ++s )
            {
                mesh.getSubMesh( (Ogre::ushort) s )->mLodFaceList[ l ] = OGRE_NEW Ogre::IndexData();
                WriteLevelIndices( mesh, (UInt32) s, (UInt32) l + 1, levels[ s ][ l ] );
            }
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        report.AddError( SourceName, CORE::CString( mesh.getName() ), "the levels of detail cannot be set: " + CORE::CString( e.getDescription() ) );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::WriteLevelIndices( Ogre::Mesh& mesh, UInt32 subMeshIndex, UInt32 level, const TUInt32Vector& indices )
{GUCEF_TRACE;

    Ogre::SubMesh* subMesh = mesh.getSubMesh( subMeshIndex );
    const Ogre::VertexData* vertexData = subMesh->useSharedVertices ? mesh.sharedVertexData : subMesh->vertexData;
    Ogre::IndexData* data = 0 == level ? subMesh->indexData : ( level - 1 < subMesh->mLodFaceList.size() ? subMesh->mLodFaceList[ level - 1 ] : GUCEF_NULL );
    if ( GUCEF_NULL == data || GUCEF_NULL == vertexData || indices.empty() )
        return;
    // two levels can share a range of a buffer: a written one gets a buffer of its own
    const bool isWide = vertexData->vertexCount > 65535;
    data->indexBuffer = mesh.getHardwareBufferManager()->createIndexBuffer( isWide ? Ogre::HardwareIndexBuffer::IT_32BIT : Ogre::HardwareIndexBuffer::IT_16BIT, indices.size(), Ogre::HBU_GPU_ONLY, true );
    data->indexStart = 0;
    data->indexCount = indices.size();
    if ( isWide )
    {
        data->indexBuffer->writeData( 0, indices.size() * sizeof( UInt32 ), &indices[ 0 ], true );
        return;
    }
    const GUCEF::vector< UInt16 > narrow( indices.begin(), indices.end() );
    data->indexBuffer->writeData( 0, narrow.size() * sizeof( UInt16 ), &narrow[ 0 ], true );
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::OrderLevels( Ogre::Mesh& mesh, UInt32 subMeshIndex )
{GUCEF_TRACE;

    Ogre::SubMesh* subMesh = mesh.getSubMesh( subMeshIndex );
    const Ogre::VertexData* vertexData = subMesh->useSharedVertices ? mesh.sharedVertexData : subMesh->vertexData;
    if ( GUCEF_NULL == vertexData )
        return;
    for ( size_t l=0; l<subMesh->mLodFaceList.size(); ++l )
    {
        TUInt32Vector indices;
        if ( ReadLevelIndices( mesh, subMeshIndex, (UInt32) l + 1, indices ) && ASSETCONVERTER::CIndexOrderOptimiser::OrderTriangles( indices, (UInt32) vertexData->vertexCount ) )
            WriteLevelIndices( mesh, subMeshIndex, (UInt32) l + 1, indices );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CLodCooker::DropFirstLevels( Ogre::Mesh& mesh, UInt32 count )
{GUCEF_TRACE;

    const UInt32 levels = mesh.getNumLodLevels();
    if ( 0 == count || levels < 2 || mesh.hasManualLodLevel() || GUCEF_NULL != mesh.sharedVertexData )
        return 0;
    if ( count > levels - 1 )
        count = levels - 1;
    for ( Ogre::ushort s=0; s<mesh.getNumSubMeshes(); ++s )
    {
        const Ogre::SubMesh* subMesh = mesh.getSubMesh( s );
        if ( subMesh->useSharedVertices || GUCEF_NULL == subMesh->vertexData || 0 != subMesh->vertexData->vertexStart || subMesh->mLodFaceList.size() + 1 != levels )
            return 0;
        while ( count > 0 && ( GUCEF_NULL == subMesh->mLodFaceList[ count - 1 ] || subMesh->mLodFaceList[ count - 1 ]->indexCount < 3 ) )
            --count;
    }
    if ( 0 == count )
        return 0;

    GUCEF::vector< Ogre::MeshLodUsage > usages;
    for ( UInt32 l=count+1; l<levels; ++l )
        usages.push_back( mesh.getLodLevel( (Ogre::ushort) l ) );
    for ( Ogre::ushort s=0; s<mesh.getNumSubMeshes(); ++s )
    {
        Ogre::SubMesh* subMesh = mesh.getSubMesh( s );
        OGRE_DELETE subMesh->indexData;
        subMesh->indexData = subMesh->mLodFaceList[ count - 1 ];
        for ( UInt32 l=0; l+1<count; ++l )
            OGRE_DELETE subMesh->mLodFaceList[ l ];
        subMesh->mLodFaceList.erase( subMesh->mLodFaceList.begin(), subMesh->mLodFaceList.begin() + count );
    }
    mesh._setLodInfo( (Ogre::ushort) ( levels - count ) );
    for ( size_t u=0; u<usages.size(); ++u )
        mesh._setLodUsage( (Ogre::ushort) ( u + 1 ), usages[ u ] );
    for ( Ogre::ushort s=0; s<mesh.getNumSubMeshes(); ++s )
        CompactVertices( mesh, s );
    return count;
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::CompactVertices( Ogre::Mesh& mesh, UInt32 subMeshIndex )
{GUCEF_TRACE;

    Ogre::SubMesh* subMesh = mesh.getSubMesh( subMeshIndex );
    Ogre::VertexData* data = subMesh->vertexData;
    const UInt32 unused = GUCEF_UINT32MAX;
    GUCEF::vector< UInt32 > renumbered( data->vertexCount, unused );
    GUCEF::vector< UInt32 > kept;

    // two levels can share a range of a buffer: each gets a buffer of its own
    for ( size_t l=0; l<=subMesh->mLodFaceList.size(); ++l )
    {
        Ogre::IndexData* level = 0 == l ? subMesh->indexData : subMesh->mLodFaceList[ l - 1 ];
        if ( GUCEF_NULL == level || !level->indexBuffer || 0 == level->indexCount )
            continue;
        const size_t indexSize = level->indexBuffer->getIndexSize();
        GUCEF::vector< UInt8 > bytes( level->indexCount * indexSize );
        level->indexBuffer->readData( level->indexStart * indexSize, bytes.size(), &bytes[ 0 ] );
        const bool isWide = Ogre::HardwareIndexBuffer::IT_32BIT == level->indexBuffer->getType();
        for ( size_t i=0; i<level->indexCount; ++i )
        {
            UInt32 index = 0;
            if ( isWide )
            {
                memcpy( &index, &bytes[ i * 4 ], 4 );
            }
            else
            {
                UInt16 narrow = 0;
                memcpy( &narrow, &bytes[ i * 2 ], 2 );
                index = narrow;
            }
            if ( unused == renumbered[ index ] )
            {
                renumbered[ index ] = (UInt32) kept.size();
                kept.push_back( index );
            }
            index = renumbered[ index ];
            if ( isWide )
            {
                memcpy( &bytes[ i * 4 ], &index, 4 );
            }
            else
            {
                const UInt16 narrow = (UInt16) index;
                memcpy( &bytes[ i * 2 ], &narrow, 2 );
            }
        }
        level->indexBuffer = mesh.getHardwareBufferManager()->createIndexBuffer( level->indexBuffer->getType(), level->indexCount, Ogre::HBU_GPU_ONLY, true );
        level->indexStart = 0;
        level->indexBuffer->writeData( 0, bytes.size(), &bytes[ 0 ], true );
    }
    if ( kept.empty() )
        return;

    const Ogre::VertexBufferBinding::VertexBufferBindingMap bindings = data->vertexBufferBinding->getBindings();
    for ( Ogre::VertexBufferBinding::VertexBufferBindingMap::const_iterator b = bindings.begin(); b != bindings.end(); ++b )
    {
        const Ogre::HardwareVertexBufferSharedPtr buffer = (*b).second;
        const size_t stride = buffer->getVertexSize();
        GUCEF::vector< UInt8 > from( stride * data->vertexCount ), to( stride * kept.size() );
        buffer->readData( 0, from.size(), &from[ 0 ] );
        for ( size_t v=0; v<kept.size(); ++v )
            memcpy( &to[ v * stride ], &from[ kept[ v ] * stride ], stride );
        Ogre::HardwareVertexBufferSharedPtr target = buffer->getManager()->createVertexBuffer( stride, kept.size(), buffer->getUsage(), buffer->hasShadowBuffer() );
        target->writeData( 0, to.size(), &to[ 0 ], true );
        data->vertexBufferBinding->setBinding( (*b).first, target );
    }

    const Ogre::SubMesh::VertexBoneAssignmentList assignments = subMesh->getBoneAssignments();
    if ( !assignments.empty() )
    {
        subMesh->clearBoneAssignments();
        for ( Ogre::SubMesh::VertexBoneAssignmentList::const_iterator a = assignments.begin(); a != assignments.end(); ++a )
        {
            Ogre::VertexBoneAssignment assignment = (*a).second;
            if ( assignment.vertexIndex >= renumbered.size() || unused == renumbered[ assignment.vertexIndex ] )
                continue;
            assignment.vertexIndex = renumbered[ assignment.vertexIndex ];
            subMesh->addBoneAssignment( assignment );
        }
    }
    for ( size_t p=0; p<mesh.getPoseCount(); ++p )
    {
        Ogre::Pose* pose = mesh.getPose( p );
        if ( subMeshIndex + 1 != pose->getTarget() )
            continue;
        const Ogre::Pose::VertexOffsetMap offsets = pose->getVertexOffsets();
        const Ogre::Pose::NormalsMap normals = pose->getNormals();
        pose->clearVertices();
        for ( Ogre::Pose::VertexOffsetMap::const_iterator o = offsets.begin(); o != offsets.end(); ++o )
        {
            const size_t vertex = (*o).first;
            if ( vertex >= renumbered.size() || unused == renumbered[ vertex ] )
                continue;
            Ogre::Pose::NormalsMap::const_iterator normal = normals.find( (*o).first );
            if ( normal == normals.end() )
                pose->addVertex( renumbered[ vertex ], (*o).second );
            else
                pose->addVertex( renumbered[ vertex ], (*o).second, (*normal).second );
        }
    }
    data->vertexCount = kept.size();
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::CountGeometry( const Ogre::MeshPtr& mesh, UInt32& vertices, UInt32& triangles )
{GUCEF_TRACE;

    vertices = 0;
    triangles = 0;
    if ( !mesh )
        return;
    if ( GUCEF_NULL != mesh->sharedVertexData )
        vertices += (UInt32) mesh->sharedVertexData->vertexCount;
    for ( Ogre::ushort s=0; s<mesh->getNumSubMeshes(); ++s )
    {
        const Ogre::SubMesh* subMesh = mesh->getSubMesh( s );
        if ( !subMesh->useSharedVertices && GUCEF_NULL != subMesh->vertexData )
            vertices += (UInt32) subMesh->vertexData->vertexCount;
        if ( GUCEF_NULL != subMesh->indexData )
            triangles += (UInt32) ( subMesh->indexData->indexCount / 3 );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
