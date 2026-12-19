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

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreLight.h"
#include "OgreParticleSystem.h"
#include "OgreBillboardSet.h"
#include "OgreBillboardChain.h"
#include "OgreRibbonTrail.h"
#include "OgreItem.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"
#include "OgreMesh2.h"
#include "OgreMeshManager2.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreHlms.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsDatablock.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreHlmsUnlitDatablock.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGASVOLUME_H
#include "pluginglueOGRENEXT_COgreNextGasVolume.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGASVOLUME_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGASVOLUME_H ? */

#include "pluginglueOGRE_CEffectLine.h"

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  The sky of OgreNext (SceneManager::setSky, the atmosphere component) is in the render queue group 212 and covers what
 *  was drawn before it without writing depth. The groups 200 to 224 take v2 objects, 225 to 254 v1 objects.
 */
static const UInt8 BlendedItemQueueGroup = 214;         /**< items that blend */
static const UInt8 BillboardQueueGroup = 230;           /**< particles, billboards, chains and trails */

/** The light of a colour of 1 on a surface that faces it, as the diffuse term of HlmsPbs (a division by pi) gives back the colour */
static const Float32 PhysicallyBasedPowerScale = 3.14159265358979f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Ogre::HlmsDatablock*
FindDatablock( const CORE::CString& name )
{GUCEF_TRACE;

    return name.IsNULLOrEmpty() || GUCEF_NULL == Ogre::Root::getSingletonPtr() ? GUCEF_NULL :
           Ogre::Root::getSingleton().getHlmsManager()->getDatablockNoDefault( name.STL_String() );
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
FindMaterial( const CEffectLine::CMaterial& material )
{GUCEF_TRACE;

    if ( material.GetName().IsNULLOrEmpty() || GUCEF_NULL == Ogre::MaterialManager::getSingletonPtr() )
        return Ogre::MaterialPtr();
    return Ogre::MaterialManager::getSingleton().getByName( material.GetName().STL_String(), material.GetGroup().IsNULLOrEmpty() ?
                Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME : material.GetGroup().STL_String() );
}

/*-------------------------------------------------------------------------*/

/** Sets the datablock or low level material of a billboard object, the default datablock when there is neither */
template < typename TRenderable >
void
SetEffectMaterial( TRenderable& renderable, const CORE::CString& name )
{GUCEF_TRACE;

    renderable.setDatablockOrMaterialName( name.STL_String(), Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME );
}

/*-------------------------------------------------------------------------*/

void
SwitchDepthWriteOff( Ogre::HlmsDatablock& datablock )
{GUCEF_TRACE;

    Ogre::HlmsMacroblock macroblock = *datablock.getMacroblock();
    if ( !macroblock.mDepthWrite )
        return;
    macroblock.mDepthWrite = false;
    datablock.setMacroblock( macroblock );
}

/*-------------------------------------------------------------------------*/

/**
 *  Multiplies the opacity of a datablock by 'alpha'. One that is opaque fades as a whole, its highlights included, and
 *  one that is transparent as glass is keeps its look and loses its reflections by the same factor
 */
void
Fade( Ogre::HlmsDatablock& datablock, Float32 alpha )
{GUCEF_TRACE;

    const Ogre::HlmsTypes type = datablock.getCreator()->getType();
    if ( Ogre::HLMS_PBS == type )
    {
        Ogre::HlmsPbsDatablock& pbs = static_cast< Ogre::HlmsPbsDatablock& >( datablock );
        const Ogre::HlmsPbsDatablock::TransparencyModes mode = pbs.getTransparencyMode();
        if ( Ogre::HlmsPbsDatablock::None == mode )
            pbs.setTransparency( alpha, Ogre::HlmsPbsDatablock::Fade, false );
        else
        {
            pbs.setTransparency( pbs.getTransparency() * alpha, Ogre::HlmsPbsDatablock::Fade == mode ? mode : Ogre::HlmsPbsDatablock::Transparent,
                                 pbs.getUseAlphaFromTextures() );
            if ( Ogre::HlmsPbsDatablock::Fade != mode )
                pbs.setSpecular( pbs.getSpecular() * alpha );
        }
    }
    else
    if ( Ogre::HLMS_UNLIT == type )
    {
        Ogre::HlmsUnlitDatablock& unlit = static_cast< Ogre::HlmsUnlitDatablock& >( datablock );
        Ogre::ColourValue colour = unlit.hasColour() ? unlit.getColour() : Ogre::ColourValue::White;
        Ogre::HlmsBlendblock blendblock = *unlit.getBlendblock();
        if ( Ogre::SBF_ONE == blendblock.mSourceBlendFactor && Ogre::SBF_ZERO == blendblock.mDestBlendFactor )
        {
            blendblock.setBlendType( Ogre::SBT_TRANSPARENT_ALPHA );
            unlit.setBlendblock( blendblock );
        }
        else
        if ( Ogre::SBF_ONE == blendblock.mSourceBlendFactor )
        {
            // premultiplied or added: the alpha does not scale the colour
            colour.r *= alpha;
            colour.g *= alpha;
            colour.b *= alpha;
        }
        colour.a *= alpha;
        unlit.setUseColour( true );
        unlit.setColour( colour );
    }
    SwitchDepthWriteOff( datablock );
}

/*-------------------------------------------------------------------------*/

Float32
Towards( Float32 from, Float32 to, Float32 part )
{GUCEF_TRACE;

    return from + ( to - from ) * part;
}

/*-------------------------------------------------------------------------*/

/** A lit datablock moves towards the colour and glows, an unlit one moves towards it; a dissolving one blends away */
void
Tint( Ogre::HlmsDatablock& datablock, const CEffectLine::CTint& tint )
{GUCEF_TRACE;

    const Ogre::HlmsTypes type = datablock.getCreator()->getType();
    if ( tint.GetStrength() > 0.0f && Ogre::HLMS_PBS == type )
    {
        Ogre::HlmsPbsDatablock& pbs = static_cast< Ogre::HlmsPbsDatablock& >( datablock );
        const Ogre::Vector3 diffuse = pbs.getDiffuse();
        const Ogre::Vector3 emissive = pbs.getEmissive();
        const Float32 glow = tint.GetStrength() * 0.5f;
        pbs.setDiffuse( Ogre::Vector3( Towards( diffuse.x, tint.GetColour().r, tint.GetStrength() ), Towards( diffuse.y, tint.GetColour().g, tint.GetStrength() ), Towards( diffuse.z, tint.GetColour().b, tint.GetStrength() ) ) );
        pbs.setEmissive( Ogre::Vector3( emissive.x + tint.GetColour().r * glow, emissive.y + tint.GetColour().g * glow, emissive.z + tint.GetColour().b * glow ) );
    }
    else
    if ( tint.GetStrength() > 0.0f && Ogre::HLMS_UNLIT == type )
    {
        Ogre::HlmsUnlitDatablock& unlit = static_cast< Ogre::HlmsUnlitDatablock& >( datablock );
        const Ogre::ColourValue colour = unlit.hasColour() ? unlit.getColour() : Ogre::ColourValue::White;
        unlit.setUseColour( true );
        unlit.setColour( Ogre::ColourValue( Towards( colour.r, tint.GetColour().r, tint.GetStrength() ), Towards( colour.g, tint.GetColour().g, tint.GetStrength() ),
                                            Towards( colour.b, tint.GetColour().b, tint.GetStrength() ), colour.a ) );
    }
    if ( tint.GetDissolve() > 0.0f )
        Fade( datablock, 1.0f - tint.GetDissolve() );
}

/*-------------------------------------------------------------------------*/

/** A clone of a low level material whose passes have the diffuse colour of the state; what shows is up to the programs that read it */
bool
CloneLowLevelMaterial( const CEffectLine::CMaterial& original, const CEffectLine::CTint& tint, CEffectLine::CMaterial& clone )
{GUCEF_TRACE;

    Ogre::MaterialPtr source = FindMaterial( original );
    if ( !source )
        return false;

    Ogre::MaterialPtr made = source->clone( clone.GetName().STL_String(), true, source->getGroup() );
    clone.SetGroup( source->getGroup() );
    for ( unsigned short t=0; t<made->getNumTechniques(); ++t )
        for ( unsigned short p=0; p<made->getTechnique( t )->getNumPasses(); ++p )
        {
            Ogre::Pass* pass = made->getTechnique( t )->getPass( p );
            Ogre::ColourValue diffuse = pass->getDiffuse();
            diffuse.r = Towards( diffuse.r, tint.GetColour().r, tint.GetStrength() );
            diffuse.g = Towards( diffuse.g, tint.GetColour().g, tint.GetStrength() );
            diffuse.b = Towards( diffuse.b, tint.GetColour().b, tint.GetStrength() );
            diffuse.a *= 1.0f - tint.GetDissolve();
            pass->setDiffuse( diffuse );
            if ( tint.GetDissolve() > 0.0f )
            {
                Ogre::HlmsBlendblock blendblock;
                blendblock.setBlendType( Ogre::SBT_TRANSPARENT_ALPHA );
                pass->setBlendblock( blendblock );
                Ogre::HlmsMacroblock macroblock = *pass->getMacroblock();
                macroblock.mDepthWrite = false;
                pass->setMacroblock( macroblock );
            }
        }
    made->load();
    return true;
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

    Ogre::SceneNode* node = parent.createChildSceneNode( Ogre::SCENE_DYNAMIC );
    node->setName( name.STL_String() );
    return node;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateParticleSystem( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& templateName )
{GUCEF_TRACE;

    Ogre::ParticleSystem* system = sceneManager.createParticleSystem( templateName.STL_String() );
    system->setName( name.STL_String() );
    system->setRenderQueueGroup( BillboardQueueGroup );
    return system;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateBillboardSet( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& material )
{GUCEF_TRACE;

    Ogre::v1::BillboardSet* set = sceneManager.createBillboardSet();
    set->setName( name.STL_String() );
    set->setRenderQueueGroup( BillboardQueueGroup );
    SetEffectMaterial( *set, material );
    return set;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateBillboardChain( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& material )
{GUCEF_TRACE;

    Ogre::v1::BillboardChain* chain = sceneManager.createBillboardChain();
    chain->setName( name.STL_String() );
    chain->setRenderQueueGroup( BillboardQueueGroup );
    SetEffectMaterial( *chain, material );
    return chain;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateRibbonTrail( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& material )
{GUCEF_TRACE;

    Ogre::v1::RibbonTrail* trail = sceneManager.createRibbonTrail();
    trail->setName( name.STL_String() );
    trail->setRenderQueueGroup( BillboardQueueGroup );
    SetEffectMaterial( *trail, material );
    return trail;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateEntity( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& mesh )
{GUCEF_TRACE;

    Ogre::Item* item = sceneManager.createItem( mesh.STL_String(), Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME, Ogre::SCENE_DYNAMIC );
    item->setName( name.STL_String() );
    return item;
}

/*-------------------------------------------------------------------------*/

Ogre::MovableObject*
CEffectLine::CreateLight( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::Light* light = sceneManager.createLight();
    light->setName( name.STL_String() );
    return light;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::LoadMesh( const CORE::CString& mesh )
{GUCEF_TRACE;

    Ogre::MeshPtr loaded = Ogre::MeshManager::getSingleton().load( mesh.STL_String(), Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME );
    return GUCEF_NULL != loaded.get();
}

/*-------------------------------------------------------------------------*/

/* The nodes of OgreNext cache their transforms, and the const getters are for nodes that were updated since they moved */

Ogre::Vector3
CEffectLine::GetPosition( const Ogre::Node& node )
{GUCEF_TRACE;

    return const_cast< Ogre::Node& >( node )._getDerivedPositionUpdated();
}

/*-------------------------------------------------------------------------*/

Ogre::Quaternion
CEffectLine::GetOrientation( const Ogre::Node& node )
{GUCEF_TRACE;

    return const_cast< Ogre::Node& >( node )._getDerivedOrientationUpdated();
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CEffectLine::GetScale( const Ogre::Node& node )
{GUCEF_TRACE;

    return const_cast< Ogre::Node& >( node )._getDerivedScaleUpdated();
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CEffectLine::ToWorld( const Ogre::Node& node, const Ogre::Vector3& position )
{GUCEF_TRACE;

    return const_cast< Ogre::Node& >( node )._getFullTransformUpdated() * position;
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::UpdateTrackedNode( Ogre::SceneNode& node )
{GUCEF_TRACE;

    // the node, its parents before it, and then its listener
    node._getFullTransformUpdated();
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::UpdateBounds( Ogre::v1::BillboardSet& set, Float32 largestSize )
{GUCEF_TRACE;

    // the billboards that have a size of their own do not use the default dimensions, which are the margin of the bounds
    set.setDefaultDimensions( largestSize, largestSize );
    set._updateBounds();
    if ( set.getNumBillboards() > 0 )
    {
        const Ogre::Aabb bounds = set.getLocalAabb();
        set.setBounds( bounds, bounds.getRadiusOrigin() );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::UpdateBounds( Ogre::v1::BillboardChain& chain )
{GUCEF_TRACE;

    const Ogre::AxisAlignedBox& box = chain.getBoundingBox();
    if ( box.isFinite() )
        chain.setLocalAabb( Ogre::Aabb( box.getCenter(), box.getHalfSize() ) );
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::PrepareLights( Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    if ( GUCEF_NULL != sceneManager.getForwardPlus() )
        return;

    // 16 x 8 cells of the view in 24 slices up to 500 units, 96 lights per cell, decals and cubemap probes for the materials that use them
    sceneManager.setForwardClustered( true, 16, 8, 24, 96, 4, 4, 1.0f, 500.0f );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "EffectPlayer: Clustered Forward+ is switched on for the lights of effects: the scene manager had no Forward+" );
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::SetUpPointLight( Ogre::Light& light, Float32 range )
{GUCEF_TRACE;

    light.setType( Ogre::Light::LT_POINT );
    light.setCastShadows( false );
    light.setPowerScale( PhysicallyBasedPowerScale );
    light.setAttenuation( range, 1.0f, 4.5f / range, 75.0f / ( range * range ) );
}

/*-------------------------------------------------------------------------*/

const Ogre::Camera*
CEffectLine::GetFirstCamera( const Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    // the type of the list is not public
    return sceneManager.getCameras().empty() ? GUCEF_NULL : sceneManager.getCameras().front();
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::FindDirectionalLight( Ogre::SceneManager& sceneManager, Ogre::Vector3& toLight, Ogre::ColourValue& colour )
{GUCEF_TRACE;

    Ogre::SceneManager::MovableObjectIterator lights = sceneManager.getMovableObjectIterator( Ogre::LightFactory::FACTORY_TYPE_NAME );
    while ( lights.hasMoreElements() )
    {
        const Ogre::Light* light = static_cast< const Ogre::Light* >( lights.getNext() );
        if ( Ogre::Light::LT_DIRECTIONAL == light->getType() && light->getVisible() && GUCEF_NULL != light->getParentNode() )
        {
            toLight = -light->getDerivedDirectionUpdated();
            const Ogre::ColourValue& diffuse = light->getDiffuseColour();
            const Float32 scale = light->getPowerScale() / PhysicallyBasedPowerScale;
            colour = Ogre::ColourValue( diffuse.r * scale, diffuse.g * scale, diffuse.b * scale, diffuse.a );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectLine::GetSubEntityCount( const TEffectEntity& entity )
{GUCEF_TRACE;

    return (UInt32) entity.getNumSubItems();
}

/*-------------------------------------------------------------------------*/

TEffectSubEntity*
CEffectLine::GetSubEntity( TEffectEntity& entity, UInt32 index )
{GUCEF_TRACE;

    return entity.getSubItem( index );
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::GetMaterial( const TEffectSubEntity& subEntity, CMaterial& material )
{GUCEF_TRACE;

    const Ogre::MaterialPtr lowLevel = subEntity.getMaterial();
    if ( lowLevel )
    {
        material.SetName( lowLevel->getName() );
        material.SetGroup( lowLevel->getGroup() );
        return;
    }

    const Ogre::HlmsDatablock* datablock = subEntity.getDatablock();
    const Ogre::String* name = GUCEF_NULL != datablock ? datablock->getNameStr() : GUCEF_NULL;
    material.SetName( GUCEF_NULL != name ? CORE::CString( *name ) : CORE::CString::Empty );
    material.SetGroup( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::GetMeshMaterial( const TEffectSubEntity& subEntity, CMaterial& material )
{GUCEF_TRACE;

    material.SetName( subEntity.getSubMesh()->getMaterialName() );
    material.SetGroup( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::SetMaterial( TEffectSubEntity& subEntity, const CMaterial& material )
{GUCEF_TRACE;

    Ogre::HlmsDatablock* datablock = material.GetGroup().IsNULLOrEmpty() ? FindDatablock( material.GetName() ) : GUCEF_NULL;
    if ( GUCEF_NULL != datablock )
    {
        subEntity.setDatablock( datablock );
        return true;
    }

    const Ogre::MaterialPtr lowLevel = FindMaterial( material );
    if ( !lowLevel )
        return false;
    subEntity.setMaterial( lowLevel );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::HasMaterial( const CMaterial& material )
{GUCEF_TRACE;

    return ( material.GetGroup().IsNULLOrEmpty() && GUCEF_NULL != FindDatablock( material.GetName() ) ) || GUCEF_NULL != FindMaterial( material ).get();
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::MakeFallbackMaterial( const CORE::CString& name )
{GUCEF_TRACE;

    if ( GUCEF_NULL != FindDatablock( name ) )
        return;
    Ogre::Hlms* unlit = Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_UNLIT );
    if ( GUCEF_NULL == unlit )
        return;

    Ogre::HlmsMacroblock macroblock;
    macroblock.mDepthWrite = false;
    macroblock.mDepthBiasConstant = 1.0f;
    macroblock.mDepthBiasSlopeScale = 1.0f;
    macroblock.mCullMode = Ogre::CULL_NONE;
    Ogre::HlmsBlendblock blendblock;
    blendblock.setBlendType( Ogre::SBT_TRANSPARENT_ALPHA );
    unlit->createDatablock( name.STL_String(), name.STL_String(), macroblock, blendblock, Ogre::HlmsParamVec(), true, Ogre::BLANKSTRING,
                            Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::MakeTintedClone( const CMaterial& original, const CTint& tint, CMaterial& clone )
{GUCEF_TRACE;

    const Ogre::HlmsDatablock* source = original.GetGroup().IsNULLOrEmpty() ? FindDatablock( original.GetName() ) : GUCEF_NULL;
    if ( GUCEF_NULL == source )
        return CloneLowLevelMaterial( original, tint, clone );

    Tint( *source->clone( clone.GetName().STL_String() ), tint );
    clone.SetGroup( CORE::CString::Empty );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectLine::MakeFadedClone( const CMaterial& original, Float32 alpha, CMaterial& clone )
{GUCEF_TRACE;

    CTint tint;
    tint.SetColour( Ogre::ColourValue::White );
    tint.SetStrength( 0.0f );
    tint.SetDissolve( 1.0f - alpha );
    return MakeTintedClone( original, tint, clone );
}

/*-------------------------------------------------------------------------*/

void
CEffectLine::DestroyClone( const CMaterial& clone )
{GUCEF_TRACE;

    Ogre::HlmsDatablock* datablock = clone.GetGroup().IsNULLOrEmpty() ? FindDatablock( clone.GetName() ) : GUCEF_NULL;
    if ( GUCEF_NULL != datablock )
    {
        // an object that left its target with the clone on would keep a datablock that is gone
        while ( !datablock->getLinkedRenderables().empty() )
            datablock->getLinkedRenderables().back()->setDatablock( Ogre::Root::getSingleton().getHlmsManager()->getDefaultDatablock() );
        datablock->getCreator()->destroyDatablock( datablock->getName() );
        return;
    }

    const Ogre::MaterialPtr lowLevel = FindMaterial( clone );
    if ( lowLevel )
        Ogre::MaterialManager::getSingleton().remove( lowLevel->getHandle() );
}

/*-------------------------------------------------------------------------*/

TEffectGasVolume*
CEffectLine::NewGasVolume( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    return GUCEF_NEW COgreNextGasVolume( sceneManager, name );
}

/*-------------------------------------------------------------------------*/

UInt8
CEffectLine::GetBlendedQueueGroup( UInt8 queueGroup )
{GUCEF_TRACE;

    return queueGroup < BlendedItemQueueGroup ? BlendedItemQueueGroup : queueGroup;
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
