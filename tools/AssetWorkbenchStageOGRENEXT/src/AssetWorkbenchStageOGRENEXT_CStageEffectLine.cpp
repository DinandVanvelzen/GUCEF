/*
 *  AssetWorkbenchStageOGRENEXT: what the effect and particle previews do differently on OgreNext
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

#include <cmath>

#include <Ogre.h>
#include <OgreParticleSystem.h>
#include <OgreSceneManager.h>

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageResourceLocations.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGERESOURCELOCATIONS_H ? */

#include "AssetWorkbenchStageOGRE_CStageEffectLine.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The particles are drawn where the layers of the effect player are: after the sky, which draws over what writes no depth */
const Ogre::uint8 ParticleQueueGroup = 230;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CStageEffectLine::LoadMaterialScriptsNear( const CORE::CString& group, const CORE::CString& fileName )
{GUCEF_TRACE;

    return COgreNextStageResourceLocations::GetDefault().LoadMaterialScriptsNear( group, fileName );
}

/*-------------------------------------------------------------------------*/

UInt32
CStageEffectLine::LoadCookedMaterialScripts( const CORE::CString& group, const CORE::CString& resourceRoot, const CORE::CString::StringVector& files )
{GUCEF_TRACE;

    return COgreNextStageResourceLocations::GetDefault().LoadCookedMaterialScripts( group, resourceRoot, files );
}

/*-------------------------------------------------------------------------*/

Ogre::ParticleSystem*
CStageEffectLine::CreateParticleSystem( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& templateName )
{GUCEF_TRACE;

    Ogre::ParticleSystem* system = sceneManager.createParticleSystem( templateName.STL_String() );
    system->setName( name.STL_String() );
    system->setRenderQueueGroup( ParticleQueueGroup );
    return system;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
CStageEffectLine::CreateNode( Ogre::SceneNode& parent, const Ogre::Vector3& position )
{GUCEF_TRACE;

    return parent.createChildSceneNode( Ogre::SCENE_DYNAMIC, position );
}

/*-------------------------------------------------------------------------*/

void
CStageEffectLine::GetChildren( Ogre::SceneNode& node, TSceneNodeVector& children )
{GUCEF_TRACE;

    children.clear();
    Ogre::Node::NodeVecIterator i = node.getChildIterator();
    while ( i.hasMoreElements() )
        children.push_back( static_cast< Ogre::SceneNode* >( i.getNext() ) );
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CStageEffectLine::GetWorldPosition( const Ogre::Node& node )
{GUCEF_TRACE;

    return const_cast< Ogre::Node& >( node )._getDerivedPositionUpdated();
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CStageEffectLine::GetWorldScale( const Ogre::Node& node )
{GUCEF_TRACE;

    return const_cast< Ogre::Node& >( node )._getDerivedScaleUpdated();
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CStageEffectLine::ToWorld( const Ogre::Node& node, const Ogre::Vector3& position )
{GUCEF_TRACE;

    return const_cast< Ogre::Node& >( node )._getFullTransformUpdated() * position;
}

/*-------------------------------------------------------------------------*/

bool
CStageEffectLine::GetWorldBox( Ogre::ParticleSystem& system, Ogre::AxisAlignedBox& box )
{GUCEF_TRACE;

    if ( GUCEF_NULL == system.getParentNode() || 0 == system.getNumParticles() )
        return false;
    system.getParentNode()->_getFullTransformUpdated();
    const Ogre::Aabb bounds = system.getWorldAabbUpdated();
    const Ogre::Vector3 low = bounds.getMinimum();
    const Ogre::Vector3 high = bounds.getMaximum();
    for ( size_t i=0; i<3; ++i )
        if ( !std::isfinite( low[ i ] ) || !std::isfinite( high[ i ] ) || low[ i ] > high[ i ] )
            return false;
    box.setExtents( low, high );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CStageEffectLine::GetPlacedSystems( Ogre::SceneManager& sceneManager, TParticleSystemVector& systems )
{GUCEF_TRACE;

    systems.clear();
    Ogre::SceneManager::MovableObjectIterator i = sceneManager.getMovableObjectIterator( Ogre::ParticleSystemFactory::FACTORY_TYPE_NAME );
    while ( i.hasMoreElements() )
    {
        Ogre::ParticleSystem* system = static_cast< Ogre::ParticleSystem* >( i.getNext() );
        if ( system->isAttached() && system->getVisible() )
            systems.push_back( system );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
