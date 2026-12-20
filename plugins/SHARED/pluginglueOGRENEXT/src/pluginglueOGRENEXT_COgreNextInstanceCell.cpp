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

#include "OgreMesh2.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H
#include "pluginglueOGRENEXT_COgreNextInstanceCell.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H ? */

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

COgreNextInstanceCell::TCellVector&
AllCells( void )
{GUCEF_TRACE;

    static COgreNextInstanceCell::TCellVector cells;
    return cells;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextInstanceCell::COgreNextInstanceCell( Ogre::SceneManager& sceneManager, const Ogre::MeshPtr& mesh, const TMatrixVector& transforms )
    : Ogre::Item( Ogre::Id::generateNewId< Ogre::MovableObject >(), &sceneManager._getEntityMemoryManager( Ogre::SCENE_STATIC ), &sceneManager, mesh )
    , m_transforms( transforms )
    , m_next()
{GUCEF_TRACE;

    AddInstancesToQueue();
    AllCells().push_back( this );
}

/*-------------------------------------------------------------------------*/

COgreNextInstanceCell::~COgreNextInstanceCell()
{GUCEF_TRACE;

    TCellVector& cells = AllCells();
    for ( size_t i=cells.size(); i>0; --i )
    {
        if ( cells[ i - 1 ] == this )
        {
            cells[ i - 1 ] = cells.back();
            cells.pop_back();
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextInstanceCell::IsSuitable( const Ogre::Mesh& mesh )
{GUCEF_TRACE;

    if ( mesh.hasSkeleton() )
        return false;
    for ( unsigned s=0; s<mesh.getNumSubMeshes(); ++s )
        if ( mesh.getSubMesh( s )->getNumPoses() > 0 )
            return false;
    return mesh.getNumSubMeshes() > 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceCell::AddInstancesToQueue( void )
{GUCEF_TRACE;

    m_next.assign( mSubItems.size(), 0 );
    mRenderables.clear();
    mRenderables.reserve( mSubItems.size() * m_transforms.size() );
    for ( size_t s=0; s<mSubItems.size(); ++s )
    {
        mSubItems[ s ].mCustomParameter |= RenderableFlag;
        for ( size_t i=0; i<m_transforms.size(); ++i )
            mRenderables.push_back( &mSubItems[ s ] );
    }

    Ogre::Aabb box( Ogre::Aabb::BOX_NULL );
    for ( size_t i=0; i<m_transforms.size(); ++i )
    {
        Ogre::Aabb instance( mMesh->getAabb() );
        instance.transformAffine( m_transforms[ i ] );
        box.merge( instance );
    }
    setLocalAabb( box );
}

/*-------------------------------------------------------------------------*/

void
COgreNextInstanceCell::loadingComplete( Ogre::Resource* resource )
{GUCEF_TRACE;

    Ogre::Item::loadingComplete( resource );
    AddInstancesToQueue();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextInstanceCell::GetInstanceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_transforms.size();
}

/*-------------------------------------------------------------------------*/

const COgreNextInstanceCell::TMatrixVector&
COgreNextInstanceCell::GetTransforms( void ) const
{GUCEF_TRACE;

    return m_transforms;
}

/*-------------------------------------------------------------------------*/

const COgreNextInstanceCell::TCellVector&
COgreNextInstanceCell::GetCells( void )
{GUCEF_TRACE;

    return AllCells();
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextInstanceCell::getMovableType( void ) const
{GUCEF_TRACE;

    static const Ogre::String typeName( "GucefInstanceCell" );
    return typeName;
}

/*-------------------------------------------------------------------------*/

COgreNextInstanceCell::CPlacement::CPlacement( const Ogre::MovableObject& object, const Ogre::Renderable& part )
    : m_transform( GUCEF_NULL )
{GUCEF_TRACE;

    const COgreNextInstanceCell& cell = static_cast< const COgreNextInstanceCell& >( object );
    const size_t index = (size_t) ( static_cast< const Ogre::SubItem* >( &part ) - &cell.mSubItems[ 0 ] );
    UInt32& next = cell.m_next[ index ];
    Ogre::Transform& transform = cell.getParentNode()->_getTransform();
    m_transform = &transform.mDerivedTransform[ transform.mIndex ];
    *m_transform = cell.m_transforms[ next ];
    next = next + 1 < cell.m_transforms.size() ? next + 1 : 0;
}

/*-------------------------------------------------------------------------*/

COgreNextInstanceCell::CPlacement::~CPlacement()
{GUCEF_TRACE;

    *m_transform = Ogre::Matrix4::IDENTITY;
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
