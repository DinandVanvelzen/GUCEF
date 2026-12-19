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

#include "OgreCamera.h"
#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

/** The items of the levels of one object */
class COgreNextLevelMeshes::CLevelSet
{
    public:

    explicit CLevelSet( Ogre::Item& item );

    void AddLevel( Ogre::Item& item, Float32 value );
    size_t GetLevelCount( void ) const { return m_items.size(); }
    Ogre::Item* GetItem( size_t level ) const { return m_items[ level ]; }
    size_t GetShown( void ) const { return m_shown; }
    void Show( size_t level );
    void Update( const Ogre::Camera& camera );

    private:

    TItemVector m_items;                    /**< the first is the item of the first level */
    GUCEF::vector< Float32 > m_values;      /**< the first is not used */
    Ogre::uint32 m_visibilityFlags;
    size_t m_shown;
};

/*-------------------------------------------------------------------------*/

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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextLevelMeshes::CLevelSet::CLevelSet( Ogre::Item& item )
    : m_items( 1, &item )
    , m_values( 1, 0.0f )
    , m_visibilityFlags( item.getVisibilityFlags() )
    , m_shown( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::CLevelSet::AddLevel( Ogre::Item& item, Float32 value )
{GUCEF_TRACE;

    m_items.push_back( &item );
    m_values.push_back( value );
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::CLevelSet::Show( size_t level )
{GUCEF_TRACE;

    if ( level == m_shown )
        return;
    m_items[ m_shown ]->setVisibilityFlags( 0 );
    m_items[ level ]->setVisibilityFlags( m_visibilityFlags );
    m_shown = level;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::CLevelSet::Update( const Ogre::Camera& camera )
{GUCEF_TRACE;

    // the bounds of the first level decide, so that the change of the bounds with the level does not change the level
    const Float32 share = GetScreenShare( *m_items[ 0 ], camera );
    size_t level = 0;
    for ( size_t l=1; l<m_items.size(); ++l )
        if ( share < m_values[ l ] && ( 0 == level || m_values[ l ] <= m_values[ level ] ) )
            level = l;
    Show( level );
}

/*-------------------------------------------------------------------------*/

COgreNextLevelMeshes::COgreNextLevelMeshes( void )
    : m_sceneManager( GUCEF_NULL )
    , m_sets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextLevelMeshes::~COgreNextLevelMeshes()
{GUCEF_TRACE;

    Clear();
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
        return Ogre::Math::PI * projection[ 0 ][ 0 ] * projection[ 1 ][ 1 ] * camera.getLodBias() * radius * radius / ( 4.0f * ( squaredDistance > 1.0e-6f ? squaredDistance : 1.0e-6f ) );
    }
    const Float32 area = camera.getOrthoWindowWidth() * camera.getOrthoWindowHeight();
    return Ogre::Math::PI * radius * radius * camera.getLodBias() / ( area > 1.0e-6f ? area : 1.0e-6f );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextLevelMeshes::AddItem( Ogre::SceneManager& sceneManager, Ogre::Item& item, const CORE::CDataNode& levelMeshes, const CORE::CString& group, TItemVector& levelItems, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == item.getParentSceneNode() || ( GUCEF_NULL != m_sceneManager && &sceneManager != m_sceneManager ) )
    {
        problem = "its item is not in the scene of the other levels";
        return false;
    }
    m_sceneManager = &sceneManager;
    CLevelSet* set = GUCEF_NEW CLevelSet( item );
    for ( const CORE::CDataNode* level = levelMeshes.GetFirstChild(); GUCEF_NULL != level; level = level->GetNext() )
    {
        const CORE::CString meshName = level->GetAttributeValueOrChildValueByName( "mesh" ).AsString();
        Ogre::Item* levelItem = GUCEF_NULL;
        try
        {
            levelItem = sceneManager.createItem( meshName.STL_String(), group.STL_String(), item.isStatic() ? Ogre::SCENE_STATIC : Ogre::SCENE_DYNAMIC );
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
            problem = "its level " + meshName + " cannot be shown: " + CORE::CString( e.getDescription().c_str() );
            if ( GUCEF_NULL != levelItem )
            {
                levelItem->detachFromParent();
                sceneManager.destroyItem( levelItem );
            }
            continue;
        }
        set->AddLevel( *levelItem, level->GetAttributeValueOrChildValueByName( "strategyValue" ).AsFloat32() );
        levelItems.push_back( levelItem );
    }
    if ( set->GetLevelCount() < 2 )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "it lists no level";
        GUCEF_DELETE set;
        return false;
    }
    m_sets.push_back( set );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::Clear( void )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_sets.size(); ++s )
    {
        CLevelSet* set = m_sets[ s ];
        set->Show( 0 );
        for ( size_t l=1; l<set->GetLevelCount(); ++l )
        {
            Ogre::Item* item = set->GetItem( l );
            item->detachFromParent();
            m_sceneManager->destroyItem( item );
        }
        GUCEF_DELETE set;
    }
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

    return index < m_sets.size() ? (UInt32) m_sets[ index ]->GetShown() : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextLevelMeshes::Update( const Ogre::Camera& camera )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_sets.size(); ++s )
        m_sets[ s ]->Update( camera );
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
