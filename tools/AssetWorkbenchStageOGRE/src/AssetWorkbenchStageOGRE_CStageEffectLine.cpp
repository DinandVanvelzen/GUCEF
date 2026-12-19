/*
 *  AssetWorkbenchStageOGRE: what the effect and particle previews do differently on Ogre 1.x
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

#include <Ogre.h>
#include <OgreParticleSystem.h>

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchStageOGRE_COgreStageResourceLocations.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGERESOURCELOCATIONS_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CStageEffectLine::LoadMaterialScriptsNear( const CORE::CString& group, const CORE::CString& fileName )
{GUCEF_TRACE;

    return COgreStageResourceLocations::GetDefault().LoadMaterialScriptsNear( group, fileName );
}

/*-------------------------------------------------------------------------*/

UInt32
CStageEffectLine::LoadCookedMaterialScripts( const CORE::CString& group, const CORE::CString& resourceRoot, const CORE::CString::StringVector& files )
{GUCEF_TRACE;

    return COgreStageResourceLocations::GetDefault().LoadCookedMaterialScripts( group, resourceRoot, files );
}

/*-------------------------------------------------------------------------*/

Ogre::ParticleSystem*
CStageEffectLine::CreateParticleSystem( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& templateName )
{GUCEF_TRACE;

    return sceneManager.createParticleSystem( name.STL_String(), templateName.STL_String() );
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
CStageEffectLine::CreateNode( Ogre::SceneNode& parent, const Ogre::Vector3& position )
{GUCEF_TRACE;

    return parent.createChildSceneNode( position );
}

/*-------------------------------------------------------------------------*/

void
CStageEffectLine::GetChildren( Ogre::SceneNode& node, TSceneNodeVector& children )
{GUCEF_TRACE;

    children.clear();
    for ( Ogre::Node::ChildNodeMap::const_iterator c = node.getChildren().begin(); c != node.getChildren().end(); ++c )
        children.push_back( static_cast< Ogre::SceneNode* >( *c ) );
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CStageEffectLine::GetWorldPosition( const Ogre::Node& node )
{GUCEF_TRACE;

    return node._getDerivedPosition();
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CStageEffectLine::GetWorldScale( const Ogre::Node& node )
{GUCEF_TRACE;

    return node._getDerivedScale();
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CStageEffectLine::ToWorld( const Ogre::Node& node, const Ogre::Vector3& position )
{GUCEF_TRACE;

    return node._getFullTransform() * position;
}

/*-------------------------------------------------------------------------*/

bool
CStageEffectLine::GetWorldBox( Ogre::ParticleSystem& system, Ogre::AxisAlignedBox& box )
{GUCEF_TRACE;

    const Ogre::AxisAlignedBox& bounds = system.getWorldBoundingBox( true );
    if ( !bounds.isFinite() || bounds.isNull() )
        return false;
    box = bounds;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CStageEffectLine::GetPlacedSystems( Ogre::SceneManager& sceneManager, TParticleSystemVector& systems )
{GUCEF_TRACE;

    systems.clear();
    const Ogre::SceneManager::MovableObjectMap& objects = sceneManager.getMovableObjects( "ParticleSystem" );
    for ( Ogre::SceneManager::MovableObjectMap::const_iterator i = objects.begin(); i != objects.end(); ++i )
    {
        Ogre::ParticleSystem* system = static_cast< Ogre::ParticleSystem* >( i->second );
        if ( system->isInScene() && system->isVisible() )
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
