/*
 *  pluginglueOGRE: Puts the instance batches of a scene in the Ogre scene as instanced cells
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

#include <math.h>

#include <map>

#include "OgreAnimation.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreMesh.h"
#include "OgreSubMesh.h"
#include "OgreMeshManager.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreCodec.h"
#include "OgreAny.h"
#include "OgreResourceGroupManager.h"
#include "OgreStringConverter.h"
#include "OgreDataStream.h"
#include "OgreShaderGenerator.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATE_H
#include "pluginglueOGRE_CImpostorSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#include "pluginglueOGRE_CInstanceCellPartition.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CGucefSkinningSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUCEFSKINNINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#include "pluginglueOGRE_CInstancedCellRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H
#include "pluginglueOGRE_CVertexColourSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H
#include "pluginglueOGRE_CSubMeshMaterials.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H ? */

#include "pluginglueOGRE_CInstanceBatchBuilder.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CInstanceBatchBuilder::DefaultCellSize = 64.0f;
const UInt32 CInstanceBatchBuilder::NoBatch;

static const Float32 TreeSway = 0.02f;                  /**< the way of the top of a tree in a wind of strength 1, as a part of its height */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** An entity of the mesh of a batch: its mesh, the materials of its submeshes and where it is in the scene of the mesh */
struct SEntity
{
    Ogre::MeshPtr mesh;
    GUCEF::vector< Ogre::String > materialNames;
    GUCEF::vector< Ogre::String > materialGroups;
    Float32 rows[ 12 ];
};
typedef GUCEF::vector< SEntity > TEntityVector;

/*-------------------------------------------------------------------------*/

/** Takes the objects and the nodes of a tree out of the scene */
void
DestroyTree( Ogre::SceneManager& scene, Ogre::SceneNode* node )
{GUCEF_TRACE;

    const Ogre::Node::ChildNodeMap children = node->getChildren();
    for ( Ogre::Node::ChildNodeMap::const_iterator c = children.begin(); c != children.end(); ++c )
        DestroyTree( scene, static_cast< Ogre::SceneNode* >( *c ) );
    while ( node->numAttachedObjects() > 0 )
    {
        Ogre::MovableObject* object = node->getAttachedObject( (size_t) 0 );
        node->detachObject( object );
        scene.destroyMovableObject( object );
    }
    node->removeAllChildren();
    scene.destroySceneNode( node );
}

/*-------------------------------------------------------------------------*/

/** Destroys the animations of the nodes of a scene that was decoded with a name prefix: they have tracks on those nodes */
void
DestroyAnimations( Ogre::SceneManager& scene, const Ogre::String& namePrefix )
{GUCEF_TRACE;

    GUCEF::vector< Ogre::String > names;
    const Ogre::AnimationContainer::AnimationList& animations = scene.getAnimations();
    for ( Ogre::AnimationContainer::AnimationList::const_iterator a = animations.begin(); a != animations.end(); ++a )
        if ( 0 == (*a).first.compare( 0, namePrefix.size(), namePrefix ) )
            names.push_back( (*a).first );
    for ( size_t n=0; n<names.size(); ++n )
    {
        if ( scene.hasAnimationState( names[ n ] ) )
            scene.destroyAnimationState( names[ n ] );
        scene.destroyAnimation( names[ n ] );
    }
}

/*-------------------------------------------------------------------------*/

/** Whether the entities have to be drawn one by one: a transparent material (of a level of detail that is a mesh of its own too) or a skeleton */
bool
NeedsEntities( const TEntityVector& entities, const SFX::CInstanceBatchFile::SBatch& batch, const CORE::CString& resourceGroup )
{GUCEF_TRACE;

    size_t slot = 0;
    for ( size_t e=0; e<entities.size(); ++e )
    {
        UInt32 texCoord = 0;
        if ( entities[ e ].mesh->hasSkeleton() || !CInstancedCellRenderable::GetInstanceTexCoord( *entities[ e ].mesh, texCoord ) )
            return true;
        for ( unsigned short lod=1; lod<entities[ e ].mesh->getNumLodLevels(); ++lod )
        {
            const Ogre::MeshLodUsage& usage = entities[ e ].mesh->getLodLevel( lod );
            if ( usage.manualName.empty() )
                continue;
            if ( !usage.manualMesh || usage.manualMesh->hasSkeleton() )
                return true;
            for ( size_t s=0; s<usage.manualMesh->getNumSubMeshes(); ++s )
            {
                const Ogre::MaterialPtr& material = usage.manualMesh->getSubMesh( s )->getMaterial();
                if ( !material || material->isTransparent() )
                    return true;
            }
        }
        for ( size_t s=0; s<entities[ e ].materialNames.size(); ++s, ++slot )
        {
            const bool isReplaced = slot < batch.materials.size() && !batch.materials[ slot ].IsNULLOrEmpty();
            const Ogre::MaterialPtr material = isReplaced ? Ogre::MaterialManager::getSingleton().getByName( batch.materials[ slot ].STL_String(), resourceGroup.STL_String() ) :
                                                            Ogre::MaterialManager::getSingleton().getByName( entities[ e ].materialNames[ s ], entities[ e ].materialGroups[ s ] );
            if ( material && material->isTransparent() )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** An entity per instance and entity of the mesh, on nodes below 'node', which is at the origin of the batch; the number of entities */
UInt32
PlaceEntities( Ogre::SceneManager& scene, Ogre::SceneNode& node, const TEntityVector& entities, const SFX::CInstanceBatchFile::SBatch& batch, const CORE::CString& resourceGroup,
               GUCEF::vector< GUCEF::vector< Ogre::MaterialPtr > >& materials )
{GUCEF_TRACE;

    UInt32 placed = 0;
    materials.clear();
    materials.resize( entities.size() );
    for ( UInt32 i=0; i<batch.GetInstanceCount(); ++i )
    {
        const Float32* t = &batch.transforms[ (size_t) i * SFX::CInstanceBatchFile::FloatsPerInstance ];
        Ogre::SceneNode* place = node.createChildSceneNode( Ogre::Vector3( t[ 0 ], t[ 1 ], t[ 2 ] ), Ogre::Quaternion( t[ 6 ], t[ 3 ], t[ 4 ], t[ 5 ] ) );
        place->setScale( t[ 7 ], t[ 8 ], t[ 9 ] );
        size_t slot = 0;
        for ( size_t e=0; e<entities.size(); ++e )
        {
            const Float32* r = entities[ e ].rows;
            const Ogre::Affine3 inMesh( r[ 0 ], r[ 1 ], r[ 2 ], r[ 3 ], r[ 4 ], r[ 5 ], r[ 6 ], r[ 7 ], r[ 8 ], r[ 9 ], r[ 10 ], r[ 11 ] );
            Ogre::Vector3 position, scale;
            Ogre::Quaternion orientation;
            inMesh.decomposition( position, scale, orientation );
            Ogre::SceneNode* holder = place->createChildSceneNode( position, orientation );
            holder->setScale( scale );
            Ogre::Entity* entity = scene.createEntity( entities[ e ].mesh );
            entity->setCastShadows( batch.castShadows );
            entity->setRenderingDistance( batch.visibleTo );
            for ( size_t s=0; s<entity->getNumSubEntities(); ++s, ++slot )
            {
                if ( slot < batch.materials.size() && !batch.materials[ slot ].IsNULLOrEmpty() )
                    entity->getSubEntity( (unsigned int) s )->setMaterialName( batch.materials[ slot ].STL_String(), resourceGroup.STL_String() );
                else
                if ( s < entities[ e ].materialNames.size() )
                    entity->getSubEntity( (unsigned int) s )->setMaterialName( entities[ e ].materialNames[ s ], entities[ e ].materialGroups[ s ] );
                Ogre::SubEntity* subEntity = entity->getSubEntity( (unsigned int) s );
                if ( subEntity->getSubMesh()->getMaterial() )
                    subEntity->setMaterial( CSubMeshMaterials::Adapt( subEntity->getMaterial(), *subEntity->getSubMesh()->getMaterial() ) );
                if ( 0 == i )
                    materials[ e ].push_back( entity->getSubEntity( (unsigned int) s )->getMaterial() );
            }
            holder->attachObject( entity );
            ++placed;
        }
    }
    return placed;
}

/*-------------------------------------------------------------------------*/

void
AddEntityOfMesh( const Ogre::MeshPtr& mesh, const Float32 rows[ 12 ], TEntityVector& entities )
{GUCEF_TRACE;

    SEntity entity;
    entity.mesh = mesh;
    for ( UInt32 i=0; i<12; ++i )
        entity.rows[ i ] = rows[ i ];
    entities.push_back( entity );
}

/*-------------------------------------------------------------------------*/

bool
CollectEntities( Ogre::SceneManager& scene, const CORE::CString& resourceGroup, const CORE::CString& resource, TEntityVector& entities, CORE::CString& problem );

/*-------------------------------------------------------------------------*/

/** A bool of the user data of a node; false when it is not there */
bool
GetNodeFlag( const Ogre::SceneNode& node, const char* name )
{GUCEF_TRACE;

    const Ogre::Any& any = node.getUserObjectBindings().getUserAny( name );
    const bool* value = any.has_value() ? Ogre::any_cast< bool >( &any ) : GUCEF_NULL;
    return GUCEF_NULL != value && *value;
}

/*-------------------------------------------------------------------------*/

/** The entities that a node of a cooked scene has as a batch of objects of that scene ("instanceBatchStatic"); 'placement' is that of the node */
bool
AddEntitiesOfStaticBatch( Ogre::SceneManager& scene, const CORE::CString& resourceGroup, const Ogre::SceneNode& node, const Ogre::Affine3& placement, TEntityVector& entities, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !GetNodeFlag( node, "instanceBatchStatic" ) )
        return true;
    const Ogre::Any& fileAny = node.getUserObjectBindings().getUserAny( "instanceBatchFile" );
    const Ogre::Any& indexAny = node.getUserObjectBindings().getUserAny( "instanceBatch" );
    const Ogre::String* fileName = fileAny.has_value() ? Ogre::any_cast< Ogre::String >( &fileAny ) : GUCEF_NULL;
    const int* index = indexAny.has_value() ? Ogre::any_cast< int >( &indexAny ) : GUCEF_NULL;
    SFX::CInstanceBatchFile file;
    if ( GUCEF_NULL == fileName || !CInstanceBatchBuilder::LoadBatchFile( resourceGroup, fileName->c_str(), file, problem ) )
        return false;
    const size_t batchIndex = GUCEF_NULL != index && *index > 0 ? (size_t) *index : 0;
    if ( batchIndex >= file.batches.size() )
    {
        problem = "the file " + CORE::CString( fileName->c_str() ) + " has no batch " + CORE::UInt32ToString( (UInt32) batchIndex );
        return false;
    }
    const SFX::CInstanceBatchFile::SBatch& batch = file.batches[ batchIndex ];
    // the batches of the cooker name meshes: a file that names a scene here could name the scene it belongs to
    TEntityVector shown;
    if ( !batch.mesh.Lowercase().EndsWith( ".mesh" ) || !CollectEntities( scene, resourceGroup, batch.mesh, shown, problem ) )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "the batch " + batch.name + " of a cooked scene does not name a mesh";
        return false;
    }
    Float32 own[ 12 ];
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<4; ++c )
            own[ r * 4 + c ] = placement[ r ][ c ];
    for ( UInt32 i=0; i<batch.GetInstanceCount(); ++i )
    {
        const Float32* t = &batch.transforms[ (size_t) i * SFX::CInstanceBatchFile::FloatsPerInstance ];
        const Float32 position[ 3 ] = { (Float32) ( batch.origin[ 0 ] + t[ 0 ] ), (Float32) ( batch.origin[ 1 ] + t[ 1 ] ), (Float32) ( batch.origin[ 2 ] + t[ 2 ] ) };
        Float32 inBatch[ 12 ];
        CInstanceCellPartition::MakeRows( position, t + 3, t + 7, inBatch );
        for ( size_t e=0; e<shown.size(); ++e )
        {
            entities.push_back( shown[ e ] );
            CInstanceCellPartition::MultiplyRows( own, inBatch, entities.back().rows );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The entities of a ".scene" or ".mesh" resource, with their transforms in it */
bool
CollectEntities( Ogre::SceneManager& scene, const CORE::CString& resourceGroup, const CORE::CString& resource, TEntityVector& entities, CORE::CString& problem )
{GUCEF_TRACE;

    static const Float32 identity[ 12 ] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 };
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    const CORE::CString lower = resource.Lowercase();
    const bool isMesh = lower.Length() > 5 && ".mesh" == lower.SubstrFromRange( lower.Length() - 5, lower.Length() );

    if ( isMesh )
    {
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( resource.STL_String(), resourceGroup.STL_String() );
        if ( !mesh )
        {
            problem = "the mesh " + resource + " cannot be loaded";
            return false;
        }
        AddEntityOfMesh( mesh, identity, entities );
        for ( size_t s=0; s<mesh->getNumSubMeshes(); ++s )
        {
            entities.back().materialNames.push_back( mesh->getSubMesh( s )->getMaterialName() );
            entities.back().materialGroups.push_back( mesh->getGroup() );
        }
        return true;
    }

    if ( !Ogre::Codec::isCodecRegistered( "scene" ) )
    {
        problem = "there is no codec for scenes (is the Ogre plugin OgrePlugin_DotScene loaded?)";
        return false;
    }
    Ogre::SceneNode* hidden = scene.getRootSceneNode()->createChildSceneNode();
    const Ogre::String previousWorldGroup = groups.getWorldResourceGroupName();
    const Ogre::String namePrefix( "CInstanceBatchBuilder:" );
    bool decoded = false;
    try
    {
        Ogre::DataStreamPtr stream = groups.openResource( resource.STL_String(), resourceGroup.STL_String() );
        groups.setWorldResourceGroupName( resourceGroup.STL_String() );
        // the nodes of the prefab can have the names of nodes that are in the scene
        std::map< Ogre::String, Ogre::Any > options;
        options[ "namePrefix" ] = Ogre::Any( namePrefix );
        hidden->getUserObjectBindings().setUserAny( "_DotSceneLoaderOptions", Ogre::Any( options ) );
        Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( hidden ) );
        decoded = true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the scene " + resource + " cannot be loaded: " + CORE::CString( e.getDescription().c_str() );
    }
    groups.setWorldResourceGroupName( previousWorldGroup );
    DestroyAnimations( scene, namePrefix );

    if ( decoded )
    {
        hidden->_update( true, false );
        const Ogre::Affine3 toScene = hidden->_getFullTransform().inverse();
        GUCEF::vector< Ogre::SceneNode* > nodes( 1, hidden );
        for ( size_t n=0; n<nodes.size(); ++n )
        {
            Ogre::SceneNode* node = nodes[ n ];
            for ( size_t o=0; o<node->numAttachedObjects(); ++o )
            {
                Ogre::MovableObject* object = node->getAttachedObject( o );
                if ( "Entity" != object->getMovableType() )
                    continue;
                Ogre::Entity* entity = static_cast< Ogre::Entity* >( object );
                const Ogre::Affine3 placement = toScene * node->_getFullTransform();
                Float32 rows[ 12 ];
                for ( UInt32 r=0; r<3; ++r )
                    for ( UInt32 c=0; c<4; ++c )
                        rows[ r * 4 + c ] = placement[ r ][ c ];
                AddEntityOfMesh( entity->getMesh(), rows, entities );
                for ( size_t s=0; s<entity->getNumSubEntities(); ++s )
                {
                    entities.back().materialNames.push_back( entity->getSubEntity( (unsigned int) s )->getMaterialName() );
                    entities.back().materialGroups.push_back( entity->getSubEntity( (unsigned int) s )->getMaterial()->getGroup() );
                }
            }
            if ( !AddEntitiesOfStaticBatch( scene, resourceGroup, *node, toScene * node->_getFullTransform(), entities, problem ) )
            {
                DestroyTree( scene, hidden );
                return false;
            }
            const Ogre::Node::ChildNodeMap children = node->getChildren();
            for ( Ogre::Node::ChildNodeMap::const_iterator c = children.begin(); c != children.end(); ++c )
                nodes.push_back( static_cast< Ogre::SceneNode* >( *c ) );
        }
        if ( entities.empty() )
        {
            problem = "the scene " + resource + " has no entities";
            decoded = false;
        }
    }
    DestroyTree( scene, hidden );
    return decoded;
}

/*-------------------------------------------------------------------------*/

CORE::CString
InstancedMaterialName( const Ogre::String& name, UInt32 texCoord, bool isDithered, bool isSwaying )
{GUCEF_TRACE;

    return CORE::CString( name.c_str() ) + "/instanced" + CORE::UInt32ToString( texCoord ) + ( isDithered ? "/dither" : "" ) + ( isSwaying ? "/sway" : "" );
}

/*-------------------------------------------------------------------------*/

/** The GUCEF_Transform state of the first pass of a material in the default scheme of the shader generator; NULL when it has none */
const CTransformSubRenderState*
FindTransformState( Ogre::RTShader::ShaderGenerator& generator, const Ogre::Material& material, unsigned short pass )
{GUCEF_TRACE;

    try
    {
        const Ogre::RTShader::RenderState* state = generator.getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, material, pass );
        if ( GUCEF_NULL == state )
            return GUCEF_NULL;
        return static_cast< const CTransformSubRenderState* >( state->getSubRenderState( CTransformSubRenderState::GetTypeName() ) );
    }
    catch ( const Ogre::Exception& )
    {
        // the material has no render state for the scheme
        return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

/** Adds the instanced transform to the render state of every pass of the default scheme technique of a material */
bool
AddInstancedTransform( Ogre::RTShader::ShaderGenerator& generator, Ogre::Material& material, const Ogre::Material* source, UInt32 texCoord, bool isDithered, bool isSwaying )
{GUCEF_TRACE;

    if ( !generator.createShaderBasedTechnique( material, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME ) )
        return false;
    Ogre::Technique* technique = material.getTechnique( (unsigned short) 0 );
    for ( unsigned short pass=0; pass<technique->getNumPasses(); ++pass )
    {
        Ogre::RTShader::RenderState* state = generator.getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, material, pass );
        if ( GUCEF_NULL == state )
            continue;
        CTransformSubRenderState* transform = static_cast< CTransformSubRenderState* >( generator.createSubRenderState( CTransformSubRenderState::GetTypeName() ) );
        const CTransformSubRenderState* own = GUCEF_NULL != source ? FindTransformState( generator, *source, pass ) : GUCEF_NULL;
        if ( GUCEF_NULL != own )
            (*transform) = (*own);
        transform->SetInstanceTexCoord( texCoord );
        if ( isDithered )
            transform->SetLodDither( true );
        if ( isSwaying )
            transform->SetSway( true );
        state->addTemplateSubRenderState( transform );

        // the other states of the script of the source pass (a material graph, its lighting, ...) apply to the clone too
        const Ogre::RTShader::RenderState* sourceState = GUCEF_NULL;
        if ( GUCEF_NULL != own )
        {
            // a source with a GUCEF_Transform state has a render state for the scheme
            sourceState = generator.getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, *source, pass );
        }
        if ( GUCEF_NULL != sourceState )
        {
            const Ogre::RTShader::SubRenderStateList& states = sourceState->getSubRenderStates();
            for ( size_t i=0; i<states.size(); ++i )
            {
                if ( states[ i ]->getType() == CTransformSubRenderState::GetTypeName() )
                    continue;
                Ogre::RTShader::SubRenderState* copy = generator.createSubRenderState( states[ i ]->getType() );
                (*copy) = (*states[ i ]);
                state->addTemplateSubRenderState( copy );
            }
        }
    }
    generator.invalidateMaterial( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, material );
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  A source material with GUCEF_Skinning (CGucefSkinningSubRenderState) is drawn skinned: its instanced shadow caster skins the
 *  position too, with the settings of the source (the normal and tangent are not needed for a shadow)
 */
void
AddCasterSkinning( Ogre::RTShader::ShaderGenerator& generator, const Ogre::Material& source, Ogre::Material& caster )
{GUCEF_TRACE;

    const Ogre::String& skinningType = CGucefSkinningSubRenderState::GetTypeName();
    const Ogre::RTShader::SubRenderState* skinning = GUCEF_NULL;
    try
    {
        const Ogre::RTShader::RenderState* sourceState = generator.getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, source, 0 );
        if ( GUCEF_NULL != sourceState )
            skinning = sourceState->getSubRenderState( skinningType );
    }
    catch ( const Ogre::Exception& )
    {
        // the source has no render state for the scheme
        return;
    }
    if ( GUCEF_NULL == skinning )
        return;
    Ogre::RTShader::RenderState* casterState = generator.getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, caster, 0 );
    if ( GUCEF_NULL == casterState )
        return;
    // the states of the source pass may have been copied to the caster already
    const Ogre::RTShader::SubRenderStateList& states = casterState->getSubRenderStates();
    for ( size_t i=0; i<states.size(); ++i )
    {
        if ( states[ i ]->getType() == skinningType )
        {
            states[ i ]->setParameter( "normals", "false" );
            states[ i ]->setParameter( "tangents", "false" );
            return;
        }
    }
    Ogre::RTShader::SubRenderState* copy = generator.createSubRenderState( skinningType );
    (*copy) = (*skinning);
    copy->setParameter( "normals", "false" );
    copy->setParameter( "tangents", "false" );
    casterState->addTemplateSubRenderState( copy );
}

/*-------------------------------------------------------------------------*/

/** A mask whose opacity takes part in the vertex colours (CVertexColourSubRenderState) casts its shadow with that opacity too */
void
AddCasterVertexOpacity( Ogre::RTShader::ShaderGenerator& generator, const Ogre::Material& source, Ogre::Material& caster )
{GUCEF_TRACE;

    const Ogre::String& type = CVertexColourSubRenderState::GetTypeName();
    try
    {
        const Ogre::RTShader::RenderState* sourceState = generator.getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, source, 0 );
        if ( GUCEF_NULL == sourceState || GUCEF_NULL == sourceState->getSubRenderState( type ) )
            return;
    }
    catch ( const Ogre::Exception& )
    {
        // the source has no render state for the scheme
        return;
    }
    Ogre::RTShader::RenderState* casterState = generator.getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, caster, 0 );
    if ( GUCEF_NULL == casterState )
        return;
    // the states of the source pass may have been copied to the caster already
    const Ogre::RTShader::SubRenderStateList& states = casterState->getSubRenderStates();
    for ( size_t i=0; i<states.size(); ++i )
    {
        if ( states[ i ]->getType() == type )
        {
            static_cast< CVertexColourSubRenderState* >( states[ i ] )->SetAlphaOnly( true );
            return;
        }
    }
    CVertexColourSubRenderState* opacity = static_cast< CVertexColourSubRenderState* >( generator.createSubRenderState( type ) );
    opacity->SetAlphaOnly( true );
    casterState->addTemplateSubRenderState( opacity );
}

/*-------------------------------------------------------------------------*/

/**
 *  The shadow caster material of an instanced material: one pass by CGucefSkinningSubRenderState::SetUpShadowCasterPass() with the
 *  instanced transform, from the shadow caster that the first technique of 'source' names, else from its first pass
 */
Ogre::MaterialPtr
MakeShadowCaster( Ogre::RTShader::ShaderGenerator& generator, const Ogre::Material& source, const Ogre::String& name, const Ogre::String& group,
                  UInt32 texCoord, bool isDithered, bool isSwaying )
{GUCEF_TRACE;

    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    Ogre::MaterialPtr caster = materials.getByName( name, group );
    if ( caster )
        return caster;
    caster = materials.create( name, group );
    Ogre::Pass* pass = caster->getTechnique( 0 )->getPass( 0 );
    Ogre::MaterialPtr ownCaster;
    if ( source.getNumTechniques() > 0 )
        ownCaster = source.getTechnique( 0 )->getShadowCasterMaterial();
    const Ogre::Material& shape = ownCaster ? *ownCaster : source;
    const Ogre::Technique* shapeTechnique = shape.getNumTechniques() > 0 ? shape.getTechnique( 0 ) : GUCEF_NULL;
    const Ogre::Pass* shapePass = GUCEF_NULL != shapeTechnique && shapeTechnique->getNumPasses() > 0 ? shapeTechnique->getPass( 0 ) : GUCEF_NULL;
    CGucefSkinningSubRenderState::SetUpShadowCasterPass( GUCEF_NULL != shapePass ? *shapePass : *pass, *pass );
    caster->load();
    AddInstancedTransform( generator, *caster, &shape, texCoord, isDithered, isSwaying );
    AddCasterVertexOpacity( generator, shape, *caster );
    AddCasterSkinning( generator, source, *caster );
    return caster;
}

/*-------------------------------------------------------------------------*/

/**
 *  The clone of a material that has the instanced transform (GUCEF_Transform) on a texture coordinate: made once, found again
 *  by its name. The state takes the settings of a GUCEF_Transform of the source (shader graph, wind, dither); 'isDithered'
 *  adds the level of detail dither, 'isSwaying' the bend in the wind. The techniques get a shadow caster material with the same transform. 'created' is set
 *  when this call made it, 'casterName' gets the name of the caster.
 */
Ogre::MaterialPtr
GetInstancedMaterial( const Ogre::String& name, const Ogre::String& group, UInt32 texCoord, bool isDithered, bool isSwaying, bool& created,
                      Ogre::String& casterName, CORE::CString& problem )
{GUCEF_TRACE;

    created = false;
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    const Ogre::String instancedName = InstancedMaterialName( name, texCoord, isDithered, isSwaying ).STL_String();
    casterName = instancedName + "/caster";
    Ogre::MaterialPtr existing = materials.getByName( instancedName, group );
    if ( existing )
        return existing;

    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    if ( GUCEF_NULL == generator )
    {
        problem = "the run time shader system is not running, which instanced drawing needs";
        return Ogre::MaterialPtr();
    }
    Ogre::MaterialPtr source = materials.getByName( name, group );
    if ( !source )
    {
        problem = "the material " + CORE::CString( name.c_str() ) + " does not exist";
        return Ogre::MaterialPtr();
    }
    Ogre::MaterialPtr clone = source->clone( instancedName, true, group );
    created = true;

    // what the shader generator made for the original is not valid for the clone; it makes its own
    for ( size_t t=clone->getNumTechniques(); t>0; --t )
    {
        if ( clone->getTechnique( (unsigned short) ( t - 1 ) )->getSchemeName() != Ogre::MaterialManager::DEFAULT_SCHEME_NAME )
            clone->removeTechnique( (unsigned short) ( t - 1 ) );
    }
    generator->cloneShaderBasedTechniques( *source, *clone );
    if ( !AddInstancedTransform( *generator, *clone, source.get(), texCoord, isDithered, isSwaying ) )
    {
        problem = "the material " + CORE::CString( name.c_str() ) + " has no technique that the run time shader system can use";
        return clone;
    }

    // instances cast shadows where they are drawn: the default caster of the scene manager has no instancing
    Ogre::MaterialPtr caster = MakeShadowCaster( *generator, *source, casterName, group, texCoord, isDithered, isSwaying );
    for ( unsigned short t=0; t<clone->getNumTechniques(); ++t )
        clone->getTechnique( t )->setShadowCasterMaterial( caster );
    return clone;
}

/*-------------------------------------------------------------------------*/

/** Whether a submesh of a mesh has a material whose pixels are cut out by their opacity, as leaves are */
bool
HasCutOut( const Ogre::Mesh& mesh )
{GUCEF_TRACE;

    for ( size_t s=0; s<mesh.getNumSubMeshes(); ++s )
    {
        const Ogre::MaterialPtr& material = mesh.getSubMesh( s )->getMaterial();
        if ( !material || 0 == material->getNumTechniques() || 0 == material->getTechnique( (unsigned short) 0 )->getNumPasses() )
            continue;
        const Ogre::Technique* technique = material->getTechnique( (unsigned short) 0 );
        if ( Ogre::CMPF_ALWAYS_PASS != technique->getPass( (unsigned short) 0 )->getAlphaRejectFunction() )
            return true;
        // a material graph cuts out in its own program: its shadow caster has the cut out
        const Ogre::MaterialPtr caster = technique->getShadowCasterMaterial();
        if ( caster && caster->getNumTechniques() > 0 && caster->getTechnique( (unsigned short) 0 )->getNumPasses() > 0 &&
             Ogre::CMPF_ALWAYS_PASS != caster->getTechnique( (unsigned short) 0 )->getPass( (unsigned short) 0 )->getAlphaRejectFunction() )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether a material draws an impostor: the first pass has the sub render state GUCEF_Impostor */
bool
IsImpostor( Ogre::RTShader::ShaderGenerator& generator, const Ogre::Material& material )
{GUCEF_TRACE;

    try
    {
        const Ogre::RTShader::RenderState* state = generator.getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, material, 0 );
        return GUCEF_NULL != state && GUCEF_NULL != state->getSubRenderState( CImpostorSubRenderState::GetTypeName() );
    }
    catch ( const Ogre::Exception& )
    {
        // the material has no render state for the scheme
        return false;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInstanceBatchBuilder::CInstanceBatchBuilder( void )
    : m_cellSize( DefaultCellSize )
    , m_scene( GUCEF_NULL )
    , m_cells()
    , m_builtBatches()
    , m_freeBatchSlots()
    , m_materialNames()
    , m_lodDitherBand( 0.0f )
    , m_isInstancingWanted( true )
    , m_placedEntityCount( 0 )
    , m_batchCount( 0 )
    , m_instanceCount( 0 )
    , m_objectCount( 0 )
    , m_serial( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstanceBatchBuilder::~CInstanceBatchBuilder()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CInstanceBatchBuilder::SetCellSize( Float32 cellSize )
{GUCEF_TRACE;

    if ( cellSize > 0.0f )
        m_cellSize = cellSize;
}

/*-------------------------------------------------------------------------*/

Float32
CInstanceBatchBuilder::GetCellSize( void ) const
{GUCEF_TRACE;

    return m_cellSize;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchBuilder::Build( Ogre::SceneManager& scene, Ogre::SceneNode& parent, const SFX::CInstanceBatchFile::SBatch& batch,
                              const CORE::CString& resourceGroup, CORE::CString& problem, bool canUseEntities )
{GUCEF_TRACE;

    const UInt32 instanceCount = batch.GetInstanceCount();
    if ( 0 == instanceCount )
        return true;
    if ( batch.mesh.IsNULLOrEmpty() )
    {
        problem = "the batch " + batch.name + " names no mesh";
        return false;
    }
    m_scene = &scene;

    const size_t firstCell = m_cells.size();
    try
    {
        TEntityVector entities;
        if ( !CollectEntities( scene, resourceGroup, batch.mesh, entities, problem ) )
            return false;

        if ( canUseEntities )
        {
            const Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
            if ( !m_isInstancingWanted || GUCEF_NULL == renderSystem || !renderSystem->getCapabilities()->hasCapability( Ogre::RSC_VERTEX_BUFFER_INSTANCE_DATA ) ||
                 NeedsEntities( entities, batch, resourceGroup ) )
            {
                SBuiltBatch placed;
                SCell made;
                made.hasEntities = true;
                made.node = parent.createChildSceneNode( Ogre::Vector3( (Ogre::Real) batch.origin[ 0 ], (Ogre::Real) batch.origin[ 1 ], (Ogre::Real) batch.origin[ 2 ] ) );
                made.batch = NoBatch;
                m_cells.push_back( made );
                m_placedEntityCount += PlaceEntities( scene, *made.node, entities, batch, resourceGroup, placed.materials );
                for ( size_t e=0; e<entities.size(); ++e )
                {
                    placed.meshes.push_back( entities[ e ].mesh );
                    placed.rows.insert( placed.rows.end(), entities[ e ].rows, entities[ e ].rows + 12 );
                }
                m_cells.back().batch = AddBuiltBatch( placed, parent, batch );
                return true;
            }
        }

        // the materials of every entity, with the batch replacing them per slot
        Ogre::RTShader::ShaderGenerator& generator = Ogre::RTShader::ShaderGenerator::getSingleton();
        GUCEF::vector< CInstancedCellRenderable::TMaterialVector > materialsOfEntity( entities.size() );
        GUCEF::vector< CInstancedCellRenderable::TMaterialVectorVector > levelMaterialsOfEntity( entities.size() );
        // of a mesh with levels that are meshes of their own: the level that casts the shadows and the impostor
        CInstanceCellPartition::TIndexVector shadowLevelOfEntity( entities.size(), CInstancedCellRenderable::NoShadowLevel );
        CInstanceCellPartition::TIndexVector impostorOfEntity( entities.size(), CInstancedCellRenderable::NoShadowLevel );
        size_t slot = 0;
        for ( size_t e=0; e<entities.size(); ++e )
        {
            UInt32 texCoord = 0;
            if ( !CInstancedCellRenderable::GetInstanceTexCoord( *entities[ e ].mesh, texCoord ) )
            {
                problem = "the mesh " + CORE::CString( entities[ e ].mesh->getName().c_str() ) + " uses too many texture coordinate sets to have the instance matrix beside them";
                return false;
            }
            // levels that are meshes of their own cross-fade, and a tree bends in the wind
            const bool hasLevelMeshes = entities[ e ].mesh->hasManualLodLevel();
            const bool isDithered = m_lodDitherBand > 0.0f || hasLevelMeshes;
            const bool isSwaying = hasLevelMeshes && HasCutOut( *entities[ e ].mesh );
            for ( size_t s=0; s<entities[ e ].materialNames.size(); ++s, ++slot )
            {
                Ogre::String name = entities[ e ].materialNames[ s ];
                Ogre::String group = entities[ e ].materialGroups[ s ];
                if ( slot < batch.materials.size() && !batch.materials[ slot ].IsNULLOrEmpty() )
                {
                    name = batch.materials[ slot ].STL_String();
                    group = resourceGroup.STL_String();
                }
                const Ogre::MaterialPtr& own = entities[ e ].mesh->getSubMesh( s )->getMaterial();
                const Ogre::MaterialPtr adapted = own ? CSubMeshMaterials::Adapt( Ogre::MaterialManager::getSingleton().getByName( name, group ), *own ) : Ogre::MaterialPtr();
                if ( adapted )
                    name = adapted->getName();
                const Ogre::MaterialPtr material = MakeInstanced( name, group, texCoord, isDithered, isSwaying, problem );
                if ( !material )
                    return false;
                materialsOfEntity[ e ].push_back( material );
            }
            if ( !hasLevelMeshes )
                continue;
            const UInt32 levels = (UInt32) entities[ e ].mesh->getNumLodLevels();
            levelMaterialsOfEntity[ e ].resize( levels );
            for ( UInt32 lod=1; lod<levels; ++lod )
            {
                const Ogre::MeshLodUsage& usage = entities[ e ].mesh->getLodLevel( (unsigned short) lod );
                bool isImpostor = false;
                for ( size_t s=0; !usage.manualName.empty() && usage.manualMesh && s<usage.manualMesh->getNumSubMeshes(); ++s )
                {
                    const Ogre::MaterialPtr& own = usage.manualMesh->getSubMesh( s )->getMaterial();
                    if ( !own )
                        break;
                    isImpostor = isImpostor || IsImpostor( generator, *own );
                    const Ogre::MaterialPtr material = MakeInstanced( own->getName(), own->getGroup(), texCoord, isDithered, isSwaying, problem );
                    if ( !material )
                        return false;
                    levelMaterialsOfEntity[ e ][ lod ].push_back( material );
                }
                if ( isImpostor )
                    impostorOfEntity[ e ] = lod;
                else
                    shadowLevelOfEntity[ e ] = lod;
            }
            // leaves cast the shadow of their last level with a shape, whatever level is seen; other meshes that of the level that is seen
            if ( !isSwaying )
                shadowLevelOfEntity[ e ] = CInstancedCellRenderable::NoShadowLevel;
            else
            if ( CInstancedCellRenderable::NoShadowLevel == shadowLevelOfEntity[ e ] )
                shadowLevelOfEntity[ e ] = 0;
        }

        // the dither band of the objects: that of the builder, else the default band when a source material asks for the dither
        GUCEF::vector< Float32 > bandOfEntity( entities.size(), m_lodDitherBand );
        for ( size_t e=0; e<entities.size(); ++e )
        {
            if ( 0.0f == bandOfEntity[ e ] && entities[ e ].mesh->hasManualLodLevel() )
                bandOfEntity[ e ] = CInstancedCellRenderable::DefaultLevelMeshDitherBand;
            for ( size_t m=0; m<materialsOfEntity[ e ].size() && 0.0f == bandOfEntity[ e ]; ++m )
            {
                const CTransformSubRenderState* own = FindTransformState( generator, *materialsOfEntity[ e ][ m ], 0 );
                if ( GUCEF_NULL != own && own->IsLodDithered() )
                    bandOfEntity[ e ] = CInstancedCellRenderable::DefaultLodDitherBand;
            }
        }

        const UInt32 batchIndex = !m_freeBatchSlots.empty() ? m_freeBatchSlots.back() : (UInt32) m_builtBatches.size();
        CInstanceCellPartition::TCellMap cells;
        CInstanceCellPartition::SortIntoCells( batch, m_cellSize, cells );
        GUCEF::vector< Float32 > rows;
        CInstanceCellPartition::TCellMap::const_iterator cell = cells.begin();
        while ( cell != cells.end() )
        {
            const CInstanceCellPartition::TIndexVector& indices = cell->second;
            Float32 centre[ 3 ];
            CInstanceCellPartition::GetCellCentre( cell->first, m_cellSize, centre );

            rows.resize( indices.size() * 12 );
            for ( size_t n=0; n<indices.size(); ++n )
            {
                const Float32* t = &batch.transforms[ (size_t) indices[ n ] * SFX::CInstanceBatchFile::FloatsPerInstance ];
                const Float32 relative[ 3 ] = { t[ 0 ] - centre[ 0 ], t[ 1 ] - centre[ 1 ], t[ 2 ] - centre[ 2 ] };
                CInstanceCellPartition::MakeRows( relative, t + 3, t + 7, &rows[ n * 12 ] );
            }

            SCell made;
            made.batch = batchIndex;
            made.hasEntities = false;
            made.instances = indices;
            made.node = parent.createChildSceneNode( Ogre::Vector3( (Ogre::Real) ( batch.origin[ 0 ] + centre[ 0 ] ),
                                                                    (Ogre::Real) ( batch.origin[ 1 ] + centre[ 1 ] ),
                                                                    (Ogre::Real) ( batch.origin[ 2 ] + centre[ 2 ] ) ) );
            for ( size_t e=0; e<entities.size(); ++e )
            {
                Float32 boundsMin[ 3 ], boundsMax[ 3 ];
                CInstanceCellPartition::ComputeCellBounds( batch, indices, centre, entities[ e ].mesh->getBoundingSphereRadius(), entities[ e ].rows, boundsMin, boundsMax );
                CInstancedCellRenderable* object = OGRE_NEW CInstancedCellRenderable( ( "GucefInstancedCell/" + CORE::UInt32ToString( m_serial++ ) ).STL_String() );
                if ( !object->Initialize( entities[ e ].mesh, materialsOfEntity[ e ], levelMaterialsOfEntity[ e ], shadowLevelOfEntity[ e ], entities[ e ].rows, &rows[ 0 ], (UInt32) indices.size(),
                                          boundsMin, boundsMax, batch.visibleFrom, batch.visibleTo, problem ) )
                {
                    OGRE_DELETE object;
                    m_cells.push_back( made );
                    ForgetCells( firstCell );
                    return false;
                }
                object->_notifyManager( &scene );
                object->setCastShadows( batch.castShadows );
                object->SetLodDitherBand( bandOfEntity[ e ] );
                if ( entities[ e ].mesh->hasManualLodLevel() && HasCutOut( *entities[ e ].mesh ) )
                    object->SetSway( TreeSway, impostorOfEntity[ e ] );
                made.node->attachObject( object );
                made.objects.push_back( object );
                ++m_objectCount;
            }
            m_cells.push_back( made );
            ++cell;
        }
        SBuiltBatch built;
        built.materials = materialsOfEntity;
        for ( size_t e=0; e<entities.size(); ++e )
        {
            built.meshes.push_back( entities[ e ].mesh );
            for ( UInt32 i=0; i<12; ++i )
                built.rows.push_back( entities[ e ].rows[ i ] );
        }
        AddBuiltBatch( built, parent, batch );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the batch " + batch.name + " cannot be built: " + CORE::CString( e.getDescription().c_str() );
        ForgetCells( firstCell );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
CInstanceBatchBuilder::MakeInstanced( const Ogre::String& name, const Ogre::String& group, UInt32 texCoord, bool isDithered, bool isSwaying, CORE::CString& problem )
{GUCEF_TRACE;

    bool created = false;
    Ogre::String casterName;
    CORE::CString failure;
    const Ogre::MaterialPtr material = GetInstancedMaterial( name, group, texCoord, isDithered, isSwaying, created, casterName, failure );
    if ( created )
    {
        m_materialNames.push_back( InstancedMaterialName( name, texCoord, isDithered, isSwaying ) + "|" + CORE::CString( group.c_str() ) );
        m_materialNames.push_back( CORE::CString( casterName.c_str() ) + "|" + CORE::CString( group.c_str() ) );
    }
    if ( failure.IsNULLOrEmpty() )
        return material;
    problem = failure;
    return Ogre::MaterialPtr();
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchBuilder::LoadBatchFile( const CORE::CString& resourceGroup, const CORE::CString& resourceName, SFX::CInstanceBatchFile& file, CORE::CString& problem )
{GUCEF_TRACE;

    try
    {
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( resourceName.STL_String(), resourceGroup.STL_String() );
        const Ogre::String content = stream->getAsString();
        CORE::CDynamicBuffer buffer;
        if ( !content.empty() && content.size() != buffer.Append( content.data(), (UInt32) content.size() ) )
        {
            problem = "the file " + resourceName + " is too large";
            return false;
        }
        CORE::CDynamicBufferAccess access( buffer );
        if ( !file.Load( access, problem ) )
        {
            problem = "the file " + resourceName + ": " + problem;
            return false;
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the file " + resourceName + " cannot be read: " + CORE::CString( e.getDescription().c_str() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchBuilder::BuildFromSceneNodes( Ogre::SceneManager& scene, Ogre::SceneNode& root, const CORE::CString& resourceGroup, CORE::CString& problem,
                                            TPrepareResourceCallback prepare, void* userData )
{GUCEF_TRACE;

    // the nodes first: building adds nodes below them
    GUCEF::vector< Ogre::SceneNode* > nodes( 1, &root );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const Ogre::Node::ChildNodeMap children = nodes[ n ]->getChildren();
        for ( Ogre::Node::ChildNodeMap::const_iterator c = children.begin(); c != children.end(); ++c )
            nodes.push_back( static_cast< Ogre::SceneNode* >( *c ) );
    }

    CORE::CString::StringVector fileNames;
    GUCEF::vector< SFX::CInstanceBatchFile* > files;
    UInt32 built = 0;
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const Ogre::UserObjectBindings& bindings = nodes[ n ]->getUserObjectBindings();
        const Ogre::Any& fileAny = bindings.getUserAny( "instanceBatchFile" );
        const Ogre::String* fileName = fileAny.has_value() ? Ogre::any_cast< Ogre::String >( &fileAny ) : GUCEF_NULL;
        if ( GUCEF_NULL == fileName || fileName->empty() )
            continue;
        const Ogre::Any& indexAny = bindings.getUserAny( "instanceBatch" );
        const int* indexValue = indexAny.has_value() ? Ogre::any_cast< int >( &indexAny ) : GUCEF_NULL;
        const UInt32 index = GUCEF_NULL != indexValue && *indexValue > 0 ? (UInt32) *indexValue : 0;

        SFX::CInstanceBatchFile* file = GUCEF_NULL;
        for ( size_t f=0; f<fileNames.size(); ++f )
        {
            if ( fileNames[ f ] == fileName->c_str() )
                file = files[ f ];
        }
        CORE::CString failure;
        if ( GUCEF_NULL == file )
        {
            file = GUCEF_NEW SFX::CInstanceBatchFile();
            fileNames.push_back( fileName->c_str() );
            files.push_back( file );
            if ( !LoadBatchFile( resourceGroup, fileName->c_str(), *file, failure ) )
            {
                file->batches.clear();
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CInstanceBatchBuilder: " << failure );
                if ( problem.IsNULLOrEmpty() )
                    problem = failure;
                continue;
            }
        }
        if ( index >= file->batches.size() )
        {
            if ( !file->batches.empty() )
            {
                failure = "the file " + CORE::CString( fileName->c_str() ) + " has no batch " + CORE::UInt32ToString( index );
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CInstanceBatchBuilder: " << failure );
                if ( problem.IsNULLOrEmpty() )
                    problem = failure;
            }
            continue;
        }
        const SFX::CInstanceBatchFile::SBatch& batch = file->batches[ index ];
        if ( GUCEF_NULL != prepare && !batch.mesh.IsNULLOrEmpty() )
            prepare( resourceGroup, batch.mesh, userData );
        if ( Build( scene, *nodes[ n ], batch, resourceGroup, failure, GetNodeFlag( *nodes[ n ], "instanceBatchStatic" ) ) )
            ++built;
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CInstanceBatchBuilder: " << failure );
            if ( problem.IsNULLOrEmpty() )
                problem = failure;
        }
    }
    for ( size_t f=0; f<files.size(); ++f )
        GUCEF_DELETE files[ f ];
    return built;
}

/*-------------------------------------------------------------------------*/

void
CInstanceBatchBuilder::Clear( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_scene && GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        for ( size_t c=0; c<m_cells.size(); ++c )
        {
            DestroyCell( m_cells[ c ] );
        }
        Ogre::MaterialManager* materials = Ogre::MaterialManager::getSingletonPtr();
        Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
        for ( size_t m=0; m<m_materialNames.size() && GUCEF_NULL != materials; ++m )
        {
            const Int32 bar = m_materialNames[ m ].HasChar( '|', false );
            if ( bar < 0 )
                continue;
            const Ogre::String name = m_materialNames[ m ].SubstrFromRange( 0, (UInt32) bar ).STL_String();
            const Ogre::String group = m_materialNames[ m ].SubstrFromRange( (UInt32) bar + 1, m_materialNames[ m ].Length() ).STL_String();
            try
            {
                if ( GUCEF_NULL != generator )
                    generator->removeAllShaderBasedTechniques( name, group );
                materials->remove( name, group );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CInstanceBatchBuilder: The material " << name.c_str() << " cannot be removed: " << e.getDescription().c_str() );
            }
        }
    }
    m_cells.clear();
    m_builtBatches.clear();
    m_freeBatchSlots.clear();
    m_materialNames.clear();
    m_scene = GUCEF_NULL;
    m_batchCount = 0;
    m_instanceCount = 0;
    m_objectCount = 0;
    m_placedEntityCount = 0;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchBuilder::ReleaseBatch( UInt32 batchIndex )
{GUCEF_TRACE;

    if ( batchIndex >= m_builtBatches.size() || GUCEF_NULL == m_builtBatches[ batchIndex ].parent )
        return false;

    const bool isSceneAlive = GUCEF_NULL != m_scene && GUCEF_NULL != Ogre::Root::getSingletonPtr();
    UInt32 released = 0;
    size_t kept = 0;
    for ( size_t c=0; c<m_cells.size(); ++c )
    {
        SCell& cell = m_cells[ c ];
        if ( cell.batch != batchIndex )
        {
            if ( kept != c )
                m_cells[ kept ] = cell;
            ++kept;
            continue;
        }
        if ( isSceneAlive )
        {
            DestroyCell( cell );
        }
        released += (UInt32) cell.objects.size();
    }
    m_cells.resize( kept );

    m_instanceCount -= m_builtBatches[ batchIndex ].batch.GetInstanceCount();
    m_objectCount -= released;
    --m_batchCount;
    m_builtBatches[ batchIndex ] = SBuiltBatch();
    m_freeBatchSlots.push_back( batchIndex );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchBuilder::GetBatchCount( void ) const
{GUCEF_TRACE;

    return m_batchCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchBuilder::GetCellCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_cells.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchBuilder::GetInstanceCount( void ) const
{GUCEF_TRACE;

    return m_instanceCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchBuilder::GetObjectCount( void ) const
{GUCEF_TRACE;

    return m_objectCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchBuilder::GetBuiltBatchCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_builtBatches.size();
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchBuilder::GetBuiltBatch( UInt32 batchIndex, Ogre::SceneNode*& parent, const SFX::CInstanceBatchFile::SBatch*& batch ) const
{GUCEF_TRACE;

    if ( batchIndex >= m_builtBatches.size() || GUCEF_NULL == m_builtBatches[ batchIndex ].parent )
        return false;
    parent = m_builtBatches[ batchIndex ].parent;
    batch = &m_builtBatches[ batchIndex ].batch;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchBuilder::GetBuiltEntityCount( UInt32 batchIndex ) const
{GUCEF_TRACE;

    return batchIndex < m_builtBatches.size() ? (UInt32) m_builtBatches[ batchIndex ].meshes.size() : 0;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchBuilder::GetBuiltEntity( UInt32 batchIndex, UInt32 entityIndex, Ogre::MeshPtr& mesh, Float32 rows[ 12 ],
                                       GUCEF::vector< Ogre::MaterialPtr >& materials ) const
{GUCEF_TRACE;

    if ( batchIndex >= m_builtBatches.size() || entityIndex >= m_builtBatches[ batchIndex ].meshes.size() )
        return false;
    const SBuiltBatch& built = m_builtBatches[ batchIndex ];
    mesh = built.meshes[ entityIndex ];
    for ( UInt32 i=0; i<12; ++i )
        rows[ i ] = built.rows[ entityIndex * 12 + i ];
    materials = built.materials[ entityIndex ];
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchBuilder::AddBuiltBatch( SBuiltBatch& built, Ogre::SceneNode& parent, const SFX::CInstanceBatchFile::SBatch& batch )
{GUCEF_TRACE;

    built.parent = &parent;
    built.batch = batch;
    ++m_batchCount;
    m_instanceCount += batch.GetInstanceCount();
    if ( m_freeBatchSlots.empty() )
    {
        m_builtBatches.push_back( built );
        return (UInt32) m_builtBatches.size() - 1;
    }
    const UInt32 slot = m_freeBatchSlots.back();
    m_freeBatchSlots.pop_back();
    m_builtBatches[ slot ] = built;
    return slot;
}

/*-------------------------------------------------------------------------*/

void
CInstanceBatchBuilder::DestroyCell( SCell& cell )
{GUCEF_TRACE;

    if ( cell.hasEntities )
    {
        const size_t children = cell.node->numChildren();
        for ( size_t i=0; i<children; ++i )
            m_placedEntityCount -= (UInt32) cell.node->getChild( i )->numChildren();
        DestroyTree( *m_scene, cell.node );
        return;
    }
    for ( size_t o=0; o<cell.objects.size(); ++o )
    {
        cell.node->detachObject( cell.objects[ o ] );
        OGRE_DELETE cell.objects[ o ];
    }
    m_scene->destroySceneNode( cell.node );
}

/*-------------------------------------------------------------------------*/

void
CInstanceBatchBuilder::SetInstancingWanted( bool wanted )
{GUCEF_TRACE;

    m_isInstancingWanted = wanted;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchBuilder::IsInstancingWanted( void ) const
{GUCEF_TRACE;

    return m_isInstancingWanted;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchBuilder::GetPlacedEntityCount( void ) const
{GUCEF_TRACE;

    return m_placedEntityCount;
}

/*-------------------------------------------------------------------------*/

void
CInstanceBatchBuilder::ForgetCells( size_t firstCell )
{GUCEF_TRACE;

    // the cells of a batch that failed stay in the scene until Clear() but belong to no built batch
    for ( size_t c=firstCell; c<m_cells.size(); ++c )
        m_cells[ c ].batch = NoBatch;
}

/*-------------------------------------------------------------------------*/

void
CInstanceBatchBuilder::SetLodDitherBand( Float32 band )
{GUCEF_TRACE;

    m_lodDitherBand = band > 0.0f ? band : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CInstanceBatchBuilder::GetLodDitherBand( void ) const
{GUCEF_TRACE;

    return m_lodDitherBand;
}

/*-------------------------------------------------------------------------*/

Int32
CInstanceBatchBuilder::FindBuiltBatch( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<m_builtBatches.size(); ++b )
    {
        if ( GUCEF_NULL != m_builtBatches[ b ].parent && m_builtBatches[ b ].batch.name == name )
            return (Int32) b;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceBatchBuilder::GetBuiltObjectCount( UInt32 batchIndex ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t c=0; c<m_cells.size(); ++c )
    {
        if ( m_cells[ c ].batch == batchIndex )
            count += (UInt32) m_cells[ c ].objects.size();
    }
    return count;
}

/*-------------------------------------------------------------------------*/

CInstancedCellRenderable*
CInstanceBatchBuilder::GetBuiltObject( UInt32 batchIndex, UInt32 objectIndex, const CInstanceCellPartition::TIndexVector*& instances ) const
{GUCEF_TRACE;

    UInt32 index = objectIndex;
    for ( size_t c=0; c<m_cells.size(); ++c )
    {
        const SCell& cell = m_cells[ c ];
        if ( cell.batch != batchIndex )
            continue;
        if ( index < cell.objects.size() )
        {
            instances = &cell.instances;
            return cell.objects[ index ];
        }
        index -= (UInt32) cell.objects.size();
    }
    instances = GUCEF_NULL;
    return GUCEF_NULL;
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
