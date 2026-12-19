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

#include "OgreHlmsDatablock.h"
#include "OgreHlmsManager.h"
#include "OgreMesh2.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H
#include "pluginglueOGRENEXT_COgreNextDistanceFade.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDISTANCEFADE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H
#include "pluginglueOGRENEXT_COgreNextInstanceField.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEFIELD_H ? */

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

namespace {

/** The order of instances along an axis */
class CAlongAxis
{
    public:

    explicit CAlongAxis( size_t a )
        : axis( a )
    {GUCEF_TRACE;
    }

    bool operator()( const Ogre::Matrix4& left, const Ogre::Matrix4& right ) const
    {GUCEF_TRACE;

        return left[ axis ][ 3 ] < right[ axis ][ 3 ];
    }

    size_t axis;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextInstanceField::COgreNextInstanceField( void )
    : m_cells()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextInstanceField::~COgreNextInstanceField()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextInstanceField::IsSuitable( const Ogre::Mesh& mesh, const TDatablockVector& datablocks )
{GUCEF_TRACE;

    if ( !COgreNextInstanceCell::IsSuitable( mesh ) )
        return false;
    Ogre::HlmsManager* manager = Ogre::Root::getSingleton().getHlmsManager();
    const Ogre::Hlms* hlms = COgreNextHlmsPbs::Get( manager );
    for ( unsigned s=0; s<mesh.getNumSubMeshes(); ++s )
    {
        const Ogre::HlmsDatablock* datablock = s < datablocks.size() ? datablocks[ s ] : GUCEF_NULL;
        if ( GUCEF_NULL == datablock )
            datablock = manager->getDatablock( mesh.getSubMesh( s )->getMaterialName() );
        if ( GUCEF_NULL == datablock || datablock->getCreator() != hlms )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceField::Divide( Ogre::SceneManager& sceneManager, const Ogre::MeshPtr& mesh, TMatrixVector& transforms, size_t begin, size_t end )
{GUCEF_TRACE;

    if ( end - begin > CellSize )
    {
        Ogre::Vector3 low = transforms[ begin ].getTrans(), high = low;
        for ( size_t i=begin+1; i<end; ++i )
        {
            low.makeFloor( transforms[ i ].getTrans() );
            high.makeCeil( transforms[ i ].getTrans() );
        }
        const Ogre::Vector3 size = high - low;
        const size_t axis = size.x >= size.y && size.x >= size.z ? 0 : ( size.y >= size.z ? 1 : 2 );
        // full cells on the left side
        const size_t cells = ( end - begin + CellSize - 1 ) / CellSize;
        const size_t middle = begin + cells / 2 * CellSize;
        std::nth_element( transforms.begin() + begin, transforms.begin() + middle, transforms.begin() + end, CAlongAxis( axis ) );
        Divide( sceneManager, mesh, transforms, begin, middle );
        Divide( sceneManager, mesh, transforms, middle, end );
        return;
    }
    COgreNextInstanceCell* cell = OGRE_NEW COgreNextInstanceCell( sceneManager, mesh, TMatrixVector( transforms.begin() + begin, transforms.begin() + end ) );
    m_cells.push_back( cell );
    sceneManager.getRootSceneNode( Ogre::SCENE_STATIC )->createChildSceneNode( Ogre::SCENE_STATIC )->attachObject( cell );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextInstanceField::Add( Ogre::SceneManager& sceneManager, const Ogre::MeshPtr& mesh, const TDatablockVector& datablocks, const TMatrixVector& transforms, bool castShadows, Float32 visibleTo, UInt32 record, CORE::CString& problem )
{GUCEF_TRACE;

    if ( transforms.empty() )
        return true;
    if ( !IsSuitable( *mesh, datablocks ) )
    {
        problem = "the mesh " + CORE::CString( mesh->getName() ) + " has a skeleton, poses or a material that is not of the PBS of GUCEF";
        return false;
    }
    const size_t first = m_cells.size();
    TMatrixVector ordered( transforms );
    Divide( sceneManager, mesh, ordered, 0, ordered.size() );
    for ( size_t c=first; c<m_cells.size(); ++c )
    {
        COgreNextInstanceCell& cell = *m_cells[ c ];
        for ( size_t s=0; s<cell.getNumSubItems(); ++s )
        {
            Ogre::SubItem* part = cell.getSubItem( s );
            if ( s < datablocks.size() && GUCEF_NULL != datablocks[ s ] )
                part->setDatablock( datablocks[ s ] );
            if ( 0 != record )
                COgreNextDistanceFade::Assign( *part, record );
        }
        cell.setCastShadows( castShadows );
        if ( visibleTo > 0.0f )
            cell.setRenderingDistance( visibleTo );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceField::Clear( void )
{GUCEF_TRACE;

    for ( size_t c=0; c<m_cells.size(); ++c )
    {
        Ogre::SceneNode* node = m_cells[ c ]->getParentSceneNode();
        m_cells[ c ]->detachFromParent();
        if ( GUCEF_NULL != node )
            node->getCreator()->destroySceneNode( node );
        OGRE_DELETE m_cells[ c ];
    }
    m_cells.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceField::SetVisible( bool visible ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<m_cells.size(); ++c )
        m_cells[ c ]->setVisible( visible );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextInstanceField::GetCellCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_cells.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextInstanceField::GetInstanceCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t c=0; c<m_cells.size(); ++c )
        count += m_cells[ c ]->GetInstanceCount();
    return count;
}

/*-------------------------------------------------------------------------*/

COgreNextInstanceCell*
COgreNextInstanceField::GetCell( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_cells.size() ? m_cells[ index ] : GUCEF_NULL;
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
