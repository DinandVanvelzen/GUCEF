/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreLight.h"
#include "OgreParticleSystem.h"
#include "OgreBillboardSet.h"
#include "OgreBillboardChain.h"
#include "OgreRibbonTrail.h"
#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreSubMesh.h"
#include "OgreMeshManager.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"

#include "pluginglueOGRE_CEffectLine.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H
#include "pluginglueOGRE_CGasVolumeRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGASVOLUMERENDERABLE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Ogre::MaterialPtr
FindMaterial( const CEffectLine::CMaterial& material )
{GUCEF_TRACE;

    const Ogre::String& group = material.GetGroup().IsNULLOrEmpty() ? Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME : material.GetGroup().STL_String();
    return Ogre::MaterialManager::getSingleton().getByName( material.GetName().STL_String(), group );
}

/*-------------------------------------------------------------------------*/

/** A clone in the group of the original, without the techniques of other schemes; a null pointer when there is no original */
Ogre::MaterialPtr
CloneMaterial( const CEffectLine::CMaterial& original, CEffectLine::CMaterial& clone )
{GUCEF_TRACE;

    Ogre::MaterialPtr source = FindMaterial( original );
    if ( !source )
        return Ogre::MaterialPtr();

    Ogre::MaterialPtr made = source->clone( clone.GetName().STL_String(), source->getGroup() );
    clone.SetGroup( source->getGroup() );
    // the techniques of other schemes (the shader generator's) were made for the original: the resolver makes them for the clone
    for ( int t=(int) made->getNumTechniques() - 1; t>=0; --t )
        if ( made->getTechnique( (unsigned short) t )->getSchemeName() != Ogre::MaterialManager::DEFAULT_SCHEME_NAME )
            made->removeTechnique( (unsigned short) t );
    return made;
}

/*-------------------------------------------------------------------------*/

void
BlendAway( Ogre::Pass& pass, Float32 alpha )
{GUCEF_TRACE;

    Ogre::ColourValue diffuse = pass.getDiffuse();
    diffuse.a *= alpha;
    pass.setDiffuse( diffuse );
    pass.setSceneBlending( Ogre::SBT_TRANSPARENT_ALPHA );
    pass.setDepthWriteEnabled( false );
}

/*-------------------------------------------------------------------------*/

/** Lit passes move towards the colour and glow, a dissolving one blends away */
void
TintPass( Ogre::Pass& pass, const CEffectLine::CTint& tint )
{GUCEF_TRACE;

    if ( tint.GetStrength() > 0.0f && pass.getLightingEnabled() )
    {
        Ogre::ColourValue diffuse = pass.getDiffuse();
        Ogre::ColourValue ambient = pass.getAmbient();
        Ogre::ColourValue emissive = pass.getSelfIllumination();
        diffuse.r += ( tint.GetColour().r - diffuse.r ) * tint.GetStrength();
        diffuse.g += ( tint.GetColour().g - diffuse.g ) * tint.GetStrength();
        diffuse.b += ( tint.GetColour().b - diffuse.b ) * tint.GetStrength();
        ambient.r += ( tint.GetColour().r - ambient.r ) * tint.GetStrength();
        ambient.g += ( tint.GetColour().g - ambient.g ) * tint.GetStrength();
        ambient.b += ( tint.GetColour().b - ambient.b ) * tint.GetStrength();
        emissive.r += tint.GetColour().r * tint.GetStrength() * 0.5f;
        emissive.g += tint.GetColour().g * tint.GetStrength() * 0.5f;
        emissive.b += tint.GetColour().b * tint.GetStrength() * 0.5f;
        pass.setDiffuse( diffuse );
        pass.setAmbient( ambient );
        pass.setSelfIllumination( emissive );
    }
    if ( tint.GetDissolve() > 0.0f )
        BlendAway( pass, 1.0f - tint.GetDissolve() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Ogre::SceneNode*
CEffectLine::CreateNode( Ogre::SceneNode& parent, const CORE::CString& name )
{GUCEF_TRACE;

    return parent.createChildSceneNode( name.STL_String() );
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateParticleSystem( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& templateName )
{GUCEF_TRACE;

    return sceneManager.createParticleSystem( name.STL_String(), templateName.STL_String() );
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateBillboardSet( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& material )
{GUCEF_TRACE;

    Ogre::BillboardSet* set = sceneManager.createBillboardSet( name.STL_String() );
    set->setMaterialName( material.STL_String() );
    return set;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateBillboardChain( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& material )
{GUCEF_TRACE;

    Ogre::BillboardChain* chain = sceneManager.createBillboardChain( name.STL_String() );
    chain->setMaterialName( material.STL_String() );
    return chain;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateRibbonTrail( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& material )
{GUCEF_TRACE;

    Ogre::RibbonTrail* trail = sceneManager.createRibbonTrail( name.STL_String() );
    trail->setMaterialName( material.STL_String() );
    return trail;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateEntity( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& mesh )
{GUCEF_TRACE;

    return sceneManager.createEntity( name.STL_String(), mesh.STL_String() );
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateLight( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    return sceneManager.createLight( name.STL_String() );
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::LoadMesh( const CORE::CString& mesh )
{GUCEF_TRACE;

    const Ogre::String group = Ogre::ResourceGroupManager::getSingleton().findGroupContainingResource( mesh.STL_String() );
    Ogre::MeshPtr loaded = Ogre::MeshManager::getSingleton().load( mesh.STL_String(), group );
    return (bool) loaded;
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CEffectLine::GetPosition( const Ogre::Node& node )
{GUCEF_TRACE;

    return node._getDerivedPosition();
}

/*-------------------------------------------------------------------------*/

Ogre::Quaternion
CEffectLine::GetOrientation( const Ogre::Node& node )
{GUCEF_TRACE;

    return node._getDerivedOrientation();
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CEffectLine::GetScale( const Ogre::Node& node )
{GUCEF_TRACE;

    return node._getDerivedScale();
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CEffectLine::ToWorld( const Ogre::Node& node, const Ogre::Vector3& position )
{GUCEF_TRACE;

    return node._getFullTransform() * position;
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::UpdateTrackedNode( Ogre::SceneNode& node )
{GUCEF_TRACE;

    node._update( false, true );
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::UpdateBounds( Ogre::BillboardSet& /*set*/, Float32 /*largestSize*/ )
{GUCEF_TRACE;

    // the set updates its bounds with its billboards
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::UpdateBounds( Ogre::BillboardChain& /*chain*/ )
{GUCEF_TRACE;

    // the chain updates its bounds with its elements
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::PrepareLights( Ogre::SceneManager& /*sceneManager*/ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEffectLine::SetUpPointLight( Ogre::Light& light, Float32 range )
{GUCEF_TRACE;

    light.setType( Ogre::Light::LT_POINT );
    light.setCastShadows( false );
    light.setAttenuation( range, 1.0f, 4.5f / range, 75.0f / ( range * range ) );
}

/*-------------------------------------------------------------------------*/

const Ogre::Camera*
CEffectLine::GetFirstCamera( const Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    const Ogre::SceneManager::CameraList& cameras = sceneManager.getCameras();
    return cameras.empty() ? GUCEF_NULL : (*cameras.begin()).second;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::FindDirectionalLight( Ogre::SceneManager& sceneManager, Ogre::Vector3& toLight, Ogre::ColourValue& colour )
{GUCEF_TRACE;

    const Ogre::SceneManager::MovableObjectMap& lights = sceneManager.getMovableObjects( Ogre::MOT_LIGHT );
    for ( Ogre::SceneManager::MovableObjectMap::const_iterator i = lights.begin(); i != lights.end(); ++i )
    {
        const Ogre::Light* light = static_cast< const Ogre::Light* >( (*i).second );
        if ( Ogre::Light::LT_DIRECTIONAL == light->getType() && light->isVisible() )
        {
            toLight = -light->getDerivedDirection();
            colour = light->getDiffuseColour();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectLine::GetSubEntityCount( const TEffectEntity& entity )
{GUCEF_TRACE;

    return (UInt32) entity.getNumSubEntities();
}

/*-------------------------------------------------------------------------*/

TEffectSubEntity*
CEffectLine::GetSubEntity( TEffectEntity& entity, UInt32 index )
{GUCEF_TRACE;

    return entity.getSubEntity( index );
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::GetMaterial( const TEffectSubEntity& subEntity, CMaterial& material )
{GUCEF_TRACE;

    material.SetName( subEntity.getMaterialName() );
    material.SetGroup( subEntity.getMaterial() ? subEntity.getMaterial()->getGroup() : Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME );
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::GetMeshMaterial( const TEffectSubEntity& subEntity, CMaterial& material )
{GUCEF_TRACE;

    material.SetName( const_cast< TEffectSubEntity& >( subEntity ).getSubMesh()->getMaterialName() );
    material.SetGroup( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::SetMaterial( TEffectSubEntity& subEntity, const CMaterial& material )
{GUCEF_TRACE;

    Ogre::MaterialPtr found = FindMaterial( material );
    if ( !found )
        return false;
    subEntity.setMaterial( found );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::HasMaterial( const CMaterial& material )
{GUCEF_TRACE;

    return GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() && !material.GetName().IsNULLOrEmpty() && FindMaterial( material );
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::MakeFallbackMaterial( const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::MaterialManager& manager = Ogre::MaterialManager::getSingleton();
    if ( manager.resourceExists( name.STL_String() ) )
        return;

    Ogre::MaterialPtr material = manager.create( name.STL_String(), Ogre::RGN_INTERNAL );
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    pass->setLightingEnabled( false );
    pass->setVertexColourTracking( Ogre::TVC_DIFFUSE );
    pass->setSceneBlending( Ogre::SBT_TRANSPARENT_ALPHA );
    pass->setDepthWriteEnabled( false );
    pass->setDepthBias( 1.0f, 1.0f );
    pass->setCullingMode( Ogre::CULL_NONE );
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::MakeTintedClone( const CMaterial& original, const CTint& tint, CMaterial& clone )
{GUCEF_TRACE;

    Ogre::MaterialPtr made = CloneMaterial( original, clone );
    if ( !made )
        return false;
    for ( unsigned short t=0; t<made->getNumTechniques(); ++t )
        for ( unsigned short p=0; p<made->getTechnique( t )->getNumPasses(); ++p )
            TintPass( *made->getTechnique( t )->getPass( p ), tint );
    made->load();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::MakeFadedClone( const CMaterial& original, Float32 alpha, CMaterial& clone )
{GUCEF_TRACE;

    Ogre::MaterialPtr made = CloneMaterial( original, clone );
    if ( !made )
        return false;
    for ( unsigned short t=0; t<made->getNumTechniques(); ++t )
        for ( unsigned short p=0; p<made->getTechnique( t )->getNumPasses(); ++p )
            BlendAway( *made->getTechnique( t )->getPass( p ), alpha );
    made->load();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::DestroyClone( const CMaterial& clone )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::MaterialManager::getSingletonPtr() )
        return;
    Ogre::MaterialPtr found = FindMaterial( clone );
    if ( found )
        Ogre::MaterialManager::getSingleton().remove( found );
}

/*-------------------------------------------------------------------------*/

TEffectGasVolume*
CEffectLine::NewGasVolume( Ogre::SceneManager& /*sceneManager*/, const CORE::CString& name )
{GUCEF_TRACE;

    return GUCEF_NEW CGasVolumeRenderable( name );
}

/*-------------------------------------------------------------------------*/

UInt8
CEffectLine::GetBlendedQueueGroup( UInt8 queueGroup )
{GUCEF_TRACE;

    return queueGroup;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
