/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreCamera.h"
#include "OgreHlmsManager.h"
#include "OgreItem.h"
#include "OgreLodStrategyManager.h"
#include "OgreMesh2.h"
#include "OgreMeshManager2.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELFADE_H
#include "pluginglueOGRENEXT_COgreNextLevelFade.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELFADE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLEVELFADE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#include "pluginglueOGRENEXT_COgreNextObjectData.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATA_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#include "pluginglueOGRENEXT_COgreNextObjectDataBuffer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTOBJECTDATABUFFER_H ? */

#include "pluginglueOGRENEXT_COgreNextLevelMeshes.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A size on the screen that changes by more than this factor from one frame to the next is another view */
static const Float32 OtherView = 2.0f;

/** The steps of a fade: smaller changes are not written */
static const Float32 LeastStep = 1.0f / 256.0f;

namespace {

/** Gives the sub items of a level the datablock that the first level has in place of that of its mesh */
void
CopyDatablocks( const Ogre::Item& from, Ogre::Item& to )
{GUCEF_TRACE;

    for ( size_t s=0; s<from.getNumSubItems(); ++s )
    {
        const Ogre::String& meshMaterial = from.getSubItem( s )->getSubMesh()->getMaterialName();
        Ogre::HlmsDatablock* datablock = from.getSubItem( s )->getDatablock();
        if ( GUCEF_NULL == datablock || datablock->getName() == Ogre::IdString( meshMaterial ) )
            continue;
        for ( size_t t=0; t<to.getNumSubItems(); ++t )
            if ( to.getSubItem( t )->getSubMesh()->getMaterialName() == meshMaterial )
                to.getSubItem( t )->setDatablock( datablock );
    }
}

/*-------------------------------------------------------------------------*/

/** Whether all sub items have materials of the HLMS that fades */
bool
CanFade( const Ogre::Item& item, const COgreNextHlmsPbs* hlms )
{GUCEF_TRACE;

    for ( size_t s=0; s<item.getNumSubItems(); ++s )
    {
        const Ogre::HlmsDatablock* const datablock = item.getSubItem( s )->getDatablock();
        if ( GUCEF_NULL == hlms || GUCEF_NULL == datablock || datablock->getCreator() != hlms )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The name of the mesh of a level that SplitMesh() makes */
Ogre::String
GetSplitName( const Ogre::MeshPtr& mesh, UInt32 level )
{GUCEF_TRACE;

    return mesh->getName() + "#level" + CORE::UInt32ToString( level ).STL_String();
}

}

/*-------------------------------------------------------------------------*/

/** The items of the levels of one object */
class COgreNextLevelMeshes::CLevelSet
{
    public:

    CLevelSet( Ogre::Item& item, UInt32 shadowLevel );

    void AddLevel( Ogre::Item& item, Float32 value );
    size_t GetLevelCount( void ) const { return m_items.size(); }
    Ogre::Item* GetItem( size_t level ) const { return m_items[ level ]; }
    Float32 GetPosition( void ) const { return m_position; }
    void SetSway( Float32 way ) { m_sway = way; }

    /** Finds out whether the levels fade, and makes their records */
    void Start( COgreNextHlmsPbs* hlms );

    /** Shows the first level alone and gives the records back */
    void Stop( COgreNextHlmsPbs* hlms );

    void Update( const Ogre::Camera& camera, Float32 band, Float32 step, COgreNextHlmsPbs* hlms );

    private:

    /** Which level the share of the screen asks for, with the part of the fade to the next one */
    Float32 FindPosition( Float32 share, Float32 band ) const;

    void Show( Float32 foot, Float32 height, COgreNextHlmsPbs* hlms );

    private:

    TItemVector m_items;                    /**< the first is the item of the first level */
    TFloatVector m_values;                  /**< the first is not used */
    GUCEF::vector< UInt32 > m_records;      /**< per level; empty when the levels do not fade */
    Ogre::uint32 m_visibilityFlags;
    UInt32 m_shadowLevel;
    Float32 m_position;                     /**< below 0 before the first update */
    Float32 m_shownPosition;                /**< what the items show */
    Float32 m_share;
    Float32 m_sway;
    Float32 m_foot;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 COgreNextLevelMeshes::DefaultBand = 0.3f;
const Float32 COgreNextLevelMeshes::DefaultShortestSeconds = 0.3f;

/*-------------------------------------------------------------------------*/

COgreNextLevelMeshes::CLevelSet::CLevelSet( Ogre::Item& item, UInt32 shadowLevel )
    : m_items( 1, &item )
    , m_values( 1, 0.0f )
    , m_records()
    , m_visibilityFlags( item.getVisibilityFlags() )
    , m_shadowLevel( shadowLevel )
    , m_position( -1.0f )
    , m_shownPosition( 0.0f )
    , m_share( 0.0f )
    , m_sway( 0.0f )
    , m_foot( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::CLevelSet::AddLevel( Ogre::Item& item, Float32 value )
{GUCEF_TRACE;

    // from the finest to the coarsest
    size_t place = 1;
    while ( place < m_items.size() && m_values[ place ] >= value )
        ++place;
    m_items.insert( m_items.begin() + place, &item );
    m_values.insert( m_values.begin() + place, value );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::CLevelSet::Start( COgreNextHlmsPbs* hlms )
{GUCEF_TRACE;

    if ( m_shadowLevel >= m_items.size() )
        m_shadowLevel = (UInt32) m_items.size() - 1;
    for ( size_t l=0; l<m_items.size(); ++l )
        if ( !CanFade( *m_items[ l ], hlms ) )
            return;
    for ( size_t l=0; l<m_items.size(); ++l )
    {
        const UInt32 record = hlms->GetObjectData().Create( COgreNextObjectData() );
        if ( 0 == record )
        {
            for ( size_t r=0; r<m_records.size(); ++r )
                hlms->GetObjectData().Release( m_records[ r ] );
            m_records.clear();
            return;
        }
        m_records.push_back( record );
    }
    for ( size_t l=0; l<m_items.size(); ++l )
        for ( size_t s=0; s<m_items[ l ]->getNumSubItems(); ++s )
        {
            // an object that has a record, as one with a lightmap does, keeps it
            const UInt32 own = COgreNextObjectDataBuffer::GetIndex( *m_items[ l ]->getSubItem( s ) );
            COgreNextLevelFade::Assign( *m_items[ l ]->getSubItem( s ), 0 != own ? own : m_records[ l ] );
        }
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::CLevelSet::Stop( COgreNextHlmsPbs* hlms )
{GUCEF_TRACE;

    m_items[ 0 ]->setVisibilityFlags( m_visibilityFlags );
    if ( m_records.empty() )
        return;
    for ( size_t s=0; s<m_items[ 0 ]->getNumSubItems(); ++s )
    {
        Ogre::SubItem& subItem = *m_items[ 0 ]->getSubItem( s );
        const UInt32 record = COgreNextObjectDataBuffer::GetIndex( subItem );
        COgreNextLevelFade::Assign( subItem, 0 );
        if ( record != m_records[ 0 ] )
        {
            // the record of another part of the application goes back as it was
            COgreNextObjectDataBuffer::Assign( subItem, record );
            COgreNextObjectData data;
            if ( GUCEF_NULL != hlms && hlms->GetObjectData().Get( record, data ) )
            {
                data.SetLevelWindow( 0.0f, 1.0f, 0.0f, 1.0f );
                data.SetSway( 0.0f, 0.0f, 0.0f, 0.0f );
                hlms->GetObjectData().Update( record, data );
            }
        }
    }
    // the other levels are destroyed: they do not read their records any more
    if ( GUCEF_NULL != hlms )
        for ( size_t r=0; r<m_records.size(); ++r )
            hlms->GetObjectData().Release( m_records[ r ] );
    m_records.clear();
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextLevelMeshes::CLevelSet::FindPosition( Float32 share, Float32 band ) const
{GUCEF_TRACE;

    Float32 position = 0.0f;
    const Float32 width = band > 0.0f && !m_records.empty() ? logf( 1.0f + band ) : 0.0f;
    for ( size_t l=1; l<m_items.size(); ++l )
    {
        // the share goes with the square of the distance
        const Float32 behind = 0.5f * logf( std::max( m_values[ l ], 1.0e-12f ) / std::max( share, 1.0e-12f ) );
        const Float32 part = width > 0.0f ? std::max( 0.0f, std::min( 1.0f, 0.5f + 0.5f * behind / width ) ) : ( behind > 0.0f ? 1.0f : 0.0f );
        // levels whose fades would overlap wait for each other
        position = part > 0.0f ? (Float32) ( l - 1 ) + part : position;
        if ( part < 1.0f )
            break;
    }
    return position;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::CLevelSet::Show( Float32 foot, Float32 height, COgreNextHlmsPbs* hlms )
{GUCEF_TRACE;

    const Float32 positions[ 2 ] = { m_position, m_shadowLevel > 0 ? (Float32) m_shadowLevel : m_position };
    for ( size_t l=0; l<m_items.size(); ++l )
    {
        // the next level has the lower part of the pattern
        Float32 windows[ 4 ];
        for ( UInt32 w=0; w<2; ++w )
        {
            const Float32 above = positions[ w ] - (Float32) l;
            windows[ w*2 ] = above >= 1.0f || above <= -1.0f ? 1.0f : ( above >= 0.0f ? above : 0.0f );
            windows[ w*2+1 ] = above >= 1.0f || above <= -1.0f ? 0.0f : ( above >= 0.0f ? 1.0f : 1.0f + above );
        }
        const bool isDrawn = m_records.empty() ? l == (size_t) ( m_position + 0.5f ) : windows[ 0 ] < windows[ 1 ] || ( windows[ 2 ] < windows[ 3 ] && m_items[ l ]->getCastShadows() );
        const Ogre::uint32 flags = isDrawn ? m_visibilityFlags : 0;
        if ( m_items[ l ]->getVisibilityFlags() != flags )
            m_items[ l ]->setVisibilityFlags( flags );
        if ( m_records.empty() || !isDrawn )
            continue;
        UInt32 last = 0;
        for ( size_t s=0; s<m_items[ l ]->getNumSubItems(); ++s )
        {
            const UInt32 record = COgreNextObjectDataBuffer::GetIndex( *m_items[ l ]->getSubItem( s ) );
            COgreNextObjectData data;
            if ( record == last || !hlms->GetObjectData().Get( record, data ) )
                continue;
            last = record;
            data.SetLevelWindow( windows[ 0 ], windows[ 1 ], windows[ 2 ], windows[ 3 ] );
            // objects beside each other do not swing in step
            const Ogre::Vector3 place = m_items[ 0 ]->getParentNode()->_getDerivedPosition();
            data.SetSway( foot, height, m_sway * height, (Float32) fmod( fabs( place.x * 0.37f + place.z * 0.73f ), 6.2831853f ) );
            hlms->GetObjectData().Update( record, data );
        }
    }
    m_shownPosition = m_position;
    m_foot = foot;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::CLevelSet::Update( const Ogre::Camera& camera, Float32 band, Float32 step, COgreNextHlmsPbs* hlms )
{GUCEF_TRACE;

    // the bounds of the first level decide, so that the change of the bounds with the level does not change the level
    const Float32 share = GetScreenShare( *m_items[ 0 ], camera );
    const Float32 wanted = FindPosition( share, band );
    const bool isFirst = m_position < 0.0f;
    if ( isFirst || m_records.empty() || band <= 0.0f || share > m_share * OtherView * OtherView || share * OtherView * OtherView < m_share )
        m_position = wanted;
    else
        m_position += std::max( -step, std::min( step, wanted - m_position ) );
    m_share = share;

    const Ogre::Aabb bounds = m_items[ 0 ]->getWorldAabbUpdated();
    const Float32 foot = m_sway > 0.0f ? (Float32) ( bounds.mCenter.y - bounds.mHalfSize.y ) : 0.0f;
    const bool isWhole = m_position == floorf( m_position );
    if ( isFirst || fabsf( m_position - m_shownPosition ) >= LeastStep || ( isWhole && m_position != m_shownPosition ) || fabsf( foot - m_foot ) > 0.001f )
        Show( foot, (Float32) ( 2.0f * bounds.mHalfSize.y ), hlms );
}

/*-------------------------------------------------------------------------*/

namespace {

COgreNextHlmsPbs*
GetHlms( void )
{GUCEF_TRACE;

    Ogre::Root* const root = Ogre::Root::getSingletonPtr();
    return GUCEF_NULL != root && GUCEF_NULL != root->getHlmsManager() ? COgreNextHlmsPbs::Get( root->getHlmsManager() ) : GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------*/

COgreNextLevelMeshes::COgreNextLevelMeshes( void )
    : m_sceneManager( GUCEF_NULL )
    , m_band( DefaultBand )
    , m_shortestSeconds( DefaultShortestSeconds )
    , m_sets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextLevelMeshes::~COgreNextLevelMeshes()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::SetFade( Float32 band, Float32 shortestSeconds )
{GUCEF_TRACE;

    m_band = std::max( 0.0f, std::min( 1.0f, band ) );
    m_shortestSeconds = std::max( 0.0f, shortestSeconds );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextLevelMeshes::GetScreenShare( Ogre::MovableObject& object, const Ogre::Camera& camera )
{GUCEF_TRACE;

    const Float32 radius = object.getWorldRadiusUpdated();
    if ( Ogre::PT_PERSPECTIVE == camera.getProjectionType() )
    {
        const Ogre::Matrix4& projection = camera.getProjectionMatrix();
        const Float32 squaredDistance = object.getWorldAabbUpdated().mCenter.squaredDistance( camera.getDerivedPosition() );
        return Ogre::Math::PI * projection[ 1 ][ 1 ] * projection[ 1 ][ 1 ] * camera.getLodBias() * radius * radius / ( 4.0f * ( squaredDistance > 1.0e-6f ? squaredDistance : 1.0e-6f ) );
    }
    const Float32 area = camera.getOrthoWindowHeight() * camera.getOrthoWindowHeight();
    return Ogre::Math::PI * radius * radius * camera.getLodBias() / ( area > 1.0e-6f ? area : 1.0e-6f );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLevelMeshes::AddLevel( CLevelSet& set, Ogre::Item& item, const Ogre::MeshPtr& mesh, Float32 value, TItemVector& levelItems, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::Item* levelItem = GUCEF_NULL;
    try
    {
        levelItem = m_sceneManager->createItem( mesh, item.isStatic() ? Ogre::SCENE_STATIC : Ogre::SCENE_DYNAMIC );
        levelItem->setName( item.getName() );
        if ( item.hasSkeleton() && levelItem->hasSkeleton() )
            levelItem->useSkeletonInstanceFrom( &item );
        CopyDatablocks( item, *levelItem );
        item.getParentSceneNode()->attachObject( levelItem );
        levelItem->setRenderQueueGroup( item.getRenderQueueGroup() );
        levelItem->setRenderingDistance( item.getRenderingDistance() );
        levelItem->setVisible( item.getVisible() );
        levelItem->setCastShadows( item.getCastShadows() );
        levelItem->setQueryFlags( item.getQueryFlags() );
        levelItem->setLightMask( item.getLightMask() );
        levelItem->setVisibilityFlags( 0 );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "its level " + CORE::CString( mesh->getName() ) + " cannot be shown: " + CORE::CString( e.getDescription().c_str() );
        if ( GUCEF_NULL != levelItem )
        {
            levelItem->detachFromParent();
            m_sceneManager->destroyItem( levelItem );
        }
        return false;
    }
    set.AddLevel( *levelItem, value );
    levelItems.push_back( levelItem );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLevelMeshes::Keep( CLevelSet* set, CORE::CString& problem )
{GUCEF_TRACE;

    if ( set->GetLevelCount() < 2 )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "it lists no level";
        GUCEF_DELETE set;
        return false;
    }
    set->Start( GetHlms() );
    m_sets.push_back( set );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLevelMeshes::AddItem( Ogre::SceneManager& sceneManager, Ogre::Item& item, const CORE::CDataNode& levelMeshes, const CORE::CString& group, UInt32 shadowLevel, TItemVector& levelItems, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == item.getParentSceneNode() || ( GUCEF_NULL != m_sceneManager && &sceneManager != m_sceneManager ) )
    {
        problem = "its item is not in the scene of the other levels";
        return false;
    }
    m_sceneManager = &sceneManager;
    CLevelSet* set = GUCEF_NEW CLevelSet( item, shadowLevel );
    for ( const CORE::CDataNode* level = levelMeshes.GetFirstChild(); GUCEF_NULL != level; level = level->GetNext() )
    {
        const CORE::CString meshName = level->GetAttributeValueOrChildValueByName( "mesh" ).AsString();
        Ogre::MeshPtr mesh;
        try
        {
            mesh = Ogre::MeshManager::getSingleton().load( meshName.STL_String(), group.STL_String() );
        }
        catch ( const Ogre::Exception& e )
        {
            problem = "its level " + meshName + " cannot be shown: " + CORE::CString( e.getDescription().c_str() );
            continue;
        }
        AddLevel( *set, item, mesh, level->GetAttributeValueOrChildValueByName( "strategyValue" ).AsFloat32(), levelItems, problem );
    }
    return Keep( set, problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLevelMeshes::AddItem( Ogre::SceneManager& sceneManager, Ogre::Item& item, const TMeshVector& meshes, const TFloatVector& values, UInt32 shadowLevel, TItemVector& levelItems, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == item.getParentSceneNode() || ( GUCEF_NULL != m_sceneManager && &sceneManager != m_sceneManager ) || meshes.size() != values.size() )
    {
        problem = "its item is not in the scene of the other levels, or a level has no value";
        return false;
    }
    m_sceneManager = &sceneManager;
    CLevelSet* set = GUCEF_NEW CLevelSet( item, shadowLevel );
    for ( size_t m=0; m<meshes.size(); ++m )
        AddLevel( *set, item, meshes[ m ], values[ m ], levelItems, problem );
    return Keep( set, problem );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::SetSway( Float32 way )
{GUCEF_TRACE;

    if ( !m_sets.empty() )
        m_sets.back()->SetSway( way );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::Destroy( CLevelSet* set )
{GUCEF_TRACE;

    for ( size_t l=1; l<set->GetLevelCount(); ++l )
    {
        Ogre::Item* item = set->GetItem( l );
        item->detachFromParent();
        m_sceneManager->destroyItem( item );
    }
    set->Stop( GetHlms() );
    GUCEF_DELETE set;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLevelMeshes::RemoveItem( const Ogre::Item& item )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_sets.size(); ++s )
        if ( m_sets[ s ]->GetItem( 0 ) == &item )
        {
            Destroy( m_sets[ s ] );
            m_sets.erase( m_sets.begin() + s );
            return true;
        }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::Clear( void )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_sets.size(); ++s )
        Destroy( m_sets[ s ] );
    m_sets.clear();
    m_sceneManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextLevelMeshes::GetItemCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sets.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextLevelMeshes::GetShownLevel( UInt32 index ) const
{GUCEF_TRACE;

    return (UInt32) ( GetLevelPosition( index ) + 0.5f );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextLevelMeshes::GetLevelPosition( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_sets.size() ? std::max( 0.0f, m_sets[ index ]->GetPosition() ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::Update( const Ogre::Camera& camera, Float32 seconds )
{GUCEF_TRACE;

    COgreNextHlmsPbs* const hlms = GetHlms();
    const Float32 step = m_shortestSeconds > 0.0f ? std::max( 0.0f, seconds ) / m_shortestSeconds : 1.0e6f;
    for ( size_t s=0; s<m_sets.size(); ++s )
        m_sets[ s ]->Update( camera, m_band, step, hlms );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLevelMeshes::SplitMesh( const Ogre::MeshPtr& mesh, TMeshVector& meshes, TFloatVector& values )
{GUCEF_TRACE;

    meshes.clear();
    values.clear();
    const UInt32 count = mesh ? mesh->getNumLodLevels() : 0;
    if ( count < 2 || mesh->hasSkeleton() || "screen_ratio_pixel_count" != Ogre::LodStrategyManager::getSingleton().getDefaultStrategy()->getName() )
        return false;
    for ( unsigned s=0; s<mesh->getNumSubMeshes(); ++s )
    {
        Ogre::SubMesh& source = *mesh->getSubMesh( s );
        if ( source.getNumPoses() > 0 || source.mVao[ Ogre::VpNormal ].size() < count || source.mVao[ Ogre::VpShadow ].size() < count )
            return false;
    }
    Ogre::MeshManager& manager = Ogre::MeshManager::getSingleton();
    for ( UInt32 l=0; l<count; ++l )
    {
        const Ogre::String name = GetSplitName( mesh, l );
        Ogre::MeshPtr level = std::static_pointer_cast< Ogre::Mesh >( manager.getResourceByName( name, mesh->getGroup() ) );
        if ( !level )
        {
            level = manager.createManual( name, mesh->getGroup() );
            for ( unsigned s=0; s<mesh->getNumSubMeshes(); ++s )
            {
                Ogre::SubMesh& source = *mesh->getSubMesh( s );
                Ogre::SubMesh& made = *level->createSubMesh();
                made.setMaterialName( source.getMaterialName() );
                made.mVao[ Ogre::VpNormal ].push_back( source.mVao[ Ogre::VpNormal ][ l ] );
                made.mVao[ Ogre::VpShadow ].push_back( source.mVao[ Ogre::VpShadow ][ l ] );
            }
            level->_setBounds( mesh->getAabb(), false );
            level->_setBoundingSphereRadius( mesh->getBoundingSphereRadius() );
        }
        meshes.push_back( level );
        // the strategy has the shares with a minus sign, for values that rise from level to level
        values.push_back( 0 == l ? 0.0f : -(Float32) ( *mesh->_getLodValueArray() )[ l ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::ReleaseSplitMeshes( const Ogre::MeshPtr& mesh )
{GUCEF_TRACE;

    Ogre::MeshManager& manager = Ogre::MeshManager::getSingleton();
    for ( UInt32 l=0; mesh && l<mesh->getNumLodLevels(); ++l )
    {
        Ogre::MeshPtr level = std::static_pointer_cast< Ogre::Mesh >( manager.getResourceByName( GetSplitName( mesh, l ), mesh->getGroup() ) );
        if ( !level )
            continue;
        // the buffers are those of the mesh
        for ( unsigned s=0; s<level->getNumSubMeshes(); ++s )
        {
            level->getSubMesh( s )->mVao[ Ogre::VpNormal ].clear();
            level->getSubMesh( s )->mVao[ Ogre::VpShadow ].clear();
        }
        manager.remove( level );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
