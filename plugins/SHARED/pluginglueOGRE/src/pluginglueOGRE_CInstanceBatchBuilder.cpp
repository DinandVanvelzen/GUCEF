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

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#include "pluginglueOGRE_CInstanceCellPartition.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#include "pluginglueOGRE_CInstancedCellRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEDCELLRENDERABLE_H ? */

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
    bool decoded = false;
    try
    {
        Ogre::DataStreamPtr stream = groups.openResource( resource.STL_String(), resourceGroup.STL_String() );
        groups.setWorldResourceGroupName( resourceGroup.STL_String() );
        Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( hidden ) );
        decoded = true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the scene " + resource + " cannot be loaded: " + CORE::CString( e.getDescription().c_str() );
    }
    groups.setWorldResourceGroupName( previousWorldGroup );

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
InstancedMaterialName( const Ogre::String& name, UInt32 texCoord )
{GUCEF_TRACE;

    return CORE::CString( name.c_str() ) + "/instanced" + CORE::UInt32ToString( texCoord );
}

/*-------------------------------------------------------------------------*/

/**
 *  The clone of a material that has the instanced transform stage of the run time shader system on a texture coordinate:
 *  made once, found again by its name. 'created' is set when this call made it.
 */
Ogre::MaterialPtr
GetInstancedMaterial( const Ogre::String& name, const Ogre::String& group, UInt32 texCoord, bool& created, CORE::CString& problem )
{GUCEF_TRACE;

    created = false;
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    const Ogre::String instancedName = InstancedMaterialName( name, texCoord ).STL_String();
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
    if ( !generator->createShaderBasedTechnique( *clone, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME ) )
    {
        problem = "the material " + CORE::CString( name.c_str() ) + " has no technique that the run time shader system can use";
        return clone;
    }
    Ogre::Technique* technique = clone->getTechnique( (unsigned short) 0 );
    for ( unsigned short pass=0; pass<technique->getNumPasses(); ++pass )
    {
        Ogre::RTShader::RenderState* state = generator->getRenderState( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, *clone, pass );
        if ( GUCEF_NULL == state )
            continue;
        Ogre::RTShader::SubRenderState* transform = generator->createSubRenderState( "FFP_Transform" );
        transform->setParameter( "instanced", Ogre::StringConverter::toString( texCoord ) );
        state->addTemplateSubRenderState( transform );
    }
    generator->invalidateMaterial( Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME, *clone );
    return clone;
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
    , m_materialNames()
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
CInstanceBatchBuilder::Build( Ogre::SceneManager& scene, Ogre::SceneNode& parent, const CInstanceBatchFile::SBatch& batch,
                              const CORE::CString& resourceGroup, CORE::CString& problem )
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

    try
    {
        TEntityVector entities;
        if ( !CollectEntities( scene, resourceGroup, batch.mesh, entities, problem ) )
            return false;

        // the materials of every entity, with the batch replacing them per slot
        GUCEF::vector< CInstancedCellRenderable::TMaterialVector > materialsOfEntity( entities.size() );
        size_t slot = 0;
        for ( size_t e=0; e<entities.size(); ++e )
        {
            UInt32 texCoord = 0;
            if ( !CInstancedCellRenderable::GetInstanceTexCoord( *entities[ e ].mesh, texCoord ) )
            {
                problem = "the mesh " + CORE::CString( entities[ e ].mesh->getName().c_str() ) + " uses too many texture coordinate sets to have the instance matrix beside them";
                return false;
            }
            for ( size_t s=0; s<entities[ e ].materialNames.size(); ++s, ++slot )
            {
                Ogre::String name = entities[ e ].materialNames[ s ];
                Ogre::String group = entities[ e ].materialGroups[ s ];
                if ( slot < batch.materials.size() && !batch.materials[ slot ].IsNULLOrEmpty() )
                {
                    name = batch.materials[ slot ].STL_String();
                    group = resourceGroup.STL_String();
                }
                bool created = false;
                Ogre::MaterialPtr material = GetInstancedMaterial( name, group, texCoord, created, problem );
                if ( created )
                    m_materialNames.push_back( InstancedMaterialName( name, texCoord ) + "|" + CORE::CString( group.c_str() ) );
                if ( !material )
                    return false;
                if ( !problem.IsNULLOrEmpty() )
                    return false;
                materialsOfEntity[ e ].push_back( material );
            }
        }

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
                const Float32* t = &batch.transforms[ (size_t) indices[ n ] * CInstanceBatchFile::FloatsPerInstance ];
                const Float32 relative[ 3 ] = { t[ 0 ] - centre[ 0 ], t[ 1 ] - centre[ 1 ], t[ 2 ] - centre[ 2 ] };
                CInstanceCellPartition::MakeRows( relative, t + 3, t + 7, &rows[ n * 12 ] );
            }

            SCell made;
            made.node = parent.createChildSceneNode( Ogre::Vector3( (Ogre::Real) ( batch.origin[ 0 ] + centre[ 0 ] ),
                                                                    (Ogre::Real) ( batch.origin[ 1 ] + centre[ 1 ] ),
                                                                    (Ogre::Real) ( batch.origin[ 2 ] + centre[ 2 ] ) ) );
            for ( size_t e=0; e<entities.size(); ++e )
            {
                Float32 boundsMin[ 3 ], boundsMax[ 3 ];
                CInstanceCellPartition::ComputeCellBounds( batch, indices, centre, entities[ e ].mesh->getBoundingSphereRadius(), entities[ e ].rows, boundsMin, boundsMax );
                CInstancedCellRenderable* object = GUCEF_NEW CInstancedCellRenderable( ( "GucefInstancedCell/" + CORE::UInt32ToString( m_serial++ ) ).STL_String() );
                if ( !object->Initialize( entities[ e ].mesh, materialsOfEntity[ e ], entities[ e ].rows, &rows[ 0 ], (UInt32) indices.size(),
                                          boundsMin, boundsMax, batch.visibleFrom, batch.visibleTo, problem ) )
                {
                    delete object;
                    m_cells.push_back( made );
                    return false;
                }
                object->_notifyManager( &scene );
                object->setCastShadows( batch.castShadows );
                made.node->attachObject( object );
                made.objects.push_back( object );
                ++m_objectCount;
            }
            m_cells.push_back( made );
            ++cell;
        }
        ++m_batchCount;
        m_instanceCount += instanceCount;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the batch " + batch.name + " cannot be built: " + CORE::CString( e.getDescription().c_str() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CInstanceBatchBuilder::LoadBatchFile( const CORE::CString& resourceGroup, const CORE::CString& resourceName, CInstanceBatchFile& file, CORE::CString& problem )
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
    GUCEF::vector< CInstanceBatchFile* > files;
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

        CInstanceBatchFile* file = GUCEF_NULL;
        for ( size_t f=0; f<fileNames.size(); ++f )
        {
            if ( fileNames[ f ] == fileName->c_str() )
                file = files[ f ];
        }
        CORE::CString failure;
        if ( GUCEF_NULL == file )
        {
            file = GUCEF_NEW CInstanceBatchFile();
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
        const CInstanceBatchFile::SBatch& batch = file->batches[ index ];
        if ( GUCEF_NULL != prepare && !batch.mesh.IsNULLOrEmpty() )
            prepare( resourceGroup, batch.mesh, userData );
        if ( Build( scene, *nodes[ n ], batch, resourceGroup, failure ) )
            ++built;
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CInstanceBatchBuilder: " << failure );
            if ( problem.IsNULLOrEmpty() )
                problem = failure;
        }
    }
    for ( size_t f=0; f<files.size(); ++f )
        delete files[ f ];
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
            SCell& cell = m_cells[ c ];
            for ( size_t o=0; o<cell.objects.size(); ++o )
            {
                cell.node->detachObject( cell.objects[ o ] );
                delete cell.objects[ o ];
            }
            m_scene->destroySceneNode( cell.node );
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
    m_materialNames.clear();
    m_scene = GUCEF_NULL;
    m_batchCount = 0;
    m_instanceCount = 0;
    m_objectCount = 0;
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
