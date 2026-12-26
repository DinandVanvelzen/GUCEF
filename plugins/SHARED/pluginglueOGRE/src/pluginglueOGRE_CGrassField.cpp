/*
 *  pluginglueOGRE: The grass of a terrain, paged around the camera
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


#include <math.h>
#include <algorithm>

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreImage.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKDATA_H
#include "pluginglueOGRE_CGrassCellTaskData.h"
#define GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKCONSUMER_H
#include "pluginglueOGRE_CGrassCellTaskConsumer.h"
#define GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKCONSUMER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSCELLTASKCONSUMER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#include "pluginglueOGRE_CTerrainBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H ? */

#include "pluginglueOGRE_CGrassField.h"

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

namespace {

const char* const LayerPrefix = "layer:";
const UInt32 MaxPooledCells = 64;

/** The index of a "layer:<i>" page weight; false for another text */
bool
ParseLayerSpec( const CORE::CString& spec, UInt32& layer )
{GUCEF_TRACE;

    const CORE::CString prefix = LayerPrefix;
    if ( spec.Length() <= prefix.Length() || spec.SubstrFromRange( 0, prefix.Length() ) != prefix )
        return false;
    const CORE::CString number = spec.SubstrFromRange( prefix.Length(), spec.Length() );
    if ( number.IsNULLOrEmpty() )
        return false;
    for ( UInt32 i=0; i<number.Length(); ++i )
    {
        if ( number[ i ] < '0' || number[ i ] > '9' )
            return false;
    }
    layer = (UInt32) CORE::StringToInt32( number );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsWeightBlend( const CORE::CString& blend )
{GUCEF_TRACE;

    return blend.IsNULLOrEmpty() || CTerrainDefinition::BlendWeight == blend;
}

/*-------------------------------------------------------------------------*/

/** The foliage definitions that were asked for, with the answer */
class CFoliageCache
{
    public:

    CFoliageCache( CGrassField::TFoliageLookup lookup, void* user ) : m_lookup( lookup ), m_user( user ) {}

    const SFX::CFoliageDefinition* Get( const CORE::CString& name, CORE::CString& problem )
    {GUCEF_TRACE;

        for ( size_t i=0; i<m_names.size(); ++i )
        {
            if ( m_names[ i ] == name )
            {
                problem = m_problems[ i ];
                return m_ok[ i ] ? &m_definitions[ i ] : GUCEF_NULL;
            }
        }
        SFX::CFoliageDefinition definition;
        CORE::CString text;
        bool ok = false;
        if ( name.IsNULLOrEmpty() )
            text = "the grass link names no foliage definition and the terrain has none";
        else if ( GUCEF_NULL == m_lookup )
            text = "there is no way to read the foliage definition " + name;
        else
            ok = m_lookup( m_user, name, definition, text );
        m_names.push_back( name );
        m_ok.push_back( ok );
        m_problems.push_back( text );
        m_definitions.push_back( definition );
        problem = text;
        return ok ? &m_definitions.back() : GUCEF_NULL;
    }

    private:

    CGrassField::TFoliageLookup m_lookup;
    void* m_user;
    CORE::CString::StringVector m_names;
    GUCEF::vector< bool > m_ok;
    CORE::CString::StringVector m_problems;
    GUCEF::vector< SFX::CFoliageDefinition > m_definitions;
};

/*-------------------------------------------------------------------------*/

bool
ReadOgreImage( void* user, const CORE::CString& name, const CORE::CString& group, GUCEF::vector< UInt8 >& bytes, UInt32& size, CORE::CString& problem )
{GUCEF_TRACE;

    try
    {
        Ogre::Image image;
        image.load( name.STL_String(), group.STL_String() );
        if ( image.getWidth() != image.getHeight() || 0 == image.getWidth() )
        {
            problem = "the picture " + name + " is not a square";
            return false;
        }
        size = (UInt32) image.getWidth();
        bytes.resize( (size_t) size * size );
        for ( UInt32 y=0; y<size; ++y )
            for ( UInt32 x=0; x<size; ++x )
            {
                const Ogre::Real v = image.getColourAt( x, y, 0 ).r;
                bytes[ (size_t) y * size + x ] = (UInt8) ( v <= 0.0f ? 0 : ( v >= 1.0f ? 255 : (int) ( v * 255.0f + 0.5f ) ) );
            }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the picture " + name + " cannot be read: " + CORE::CString( e.getDescription().c_str() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
LoadFoliageFromVfs( void* user, const CORE::CString& name, SFX::CFoliageDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    return SFX::CFoliageDefinition::Load( name, out, problem );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

enum ECellState
{
    CELLSTATE_FREE = 0      ,
    CELLSTATE_GENERATING    ,
    CELLSTATE_READY         ,
    CELLSTATE_LIVE          ,
    CELLSTATE_FAILED
};

struct CGrassField::SCell
{
    SCellKey key;
    ECellState state;
    CGrassCellJob job;
    CORE::CFutureResult* future;
    Int32 batchIndex;                           /**< in the builder; -1 for a cell without instances */
    GUCEF::vector< UInt64 > usedPages;          /**< the page cache entries that the job reads */
    Float32 distance;

    SCell( void ) : key(), state( CELLSTATE_FREE ), job(), future( GUCEF_NULL ), batchIndex( -1 ), usedPages(), distance( 0.0f ) {}
};

struct CGrassField::SPageData
{
    GUCEF::vector< UInt8 > weights;
    bool hasWeight;
    UInt32 users;                               /**< the jobs that read the page */
    UInt64 lastUsed;

    SPageData( void ) : weights(), hasWeight( false ), users( 0 ), lastUsed( 0 ) {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGrassField::SSettings::SSettings( void )
    : cellSize( 32.0f )
    , defaultViewDistance( 150.0f )
    , viewDistanceScale( 1.0f )
    , releaseMargin( 8.0f )
    , maxCellsPerUpdate( 2 )
    , maxInstancesPerUpdate( 0 )
    , maxJobsInFlight( 4 )
    , maxInstancesPerCell( 20000 )
    , maxCachedPages( 64 )
    , lodDitherBand( 0.0f )
    , useTaskSystem( true )
    , threadPoolName( "GucefGrass" )
    , imageReader( GUCEF_NULL )
    , imageReaderUser( GUCEF_NULL )
    , foliageLookup( GUCEF_NULL )
    , foliageLookupUser( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGrassField::SSource::SSource( void )
    : foliage()
    , grassType()
    , seedName()
    , varieties()
    , pageWeights()
    , detail( -1 )
    , detailDensity()
    , detailResolution( 0 )
    , detailAsCount( false )
    , detailScale( 1.0f )
    , detailVisibleTo( 0.0f )
{GUCEF_TRACE;

    detailExtent[ 0 ] = 0.0f;
    detailExtent[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CGrassField::SCellKey::SCellKey( void )
    : source( 0 ), variety( 0 ), x( 0 ), z( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGrassField::SCellKey::SCellKey( UInt32 s, UInt32 v, Int32 cx, Int32 cz )
    : source( s ), variety( v ), x( cx ), z( cz )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGrassField::SCellKey::operator<( const SCellKey& other ) const
{GUCEF_TRACE;

    if ( source != other.source )
        return source < other.source;
    if ( variety != other.variety )
        return variety < other.variety;
    if ( z != other.z )
        return z < other.z;
    return x < other.x;
}

/*-------------------------------------------------------------------------*/

bool
CGrassField::SCellKey::operator==( const SCellKey& other ) const
{GUCEF_TRACE;

    return source == other.source && variety == other.variety && x == other.x && z == other.z;
}

/*-------------------------------------------------------------------------*/

CGrassField::CGrassField( void )
    : m_settings()
    , m_foliageNames()
    , m_foliage()
    , m_scene( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_resourceGroup()
    , m_definition()
    , m_samples()
    , m_pageOfGrid()
    , m_sources()
    , m_refusals()
    , m_lastProblem()
    , m_builder()
    , m_cells()
    , m_pool()
    , m_allocatedCells( 0 )
    , m_pages()
    , m_holes()
    , m_threadPool()
    , m_updateCounter( 0 )
    , m_generated( 0 )
    , m_released( 0 )
    , m_failed( 0 )
    , m_synchronousJobs( 0 )
    , m_cellsBuilt( 0 )
    , m_instancesBuilt( 0 )
    , m_pendingCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGrassField::~CGrassField()
{GUCEF_TRACE;

    Detach();
}

/*-------------------------------------------------------------------------*/

void
CGrassField::SetSettings( const SSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
    if ( !( m_settings.cellSize > 0.0f ) )
        m_settings.cellSize = 32.0f;
    if ( m_settings.maxJobsInFlight < 1 )
        m_settings.maxJobsInFlight = 1;
    if ( m_settings.maxCellsPerUpdate < 1 )
        m_settings.maxCellsPerUpdate = 1;
    if ( !( m_settings.releaseMargin >= 0.0f ) )
        m_settings.releaseMargin = 0.0f;
}

/*-------------------------------------------------------------------------*/

const CGrassField::SSettings&
CGrassField::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CGrassField::AddFoliage( const CORE::CString& resourceName, const SFX::CFoliageDefinition& definition )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_foliageNames.size(); ++i )
    {
        if ( m_foliageNames[ i ] == resourceName )
        {
            m_foliage[ i ] = definition;
            return;
        }
    }
    m_foliageNames.push_back( resourceName );
    m_foliage.push_back( definition );
}

/*-------------------------------------------------------------------------*/

namespace {

/** The lookup of the field: the definitions given to AddFoliage() first, then the VFS */
struct SFieldLookup
{
    const CORE::CString::StringVector* names;
    const GUCEF::vector< SFX::CFoliageDefinition >* definitions;
    CGrassField::TFoliageLookup next;
    void* nextUser;
};

bool
LookupInField( void* user, const CORE::CString& name, SFX::CFoliageDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    const SFieldLookup* lookup = static_cast< const SFieldLookup* >( user );
    for ( size_t i=0; i<lookup->names->size(); ++i )
    {
        if ( (*lookup->names)[ i ] == name )
        {
            out = (*lookup->definitions)[ i ];
            return true;
        }
    }
    if ( GUCEF_NULL != lookup->next )
        return lookup->next( lookup->nextUser, name, out, problem );
    return LoadFoliageFromVfs( GUCEF_NULL, name, out, problem );
}

}

/*-------------------------------------------------------------------------*/

void
CGrassField::BuildSources( const CTerrainDefinition& definition, TFoliageLookup lookup, void* lookupUser,
                           TSourceVector& sources, CORE::CString::StringVector& refusals )
{GUCEF_TRACE;

    sources.clear();
    refusals.clear();
    const UInt32 gridCount = definition.pagesX * definition.pagesZ;
    CFoliageCache foliage( lookup, lookupUser );

    // the grid slot of every page of the definition
    GUCEF::vector< Int32 > slotOfPage( definition.pages.size(), -1 );
    for ( size_t k=0; k<definition.pages.size(); ++k )
    {
        if ( definition.pages[ k ].GetX() < definition.pagesX && definition.pages[ k ].GetZ() < definition.pagesZ )
            slotOfPage[ k ] = (Int32) ( definition.pages[ k ].GetZ() * definition.pagesX + definition.pages[ k ].GetX() );
    }

    // the (foliage, grass type, layer) triples that a grass map covers with "layer:<i>"
    CORE::CString::StringVector covered;

    for ( size_t m=0; m<definition.grassMaps.size(); ++m )
    {
        const CTerrainDefinition::CGrassMap& map = definition.grassMaps[ m ];
        const CORE::CString subject = "the grass map " + CORE::UInt32ToString( (UInt32) m ) + " (" + map.GetGrass().GetGrassType() + ")";
        if ( !map.GetMode().IsNULLOrEmpty() && CTerrainDefinition::GrassModeWeight != map.GetMode() )
        {
            refusals.push_back( subject + " has the mode " + map.GetMode() + ", only " + CTerrainDefinition::GrassModeWeight + " is known: no grass from this map" );
            continue;
        }
        const CORE::CString foliageName = map.GetGrass().GetFoliage().IsNULLOrEmpty() ? definition.foliageFile : map.GetGrass().GetFoliage();
        CORE::CString problem;
        const SFX::CFoliageDefinition* definitionOfFoliage = foliage.Get( foliageName, problem );
        if ( GUCEF_NULL == definitionOfFoliage )
        {
            refusals.push_back( subject + ": " + problem + ": no grass from this map" );
            continue;
        }
        const SFX::CFoliageDefinition::SGrassType* grassType = GUCEF_NULL;
        for ( size_t g=0; g<definitionOfFoliage->grassTypes.size(); ++g )
        {
            if ( definitionOfFoliage->grassTypes[ g ].name == map.GetGrass().GetGrassType() )
                grassType = &definitionOfFoliage->grassTypes[ g ];
        }
        if ( GUCEF_NULL == grassType )
        {
            refusals.push_back( subject + ": the foliage definition " + foliageName + " has no grass type " + map.GetGrass().GetGrassType() + ": no grass from this map" );
            continue;
        }

        SSource source;
        source.foliage = foliageName;
        source.grassType = map.GetGrass().GetGrassType();
        source.varieties = grassType->varieties;
        source.pageWeights.assign( gridCount, CORE::CString() );
        bool refused = false;
        CORE::CString::StringVector layersOfMap;
        for ( size_t k=0; k<map.GetPages().size() && !refused; ++k )
        {
            if ( k >= slotOfPage.size() || slotOfPage[ k ] < 0 )
                continue;
            source.pageWeights[ (size_t) slotOfPage[ k ] ] = map.GetPages()[ k ];
            UInt32 layer = 0;
            if ( ParseLayerSpec( map.GetPages()[ k ], layer ) )
            {
                if ( layer >= definition.layers.size() )
                {
                    refusals.push_back( subject + " names the layer " + CORE::UInt32ToString( layer ) + " that the terrain does not have: no grass from this map" );
                    refused = true;
                }
                else if ( !IsWeightBlend( definition.layers[ layer ].GetBlend() ) )
                {
                    refusals.push_back( subject + " takes the weight of the layer " + definition.layers[ layer ].GetName() + " that blends by " + definition.layers[ layer ].GetBlend() +
                                        ": that weight needs the heights of the layer textures, which are not on the CPU: no grass from this map" );
                    refused = true;
                }
                else
                    covered.push_back( foliageName + "|" + map.GetGrass().GetGrassType() + "|" + CORE::UInt32ToString( layer ) );
            }
        }
        if ( refused )
            continue;
        sources.push_back( source );
    }

    for ( size_t l=0; l<definition.layers.size(); ++l )
    {
        const CTerrainDefinition::CLayer& layer = definition.layers[ l ];
        for ( size_t g=0; g<layer.GetGrass().size(); ++g )
        {
            const CORE::CString foliageName = layer.GetGrass()[ g ].GetFoliage().IsNULLOrEmpty() ? definition.foliageFile : layer.GetGrass()[ g ].GetFoliage();
            const CORE::CString key = foliageName + "|" + layer.GetGrass()[ g ].GetGrassType() + "|" + CORE::UInt32ToString( (UInt32) l );
            if ( std::find( covered.begin(), covered.end(), key ) != covered.end() )
                continue;
            const CORE::CString subject = "the grass type " + layer.GetGrass()[ g ].GetGrassType() + " of the layer " + layer.GetName();
            if ( !IsWeightBlend( layer.GetBlend() ) )
            {
                refusals.push_back( subject + " grows by the weight of a layer that blends by " + layer.GetBlend() + ", which needs the heights of the layer textures that are not on the CPU: no grass from this link" );
                continue;
            }
            CORE::CString problem;
            const SFX::CFoliageDefinition* definitionOfFoliage = foliage.Get( foliageName, problem );
            if ( GUCEF_NULL == definitionOfFoliage )
            {
                refusals.push_back( subject + ": " + problem + ": no grass from this link" );
                continue;
            }
            const SFX::CFoliageDefinition::SGrassType* grassType = GUCEF_NULL;
            for ( size_t t=0; t<definitionOfFoliage->grassTypes.size(); ++t )
            {
                if ( definitionOfFoliage->grassTypes[ t ].name == layer.GetGrass()[ g ].GetGrassType() )
                    grassType = &definitionOfFoliage->grassTypes[ t ];
            }
            if ( GUCEF_NULL == grassType )
            {
                refusals.push_back( subject + ": the foliage definition " + foliageName + " has no such grass type: no grass from this link" );
                continue;
            }
            SSource source;
            source.foliage = foliageName;
            source.grassType = layer.GetGrass()[ g ].GetGrassType();
            source.varieties = grassType->varieties;
            source.pageWeights.assign( gridCount, CORE::CString() );
            for ( size_t k=0; k<definition.pages.size(); ++k )
            {
                if ( slotOfPage[ k ] < 0 )
                    continue;
                for ( size_t u=0; u<definition.pages[ k ].GetLayers().size(); ++u )
                {
                    if ( definition.pages[ k ].GetLayers()[ u ] == (UInt32) l )
                        source.pageWeights[ (size_t) slotOfPage[ k ] ] = CORE::CString( LayerPrefix ) + CORE::UInt32ToString( (UInt32) l );
                }
            }
            sources.push_back( source );
        }
    }

    for ( size_t d=0; d<definition.details.size(); ++d )
    {
        const CTerrainDefinition::CDetail& detail = definition.details[ d ];
        const CORE::CString subject = "the detail layer " + CORE::UInt32ToString( (UInt32) d ) + " (" + detail.GetGrassType() + ")";
        CORE::CString problem;
        const SFX::CFoliageDefinition* definitionOfFoliage = foliage.Get( definition.foliageFile, problem );
        if ( GUCEF_NULL == definitionOfFoliage )
        {
            refusals.push_back( subject + ": " + problem + ": no grass from this detail layer" );
            continue;
        }
        const SFX::CFoliageDefinition::SGrassType* grassType = GUCEF_NULL;
        for ( size_t t=0; t<definitionOfFoliage->grassTypes.size(); ++t )
        {
            if ( definitionOfFoliage->grassTypes[ t ].name == detail.GetGrassType() )
                grassType = &definitionOfFoliage->grassTypes[ t ];
        }
        if ( GUCEF_NULL == grassType )
        {
            refusals.push_back( subject + ": the foliage definition " + definition.foliageFile + " has no such grass type: no grass from this detail layer" );
            continue;
        }
        SSource source;
        source.foliage = definition.foliageFile;
        source.grassType = detail.GetGrassType();
        source.varieties = grassType->varieties;
        source.pageWeights.assign( gridCount, CORE::CString() );
        source.detail = (Int32) d;
        source.detailDensity = detail.GetDensity();
        source.detailResolution = detail.GetResolution();
        source.detailAsCount = CTerrainDefinition::DensityInstanceCount == detail.GetMode();
        source.detailScale = detail.GetDensityScale();
        source.detailExtent[ 0 ] = detail.GetExtent( 0 );
        source.detailExtent[ 1 ] = detail.GetExtent( 1 );
        source.detailVisibleTo = detail.GetVisibleTo();
        sources.push_back( source );
    }

    // the seed name of a grass type that more than one source grows
    for ( size_t s=0; s<sources.size(); ++s )
    {
        UInt32 earlier = 0;
        for ( size_t e=0; e<s; ++e )
        {
            if ( sources[ e ].grassType == sources[ s ].grassType )
                ++earlier;
        }
        sources[ s ].seedName = 0 == earlier ? sources[ s ].grassType : sources[ s ].grassType + "#" + CORE::UInt32ToString( earlier );
    }
}

/*-------------------------------------------------------------------------*/

Float32
CGrassField::GetCellDistance( Float32 cameraX, Float32 cameraZ, Int32 cellX, Int32 cellZ, Float32 cellSize )
{GUCEF_TRACE;

    const Float32 minX = (Float32) cellX * cellSize;
    const Float32 minZ = (Float32) cellZ * cellSize;
    const Float32 dx = cameraX < minX ? minX - cameraX : ( cameraX > minX + cellSize ? cameraX - ( minX + cellSize ) : 0.0f );
    const Float32 dz = cameraZ < minZ ? minZ - cameraZ : ( cameraZ > minZ + cellSize ? cameraZ - ( minZ + cellSize ) : 0.0f );
    return sqrtf( dx * dx + dz * dz );
}

/*-------------------------------------------------------------------------*/

void
CGrassField::SelectCells( Float32 cameraX, Float32 cameraZ, Float32 range, Float32 cellSize, Float32 extentX, Float32 extentZ,
                          GUCEF::vector< Int32 >& cellsX, GUCEF::vector< Int32 >& cellsZ )
{GUCEF_TRACE;

    cellsX.clear();
    cellsZ.clear();
    if ( !( range >= 0.0f ) || !( cellSize > 0.0f ) || !( extentX > 0.0f ) || !( extentZ > 0.0f ) )
        return;
    Int32 minX = (Int32) floorf( ( cameraX - range ) / cellSize );
    Int32 maxX = (Int32) floorf( ( cameraX + range ) / cellSize );
    Int32 minZ = (Int32) floorf( ( cameraZ - range ) / cellSize );
    Int32 maxZ = (Int32) floorf( ( cameraZ + range ) / cellSize );
    const Int32 lastX = (Int32) ceilf( extentX / cellSize ) - 1;
    const Int32 lastZ = (Int32) ceilf( extentZ / cellSize ) - 1;
    if ( minX < 0 ) minX = 0;
    if ( minZ < 0 ) minZ = 0;
    if ( maxX > lastX ) maxX = lastX;
    if ( maxZ > lastZ ) maxZ = lastZ;

    struct SEntry { Float32 distance; Int32 x; Int32 z; };
    GUCEF::vector< SEntry > found;
    for ( Int32 z=minZ; z<=maxZ; ++z )
    {
        for ( Int32 x=minX; x<=maxX; ++x )
        {
            const Float32 distance = GetCellDistance( cameraX, cameraZ, x, z, cellSize );
            if ( distance <= range )
            {
                SEntry entry = { distance, x, z };
                found.push_back( entry );
            }
        }
    }
    struct SLess
    {
        bool operator()( const SEntry& a, const SEntry& b ) const
        {
            if ( a.distance != b.distance ) return a.distance < b.distance;
            if ( a.z != b.z ) return a.z < b.z;
            return a.x < b.x;
        }
    };
    std::sort( found.begin(), found.end(), SLess() );
    for ( size_t i=0; i<found.size(); ++i )
    {
        cellsX.push_back( found[ i ].x );
        cellsZ.push_back( found[ i ].z );
    }
}

/*-------------------------------------------------------------------------*/

bool
CGrassField::Attach( Ogre::SceneManager& scene, Ogre::SceneNode& terrainNode, const CTerrainDefinition& definition,
                     const GUCEF::vector< UInt16 >& samples, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    if ( IsAttached() )
    {
        problem = "the grass field is attached to a terrain already";
        return false;
    }
    if ( !definition.Validate( problem ) )
        return false;
    const size_t needed = (size_t) ( definition.pagesX * definition.pageQuads + 1 ) * ( definition.pagesZ * definition.pageQuads + 1 );
    if ( samples.size() < (size_t) definition.columns * definition.rows || (size_t) definition.columns * definition.rows < needed )
    {
        problem = "the heights of the terrain " + definition.name + " do not cover its pages";
        return false;
    }

    m_scene = &scene;
    m_node = &terrainNode;
    m_resourceGroup = resourceGroup;
    m_definition = definition;
    m_samples = samples;
    m_refusals.clear();
    m_lastProblem.Clear();
    m_updateCounter = 0;
    m_generated = m_released = m_failed = m_synchronousJobs = 0;
    m_cellsBuilt = m_instancesBuilt = 0;

    m_pageOfGrid.assign( (size_t) definition.pagesX * definition.pagesZ, -1 );
    for ( size_t k=0; k<definition.pages.size(); ++k )
    {
        const CTerrainDefinition::CPage& page = definition.pages[ k ];
        if ( page.GetX() < definition.pagesX && page.GetZ() < definition.pagesZ )
            m_pageOfGrid[ (size_t) page.GetZ() * definition.pagesX + page.GetX() ] = (Int32) k;
    }

    SFieldLookup lookup;
    lookup.names = &m_foliageNames;
    lookup.definitions = &m_foliage;
    lookup.next = m_settings.foliageLookup;
    lookup.nextUser = m_settings.foliageLookupUser;
    BuildSources( definition, &LookupInField, &lookup, m_sources, m_refusals );
    for ( size_t s=0; s<m_sources.size(); ++s )
    {
        for ( size_t v=0; v<m_sources[ s ].varieties.size(); ++v )
        {
            if ( m_sources[ s ].varieties[ v ].mesh.IsNULLOrEmpty() )
                Refuse( "the variety " + m_sources[ s ].varieties[ v ].name + " of the grass type " + m_sources[ s ].grassType + " has no mesh: it is not drawn" );
        }
    }
    for ( size_t r=0; r<m_refusals.size(); ++r )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CGrassField: " << m_refusals[ r ] );

    m_builder.SetLodDitherBand( m_settings.lodDitherBand );
    m_threadPool.Unlink();
    if ( m_settings.useTaskSystem )
        m_threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( m_settings.threadPoolName );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrassField::IsAttached( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_scene;
}

/*-------------------------------------------------------------------------*/

void
CGrassField::WaitForJobs( void )
{GUCEF_TRACE;

    for ( TCellMap::iterator i = m_cells.begin(); i != m_cells.end(); ++i )
    {
        SCell& cell = *i->second;
        if ( CELLSTATE_GENERATING != cell.state )
            continue;
        while ( GUCEF_NULL != cell.future && !cell.future->IsReady() )
            MT::PrecisionDelay( 1 );
        EndJob( cell );
        cell.state = CELLSTATE_READY;
    }
}

/*-------------------------------------------------------------------------*/

void
CGrassField::Detach( void )
{GUCEF_TRACE;

    if ( !IsAttached() )
        return;
    WaitForJobs();
    m_builder.Clear();
    for ( TCellMap::iterator i = m_cells.begin(); i != m_cells.end(); ++i )
        GUCEF_DELETE i->second;
    m_cells.clear();
    for ( size_t p=0; p<m_pool.size(); ++p )
        GUCEF_DELETE m_pool[ p ];
    m_pool.clear();
    m_allocatedCells = 0;
    for ( TPageMap::iterator i = m_pages.begin(); i != m_pages.end(); ++i )
        GUCEF_DELETE i->second;
    m_pages.clear();
    for ( THoleMap::iterator i = m_holes.begin(); i != m_holes.end(); ++i )
        GUCEF_DELETE i->second;
    m_holes.clear();
    m_threadPool.Unlink();
    m_sources.clear();
    m_samples.clear();
    m_pageOfGrid.clear();
    m_scene = GUCEF_NULL;
    m_node = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Float32
CGrassField::GetRange( const SSource& source, const SFX::CFoliageDefinition::SType& variety ) const
{GUCEF_TRACE;

    const Float32 range = variety.visibleTo > 0.0f ? variety.visibleTo * m_settings.viewDistanceScale : m_settings.defaultViewDistance;
    if ( source.detail >= 0 && source.detailVisibleTo > 0.0f )
    {
        // the cull distance of a detail layer limits its varieties
        const Float32 limit = source.detailVisibleTo * m_settings.viewDistanceScale;
        return variety.visibleTo > 0.0f && range < limit ? range : limit;
    }
    return range;
}

/*-------------------------------------------------------------------------*/

bool
CGrassField::IsWanted( const SCellKey& key, Float32 cameraX, Float32 cameraZ, Float32 margin ) const
{GUCEF_TRACE;

    if ( key.source >= m_sources.size() || key.variety >= m_sources[ key.source ].varieties.size() )
        return false;
    const Float32 range = GetRange( m_sources[ key.source ], m_sources[ key.source ].varieties[ key.variety ] );
    return GetCellDistance( cameraX, cameraZ, key.x, key.z, m_settings.cellSize ) <= range + margin;
}

/*-------------------------------------------------------------------------*/

bool
CGrassField::HasWeightOn( const SSource& source, Int32 cellX, Int32 cellZ ) const
{GUCEF_TRACE;

    if ( source.detail >= 0 )
        return (Float32) cellX * m_settings.cellSize < source.detailExtent[ 0 ] && (Float32) cellZ * m_settings.cellSize < source.detailExtent[ 1 ] &&
               ( (Float32) ( cellX + 1 ) * m_settings.cellSize > 0.0f ) && ( (Float32) ( cellZ + 1 ) * m_settings.cellSize > 0.0f );

    const Float32 pageLength = (Float32) m_definition.pageQuads * m_definition.spacing;
    const Float32 minX = (Float32) cellX * m_settings.cellSize;
    const Float32 minZ = (Float32) cellZ * m_settings.cellSize;
    Int32 px0 = (Int32) floorf( minX / pageLength );
    Int32 pz0 = (Int32) floorf( minZ / pageLength );
    Int32 px1 = (Int32) floorf( ( minX + m_settings.cellSize ) / pageLength );
    Int32 pz1 = (Int32) floorf( ( minZ + m_settings.cellSize ) / pageLength );
    if ( px0 < 0 ) px0 = 0;
    if ( pz0 < 0 ) pz0 = 0;
    if ( px1 >= (Int32) m_definition.pagesX ) px1 = (Int32) m_definition.pagesX - 1;
    if ( pz1 >= (Int32) m_definition.pagesZ ) pz1 = (Int32) m_definition.pagesZ - 1;
    for ( Int32 pz=pz0; pz<=pz1; ++pz )
        for ( Int32 px=px0; px<=px1; ++px )
        {
            const size_t slot = (size_t) pz * m_definition.pagesX + (size_t) px;
            if ( slot < source.pageWeights.size() && !source.pageWeights[ slot ].IsNULLOrEmpty() )
                return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGrassField::Refuse( const CORE::CString& text )
{GUCEF_TRACE;

    if ( std::find( m_refusals.begin(), m_refusals.end(), text ) == m_refusals.end() )
    {
        m_refusals.push_back( text );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CGrassField: " << text );
    }
}

/*-------------------------------------------------------------------------*/

bool
CGrassField::ReadPicture( const CORE::CString& name, GUCEF::vector< UInt8 >& bytes, UInt32& size, UInt32 expectedSize, CORE::CString& problem ) const
{GUCEF_TRACE;

    bool ok = false;
    if ( GUCEF_NULL != m_settings.imageReader )
        ok = m_settings.imageReader( m_settings.imageReaderUser, name, m_resourceGroup, bytes, size, problem );
    else
        ok = ReadOgreImage( GUCEF_NULL, name, m_resourceGroup, bytes, size, problem );
    if ( !ok )
        return false;
    if ( 0 == size || bytes.size() < (size_t) size * size )
    {
        problem = "the picture " + name + " has no pixels";
        return false;
    }
    if ( size != expectedSize && expectedSize > 0 )
    {
        GUCEF::vector< Float32 > values;
        CTerrainBuilder::ResampleBlend( bytes, size, expectedSize, values );
        bytes.resize( values.size() );
        for ( size_t i=0; i<values.size(); ++i )
            bytes[ i ] = (UInt8) ( values[ i ] <= 0.0f ? 0 : ( values[ i ] >= 1.0f ? 255 : (int) ( values[ i ] * 255.0f + 0.5f ) ) );
        size = expectedSize;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGrassField::LoadLayerWeights( UInt32 gridIndex, UInt32 layer, GUCEF::vector< UInt8 >& weights )
{GUCEF_TRACE;

    if ( gridIndex >= m_pageOfGrid.size() || m_pageOfGrid[ gridIndex ] < 0 )
        return false;
    const CTerrainDefinition::CPage& page = m_definition.pages[ (size_t) m_pageOfGrid[ gridIndex ] ];
    size_t position = page.GetLayers().size();
    for ( size_t k=0; k<page.GetLayers().size(); ++k )
    {
        if ( page.GetLayers()[ k ] == layer )
            position = k;
    }
    if ( position >= page.GetLayers().size() )
        return false;
    const UInt32 side = m_definition.pageQuads + 1;
    CORE::CString problem;
    UInt32 size = 0;
    if ( position > 0 )
    {
        if ( position - 1 >= page.GetBlend().size() )
            return false;
        if ( !ReadPicture( page.GetBlend()[ position - 1 ], weights, size, side, problem ) )
        {
            Refuse( "the blend picture of the layer " + m_definition.layers[ layer ].GetName() + " cannot be read: " + problem );
            return false;
        }
        return true;
    }

    // the base layer has what the others leave, which holds when all layers of the page blend by weight
    for ( size_t k=0; k<page.GetLayers().size(); ++k )
    {
        if ( !IsWeightBlend( m_definition.layers[ page.GetLayers()[ k ] ].GetBlend() ) )
        {
            Refuse( "the weight of the base layer of a page whose layer " + m_definition.layers[ page.GetLayers()[ k ] ].GetName() + " blends by " + m_definition.layers[ page.GetLayers()[ k ] ].GetBlend() +
                    " needs the heights of the layer textures, which are not on the CPU: no grass on that page" );
            return false;
        }
    }
    GUCEF::vector< UInt32 > sum( (size_t) side * side, 0 );
    for ( size_t b=0; b<page.GetBlend().size(); ++b )
    {
        GUCEF::vector< UInt8 > bytes;
        if ( !ReadPicture( page.GetBlend()[ b ], bytes, size, side, problem ) )
        {
            Refuse( "the blend picture " + page.GetBlend()[ b ] + " cannot be read: " + problem );
            return false;
        }
        for ( size_t i=0; i<sum.size(); ++i )
            sum[ i ] += bytes[ i ];
    }
    weights.resize( sum.size() );
    for ( size_t i=0; i<sum.size(); ++i )
        weights[ i ] = (UInt8) ( sum[ i ] >= 255 ? 0 : 255 - sum[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

CGrassField::SPageData*
CGrassField::GetPage( UInt32 source, UInt32 pageX, UInt32 pageZ )
{GUCEF_TRACE;

    const UInt32 slot = pageZ * m_definition.pagesX + pageX;
    const UInt64 key = ( (UInt64) source << 32 ) | slot;
    TPageMap::iterator found = m_pages.find( key );
    if ( found != m_pages.end() )
    {
        found->second->lastUsed = m_updateCounter;
        return found->second;
    }
    SPageData* data = GUCEF_NEW SPageData();
    data->lastUsed = m_updateCounter;
    const CORE::CString& spec = m_sources[ source ].pageWeights[ slot ];
    UInt32 layer = 0;
    if ( spec.IsNULLOrEmpty() )
        data->hasWeight = false;
    else if ( ParseLayerSpec( spec, layer ) )
        data->hasWeight = LoadLayerWeights( slot, layer, data->weights );
    else
    {
        CORE::CString problem;
        UInt32 size = 0;
        data->hasWeight = ReadPicture( spec, data->weights, size, m_definition.pageQuads + 1, problem );
        if ( !data->hasWeight )
            Refuse( "the grass weight picture " + spec + " cannot be read: " + problem + ": no grass on that page" );
    }
    m_pages[ key ] = data;
    return data;
}

/*-------------------------------------------------------------------------*/

CGrassField::SPageData*
CGrassField::GetDetailPicture( UInt32 source )
{GUCEF_TRACE;

    const UInt64 key = ( (UInt64) source << 32 ) | 0xFFFFFFFFU;
    TPageMap::iterator found = m_pages.find( key );
    if ( found != m_pages.end() )
    {
        found->second->lastUsed = m_updateCounter;
        return found->second;
    }
    SPageData* data = GUCEF_NEW SPageData();
    data->lastUsed = m_updateCounter;
    CORE::CString problem;
    UInt32 size = 0;
    data->hasWeight = ReadPicture( m_sources[ source ].detailDensity, data->weights, size, m_sources[ source ].detailResolution, problem );
    if ( !data->hasWeight )
        Refuse( "the detail density picture " + m_sources[ source ].detailDensity + " cannot be read: " + problem + ": no grass from that detail layer" );
    m_pages[ key ] = data;
    return data;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< UInt8 >*
CGrassField::GetHoles( UInt32 pageX, UInt32 pageZ )
{GUCEF_TRACE;

    const UInt32 slot = pageZ * m_definition.pagesX + pageX;
    if ( slot >= m_pageOfGrid.size() || m_pageOfGrid[ slot ] < 0 )
        return GUCEF_NULL;
    const CTerrainDefinition::CPage& page = m_definition.pages[ (size_t) m_pageOfGrid[ slot ] ];
    if ( page.GetHoles().IsNULLOrEmpty() )
        return GUCEF_NULL;
    THoleMap::iterator found = m_holes.find( slot );
    if ( found != m_holes.end() )
        return found->second;
    GUCEF::vector< UInt8 >* holes = GUCEF_NEW GUCEF::vector< UInt8 >();
    CORE::CString problem;
    UInt32 size = 0;
    const UInt32 expected = m_definition.holesPerQuad ? m_definition.pageQuads : m_definition.pageQuads + 1;
    if ( !ReadPicture( page.GetHoles(), *holes, size, expected, problem ) )
    {
        Refuse( "the hole picture " + page.GetHoles() + " cannot be read: " + problem + ": the grass ignores the holes of that page" );
        holes->clear();
    }
    m_holes[ slot ] = holes;
    return holes->empty() ? GUCEF_NULL : holes;
}

/*-------------------------------------------------------------------------*/

CGrassField::SCell*
CGrassField::AcquireCell( void )
{GUCEF_TRACE;

    if ( !m_pool.empty() )
    {
        SCell* cell = m_pool.back();
        m_pool.pop_back();
        return cell;
    }
    ++m_allocatedCells;
    return GUCEF_NEW SCell();
}

/*-------------------------------------------------------------------------*/

void
CGrassField::ReleaseCell( SCell* cell )
{GUCEF_TRACE;

    cell->state = CELLSTATE_FREE;
    cell->batchIndex = -1;
    cell->job.Reset();
    cell->usedPages.clear();
    if ( m_pool.size() < MaxPooledCells )
        m_pool.push_back( cell );
    else
    {
        GUCEF_DELETE cell;
        --m_allocatedCells;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGrassField::GetCellName( const SCellKey& key ) const
{GUCEF_TRACE;

    const CORE::CString seed = key.source < m_sources.size() ? m_sources[ key.source ].seedName : CORE::CString( "?" );
    return "grass/" + m_definition.name + "/" + seed + "/" + CORE::UInt32ToString( key.variety ) + "/" + CORE::Int32ToString( key.x ) + "_" + CORE::Int32ToString( key.z );
}

/*-------------------------------------------------------------------------*/

bool
CGrassField::StartJob( SCell& cell, const SCellKey& key )
{GUCEF_TRACE;

    const SSource& source = m_sources[ key.source ];
    const SFX::CFoliageDefinition::SType& variety = source.varieties[ key.variety ];
    CGrassCellJob& job = cell.job;
    job.Reset();
    job.seedTerrain = m_definition.name;
    job.seedGrassType = source.seedName;
    job.varietyIndex = key.variety;
    job.variety = variety;
    job.cellX = key.x;
    job.cellZ = key.z;
    job.cellSize = m_settings.cellSize;
    job.sampler = CTerrainHeightSampler( m_definition, m_samples );
    job.spacing = m_definition.spacing;
    job.pageQuads = m_definition.pageQuads;
    job.pagesX = m_definition.pagesX;
    job.pagesZ = m_definition.pagesZ;
    job.holesPerQuad = m_definition.holesPerQuad;
    job.holeMinimum = m_definition.GetHoleMinimum();
    job.maxInstances = m_settings.maxInstancesPerCell;
    job.batch.name = GetCellName( key );
    job.batch.mesh = variety.mesh;
    job.batch.source = variety.source;
    job.batch.materials.clear();
    job.batch.visibleFrom = variety.visibleFrom * m_settings.viewDistanceScale;
    job.batch.visibleTo = variety.visibleTo * m_settings.viewDistanceScale;
    job.batch.windDisableDistance = variety.windDisableDistance;
    job.batch.castShadows = variety.castShadows;
    job.batch.foliageType = -1;

    // the pages that the cell reaches
    const Float32 pageLength = (Float32) m_definition.pageQuads * m_definition.spacing;
    const Float32 minX = (Float32) key.x * m_settings.cellSize;
    const Float32 minZ = (Float32) key.z * m_settings.cellSize;
    Int32 px0 = (Int32) floorf( minX / pageLength );
    Int32 pz0 = (Int32) floorf( minZ / pageLength );
    Int32 px1 = (Int32) floorf( ( minX + m_settings.cellSize ) / pageLength );
    Int32 pz1 = (Int32) floorf( ( minZ + m_settings.cellSize ) / pageLength );
    if ( px0 < 0 ) px0 = 0;
    if ( pz0 < 0 ) pz0 = 0;
    if ( px1 >= (Int32) m_definition.pagesX ) px1 = (Int32) m_definition.pagesX - 1;
    if ( pz1 >= (Int32) m_definition.pagesZ ) pz1 = (Int32) m_definition.pagesZ - 1;
    for ( Int32 pz=pz0; pz<=pz1; ++pz )
        for ( Int32 px=px0; px<=px1; ++px )
        {
            const UInt32 slot = (UInt32) pz * m_definition.pagesX + (UInt32) px;
            if ( source.detail >= 0 )
            {
                // a detail layer reads the holes of the pages only
                CGrassCellJob::SPage page;
                page.x = (UInt32) px;
                page.z = (UInt32) pz;
                page.holes = GetHoles( (UInt32) px, (UInt32) pz );
                job.pages.push_back( page );
                continue;
            }
            if ( source.pageWeights[ slot ].IsNULLOrEmpty() )
                continue;
            SPageData* data = GetPage( key.source, (UInt32) px, (UInt32) pz );
            ++data->users;
            cell.usedPages.push_back( ( (UInt64) key.source << 32 ) | slot );
            CGrassCellJob::SPage page;
            page.x = (UInt32) px;
            page.z = (UInt32) pz;
            page.weights = data->hasWeight ? &data->weights : GUCEF_NULL;
            page.holes = GetHoles( (UInt32) px, (UInt32) pz );
            job.pages.push_back( page );
        }
    if ( source.detail >= 0 )
    {
        SPageData* picture = GetDetailPicture( key.source );
        ++picture->users;
        cell.usedPages.push_back( ( (UInt64) key.source << 32 ) | 0xFFFFFFFFU );
        job.detail = picture->hasWeight ? &picture->weights : GUCEF_NULL;
        job.detailResolution = source.detailResolution;
        job.detailExtent[ 0 ] = source.detailExtent[ 0 ];
        job.detailExtent[ 1 ] = source.detailExtent[ 1 ];
        job.detailAsCount = source.detailAsCount;
        job.detailScale = source.detailScale;
    }

    cell.key = key;
    cell.state = CELLSTATE_GENERATING;
    ++m_generated;

    if ( !m_threadPool.IsNULL() )
    {
        CGrassCellTaskData taskData( &job );
        CORE::CFutureResult future = m_threadPool->StartTask( CGrassCellTaskConsumer::TaskType, &taskData, false );
        if ( future.HasAFuture() )
        {
            cell.future = GUCEF_NEW CORE::CFutureResult( future );
            return true;
        }
    }
    ++m_synchronousJobs;
    job.Run();
    EndJob( cell );
    cell.state = CELLSTATE_READY;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGrassField::EndJob( SCell& cell )
{GUCEF_TRACE;

    GUCEF_DELETE cell.future;
    cell.future = GUCEF_NULL;
    for ( size_t u=0; u<cell.usedPages.size(); ++u )
    {
        TPageMap::iterator page = m_pages.find( cell.usedPages[ u ] );
        if ( page != m_pages.end() && page->second->users > 0 )
            --page->second->users;
    }
    cell.usedPages.clear();
    cell.job.pages.clear();
}

/*-------------------------------------------------------------------------*/

bool
CGrassField::BuildCell( SCell& cell )
{GUCEF_TRACE;

    CGrassCellJob& job = cell.job;
    if ( 0 == job.instanceCount )
    {
        cell.batchIndex = -1;
        cell.state = CELLSTATE_LIVE;
        return true;
    }
    // the instances lie in [ 1, cellSize + 1 ) of the origin of the batch along x and z: one builder cell holds them all
    Float32 extent = job.batch.boundsMax[ 0 ];
    if ( job.batch.boundsMax[ 1 ] > extent ) extent = job.batch.boundsMax[ 1 ];
    if ( job.batch.boundsMax[ 2 ] > extent ) extent = job.batch.boundsMax[ 2 ];
    m_builder.SetCellSize( extent + 4.0f );
    CORE::CString problem;
    if ( !m_builder.Build( *m_scene, *m_node, job.batch, m_resourceGroup, problem ) )
    {
        ++m_failed;
        cell.state = CELLSTATE_FAILED;
        if ( m_lastProblem.IsNULLOrEmpty() )
            m_lastProblem = problem;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGrassField: " << problem );
        return false;
    }
    cell.batchIndex = m_builder.FindBuiltBatch( job.batch.name );
    cell.state = CELLSTATE_LIVE;
    job.batch.transforms.clear();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGrassField::DropCell( TCellMap::iterator& cell )
{GUCEF_TRACE;

    SCell* dropped = cell->second;
    if ( dropped->batchIndex >= 0 )
        m_builder.ReleaseBatch( (UInt32) dropped->batchIndex );
    if ( CELLSTATE_FAILED == dropped->state && m_failed > 0 )
        --m_failed;
    m_cells.erase( cell++ );
    ReleaseCell( dropped );
    ++m_released;
}

/*-------------------------------------------------------------------------*/

void
CGrassField::TrimPages( void )
{GUCEF_TRACE;

    while ( m_pages.size() > m_settings.maxCachedPages )
    {
        TPageMap::iterator oldest = m_pages.end();
        for ( TPageMap::iterator i = m_pages.begin(); i != m_pages.end(); ++i )
        {
            if ( 0 == i->second->users && ( oldest == m_pages.end() || i->second->lastUsed < oldest->second->lastUsed ) )
                oldest = i;
        }
        if ( oldest == m_pages.end() )
            return;
        GUCEF_DELETE oldest->second;
        m_pages.erase( oldest );
    }
}

/*-------------------------------------------------------------------------*/

void
CGrassField::Update( const Ogre::Vector3& cameraInWorld )
{GUCEF_TRACE;

    if ( !IsAttached() )
        return;
    const Ogre::Vector3 local = m_node->convertWorldToLocalPosition( cameraInWorld );
    Update( (Float32) local.x, (Float32) local.z );
}

/*-------------------------------------------------------------------------*/

void
CGrassField::Update( Float32 cameraX, Float32 cameraZ )
{GUCEF_TRACE;

    if ( !IsAttached() )
        return;
    ++m_updateCounter;
    m_cellsBuilt = 0;
    m_instancesBuilt = 0;

    // the jobs that are done
    for ( TCellMap::iterator i = m_cells.begin(); i != m_cells.end(); ++i )
    {
        SCell& cell = *i->second;
        if ( CELLSTATE_GENERATING == cell.state && ( GUCEF_NULL == cell.future || cell.future->IsReady() ) )
        {
            EndJob( cell );
            cell.state = CELLSTATE_READY;
        }
    }

    // the cells that are out of range go: those that are being generated when their job is done
    const Float32 extentX = (Float32) m_definition.pagesX * (Float32) m_definition.pageQuads * m_definition.spacing;
    const Float32 extentZ = (Float32) m_definition.pagesZ * (Float32) m_definition.pageQuads * m_definition.spacing;
    for ( TCellMap::iterator i = m_cells.begin(); i != m_cells.end(); )
    {
        const SCell& cell = *i->second;
        if ( CELLSTATE_GENERATING != cell.state && !IsWanted( cell.key, cameraX, cameraZ, m_settings.releaseMargin ) )
            DropCell( i );
        else
            ++i;
    }

    // the cells that are missing, nearest first
    struct SMissing
    {
        Float32 distance;
        SCellKey key;
        bool operator<( const SMissing& other ) const
        {
            if ( distance != other.distance ) return distance < other.distance;
            return key < other.key;
        }
    };
    GUCEF::vector< SMissing > missing;
    UInt32 generating = 0;
    for ( TCellMap::const_iterator i = m_cells.begin(); i != m_cells.end(); ++i )
    {
        if ( CELLSTATE_GENERATING == i->second->state )
            ++generating;
    }
    GUCEF::vector< Int32 > cellsX, cellsZ;
    for ( size_t s=0; s<m_sources.size(); ++s )
    {
        for ( size_t v=0; v<m_sources[ s ].varieties.size(); ++v )
        {
            if ( m_sources[ s ].varieties[ v ].mesh.IsNULLOrEmpty() || !( m_sources[ s ].varieties[ v ].densityPerSquareMetre > 0.0f ) )
                continue;
            SelectCells( cameraX, cameraZ, GetRange( m_sources[ s ], m_sources[ s ].varieties[ v ] ), m_settings.cellSize, extentX, extentZ, cellsX, cellsZ );
            for ( size_t c=0; c<cellsX.size(); ++c )
            {
                const SCellKey key( (UInt32) s, (UInt32) v, cellsX[ c ], cellsZ[ c ] );
                if ( m_cells.find( key ) != m_cells.end() || !HasWeightOn( m_sources[ s ], cellsX[ c ], cellsZ[ c ] ) )
                    continue;
                SMissing entry;
                entry.distance = GetCellDistance( cameraX, cameraZ, cellsX[ c ], cellsZ[ c ], m_settings.cellSize );
                entry.key = key;
                missing.push_back( entry );
            }
        }
    }
    std::sort( missing.begin(), missing.end() );
    for ( size_t m=0; m<missing.size() && generating < m_settings.maxJobsInFlight; ++m )
    {
        SCell* cell = AcquireCell();
        StartJob( *cell, missing[ m ].key );
        m_cells[ missing[ m ].key ] = cell;
        if ( CELLSTATE_GENERATING == cell->state )
            ++generating;
    }

    // the cells that are generated are built, nearest first, within the budget
    GUCEF::vector< SMissing > ready;
    for ( TCellMap::const_iterator i = m_cells.begin(); i != m_cells.end(); ++i )
    {
        if ( CELLSTATE_READY == i->second->state )
        {
            SMissing entry;
            entry.distance = GetCellDistance( cameraX, cameraZ, i->first.x, i->first.z, m_settings.cellSize );
            entry.key = i->first;
            ready.push_back( entry );
        }
    }
    std::sort( ready.begin(), ready.end() );
    for ( size_t r=0; r<ready.size(); ++r )
    {
        if ( m_cellsBuilt >= m_settings.maxCellsPerUpdate || ( m_settings.maxInstancesPerUpdate > 0 && m_instancesBuilt >= m_settings.maxInstancesPerUpdate ) )
            break;
        SCell& cell = *m_cells[ ready[ r ].key ];
        const UInt32 instances = cell.job.instanceCount;
        if ( BuildCell( cell ) )
        {
            ++m_cellsBuilt;
            m_instancesBuilt += instances;
        }
    }
    TrimPages();
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetLiveCellCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( TCellMap::const_iterator i = m_cells.begin(); i != m_cells.end(); ++i )
    {
        if ( CELLSTATE_LIVE == i->second->state )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetLiveCellCount( UInt32 source, UInt32 variety ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( TCellMap::const_iterator i = m_cells.begin(); i != m_cells.end(); ++i )
    {
        if ( CELLSTATE_LIVE == i->second->state && i->first.source == source && i->first.variety == variety )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetPendingCellCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( TCellMap::const_iterator i = m_cells.begin(); i != m_cells.end(); ++i )
    {
        if ( CELLSTATE_GENERATING == i->second->state || CELLSTATE_READY == i->second->state )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetFailedCellCount( void ) const
{GUCEF_TRACE;

    return m_failed;
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetInstanceCount( void ) const
{GUCEF_TRACE;

    return m_builder.GetInstanceCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetCellsBuiltByLastUpdate( void ) const
{GUCEF_TRACE;

    return m_cellsBuilt;
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetInstancesBuiltByLastUpdate( void ) const
{GUCEF_TRACE;

    return m_instancesBuilt;
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetGeneratedCellCount( void ) const
{GUCEF_TRACE;

    return m_generated;
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetReleasedCellCount( void ) const
{GUCEF_TRACE;

    return m_released;
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetPooledCellCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_pool.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetAllocatedCellCount( void ) const
{GUCEF_TRACE;

    return m_allocatedCells;
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetCachedPageCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_pages.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetSynchronousJobCount( void ) const
{GUCEF_TRACE;

    return m_synchronousJobs;
}

/*-------------------------------------------------------------------------*/

bool
CGrassField::IsIdle( void ) const
{GUCEF_TRACE;

    return 0 == GetPendingCellCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CGrassField::GetSourceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sources.size();
}

/*-------------------------------------------------------------------------*/

const CGrassField::SSource*
CGrassField::GetSource( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_sources.size() ? &m_sources[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CGrassField::GetRefusals( void ) const
{GUCEF_TRACE;

    return m_refusals;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGrassField::GetLastProblem( void ) const
{GUCEF_TRACE;

    return m_lastProblem;
}

/*-------------------------------------------------------------------------*/

const CInstanceBatchBuilder&
CGrassField::GetBuilder( void ) const
{GUCEF_TRACE;

    return m_builder;
}

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */
