/*
 *  pluginglueOGRE: applies a baked lighting definition to a loaded scene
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

#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreSceneNode.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyAmbientSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CBakedLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#include "pluginglueOGRE_CInstancedCellRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H
#include "pluginglueOGRE_CBakedLightingBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H ? */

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

typedef CBakedLightingSubRenderState TState;
typedef MATERIAL::CBakedLightingDefinition TDefinition;

void
SetSlot( Ogre::Renderable* renderable, UInt32 slot, Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    renderable->setCustomParameter( TState::GetCustomParameterIndex( slot ), Ogre::Vector4( x, y, z, w ) );
}

void
SetSlot( Ogre::Renderable* renderable, UInt32 slot, const Float32 v[ 4 ] )
{GUCEF_TRACE;

    SetSlot( renderable, slot, v[ 0 ], v[ 1 ], v[ 2 ], v[ 3 ] );
}

TState::ELightmap
ToLightmap( TDefinition::ELightmapEncoding encoding )
{GUCEF_TRACE;

    switch ( encoding )
    {
        case TDefinition::LIGHTMAPENCODING_UNREAL_HQ: return TState::LIGHTMAP_UNREAL_HQ;
        case TDefinition::LIGHTMAPENCODING_UNREAL_LQ: return TState::LIGHTMAP_UNREAL_LQ;
        case TDefinition::LIGHTMAPENCODING_LINEAR: return TState::LIGHTMAP_LINEAR;
        case TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL: return TState::LIGHTMAP_LINEAR_DIRECTIONAL;
        default: return TState::LIGHTMAP_NONE;
    }
}

Ogre::SceneNode*
FindNode( Ogre::SceneManager* sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || !sceneManager->hasSceneNode( name.STL_String() ) )
        return GUCEF_NULL;
    return sceneManager->getSceneNode( name.STL_String() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CBakedLightingBuilder::BakedLightMask;
const UInt32 CBakedLightingBuilder::StationaryLightMask;

/*-------------------------------------------------------------------------*/

CBakedLightingBuilder::CBakedLightingBuilder( void )
    : m_sceneManager( GUCEF_NULL )
    , m_definition()
    , m_group()
    , m_sampler()
    , m_selector()
    , m_batches( GUCEF_NULL )
    , m_isApplied( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBakedLightingBuilder::~CBakedLightingBuilder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBakedLightingBuilder::GetInstanceBiasAttributeName( void )
{GUCEF_TRACE;

    static const CORE::CString name( "gucefBakedBias" );
    return name;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingBuilder::SetInstanceBatches( CInstanceBatchBuilder* batches )
{GUCEF_TRACE;

    m_batches = batches;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBakedLightingBuilder::GetCloneName( const CORE::CString& material, UInt32 index )
{GUCEF_TRACE;

    return material + "#bake" + CORE::UInt32ToString( index );
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingBuilder::IsApplied( void ) const
{GUCEF_TRACE;

    return m_isApplied;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< CORE::CString >&
CBakedLightingBuilder::GetCloneNames( void ) const
{GUCEF_TRACE;

    return m_cloneNames;
}

/*-------------------------------------------------------------------------*/

Ogre::Light*
CBakedLightingBuilder::FindLight( const CORE::CString& node ) const
{GUCEF_TRACE;

    Ogre::SceneNode* sceneNode = FindNode( m_sceneManager, node );
    if ( GUCEF_NULL == sceneNode )
        return GUCEF_NULL;
    const Ogre::SceneNode::ObjectMap& objects = sceneNode->getAttachedObjects();
    for ( size_t i=0; i<objects.size(); ++i )
    {
        if ( objects[ i ]->getMovableType() == Ogre::MOT_LIGHT )
            return static_cast< Ogre::Light* >( objects[ i ] );
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingBuilder::Apply( Ogre::SceneManager* sceneManager                ,
                              const MATERIAL::CBakedLightingDefinition& definition      ,
                              const MATERIAL::CBakedLightingData* data                  ,
                              const CORE::CString& resourceGroup              ,
                              CORE::CString& problem                          )
{GUCEF_TRACE;

    if ( m_isApplied )
        Remove();
    if ( GUCEF_NULL == sceneManager )
    {
        problem = "CBakedLightingBuilder: no scene manager";
        return false;
    }
    if ( !definition.Validate( problem ) )
        return false;
    m_sceneManager = sceneManager;
    m_definition = definition;
    m_group = resourceGroup;
    m_sampler = MATERIAL::CLightProbeSampler();
    m_selector.Clear();
    m_selector.SetOrder( definition.source == "unreal" ? MATERIAL::CReflectionProbeSelector::ORDER_UNREAL : MATERIAL::CReflectionProbeSelector::ORDER_UNITY );
    m_probeCubes.clear();
    m_probeDefinitions.clear();
    m_probeCaptures.clear();
    m_probeBoxMin.clear();
    m_probeBoxMax.clear();

    // the light probes: the first field
    if ( !definition.probeFields.empty() )
    {
        const Int32 field = GUCEF_NULL != data ? data->FindFieldAt( definition.probeFields[ 0 ].offset ) : -1;
        if ( field < 0 )
        {
            problem = "CBakedLightingBuilder: the probe field of the definition is not in the probes data";
            return false;
        }
        if ( !m_sampler.SetField( data->fields[ (size_t) field ], problem ) )
            return false;
    }

    // the reflection probes in the world frame
    for ( size_t i=0; i<definition.reflectionProbes.size(); ++i )
    {
        const TDefinition::CReflectionProbe& probe = definition.reflectionProbes[ i ];
        Ogre::SceneNode* node = FindNode( sceneManager, probe.node );
        if ( GUCEF_NULL == node )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingBuilder: The node " << probe.node << " of a reflection probe is not in the scene" );
            continue;
        }
        const Ogre::Vector3 position = node->_getDerivedPosition();
        const Ogre::Quaternion orientation = node->_getDerivedOrientation();
        const Ogre::Vector3 scale = node->_getDerivedScale();
        Ogre::Matrix3 rotation;
        orientation.ToRotationMatrix( rotation );
        MATERIAL::CReflectionProbeSelector::CProbe selectorProbe;
        const Ogre::Vector3 centre = position + orientation * ( scale * Ogre::Vector3( probe.offset[ 0 ], probe.offset[ 1 ], probe.offset[ 2 ] ) );
        const Ogre::Vector3 halfExtents = 0.5f * scale * Ogre::Vector3( probe.box[ 0 ], probe.box[ 1 ], probe.box[ 2 ] );
        selectorProbe.isBox = TDefinition::REFLECTIONSHAPE_BOX == probe.shape;
        selectorProbe.radius = probe.radius * scale.x;
        selectorProbe.blend = probe.blend;
        selectorProbe.priority = probe.priority;
        Ogre::Vector3 boxMin = centre, boxMax = centre;
        for ( UInt32 a=0; a<3; ++a )
        {
            selectorProbe.centre[ a ] = selectorProbe.isBox ? centre[ a ] : position[ a ];
            selectorProbe.halfExtents[ a ] = halfExtents[ a ];
            for ( UInt32 b=0; b<3; ++b )
                selectorProbe.rotation[ a * 3 + b ] = rotation[ a ][ b ];
            // the box of the projection is axis aligned in the world: the extent of the rotated box along each axis
            const Float32 extent = ::fabs( rotation[ a ][ 0 ] ) * halfExtents.x + ::fabs( rotation[ a ][ 1 ] ) * halfExtents.y + ::fabs( rotation[ a ][ 2 ] ) * halfExtents.z;
            boxMin[ a ] -= extent;
            boxMax[ a ] += extent;
        }
        if ( !selectorProbe.isBox )
        {
            // the sphere of Unreal's parallax: centre and influence radius
            boxMin = position;
            boxMax = Ogre::Vector3( selectorProbe.radius, 0.0f, 0.0f );
        }
        m_selector.AddProbe( selectorProbe );
        m_probeCubes.push_back( probe.cube );
        m_probeDefinitions.push_back( (Int32) i );
        m_probeCaptures.push_back( position + orientation * ( scale * Ogre::Vector3( probe.captureOffset[ 0 ], probe.captureOffset[ 1 ], probe.captureOffset[ 2 ] ) ) );
        m_probeBoxMin.push_back( boxMin );
        m_probeBoxMax.push_back( boxMax );
    }

    // light masks: baked lights and mixed lights only light the objects without baked light
    for ( size_t i=0; i<definition.lights.size(); ++i )
    {
        const TDefinition::CLight& entry = definition.lights[ i ];
        if ( TDefinition::BAKEMODE_REALTIME == entry.bakeMode )
            continue;
        Ogre::Light* light = FindLight( entry.node );
        if ( GUCEF_NULL == light )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingBuilder: The light " << entry.node << " is not in the scene" );
            continue;
        }
        m_maskedObjects.push_back( light );
        m_originalMasks.push_back( light->getLightMask() );
        light->setLightMask( TDefinition::BAKEMODE_BAKED == entry.bakeMode ? BakedLightMask : StationaryLightMask );
    }

    // the bound nodes
    UInt32 batchCount = 0;
    for ( size_t b=0; b<definition.bindings.size(); ++b )
    {
        const TDefinition::CBinding& binding = definition.bindings[ b ];
        if ( binding.node.IsNULLOrEmpty() )
        {
            if ( GUCEF_NULL == m_batches )
                ++batchCount;
            else
                ApplyToBatch( (Int32) b, data );
            continue;
        }
        Ogre::SceneNode* node = FindNode( sceneManager, binding.node );
        if ( GUCEF_NULL == node )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingBuilder: The node " << binding.node << " of a binding is not in the scene" );
            continue;
        }
        const Ogre::SceneNode::ObjectMap& objects = node->getAttachedObjects();
        for ( size_t i=0; i<objects.size(); ++i )
        {
            if ( objects[ i ]->getMovableType() != Ogre::MOT_ENTITY )
                continue;
            Ogre::Entity* entity = static_cast< Ogre::Entity* >( objects[ i ] );
            if ( 0 < binding.lod )
            {
                if ( binding.lod > entity->getNumManualLodLevels() )
                    continue;
                entity = entity->getManualLodLevel( binding.lod - 1 );
            }
            ApplyToEntity( entity, (Int32) b );
        }
    }
    if ( 0 < batchCount )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingBuilder: " << batchCount << " instance batch bindings are not applied: no instance batches were given" );
    m_isApplied = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingBuilder::ApplyToEntity( Ogre::Entity* entity, Int32 binding )
{GUCEF_TRACE;

    if ( GUCEF_NULL == entity )
        return;
    if ( 0 <= binding )
    {
        const TDefinition::CBinding& entry = m_definition.bindings[ (size_t) binding ];
        if ( 0 <= entry.page || 0 <= entry.shadowPage )
        {
            m_maskedObjects.push_back( entity );
            m_originalMasks.push_back( entity->getLightMask() );
            entity->setLightMask( entity->getLightMask() & ~( BakedLightMask | StationaryLightMask ) );
        }
    }
    const Ogre::Vector3 centre = entity->getWorldBoundingBox( true ).getCenter();
    for ( size_t i=0; i<entity->getNumSubEntities(); ++i )
    {
        Ogre::SubEntity* subEntity = entity->getSubEntity( i );
        if ( !subEntity->getMaterial() )
            continue;
        m_targets.push_back( subEntity );
        m_targetEntities.push_back( subEntity );
        m_targetCells.push_back( GUCEF_NULL );
        m_targetParts.push_back( 0 );
        m_targetBiases.push_back( 0 );
        m_originals.push_back( subEntity->getMaterial() );
        m_targetBindings.push_back( binding );
        ApplyToTarget( (UInt32) m_targets.size() - 1, centre );
    }
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingBuilder::ApplyToBatch( Int32 binding, const MATERIAL::CBakedLightingData* data )
{GUCEF_TRACE;

    const TDefinition::CBinding& entry = m_definition.bindings[ (size_t) binding ];
    const Int32 batchIndex = m_batches->FindBuiltBatch( entry.batch );
    Ogre::SceneNode* parent = GUCEF_NULL;
    const SFX::CInstanceBatchFile::SBatch* batch = GUCEF_NULL;
    if ( batchIndex < 0 || !m_batches->GetBuiltBatch( (UInt32) batchIndex, parent, batch ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingBuilder: The instance batch " << entry.batch << " of a binding is not built" );
        return;
    }

    // the biases of the instances, in the order of the batch
    const MATERIAL::CBakedLightingData::TFloatVector* biases = GUCEF_NULL;
    if ( 0 != entry.instanceBiasesLength )
    {
        const Int32 block = GUCEF_NULL != data ? data->FindInstanceBiasesAt( entry.instanceBiasesOffset ) : -1;
        if ( block < 0 )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingBuilder: The instance biases of the batch " << entry.batch << " are not in the probes data, the batch keeps no baked light" );
            return;
        }
        biases = &data->instanceBiases[ (size_t) block ];
        if ( biases->size() != (size_t) batch->GetInstanceCount() * 4 )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingBuilder: The batch " << entry.batch << " has " << batch->GetInstanceCount()
                << " instances and " << (UInt32) ( biases->size() / 4 ) << " instance biases, it keeps no baked light" );
            return;
        }
    }

    const bool isMasked = 0 <= entry.page || 0 <= entry.shadowPage;
    const UInt32 objectCount = m_batches->GetBuiltObjectCount( (UInt32) batchIndex );
    for ( UInt32 o=0; o<objectCount; ++o )
    {
        const CInstanceCellPartition::TIndexVector* instances = GUCEF_NULL;
        CInstancedCellRenderable* object = m_batches->GetBuiltObject( (UInt32) batchIndex, o, instances );
        if ( GUCEF_NULL == object || GUCEF_NULL == instances )
            continue;
        if ( entry.lod >= object->GetLodCount() )
            continue;

        UInt32 biasTexCoord = 0;
        if ( GUCEF_NULL != biases )
        {
            CInstancedCellRenderable::TFloatVector values( instances->size() * 4 );
            for ( size_t i=0; i<instances->size(); ++i )
                for ( UInt32 c=0; c<4; ++c )
                    values[ i * 4 + c ] = (*biases)[ (size_t) (*instances)[ i ] * 4 + c ];
            CORE::CString problem;
            if ( !object->SetInstanceAttribute( GetInstanceBiasAttributeName(), values, biasTexCoord, problem ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingBuilder: The batch " << entry.batch << " keeps no baked light in a cell: " << problem );
                continue;
            }
            if ( std::find( m_biasedCells.begin(), m_biasedCells.end(), object ) == m_biasedCells.end() )
                m_biasedCells.push_back( object );
        }
        if ( isMasked )
        {
            m_maskedObjects.push_back( object );
            m_originalMasks.push_back( object->getLightMask() );
            object->setLightMask( object->getLightMask() & ~( BakedLightMask | StationaryLightMask ) );
        }

        const Ogre::Vector3 centre = object->getWorldBoundingBox( true ).getCenter();
        for ( UInt32 r=0; r<object->GetRenderableCount(); ++r )
        {
            UInt32 subMesh = 0, lod = 0;
            if ( !object->GetRenderableSource( r, subMesh, lod ) || lod != entry.lod )
                continue;
            m_targets.push_back( object->GetRenderable( r ) );
            m_targetEntities.push_back( GUCEF_NULL );
            m_targetCells.push_back( object );
            m_targetParts.push_back( r );
            m_targetBiases.push_back( biasTexCoord );
            m_originals.push_back( object->GetRenderableMaterial( r ) );
            m_targetBindings.push_back( binding );
            ApplyToTarget( (UInt32) m_targets.size() - 1, centre );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingBuilder::SetTargetMaterial( UInt32 target, const Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_targetEntities[ target ] )
        m_targetEntities[ target ]->setMaterial( material );
    else if ( GUCEF_NULL != m_targetCells[ target ] )
        m_targetCells[ target ]->SetRenderableMaterial( m_targetParts[ target ], material );
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingBuilder::ApplyToTarget( UInt32 target, const Ogre::Vector3& centre )
{GUCEF_TRACE;

    Ogre::Renderable* renderable = m_targets[ target ];
    const Int32 bindingIndex = m_targetBindings[ target ];
    const TDefinition::CBinding* binding = 0 <= bindingIndex ? &m_definition.bindings[ (size_t) bindingIndex ] : GUCEF_NULL;
    CBakedLightingSubRenderState state;
    state.SetResourceGroup( m_group.STL_String() );
    CORE::CString key = m_originals[ target ]->getName();
    if ( 0 < m_targetBiases[ target ] )
    {
        state.SetInstanceBiases( m_targetBiases[ target ] );
        key += "|bias:" + CORE::UInt32ToString( m_targetBiases[ target ] );
    }

    // the lightmap
    const TDefinition::CPage* page = GUCEF_NULL != binding && 0 <= binding->page ? &m_definition.pages[ (size_t) binding->page ] : GUCEF_NULL;
    if ( GUCEF_NULL != page && TState::LIGHTMAP_NONE != ToLightmap( page->encoding ) )
    {
        state.SetLightmap( ToLightmap( page->encoding ), binding->uvSet, page->texture.STL_String(), page->direction.STL_String() );
        key += "|lm:" + CORE::Int32ToString( binding->page ) + ":" + CORE::UInt32ToString( binding->uvSet );
        if ( !page->skyOcclusion.IsNULLOrEmpty() )
        {
            state.SetSkyOcclusion( page->skyOcclusion.STL_String() );
            key += "|sky";
        }
        if ( !page->aoMask.IsNULLOrEmpty() )
        {
            state.SetAmbientOcclusion( page->aoMask.STL_String() );
            key += "|ao";
        }
        state.SetDirectionalSpecular( m_definition.directionalSpecular > 0.0f );
        SetSlot( renderable, TState::SLOT_LIGHTMAP_SCALE_BIAS, binding->scaleBias );
        const UInt32 first = TDefinition::LIGHTMAPENCODING_UNREAL_LQ == page->encoding ? 2 : 0;
        SetSlot( renderable, TState::SLOT_COEFFICIENT_SCALE0, binding->coefficientScale[ first ] );
        SetSlot( renderable, TState::SLOT_COEFFICIENT_ADD0, binding->coefficientAdd[ first ] );
        SetSlot( renderable, TState::SLOT_COEFFICIENT_SCALE1, binding->coefficientScale[ first + 1 ] );
        SetSlot( renderable, TState::SLOT_COEFFICIENT_ADD1, binding->coefficientAdd[ first + 1 ] );
    }
    // the rows of the scene to source rotation: the transpose of the source to scene basis
    const Float32* basis = m_definition.sourceBasis;
    const Float32 besideBasis[ 3 ] = { GUCEF_NULL != page ? page->directionScale : 1.0f, m_definition.directionalSpecular, 0.0f };
    for ( UInt32 r=0; r<3; ++r )
        SetSlot( renderable, TState::SLOT_SOURCE_BASIS + r, basis[ r ], basis[ 3 + r ], basis[ 6 + r ], besideBasis[ r ] );

    // the probes where there is no lightmap
    Float32 polynomial[ 7 ][ 4 ];
    memset( polynomial, 0, sizeof( polynomial ) );
    if ( state.GetLightmap() == TState::LIGHTMAP_NONE && m_sampler.IsReady() && ( GUCEF_NULL == binding || binding->usesProbes || binding->page < 0 ) )
    {
        MATH::CSphericalHarmonicsL2 radiance;
        const Float32 position[ 3 ] = { centre.x, centre.y, centre.z };
        if ( m_sampler.Sample( position, radiance ) )
        {
            CSkyAmbientSubRenderState::GetIrradiancePolynomial( radiance, polynomial );
            state.SetUsesProbes( true );
            key += "|probes";
        }
    }
    for ( UInt32 i=0; i<7; ++i )
        SetSlot( renderable, TState::SLOT_PROBE + i, polynomial[ i ] );

    // the mixed lights of the shadow map channels
    UInt32 lightCount = 0;
    const TDefinition::CPage* shadowPage = GUCEF_NULL != binding && 0 <= binding->shadowPage ? &m_definition.pages[ (size_t) binding->shadowPage ] : GUCEF_NULL;
    if ( GUCEF_NULL != binding )
    {
        for ( UInt32 c=0; c<4; ++c )
        {
            Ogre::Light* light = binding->channelLights[ c ].IsNULLOrEmpty() ? GUCEF_NULL : FindLight( binding->channelLights[ c ] );
            if ( GUCEF_NULL == light )
                continue;
            const UInt32 slot = TState::SLOT_LIGHT + lightCount * 5;
            const Ogre::Vector4 position = light->getAs4DVector();
            const Ogre::ColourValue colour = light->getDiffuseColour() * light->getPowerScale();
            const Ogre::Vector3 direction = light->getDerivedDirection();
            const bool isSpot = Ogre::Light::LT_SPOTLIGHT == light->getType();
            SetSlot( renderable, slot, position.x, position.y, position.z, position.w );
            SetSlot( renderable, slot + 1, colour.r, colour.g, colour.b, GUCEF_NULL != shadowPage ? (Float32) c : -1.0f );
            SetSlot( renderable, slot + 2, light->getAttenuationRange(), light->getAttenuationConstant(), light->getAttenuationLinear(), light->getAttenuationQuadric() );
            SetSlot( renderable, slot + 3, direction.x, direction.y, direction.z, 0.0f );
            if ( isSpot )
                SetSlot( renderable, slot + 4, ::cosf( light->getSpotlightInnerAngle().valueRadians() * 0.5f ), ::cosf( light->getSpotlightOuterAngle().valueRadians() * 0.5f ), light->getSpotlightFalloff(), 1.0f );
            else
                SetSlot( renderable, slot + 4, 1.0f, 0.0f, 0.0f, 0.0f );
            ++lightCount;
        }
        if ( 0 < lightCount )
        {
            state.SetStationaryLightCount( lightCount );
            if ( TState::LIGHTMAP_NONE == state.GetLightmap() )
            {
                // the shadow map coordinate is of the lightmap texture coordinate set
                state.SetLightmap( TState::LIGHTMAP_NONE, binding->uvSet, Ogre::String(), Ogre::String() );
                key += "|uv:" + CORE::UInt32ToString( binding->uvSet );
            }
            key += "|lights:" + CORE::UInt32ToString( lightCount );
            if ( GUCEF_NULL != shadowPage )
            {
                state.SetShadow( TDefinition::LIGHTMAPENCODING_SHADOW_DISTANCE_FIELD == shadowPage->encoding ? TState::SHADOW_DISTANCE_FIELD : TState::SHADOW_SHADOWMASK, shadowPage->texture.STL_String() );
                key += "|shadow:" + CORE::Int32ToString( binding->shadowPage );
                SetSlot( renderable, TState::SLOT_SHADOW_SCALE_BIAS, binding->shadowScaleBias );
                SetSlot( renderable, TState::SLOT_INV_PENUMBRA, binding->invPenumbra );
            }
        }
    }

    // the reflection probes
    Int32 indices[ 2 ] = { -1, -1 };
    Float32 weights[ 2 ] = { 0.0f, 0.0f };
    const Float32 point[ 3 ] = { centre.x, centre.y, centre.z };
    const UInt32 probeCount = m_selector.Select( point, indices, weights );
    for ( UInt32 i=0; i<probeCount; ++i )
    {
        const TDefinition::CReflectionProbe& probe = m_definition.reflectionProbes[ (size_t) m_probeDefinitions[ (size_t) indices[ i ] ] ];
        state.SetReflection( i, probe.cube.STL_String(), (TState::EMips) probe.mips );
        key += "|cube:" + probe.cube;
        const UInt32 slot = TState::SLOT_REFLECTION + i * 4;
        const Ogre::Vector3& capture = m_probeCaptures[ (size_t) indices[ i ] ];
        const Ogre::Vector3& boxMin = m_probeBoxMin[ (size_t) indices[ i ] ];
        const Ogre::Vector3& boxMax = m_probeBoxMax[ (size_t) indices[ i ] ];
        // projection: 1 box (Unity, when the probe asks for it), 2 sphere (Unreal: always)
        const Float32 projection = TDefinition::REFLECTIONSHAPE_BOX == probe.shape ? ( probe.boxProjection ? 1.0f : 0.0f ) : 2.0f;
        SetSlot( renderable, slot, capture.x, capture.y, capture.z, weights[ i ] );
        SetSlot( renderable, slot + 1, boxMin.x, boxMin.y, boxMin.z, projection );
        SetSlot( renderable, slot + 2, boxMax.x, boxMax.y, boxMax.z, probe.intensity * m_definition.reflectionIntensity );
        SetSlot( renderable, slot + 3, probe.averageBrightness, 0.0f, 0.0f, 0.0f );
    }

    // Unreal mixes the captures with the luminance of the lightmap
    if ( 0 < probeCount && m_definition.source == "unreal" )
    {
        state.SetReflectionMixing( true );
        key += "|mixing";
    }
    if ( !state.HasDiffuse() && 0 == lightCount && 0 == probeCount )
    {
        SetTargetMaterial( target, m_originals[ target ] );
        return;
    }
    const CORE::CString clone = GetClone( m_originals[ target ], key, state );
    if ( !clone.IsNULLOrEmpty() )
        SetTargetMaterial( target, Ogre::MaterialManager::getSingleton().getByName( clone.STL_String(), m_originals[ target ]->getGroup() ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBakedLightingBuilder::GetClone( const Ogre::MaterialPtr& source, const CORE::CString& key, const Ogre::RTShader::SubRenderState& state )
{GUCEF_TRACE;

    TStringMap::const_iterator existing = m_clones.find( key );
    if ( existing != m_clones.end() )
        return (*existing).second;

    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
    const Ogre::String& scheme = Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME;
    UInt32 index = 0;
    CORE::CString name = GetCloneName( source->getName(), index );
    while ( materials.resourceExists( name.STL_String(), source->getGroup() ) )
        name = GetCloneName( source->getName(), ++index );

    Ogre::MaterialPtr clone = source->clone( name.STL_String() );
    // the generated techniques of the source belong to its own shaders; the clone gets its own
    for ( unsigned short t=clone->getNumTechniques(); t>0; --t )
    {
        if ( generator.hasRenderState( clone->getTechnique( t - 1 )->getSchemeName() ) )
            clone->removeTechnique( t - 1 );
    }
    // the baked light holds the ambient light; lightmapped passes leave the baked and the mixed lights to the state (the pass
    // mask also holds when the scene manager does not keep lights per renderable)
    const TState& baked = static_cast< const TState& >( state );
    const bool isMasked = TState::LIGHTMAP_NONE != baked.GetLightmap() || TState::SHADOW_NONE != baked.GetShadow() || 0 < baked.GetStationaryLightCount();
    for ( unsigned short t=0; t<clone->getNumTechniques(); ++t )
    {
        Ogre::Technique* technique = clone->getTechnique( t );
        for ( unsigned short p=0; p<technique->getNumPasses(); ++p )
        {
            Ogre::Pass* pass = technique->getPass( p );
            pass->setAmbient( 0.0f, 0.0f, 0.0f );
            if ( isMasked )
                pass->setLightMask( pass->getLightMask() & ~( BakedLightMask | StationaryLightMask ) );
        }
    }
    clone->load();
    if ( !generator.createShaderBasedTechnique( *clone, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, scheme ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingBuilder: No generated shaders for the material " << source->getName() << ", it keeps no baked light" );
        materials.remove( clone );
        m_clones[ key ] = CORE::CString();
        return CORE::CString();
    }
    const Ogre::Technique* technique = clone->getTechnique( 0 );
    for ( unsigned short p=0; GUCEF_NULL != technique && p<technique->getNumPasses(); ++p )
    {
        Ogre::RTShader::RenderState* target = generator.getRenderState( scheme, *clone, p );
        if ( GUCEF_NULL == target )
            continue;
        const Ogre::RTShader::RenderState* own = generator.getRenderState( scheme, *source, p );
        if ( GUCEF_NULL != own )
        {
            const Ogre::RTShader::SubRenderStateList& states = own->getSubRenderStates();
            for ( size_t i=0; i<states.size(); ++i )
            {
                Ogre::RTShader::SubRenderState* copy = generator.createSubRenderState( states[ i ]->getType() );
                (*copy) = (*states[ i ]);
                target->addTemplateSubRenderState( copy );
            }
        }
        Ogre::RTShader::SubRenderState* baked = generator.createSubRenderState( TState::GetTypeName() );
        (*baked) = state;
        target->addTemplateSubRenderState( baked );
    }
    generator.validateMaterial( scheme, *clone );
    m_clones[ key ] = name;
    m_cloneNames.push_back( name );
    return name;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingBuilder::AddMovable( Ogre::Entity* entity )
{GUCEF_TRACE;

    if ( !m_isApplied || GUCEF_NULL == entity )
        return false;
    m_movables.push_back( entity );
    m_movableCentres.push_back( entity->getWorldBoundingBox( true ).getCenter() );
    ApplyToEntity( entity, -1 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingBuilder::Update( void )
{GUCEF_TRACE;

    for ( size_t m=0; m<m_movables.size(); ++m )
    {
        Ogre::Entity* entity = m_movables[ m ];
        const Ogre::Vector3 centre = entity->getWorldBoundingBox( true ).getCenter();
        if ( centre.squaredDistance( m_movableCentres[ m ] ) < 1e-8f )
            continue;
        m_movableCentres[ m ] = centre;
        for ( size_t t=0; t<m_targets.size(); ++t )
        {
            if ( m_targetBindings[ t ] < 0 && GUCEF_NULL != m_targetEntities[ t ] && m_targetEntities[ t ]->getParent() == entity )
                ApplyToTarget( (UInt32) t, centre );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingBuilder::Remove( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_targets.size(); ++i )
        SetTargetMaterial( (UInt32) i, m_originals[ i ] );
    for ( size_t i=0; i<m_biasedCells.size(); ++i )
        m_biasedCells[ i ]->RemoveInstanceAttribute( GetInstanceBiasAttributeName() );
    for ( size_t i=m_maskedObjects.size(); i>0; --i )
    {
        Ogre::MovableObject* object = m_maskedObjects[ i - 1 ];
        if ( object->getMovableType() == Ogre::MOT_LIGHT )
            static_cast< Ogre::Light* >( object )->setLightMask( m_originalMasks[ i - 1 ] );
        else
            object->setLightMask( m_originalMasks[ i - 1 ] );
    }
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    for ( size_t i=0; i<m_cloneNames.size(); ++i )
    {
        Ogre::MaterialPtr clone = materials.getByName( m_cloneNames[ i ].STL_String() );
        if ( !clone )
            continue;
        if ( GUCEF_NULL != generator )
            generator->removeAllShaderBasedTechniques( *clone );
        materials.remove( clone );
    }
    m_targets.clear();
    m_targetEntities.clear();
    m_targetCells.clear();
    m_targetParts.clear();
    m_targetBiases.clear();
    m_biasedCells.clear();
    m_originals.clear();
    m_targetBindings.clear();
    m_movables.clear();
    m_movableCentres.clear();
    m_maskedObjects.clear();
    m_originalMasks.clear();
    m_clones.clear();
    m_cloneNames.clear();
    m_isApplied = false;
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
