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

#include <algorithm>
#include <math.h>

#include "Ogre.h"
#include "OgreRenderOperation.h"
#include "OgrePixelCountLodStrategy.h"
#include "OgreMeshLodGenerator.h"
#include "OgreLodConfig.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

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
static const Float64 QuarterPi = 0.78539816339744830962;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
IsNearer( const CLodCooker::SLevel& a, const CLodCooker::SLevel& b )
{
    return a.screenRelativeHeight > b.screenRelativeHeight;
}

static bool
HasLowerLodIndex( const ASSETCONVERTER::CAssetLodGroup::SGeneratedLevel& a, const ASSETCONVERTER::CAssetLodGroup::SGeneratedLevel& b )
{
    return a.lodIndex < b.lodIndex;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLodCooker::SLevel::SLevel( void )
    : screenRelativeHeight( 0.0f )
    , manualMeshName()
    , reduction( 0.0f )
    , hysteresis( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float32
CLodCooker::ToStrategyValue( Float32 screenRelativeHeight, Float32 lodBias )
{GUCEF_TRACE;

    const Float64 height = (Float64) screenRelativeHeight * pow( 2.0, -(Float64) lodBias );
    return (Float32) ( QuarterPi * height * height );
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::ReadReductionTable( const CORE::CDataNode& lodSettings, TLevelVector& levels, CORE::CString& method )
{GUCEF_TRACE;

    levels.clear();
    method = lodSettings.GetAttributeValueOrChildValueByName( "method" ).AsString();
    if ( method.IsNULLOrEmpty() )
        method = "proportional";
    const CORE::CDataNode* table = lodSettings.FindChild( "levels" );
    if ( GUCEF_NULL != table )
    {
        CORE::CDataNode::const_iterator i = table->ConstBegin();
        while ( i != table->ConstEnd() )
        {
            SLevel level;
            level.screenRelativeHeight = (*i)->GetAttributeValueOrChildValueByName( "screenRelativeHeight" ).AsFloat32( 0.0f );
            level.reduction = (*i)->GetAttributeValueOrChildValueByName( "reduction" ).AsFloat32( 0.0f );
            if ( level.screenRelativeHeight > 0.0f && level.reduction > 0.0f )
                levels.push_back( level );
            ++i;
        }
    }
    if ( levels.empty() )
    {
        SLevel level;
        level.screenRelativeHeight = 0.25f;
        level.reduction = 0.5f;
        levels.push_back( level );
        level.screenRelativeHeight = 0.1f;
        level.reduction = 0.8f;
        levels.push_back( level );
    }
    std::stable_sort( levels.begin(), levels.end(), IsNearer );
}

/*-------------------------------------------------------------------------*/

UInt32
CLodCooker::ApplyManualLevels( Ogre::MeshPtr& mesh, const TLevelVector& sourceLevels, Float32 lodBias, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !mesh || sourceLevels.empty() )
        return 0;
    TLevelVector levels( sourceLevels );
    std::stable_sort( levels.begin(), levels.end(), IsNearer );
    try
    {
        Ogre::LodConfig config( mesh, Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
        for ( size_t l=0; l<levels.size(); ++l )
            config.createManualLodLevel( ToStrategyValue( levels[ l ].screenRelativeHeight, lodBias ), levels[ l ].manualMeshName.STL_String() );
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
CLodCooker::AppendManualLevel( Ogre::MeshPtr& mesh, const SLevel& level, Float32 lastLevelHeight, Float32 lodBias, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !mesh || level.manualMeshName.IsNULLOrEmpty() )
        return false;
    const Ogre::ushort count = mesh->getNumLodLevels();
    if ( count <= 1 )
    {
        TLevelVector only( 1, level );
        return 1 == ApplyManualLevels( mesh, only, lodBias, report );
    }
    if ( !( ToStrategyValue( level.screenRelativeHeight, lodBias ) < ToStrategyValue( lastLevelHeight, lodBias ) ) )
    {
        report.AddError( SourceName, CORE::CString( mesh->getName() ), "the manual level " + level.manualMeshName + " does not switch in below the level before it" );
        return false;
    }
    try
    {
        // the usage of a manual level holds its name, the submeshes hold an empty face list in its place (as MeshLodGenerator makes them)
        mesh->_setLodInfo( (Ogre::ushort) ( count + 1 ) );
        Ogre::MeshLodUsage usage;
        usage.userValue = ToStrategyValue( level.screenRelativeHeight, lodBias );
        usage.value = mesh->getLodStrategy()->transformUserValue( usage.userValue );
        usage.edgeData = GUCEF_NULL;
        usage.manualName = level.manualMeshName.STL_String();
        mesh->_setLodUsage( count, usage );
        for ( Ogre::ushort s=0; s<mesh->getNumSubMeshes(); ++s )
            mesh->getSubMesh( s )->mLodFaceList[ count - 1 ] = OGRE_NEW Ogre::IndexData();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        report.AddError( SourceName, CORE::CString( mesh->getName() ), "the manual level " + level.manualMeshName + " cannot be set: " + CORE::CString( e.getDescription() ) );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CLodCooker::GenerateLevels( Ogre::MeshPtr& mesh, const CORE::CDataNode& lodSettings, Float32 lodBias, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !mesh )
        return 0;
    TLevelVector levels;
    CORE::CString method;
    ReadReductionTable( lodSettings, levels, method );
    return GenerateLevels( mesh, levels, method, lodBias, report );
}

/*-------------------------------------------------------------------------*/

UInt32
CLodCooker::GenerateLevels( Ogre::MeshPtr& mesh, const TLevelVector& sourceLevels, const CORE::CString& method, Float32 lodBias, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !mesh )
        return 0;
    TLevelVector levels( sourceLevels );
    std::stable_sort( levels.begin(), levels.end(), IsNearer );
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
        Ogre::LodConfig config( mesh, Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
        config.advanced.useBackgroundQueue = false;
        for ( size_t l=0; l<levels.size(); ++l )
            config.createGeneratedLodLevel( ToStrategyValue( levels[ l ].screenRelativeHeight, lodBias ), levels[ l ].reduction, reduction );
        Ogre::MeshLodGenerator::getSingleton().generateLodLevels( config );
        const UInt32 made = (UInt32) mesh->getNumLodLevels() - 1;
        if ( made < levels.size() )
            report.AddInfo( SourceName, CORE::CString( mesh->getName() ), CORE::UInt32ToString( (UInt32) levels.size() - made ) + " generated level(s) skipped: they would not have fewer vertices" );
        return made;
    }
    catch ( const Ogre::Exception& e )
    {
        report.AddError( SourceName, CORE::CString( mesh->getName() ), "the levels of detail cannot be generated: " + CORE::CString( e.getDescription() ) );
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

Float32
CLodCooker::UnrealAutoScreenSize( Float32 maxDeviation, Float32 pixelError, Float32 sphereRadius )
{GUCEF_TRACE;

    if ( maxDeviation <= 0.0f || pixelError <= 0.0f || sphereRadius <= 0.0f )
        return 1.0f;
    const Float64 viewDistance = (Float64) maxDeviation * 960.0 / (Float64) pixelError;
    const Float64 projection00 = 1.0 / tan( 0.78539816339744830962 );
    const Float64 projection11 = projection00 * 1920.0 / 1080.0;
    const Float64 multiple = std::max( 0.5 * projection00, 0.5 * projection11 );
    const Float64 distance = viewDistance + (Float64) sphereRadius;
    const Float64 size = 2.0 * multiple * (Float64) sphereRadius / std::max( 1.0, distance );
    return (Float32) std::min( 1.0, size );
}

/*-------------------------------------------------------------------------*/

Float32
CLodCooker::AuthoredLevelHeight( const ASSETCONVERTER::CAssetMesh& first, const ASSETCONVERTER::CAssetMesh& level, Float32 pixelError, Float32 unitsToCentimetres )
{GUCEF_TRACE;

    GUCEF::vector< Float32 > referencePositions, surfacePositions;
    GUCEF::vector< UInt32 > surfaceIndices;
    for ( size_t s=0; s<first.subMeshes.size(); ++s )
        referencePositions.insert( referencePositions.end(), first.subMeshes[ s ].positions.begin(), first.subMeshes[ s ].positions.end() );
    for ( size_t s=0; s<level.subMeshes.size(); ++s )
    {
        const UInt32 offset = (UInt32) ( surfacePositions.size() / 3 );
        surfacePositions.insert( surfacePositions.end(), level.subMeshes[ s ].positions.begin(), level.subMeshes[ s ].positions.end() );
        for ( size_t i=0; i<level.subMeshes[ s ].indices.size(); ++i )
            surfaceIndices.push_back( offset + level.subMeshes[ s ].indices[ i ] );
    }
    if ( referencePositions.size() < 3 || surfacePositions.size() < 3 || surfaceIndices.size() < 3 )
        return 1.0f;
    const Float32 deviation = CMeshDeviation::Compute( &referencePositions[ 0 ], (UInt32) ( referencePositions.size() / 3 ), &surfacePositions[ 0 ], (UInt32) ( surfacePositions.size() / 3 ), &surfaceIndices[ 0 ], (UInt32) surfaceIndices.size() );
    if ( deviation < 0.0f )
        return 1.0f;
    Float32 minimum[ 3 ] = { referencePositions[ 0 ], referencePositions[ 1 ], referencePositions[ 2 ] };
    Float32 maximum[ 3 ] = { minimum[ 0 ], minimum[ 1 ], minimum[ 2 ] };
    for ( size_t v=1; v<referencePositions.size() / 3; ++v )
        for ( UInt32 c=0; c<3; ++c )
        {
            minimum[ c ] = std::min( minimum[ c ], referencePositions[ v*3+c ] );
            maximum[ c ] = std::max( maximum[ c ], referencePositions[ v*3+c ] );
        }
    const Float32 radius = 0.5f * sqrtf( ( maximum[ 0 ] - minimum[ 0 ] ) * ( maximum[ 0 ] - minimum[ 0 ] ) + ( maximum[ 1 ] - minimum[ 1 ] ) * ( maximum[ 1 ] - minimum[ 1 ] ) + ( maximum[ 2 ] - minimum[ 2 ] ) * ( maximum[ 2 ] - minimum[ 2 ] ) );
    return UnrealAutoScreenSize( deviation * unitsToCentimetres, pixelError, radius * unitsToCentimetres );
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::NaniteChain( UInt32 triangleCount, Float32 pixelError, UInt32 minTriangles, UInt32 maxLevels, ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& chain )
{GUCEF_TRACE;

    chain.clear();
    Float64 triangles = (Float64) triangleCount;
    for ( UInt32 level=1; level<=maxLevels && triangles >= (Float64) minTriangles; ++level )
    {
        ASSETCONVERTER::CAssetLodGroup::SGeneratedLevel entry;
        entry.lodIndex = level;
        entry.baseLevel = level - 1;
        entry.percentTriangles = 0.5f;
        entry.percentVertices = 1.0f;
        entry.pixelError = pixelError;
        entry.criterion = "triangles";
        chain.push_back( entry );
        triangles *= 0.5;
    }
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

namespace {

struct SLodPlan
{
    UInt32 lodIndex;
    Float32 target;             /**< the share of the measured quantity that stays, of level 0 */
    bool useVertices;           /**< the measured quantity is the vertex count, else the triangle count */
    Float32 remaining;          /**< the share of the vertices that stays in the reduction of the generator */
    Float32 height;             /**< the screen relative height, 0 while not known */
    Float32 pixelError;
    Float32 maxDeviation;
    bool stated;                /**< the height is stated by the source */
    UInt32 requested;           /**< position in the requests of the last generation */
};

}

/*-------------------------------------------------------------------------*/

UInt32
CLodCooker::GenerateFromSettings( Ogre::MeshPtr& mesh, const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, bool autoScreenSize, Float32 unitsToCentimetres, Float32 lodBias, TLevelVector& levels, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    levels.clear();
    if ( !mesh || generated.empty() )
        return 0;
    const CORE::CString subject( mesh->getName() );
    UInt32 baseVertices = 0, baseTriangles = 0;
    CountLevel( mesh, 0, baseVertices, baseTriangles );
    if ( 0 == baseTriangles )
        return 0;

    // the plans: the share of the original that each level keeps, by the chain of base levels
    ASSETCONVERTER::CAssetLodGroup::TGeneratedVector sorted( generated );
    std::stable_sort( sorted.begin(), sorted.end(), HasLowerLodIndex );
    GUCEF::map< UInt32, std::pair< Float32, Float32 > > shares;       // lodIndex -> triangle share, vertex share of the original
    shares[ 0 ] = std::pair< Float32, Float32 >( 1.0f, 1.0f );
    GUCEF::vector< SLodPlan > plans;
    for ( size_t g=0; g<sorted.size(); ++g )
    {
        const ASSETCONVERTER::CAssetLodGroup::SGeneratedLevel& level = sorted[ g ];
        const CORE::CString name = "LOD " + CORE::UInt32ToString( level.lodIndex );
        GUCEF::map< UInt32, std::pair< Float32, Float32 > >::const_iterator base = shares.find( level.baseLevel );
        if ( base == shares.end() )
        {
            report.AddSkipped( SourceName, subject, name + " is generated from LOD " + CORE::UInt32ToString( level.baseLevel ) + ", which this mesh does not make: the level is not made" );
            continue;
        }
        const bool trianglesReduce = level.percentTriangles < 1.0f;
        const bool verticesReduce = level.percentVertices < 1.0f;
        const bool useTriangles = level.criterion.Equals( "vertices", false ) ? false : trianglesReduce;
        const bool useVertices = level.criterion.Equals( "triangles", false ) ? false : verticesReduce;
        if ( !useTriangles && !useVertices )
        {
            if ( level.maxDeviation > 0.0f )
                report.AddSkipped( SourceName, subject, name + " is reduced to a maximum deviation of " + CORE::FloatToString( level.maxDeviation ) + " alone, with no share of triangles or vertices that stays (criterion " + level.criterion + "): a deviation target is not reachable with the edge collapse of the cooker, the level is not made" );
            else
                report.AddInfo( SourceName, subject, name + " keeps all triangles and vertices of its base level: no level is made" );
            continue;
        }
        const Float32 triangleShare = level.percentTriangles * (*base).second.first;
        const Float32 vertexShare = level.percentVertices * (*base).second.second;
        SLodPlan plan;
        plan.lodIndex = level.lodIndex;
        // 'any' ends the reduction when either share is met: the share of the smaller reduction
        if ( useTriangles && useVertices )
            plan.useVertices = vertexShare > triangleShare;
        else
            plan.useVertices = useVertices;
        plan.target = plan.useVertices ? vertexShare : triangleShare;
        plan.remaining = plan.target;
        plan.height = 0.0f;
        plan.pixelError = level.pixelError;
        plan.maxDeviation = level.maxDeviation;
        plan.stated = !autoScreenSize && level.screenRelativeHeight > 0.0f;
        if ( plan.stated )
            plan.height = level.screenRelativeHeight;
        plan.requested = 0;
        plans.push_back( plan );
        shares[ level.lodIndex ] = std::pair< Float32, Float32 >( useTriangles ? triangleShare : (*base).second.first * level.percentVertices, useVertices ? vertexShare : (*base).second.second );
        if ( autoScreenSize && level.screenRelativeHeight > 0.0f )
        {
            // the engine computes the size again; the stored value is what it computed when it saved the mesh
            plans.back().height = level.screenRelativeHeight;
            plans.back().stated = true;
        }
    }
    if ( plans.empty() )
        return 0;

    // the heights that are not stated come from the deviation; before the first generation the levels get placeholder heights in the order of the reduction
    GUCEF::vector< Float32 > heights( plans.size(), 0.0f );
    for ( size_t p=0; p<plans.size(); ++p )
        heights[ p ] = plans[ p ].stated ? plans[ p ].height : (Float32) ( 0.5 / ( (Float64) p + 1.0 ) );
    // placeholder heights must fall; stated heights that do not fall are held below the level before
    for ( size_t p=1; p<plans.size(); ++p )
        if ( heights[ p ] >= heights[ p - 1 ] )
            heights[ p ] = heights[ p - 1 ] * 0.999f;

    const Float32 tolerance = 0.05f;
    UInt32 made = 0;
    GUCEF::vector< UInt32 > lodOfPlan;
    for ( UInt32 pass=0; pass<8; ++pass )
    {
        try
        {
            mesh->removeLodLevels();
            Ogre::LodConfig config( mesh, Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
            config.advanced.useBackgroundQueue = false;
            for ( size_t p=0; p<plans.size(); ++p )
                config.createGeneratedLodLevel( ToStrategyValue( heights[ p ], lodBias ), 1.0f - plans[ p ].remaining, Ogre::LodLevel::VRM_PROPORTIONAL );
            Ogre::MeshLodGenerator::getSingleton().generateLodLevels( config );
        }
        catch ( const Ogre::Exception& e )
        {
            report.AddError( SourceName, subject, "the levels of detail cannot be generated: " + CORE::CString( e.getDescription() ) );
            return 0;
        }
        made = (UInt32) mesh->getNumLodLevels() - 1;

        // the level of the mesh that each plan became: by the value of the level
        lodOfPlan.assign( plans.size(), 0 );
        GUCEF::vector< UInt8 > used( plans.size(), 0 );
        for ( UInt32 lod=1; lod<=made; ++lod )
        {
            const Float64 value = (Float64) mesh->getLodLevel( (Ogre::ushort) lod ).userValue;
            size_t best = plans.size();
            Float64 bestDistance = 0.0;
            for ( size_t p=0; p<plans.size(); ++p )
            {
                if ( used[ p ] )
                    continue;
                const Float64 expected = (Float64) ToStrategyValue( heights[ p ], lodBias );
                const Float64 distance = fabs( expected - value ) / ( expected > 1.0e-12 ? expected : 1.0e-12 );
                if ( best == plans.size() || distance < bestDistance )
                {
                    best = p;
                    bestDistance = distance;
                }
            }
            if ( best < plans.size() )
            {
                used[ best ] = 1;
                lodOfPlan[ best ] = lod;
            }
        }

        // measure the shares and correct the reductions that are off
        bool converged = true;
        for ( size_t p=0; p<plans.size(); ++p )
        {
            if ( 0 == lodOfPlan[ p ] )
                continue;
            UInt32 vertices = 0, triangles = 0;
            CountLevel( mesh, lodOfPlan[ p ], vertices, triangles );
            const Float32 measured = plans[ p ].useVertices ? (Float32) vertices / (Float32) baseVertices : (Float32) triangles / (Float32) baseTriangles;
            if ( fabs( measured - plans[ p ].target ) > tolerance * std::max( plans[ p ].target, 0.05f ) && measured > 0.0f )
            {
                const Float32 next = std::min( 0.999f, std::max( 0.005f, plans[ p ].remaining * plans[ p ].target / measured ) );
                if ( fabs( next - plans[ p ].remaining ) > 1.0e-4f )
                {
                    plans[ p ].remaining = next;
                    converged = false;
                }
            }
        }
        if ( converged )
            break;
    }

    // the heights from the deviation, for the levels that state none
    bool heightsChanged = false;
    const Float32 radius = (Float32) mesh->getBounds().getHalfSize().length() * unitsToCentimetres;
    Float32 previous = 1.0f;
    for ( size_t p=0; p<plans.size(); ++p )
    {
        Float32 height = heights[ p ];
        if ( !plans[ p ].stated && lodOfPlan[ p ] > 0 )
        {
            const Float32 deviation = CMeshDeviation::Compute( *mesh, 0, lodOfPlan[ p ] );
            if ( deviation >= 0.0f )
                height = CLodCooker::UnrealAutoScreenSize( deviation * unitsToCentimetres, plans[ p ].pixelError, radius );
            else
                report.AddWarning( SourceName, subject, "LOD " + CORE::UInt32ToString( plans[ p ].lodIndex ) + ": the deviation of the level cannot be measured, the level keeps a placeholder screen size" );
        }
        if ( height >= previous )
            height = previous * 0.999f;
        if ( fabs( height - heights[ p ] ) > 1.0e-6f )
            heightsChanged = true;
        heights[ p ] = height;
        previous = height;
    }
    if ( heightsChanged )
    {
        try
        {
            mesh->removeLodLevels();
            Ogre::LodConfig config( mesh, Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() );
            config.advanced.useBackgroundQueue = false;
            for ( size_t p=0; p<plans.size(); ++p )
                config.createGeneratedLodLevel( ToStrategyValue( heights[ p ], lodBias ), 1.0f - plans[ p ].remaining, Ogre::LodLevel::VRM_PROPORTIONAL );
            Ogre::MeshLodGenerator::getSingleton().generateLodLevels( config );
            made = (UInt32) mesh->getNumLodLevels() - 1;
        }
        catch ( const Ogre::Exception& e )
        {
            report.AddError( SourceName, subject, "the levels of detail cannot be generated: " + CORE::CString( e.getDescription() ) );
            return 0;
        }
    }

    // the table of what was made, and what is not as the source states it
    for ( size_t p=0; p<plans.size(); ++p )
    {
        SLevel level;
        level.screenRelativeHeight = heights[ p ];
        level.reduction = 1.0f - plans[ p ].remaining;
        levels.push_back( level );
        if ( 0 == lodOfPlan[ p ] )
        {
            report.AddInfo( SourceName, subject, "LOD " + CORE::UInt32ToString( plans[ p ].lodIndex ) + " would not have fewer vertices: no level is made" );
            continue;
        }
        UInt32 vertices = 0, triangles = 0;
        CountLevel( mesh, lodOfPlan[ p ], vertices, triangles );
        const Float32 measured = plans[ p ].useVertices ? (Float32) vertices / (Float32) baseVertices : (Float32) triangles / (Float32) baseTriangles;
        if ( fabs( measured - plans[ p ].target ) > 2.0f * tolerance * std::max( plans[ p ].target, 0.05f ) )
            report.AddApproximation( SourceName, subject, "LOD " + CORE::UInt32ToString( plans[ p ].lodIndex ) + " keeps " + CORE::FloatToString( measured * 100.0f ) + " percent of the " + ( plans[ p ].useVertices ? "vertices" : "triangles" ) + " instead of " + CORE::FloatToString( plans[ p ].target * 100.0f ) + ": the edge collapse has no further candidates" );
        if ( plans[ p ].maxDeviation > 0.0f )
        {
            const Float32 deviation = CMeshDeviation::Compute( *mesh, 0, lodOfPlan[ p ] ) * unitsToCentimetres;
            if ( deviation > plans[ p ].maxDeviation )
                report.AddApproximation( SourceName, subject, "LOD " + CORE::UInt32ToString( plans[ p ].lodIndex ) + " deviates " + CORE::FloatToString( deviation ) + " from LOD 0 where the source limits it to " + CORE::FloatToString( plans[ p ].maxDeviation ) + ": the share of the triangles is met, the limit of the deviation is not" );
        }
    }
    return made;
}

/*-------------------------------------------------------------------------*/

void
CLodCooker::SelectAppliedLevels( const Ogre::MeshPtr& mesh, const TLevelVector& sourceLevels, Float32 lodBias, TLevelVector& applied )
{GUCEF_TRACE;

    applied.clear();
    if ( !mesh )
        return;
    TLevelVector levels( sourceLevels );
    std::stable_sort( levels.begin(), levels.end(), IsNearer );
    // manual levels are all applied; reading their usage would load the manual meshes into the mesh manager
    if ( mesh->hasManualLodLevel() )
    {
        applied = levels;
        return;
    }
    GUCEF::vector< UInt8 > used( levels.size(), 0 );
    for ( Ogre::ushort i=1; i<mesh->getNumLodLevels(); ++i )
    {
        const Float64 value = (Float64) mesh->getLodLevel( i ).userValue;
        size_t best = levels.size();
        Float64 bestDistance = 0.0;
        for ( size_t l=0; l<levels.size(); ++l )
        {
            if ( used[ l ] )
                continue;
            const Float64 expected = (Float64) ToStrategyValue( levels[ l ].screenRelativeHeight, lodBias );
            const Float64 distance = fabs( expected - value ) / ( expected > 1.0e-12 ? expected : 1.0e-12 );
            if ( best == levels.size() || distance < bestDistance )
            {
                best = l;
                bestDistance = distance;
            }
        }
        if ( best < levels.size() )
        {
            used[ best ] = 1;
            applied.push_back( levels[ best ] );
        }
    }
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
