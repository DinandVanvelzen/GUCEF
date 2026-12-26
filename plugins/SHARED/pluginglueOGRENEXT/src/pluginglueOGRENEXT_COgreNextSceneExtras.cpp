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

#include "OgreAnimation.h"
#include "OgreAnimationState.h"
#include "OgreAnimationTrack.h"
#include "OgreDecal.h"
#include "OgreItem.h"
#include "OgreKeyFrame.h"
#include "OgreLight.h"
#include "OgreMesh.h"
#include "OgreMesh2.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreParticleEmitter.h"
#include "OgreParticleSystem.h"
#include "OgreParticleSystemManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRENEXT_CIOgreNextSceneImporter.h"
#include "pluginglueOGRENEXT_COgreNextDecals.h"
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#include "pluginglueOGRENEXT_COgreNextParticleStepping.h"
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"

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

const char* const SceneExtension = ".scene.json";
const char* const ExtrasExtension = ".scene.gucef.json";

/** Blended objects of the v1 kind, which particle systems are drawn as */
const Ogre::uint8 ParticleQueueGroup = 230;

/** The way of the top of a tree in a wind of strength 1, as a part of its height */
static const Float32 TreeSway = 0.02f;

/** The bits of an object that OgreNext keeps with the visibility flags of the application: shown, casts shadows */
Ogre::uint32
GetRawVisibilityFlags( Ogre::MovableObject& object )
{GUCEF_TRACE;

    const Ogre::ObjectData& data = object._getObjectData();
    return data.mVisibilityFlags[ data.mIndex ];
}

void
SetRawVisibilityFlags( Ogre::MovableObject& object, Ogre::uint32 flags )
{GUCEF_TRACE;

    Ogre::ObjectData& data = object._getObjectData();
    data.mVisibilityFlags[ data.mIndex ] = flags;
}

void
CollectNodes( Ogre::SceneNode& node, GUCEF::map< CORE::CString, Ogre::SceneNode* >& nodes )
{GUCEF_TRACE;

    for ( size_t c=0; c<node.numChildren(); ++c )
    {
        Ogre::SceneNode* child = static_cast< Ogre::SceneNode* >( node.getChild( c ) );
        nodes.insert( std::make_pair( CORE::CString( child->getName().c_str() ), child ) );
        CollectNodes( *child, nodes );
    }
}

void
CollectItems( Ogre::SceneNode& node, GUCEF::vector< Ogre::Item* >& items )
{GUCEF_TRACE;

    for ( size_t i=0; i<node.numAttachedObjects(); ++i )
    {
        Ogre::Item* item = dynamic_cast< Ogre::Item* >( node.getAttachedObject( i ) );
        if ( GUCEF_NULL != item )
            items.push_back( item );
    }
}

/** Whether a node has objects or nodes of its own. Decals are none: a cooked scene has the decal of a node in a node below it */
bool
HasOwnContent( Ogre::SceneNode& node )
{GUCEF_TRACE;

    for ( size_t i=0; i<node.numAttachedObjects(); ++i )
        if ( Ogre::DecalFactory::FACTORY_TYPE_NAME != node.getAttachedObject( i )->getMovableType() )
            return true;
    for ( size_t c=0; c<node.numChildren(); ++c )
    {
        Ogre::SceneNode* child = static_cast< Ogre::SceneNode* >( node.getChild( c ) );
        if ( 0 == child->numAttachedObjects() || HasOwnContent( *child ) )
            return true;
    }
    return false;
}

/** A node that moves is no static one, nor is what hangs below it */
void
MakeDynamic( Ogre::SceneNode& node )
{GUCEF_TRACE;

    for ( size_t c=0; c<node.numChildren(); ++c )
        MakeDynamic( *static_cast< Ogre::SceneNode* >( node.getChild( c ) ) );
    if ( node.isStatic() )
        node.setStatic( false );
}

/** The numbers of an array; the values stay for an array that is not there or is shorter */
void
ReadFloats( const CORE::CDataNode& description, const char* name, Float32* values, UInt32 count )
{GUCEF_TRACE;

    const CORE::CDataNode* list = description.FindChild( name );
    if ( GUCEF_NULL == list || (UInt32) list->GetNrOfDirectChildNodes() != count )
        return;
    for ( const CORE::CDataNode* value = list->GetFirstChild(); GUCEF_NULL != value; value = value->GetNext(), ++values )
        *values = value->GetValue().AsFloat32();
}

Ogre::Item*
CopyItem( Ogre::SceneManager& sceneManager, const Ogre::Item& source, Ogre::SceneMemoryMgrTypes type )
{GUCEF_TRACE;

    Ogre::Item* item = sceneManager.createItem( source.getMesh(), type );
    for ( size_t s=0; s<source.getNumSubItems(); ++s )
    {
        const Ogre::SubItem* from = source.getSubItem( s );
        Ogre::SubItem* to = item->getSubItem( s );
        if ( GUCEF_NULL != from->getDatablock() )
            to->setDatablock( from->getDatablock() );
        to->setRenderQueueSubGroup( from->getRenderQueueSubGroup() );
        to->mCustomParameter = from->mCustomParameter;
    }
    return item;
}

Ogre::Light*
CopyLight( Ogre::SceneManager& sceneManager, const Ogre::Light& source )
{GUCEF_TRACE;

    Ogre::Light* light = sceneManager.createLight();
    light->setType( source.getType() );
    light->setDiffuseColour( source.getDiffuseColour() );
    light->setSpecularColour( source.getSpecularColour() );
    light->setPowerScale( source.getPowerScale() );
    light->setAttenuation( source.getAttenuationRange(), source.getAttenuationConstant(), source.getAttenuationLinear(), source.getAttenuationQuadric() );
    light->setSpotlightInnerAngle( source.getSpotlightInnerAngle() );
    light->setSpotlightOuterAngle( source.getSpotlightOuterAngle() );
    light->setSpotlightFalloff( source.getSpotlightFalloff() );
    light->setSpotlightNearClipDistance( source.getSpotlightNearClipDistance() );
    light->setAffectParentNode( source.getAffectParentNode() );
    light->setDoubleSided( source.getDoubleSided() );
    light->setRectSize( source.getRectSize() );
    if ( source._getOwnShadowFarDistance() )
        light->setShadowFarDistance( source.getShadowFarDistance() );
    light->setShadowNearClipDistance( source.getShadowNearClipDistance() );
    light->setShadowFarClipDistance( source.getShadowFarClipDistance() );
    light->mTextureLightMaskIdx = source.mTextureLightMaskIdx;
    return light;
}

}

/*-------------------------------------------------------------------------*/

/** A scene file with its document, and for a prefab the import that its instances are copies of */
class COgreNextSceneExtras::CScene
{
    public:

    CScene( void )
        : document()
        , hasDocument( false )
        , hasWork( false )
        , importTried( false )
        , dynamicRoot( GUCEF_NULL )
        , staticRoot( GUCEF_NULL )
        , visibilityFlags()
        , unknownObjects()
    {GUCEF_TRACE;

    }

    /** Below 'target' what is below 'source', which belongs to the import of the prefab */
    void CopyContent( Ogre::SceneManager& sceneManager, Ogre::SceneNode& source, Ogre::SceneNode& target ) const;

    /** Hides the objects below the node and keeps the flags that their copies get */
    void HideContent( Ogre::SceneNode& node );

    // a record of the implementation file: the members are used by the outer class only
    CORE::CDataNode document;
    bool hasDocument;
    bool hasWork;                   /**< the document has something that Apply() does */
    bool importTried;
    Ogre::SceneNode* dynamicRoot;   /**< of the import; NULL without one */
    Ogre::SceneNode* staticRoot;
    GUCEF::map< const Ogre::MovableObject*, Ogre::uint32 > visibilityFlags;
    CORE::CString unknownObjects;   /**< the type of objects that are not copied */

    private:

    CScene( const CScene& src );
    CScene& operator=( const CScene& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::CScene::HideContent( Ogre::SceneNode& node )
{GUCEF_TRACE;

    for ( size_t i=0; i<node.numAttachedObjects(); ++i )
    {
        Ogre::MovableObject* object = node.getAttachedObject( i );
        visibilityFlags[ object ] = GetRawVisibilityFlags( *object );
        SetRawVisibilityFlags( *object, 0 );
        if ( "Item" != object->getMovableType() && "Light" != object->getMovableType() )
            unknownObjects = CORE::CString( object->getMovableType().c_str() );
    }
    for ( size_t c=0; c<node.numChildren(); ++c )
        HideContent( *static_cast< Ogre::SceneNode* >( node.getChild( c ) ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::CScene::CopyContent( Ogre::SceneManager& sceneManager, Ogre::SceneNode& source, Ogre::SceneNode& target ) const
{GUCEF_TRACE;

    const Ogre::SceneMemoryMgrTypes type = target.isStatic() ? Ogre::SCENE_STATIC : Ogre::SCENE_DYNAMIC;
    for ( size_t i=0; i<source.numAttachedObjects(); ++i )
    {
        Ogre::MovableObject* object = source.getAttachedObject( i );
        Ogre::MovableObject* copy = GUCEF_NULL;
        if ( "Item" == object->getMovableType() )
            copy = CopyItem( sceneManager, *static_cast< Ogre::Item* >( object ), type );
        else
        if ( "Light" == object->getMovableType() )
            copy = CopyLight( sceneManager, *static_cast< Ogre::Light* >( object ) );
        else
            continue;
        copy->setName( object->getName() );
        target.attachObject( copy );
        copy->setRenderQueueGroup( object->getRenderQueueGroup() );
        copy->setRenderingDistance( object->getRenderingDistance() );
        copy->setQueryFlags( object->getQueryFlags() );
        copy->setLightMask( object->getLightMask() );
        SetRawVisibilityFlags( *copy, (*visibilityFlags.find( object )).second );
    }
    for ( size_t c=0; c<source.numChildren(); ++c )
    {
        Ogre::SceneNode* child = static_cast< Ogre::SceneNode* >( source.getChild( c ) );
        Ogre::SceneNode* copy = target.createChildSceneNode( type, child->getPosition(), child->getOrientation() );
        copy->setScale( child->getScale() );
        copy->setInheritOrientation( child->getInheritOrientation() );
        copy->setInheritScale( child->getInheritScale() );
        copy->setName( child->getName() );
        CopyContent( sceneManager, *child, *copy );
    }
}

/*-------------------------------------------------------------------------*/

COgreNextSceneExtras::CNodeData::CNodeData( void )
    : node( GUCEF_NULL )
    , userData( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextSceneExtras::COgreNextSceneExtras( void )
    : m_group()
    , m_meshGroup()
    , m_sceneName()
    , m_scenes()
    , m_sceneManager( GUCEF_NULL )
    , m_importer( GUCEF_NULL )
    , m_morphs()
    , m_levels()
    , m_decals()
    , m_refusingItems()
    , m_nodeData()
    , m_instances()
    , m_particleSystems()
    , m_animations()
    , m_importedMeshes()
    , m_problems()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextSceneExtras::~COgreNextSceneExtras()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::AddProblem( const CORE::CString& problem )
{GUCEF_TRACE;

    // the instances of a prefab have the same problems
    for ( size_t p=0; p<m_problems.size(); ++p )
        if ( m_problems[ p ] == problem )
            return;
    m_problems.push_back( problem );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneExtras: " << problem );
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextSceneExtras::GetNameForScene( const CORE::CString& sceneName )
{GUCEF_TRACE;

    const CORE::CString lower = sceneName.Lowercase();
    static const char* const endings[] = { ".scene.json", ".gupscene.json", ".gupscene", GUCEF_NULL };
    for ( size_t i = 0; GUCEF_NULL != endings[ i ]; ++i )
    {
        const CORE::CString ending( endings[ i ] );
        if ( lower.Length() > ending.Length() && lower.EndsWith( ending ) )
            return sceneName.SubstrFromRange( 0, sceneName.Length() - ending.Length() ) + ExtrasExtension;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneExtras::ReadDocument( const CORE::CString& name, const CORE::CString& group, CORE::CDataNode& document, CORE::CString& problem )
{GUCEF_TRACE;

    try
    {
        const Ogre::String content = Ogre::ResourceGroupManager::getSingleton().openResource( name.STL_String(), group.STL_String() )->getAsString();
        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
        const CORE::CString extension = CORE::ExtractFileExtention( name );
        const CORE::CString type = extension.IsNULLOrEmpty() ? CORE::CString( "json" ) : extension;
        CORE::CDStoreCodecRegistry& codecs = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
        // a name that ends in the extension of its format is json
        if ( ( !codecs.TryLookup( type, codec, false ) || codec.IsNULL() ) && ( !codecs.TryLookup( "json", codec, false ) || codec.IsNULL() ) )
        {
            problem = "The document " + name + " cannot be read: there is no data store codec for " + type;
            return false;
        }
        CORE::CDynamicBuffer buffer( content.c_str(), (UInt32) content.size(), true );
        CORE::CDynamicBufferAccess access( buffer );
        CORE::CDataNode tree;
        if ( !codec->BuildDataTree( &tree, &access ) )
        {
            problem = "The document " + name + " cannot be read as " + type;
            return false;
        }
        const bool isWrapped = tree.GetName().IsNULLOrEmpty() && 0 == tree.GetAttCount() && 1 == tree.GetNrOfDirectChildNodes() && GUCEF_NULL == tree.FindChild( "nodes" ) && GUCEF_NULL == tree.FindChild( "instanceBatches" );
        document = isWrapped ? *tree.GetFirstChild() : tree;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "The document " + name + " cannot be read: " + CORE::CString( e.getDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneExtras::LoadScene( const CORE::CString& sceneName )
{GUCEF_TRACE;

    if ( m_scenes.end() != m_scenes.find( sceneName ) )
        return true;
    CScene* scene = GUCEF_NEW CScene();
    m_scenes[ sceneName ] = scene;
    const CORE::CString name = GetNameForScene( sceneName );
    try
    {
        Ogre::ResourceGroupManager& resources = Ogre::ResourceGroupManager::getSingleton();
        if ( name.IsNULLOrEmpty() || !resources.resourceExists( m_group.STL_String(), name.STL_String() ) )
            return true;
        CORE::CString problem;
        if ( !ReadDocument( name, m_group, scene->document, problem ) )
        {
            AddProblem( problem );
            return false;
        }
        scene->hasDocument = true;
    }
    catch ( const Ogre::Exception& e )
    {
        AddProblem( "The document " + name + " cannot be read: " + CORE::CString( e.getDescription().c_str() ) );
        return false;
    }

    // the prefabs that it names
    CORE::CString::StringVector prefabs;
    const CORE::CDataNode* nodes = scene->document.FindChild( "nodes" );
    if ( GUCEF_NULL != nodes )
        for ( const CORE::CDataNode* entry = nodes->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            const CORE::CString prefab = entry->GetAttributeValueOrChildValueByName( "prefabScene" ).AsString();
            if ( !prefab.IsNULLOrEmpty() )
                prefabs.push_back( prefab );
            scene->hasWork = scene->hasWork || !prefab.IsNULLOrEmpty() || GUCEF_NULL != entry->FindChild( "morph" ) || GUCEF_NULL != entry->FindChild( "lodMeshes" ) || GUCEF_NULL != entry->FindChild( "particleSystem" ) ||
                             GUCEF_NULL != entry->FindChild( "animations" ) || GUCEF_NULL != entry->FindChild( "decal" ) ||
                             GUCEF_NULL != entry->FindChild( "userData" );
        }
    const CORE::CDataNode* batches = scene->document.FindChild( "instanceBatches" );
    if ( GUCEF_NULL != batches )
        for ( const CORE::CDataNode* batch = batches->GetFirstChild(); GUCEF_NULL != batch; batch = batch->GetNext() )
        {
            const CORE::CString prefab = batch->GetAttributeValueOrChildValueByName( "prefabScene" ).AsString();
            if ( prefab.IsNULLOrEmpty() )
                AddProblem( "An instance batch of " + sceneName + " names no scene of its prefab " + batch->GetAttributeValueOrChildValueByName( "prefabInstance" ).AsString() );
            else
                prefabs.push_back( prefab );
            scene->hasWork = true;
        }
    bool loaded = true;
    for ( size_t p=0; p<prefabs.size(); ++p )
        loaded = LoadScene( prefabs[ p ] ) && loaded;
    return loaded;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneExtras::Load( const CORE::CString& sceneName, const CORE::CString& group, const CORE::CString& meshGroup )
{GUCEF_TRACE;

    Clear();
    m_sceneName = sceneName;
    m_group = group;
    m_meshGroup = meshGroup;
    return LoadScene( sceneName );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::GetPrefabScenes( CORE::CString::StringVector& sceneNames ) const
{GUCEF_TRACE;

    sceneNames.clear();
    for ( TSceneMap::const_iterator s = m_scenes.begin(); s != m_scenes.end(); ++s )
        if ( (*s).first != m_sceneName )
            sceneNames.push_back( (*s).first );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneExtras::ImportMeshes( void )
{GUCEF_TRACE;

    bool imported = true;
    for ( TSceneMap::const_iterator s = m_scenes.begin(); s != m_scenes.end(); ++s )
    {
        CORE::CString::StringVector names;
        (*s).second->document.GetValuesOfChildByName( "v1Meshes", names );
        for ( size_t n=0; n<names.size(); ++n )
        {
            const Ogre::String name = names[ n ].STL_String();
            const Ogre::String group = m_meshGroup.STL_String();
            Ogre::v1::MeshPtr source;
            try
            {
                if ( Ogre::MeshManager::getSingleton().getByName( name, group ) )
                    continue;
                source = Ogre::v1::MeshManager::getSingleton().load( name, group, Ogre::v1::HardwareBuffer::HBU_STATIC, Ogre::v1::HardwareBuffer::HBU_STATIC );
                Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createByImportingV1( name, group, source.get(), false, false, false );
                m_importedMeshes.push_back( names[ n ] );
                mesh->load();
            }
            catch ( const Ogre::Exception& e )
            {
                AddProblem( "The mesh " + names[ n ] + " with morph targets cannot be imported: " + CORE::CString( e.getDescription().c_str() ) );
                imported = false;
            }
            if ( source )
                Ogre::v1::MeshManager::getSingleton().remove( source->getHandle() );
        }
    }
    return imported;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::Apply( Ogre::SceneManager& sceneManager, Ogre::SceneNode& dynamicRoot, Ogre::SceneNode* staticRoot, CIOgreNextSceneImporter* importer )
{GUCEF_TRACE;

    TSceneMap::const_iterator scene = m_scenes.find( m_sceneName );
    if ( m_scenes.end() == scene )
        return;
    Detach();
    m_sceneManager = &sceneManager;
    m_importer = importer;
    ApplyScene( *(*scene).second, dynamicRoot, staticRoot, 0, CORE::CString::Empty );
    m_importer = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::ApplyScene( const CScene& scene, Ogre::SceneNode& dynamicRoot, Ogre::SceneNode* staticRoot, UInt32 depth, const CORE::CString& animationPrefix )
{GUCEF_TRACE;

    if ( !scene.hasWork )
        return;
    // before the instances of prefabs come, whose nodes have the names of the prefab
    TNodeMap nodes;
    CollectNodes( dynamicRoot, nodes );
    if ( GUCEF_NULL != staticRoot )
        CollectNodes( *staticRoot, nodes );

    const CORE::CDataNode* entries = scene.document.FindChild( "nodes" );
    if ( GUCEF_NULL != entries )
        for ( const CORE::CDataNode* entry = entries->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            TNodeMap::const_iterator node = nodes.find( entry->GetName() );
            if ( nodes.end() == node )
                continue;
            const bool ownContent = HasOwnContent( *(*node).second );
            ApplyNode( scene, *entry, *(*node).second, nodes, animationPrefix );
            const CORE::CString prefab = entry->GetAttributeValueOrChildValueByName( "prefabScene" ).AsString();
            if ( !prefab.IsNULLOrEmpty() && !ownContent )
                AddInstance( prefab, *(*node).second, depth, animationPrefix );
        }

    const CORE::CDataNode* batches = scene.document.FindChild( "instanceBatches" );
    if ( GUCEF_NULL == batches )
        return;
    for ( const CORE::CDataNode* batch = batches->GetFirstChild(); GUCEF_NULL != batch; batch = batch->GetNext() )
    {
        const CORE::CString prefab = batch->GetAttributeValueOrChildValueByName( "prefabScene" ).AsString();
        if ( prefab.IsNULLOrEmpty() )
            continue;
        CORE::CString::StringVector names;
        batch->GetValuesOfChildByName( "nodes", names );
        for ( size_t n=0; n<names.size(); ++n )
        {
            TNodeMap::const_iterator node = nodes.find( names[ n ] );
            if ( nodes.end() == node )
                AddProblem( "The node " + names[ n ] + " of an instance of " + prefab + " is not in the scene" );
            else
                AddInstance( prefab, *(*node).second, depth, animationPrefix );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::ApplyNode( const CScene& scene, const CORE::CDataNode& entry, Ogre::SceneNode& node, const TNodeMap& nodes, const CORE::CString& animationPrefix )
{GUCEF_TRACE;

    const CORE::CDataNode* animations = entry.FindChild( "animations" );
    if ( GUCEF_NULL != animations )
        for ( const CORE::CDataNode* animation = animations->GetFirstChild(); GUCEF_NULL != animation; animation = animation->GetNext() )
            AddAnimation( *animation, node, animationPrefix );
    const CORE::CDataNode* decal = entry.FindChild( "decal" );
    if ( GUCEF_NULL != decal )
        ApplyDecal( *decal, nodes );
    const CORE::CDataNode* userData = entry.FindChild( "userData" );
    if ( GUCEF_NULL != userData )
    {
        CNodeData data;
        data.node = &node;
        data.userData = userData;
        m_nodeData.push_back( data );
        if ( !userData->GetAttributeValueOrChildValueByName( "receivesDecals" ).AsBool( true ) )
            RefuseDecals( node );
    }
    const CORE::CDataNode* particles = entry.FindChild( "particleSystem" );
    if ( GUCEF_NULL != particles )
        AddParticleSystem( *particles, node );
    const CORE::CDataNode* morph = entry.FindChild( "morph" );
    const CORE::CDataNode* levelMeshes = entry.FindChild( "lodMeshes" );
    if ( GUCEF_NULL == morph && GUCEF_NULL == levelMeshes )
        return;

    // a skinned mesh hangs below a node of its own
    COgreNextMorphPlayer::TItemVector items;
    const CORE::CString skinNode = entry.GetAttributeValueOrChildValueByName( "skinNode" ).AsString();
    TNodeMap::const_iterator skin = skinNode.IsNULLOrEmpty() ? nodes.end() : nodes.find( skinNode );
    CollectItems( nodes.end() != skin ? *(*skin).second : node, items );

    CORE::CString problem;
    if ( GUCEF_NULL != levelMeshes )
    {
        COgreNextLevelMeshes::TItemVector levelItems;
        if ( items.empty() )
            AddProblem( "The levels of detail of the node " + entry.GetName() + " cannot be switched: it has no item" );
        else
        {
            const UInt32 shadowLevel = entry.GetAttributeValueOrChildValueByName( "shadowLevel" ).AsUInt32( 0 );
            const bool added = m_levels.AddItem( *m_sceneManager, *items[ 0 ], *levelMeshes, m_meshGroup, shadowLevel, levelItems, problem );
            // a tree bends in the wind of the scene
            if ( added && shadowLevel > 0 )
                m_levels.SetSway( TreeSway );
            if ( !added || !problem.IsNULLOrEmpty() )
                AddProblem( "The levels of detail of the node " + entry.GetName() + " are not complete: " + problem );
            // the targets move every level that has them
            items.insert( items.end(), levelItems.begin(), levelItems.end() );
        }
    }
    problem.Clear();
    if ( GUCEF_NULL != morph && !m_morphs.AddNode( entry.GetName(), items, *morph, problem ) )
        AddProblem( "The morph targets of the node " + entry.GetName() + " cannot be shown: " + problem );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::AddAnimation( const CORE::CDataNode& description, Ogre::SceneNode& node, const CORE::CString& animationPrefix )
{GUCEF_TRACE;

    const CORE::CString name = animationPrefix + description.GetAttributeValueOrChildValueByName( "name" ).AsString();
    const CORE::CDataNode* keys = description.FindChild( "keys" );
    if ( GUCEF_NULL == keys || !keys->HasChildren() )
        return;
    if ( m_sceneManager->hasAnimation( name.STL_String() ) )
    {
        AddProblem( "The clip " + name + " is left out: the scene manager has an animation of that name" );
        return;
    }
    try
    {
        MakeDynamic( node );
        Ogre::v1::Animation* animation = m_sceneManager->createAnimation( name.STL_String(), description.GetAttributeValueOrChildValueByName( "length" ).AsFloat32() );
        m_animations.push_back( name );
        animation->setInterpolationMode( Ogre::v1::Animation::IM_LINEAR );
        Ogre::v1::NodeAnimationTrack* track = animation->createNodeTrack( &node );
        // the constructor of the track does not take the state of the node, to which the scene manager resets it every frame
        track->setInitialState( node.getPosition(), node.getOrientation(), node.getScale() );
        for ( const CORE::CDataNode* key = keys->GetFirstChild(); GUCEF_NULL != key; key = key->GetNext() )
        {
            Float32 position[ 3 ] = { 0.0f, 0.0f, 0.0f };
            Float32 rotation[ 4 ] = { 1.0f, 0.0f, 0.0f, 0.0f };
            Float32 scale[ 3 ] = { 1.0f, 1.0f, 1.0f };
            ReadFloats( *key, "position", position, 3 );
            ReadFloats( *key, "rotation", rotation, 4 );
            ReadFloats( *key, "scale", scale, 3 );
            Ogre::v1::TransformKeyFrame* frame = track->createNodeKeyFrame( key->GetAttributeValueOrChildValueByName( "time" ).AsFloat32() );
            frame->setTranslate( Ogre::Vector3( position[ 0 ], position[ 1 ], position[ 2 ] ) );
            frame->setRotation( Ogre::Quaternion( rotation[ 0 ], rotation[ 1 ], rotation[ 2 ], rotation[ 3 ] ) );
            frame->setScale( Ogre::Vector3( scale[ 0 ], scale[ 1 ], scale[ 2 ] ) );
        }
        Ogre::v1::AnimationState* state = m_sceneManager->createAnimationState( name.STL_String() );
        state->setLoop( description.GetAttributeValueOrChildValueByName( "loop" ).AsBool( true ) );
        state->setEnabled( false );
    }
    catch ( const Ogre::Exception& e )
    {
        AddProblem( "The clip " + name + " cannot be made: " + CORE::CString( e.getDescription() ) );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::ApplyDecal( const CORE::CDataNode& description, const TNodeMap& nodes )
{GUCEF_TRACE;

    // a scene that is imported without its decals has the node alone
    TNodeMap::const_iterator holder = nodes.find( description.GetAttributeValueOrChildValueByName( "object" ).AsString() );
    if ( nodes.end() == holder )
        return;
    for ( size_t i=0; i<(*holder).second->numAttachedObjects(); ++i )
    {
        Ogre::Decal* decal = dynamic_cast< Ogre::Decal* >( (*holder).second->getAttachedObject( i ) );
        if ( GUCEF_NULL == decal )
            continue;
        decal->setRoughness( description.GetAttributeValueOrChildValueByName( "roughness" ).AsFloat32( 1.0f ) );
        decal->setMetalness( description.GetAttributeValueOrChildValueByName( "metalness" ).AsFloat32() );
        const bool ignoresAlpha = description.GetAttributeValueOrChildValueByName( "ignoreAlphaDiffuse" ).AsBool( false );
        COgreNextHlmsPbs* hlms = COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
        if ( GUCEF_NULL == hlms )
        {
            decal->setIgnoreAlphaDiffuse( ignoresAlpha );
            continue;
        }

        // the opacity and the rectangle of the picture are in the arrays. The names and the values that are not there are those of ASSETCONVERTER::CAssetDecal
        COgreNextDecals::CSettings settings;
        settings.sortOrder = description.GetAttributeValueOrChildValueByName( "sortOrder" ).AsInt32( 0 );
        settings.startAngle = description.GetAttributeValueOrChildValueByName( "startAngleFade" ).AsFloat32( 180.0f );
        settings.endAngle = description.GetAttributeValueOrChildValueByName( "endAngleFade" ).AsFloat32( 180.0f );
        settings.drawDistance = description.GetAttributeValueOrChildValueByName( "drawDistance" ).AsFloat32( 0.0f );
        settings.fadeScale = description.GetAttributeValueOrChildValueByName( "fadeScale" ).AsFloat32( 0.9f );
        settings.fadeScreenSize = description.GetAttributeValueOrChildValueByName( "fadeScreenSize" ).AsFloat32( 0.0f );
        settings.fadeStartDelay = description.GetAttributeValueOrChildValueByName( "fadeStartDelay" ).AsFloat32( 0.0f );
        settings.fadeDuration = description.GetAttributeValueOrChildValueByName( "fadeDuration" ).AsFloat32( 0.0f );
        settings.affects = description.GetAttributeValueOrChildValueByName( "changes" ).AsUInt32( COgreNextDecals::AFFECTS_ALL );
        settings.affectsTransparent = description.GetAttributeValueOrChildValueByName( "affectsTransparency" ).AsBool( false );
        settings.multiplies = description.GetAttributeValueOrChildValueByName( "multiplies" ).AsBool( false );
        settings.ignoresAlphaDiffuse = ignoresAlpha;
        if ( hlms->GetDecals().Set( *decal, settings ) )
            m_decals.push_back( decal );
        else
            AddProblem( "The decal " + (*holder).first + " has no settings: there are too many decals" );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::RefuseDecals( Ogre::SceneNode& node )
{GUCEF_TRACE;

    COgreNextHlmsPbs* hlms = COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
    if ( GUCEF_NULL == hlms )
        return;
    COgreNextObjectDataBuffer& records = hlms->GetObjectData();
    for ( size_t i=0; i<node.numAttachedObjects(); ++i )
    {
        Ogre::Item* item = dynamic_cast< Ogre::Item* >( node.getAttachedObject( i ) );
        if ( GUCEF_NULL == item || 0 == item->getNumSubItems() )
            continue;
        COgreNextObjectData data;
        UInt32 record = COgreNextObjectDataBuffer::GetIndex( *item->getSubItem( 0 ) );
        const bool hasRecord = 0 != record && records.Get( record, data );
        data.SetFlags( data.GetFlags() | COgreNextObjectData::FLAG_NO_DECALS );
        if ( hasRecord )
        {
            records.Update( record, data );
            continue;
        }
        record = records.Create( data );
        if ( 0 == record )
        {
            AddProblem( "There is no room for the record of an item that has no decals" );
            return;
        }
        for ( size_t s=0; s<item->getNumSubItems(); ++s )
            COgreNextObjectDataBuffer::Assign( *item->getSubItem( s ), record );
        m_refusingItems.push_back( item );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::AddParticleSystem( const CORE::CDataNode& description, Ogre::SceneNode& node )
{GUCEF_TRACE;

    const CORE::CString templateName = description.GetAttributeValueOrChildValueByName( "template" ).AsString();
    if ( GUCEF_NULL == Ogre::ParticleSystemManager::getSingletonPtr() || GUCEF_NULL == Ogre::ParticleSystemManager::getSingleton().getTemplate( templateName.STL_String() ) )
    {
        AddProblem( "The particle system of the node " + CORE::CString( node.getName() ) + " is left out: the template " + templateName + " is not known" );
        return;
    }
    try
    {
        Ogre::ParticleSystem* system = m_sceneManager->createParticleSystem( templateName.STL_String() );
        node.attachObject( system );
        m_particleSystems.push_back( system );
        system->setName( node.getName() + "/" + templateName.STL_String() );
        system->setRenderQueueGroup( ParticleQueueGroup );
        const Float32 startDelay = description.GetAttributeValueOrChildValueByName( "startDelay" ).AsFloat32();
        for ( unsigned short e=0; startDelay > 0.0f && e<system->getNumEmitters(); ++e )
            system->getEmitter( e )->setStartTime( startDelay );
        const Float32 prewarm = description.GetAttributeValueOrChildValueByName( "prewarm" ).AsFloat32();
        if ( prewarm > 0.0f )
            node.getUserObjectBindings().setUserAny( COgreNextParticleStepping::PrewarmUserDataKey, Ogre::Any( prewarm ) );
        if ( !description.GetAttributeValueOrChildValueByName( "playOnAwake" ).AsBool( true ) )
            system->setEmitting( false );
    }
    catch ( const Ogre::Exception& e )
    {
        AddProblem( "The particle system of the node " + CORE::CString( node.getName() ) + " cannot be made: " + CORE::CString( e.getDescription() ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneExtras::ImportPrefab( CScene& prefab )
{GUCEF_TRACE;

    if ( prefab.importTried )
        return GUCEF_NULL != prefab.dynamicRoot;
    prefab.importTried = true;
    CORE::CString name;
    for ( TSceneMap::const_iterator s = m_scenes.begin(); s != m_scenes.end(); ++s )
        if ( (*s).second == &prefab )
            name = (*s).first;
    CORE::CString problem;
    bool imported = false;
    if ( GUCEF_NULL == m_importer )
        problem = "the application has no importer for it";
    else
    {
        prefab.dynamicRoot = m_sceneManager->createSceneNode( Ogre::SCENE_DYNAMIC );
        prefab.staticRoot = m_sceneManager->createSceneNode( Ogre::SCENE_STATIC );
        try
        {
            imported = m_importer->ImportScene( name, m_group, *m_sceneManager, *prefab.dynamicRoot, *prefab.staticRoot, problem );
        }
        catch ( const Ogre::Exception& e )
        {
            problem = CORE::CString( e.getDescription().c_str() );
        }
    }
    if ( !imported )
    {
        if ( GUCEF_NULL != prefab.dynamicRoot )
        {
            DestroyContent( *prefab.dynamicRoot );
            DestroyContent( *prefab.staticRoot );
            m_sceneManager->destroySceneNode( prefab.dynamicRoot );
            m_sceneManager->destroySceneNode( prefab.staticRoot );
            prefab.dynamicRoot = GUCEF_NULL;
            prefab.staticRoot = GUCEF_NULL;
        }
        AddProblem( "The prefab scene " + name + " cannot be imported, its instances are empty: " + problem );
        return false;
    }
    prefab.HideContent( *prefab.dynamicRoot );
    prefab.HideContent( *prefab.staticRoot );
    if ( !prefab.unknownObjects.IsNULLOrEmpty() )
        AddProblem( "The prefab scene " + name + " has objects of the type " + prefab.unknownObjects + ", which its instances do not get" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::AddInstance( const CORE::CString& prefabScene, Ogre::SceneNode& node, UInt32 depth, const CORE::CString& animationPrefix )
{GUCEF_TRACE;

    if ( depth >= (UInt32) MaxPrefabDepth )
    {
        AddProblem( "The prefab scene " + prefabScene + " is too deep in other prefabs or has itself in it" );
        return;
    }
    TSceneMap::iterator prefab = m_scenes.find( prefabScene );
    if ( m_scenes.end() == prefab || !ImportPrefab( *(*prefab).second ) )
        return;
    m_instances.push_back( &node );
    try
    {
        (*prefab).second->CopyContent( *m_sceneManager, *(*prefab).second->dynamicRoot, node );
        (*prefab).second->CopyContent( *m_sceneManager, *(*prefab).second->staticRoot, node );
        if ( node.isStatic() )
            m_sceneManager->notifyStaticDirty( &node );
    }
    catch ( const Ogre::Exception& e )
    {
        AddProblem( "An instance of the prefab scene " + prefabScene + " is not complete: " + CORE::CString( e.getDescription().c_str() ) );
    }
    ApplyScene( *(*prefab).second, node, GUCEF_NULL, depth + 1, animationPrefix + CORE::CString( node.getName() ) + "/" );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::Update( const Ogre::Camera* camera, Float32 deltaSeconds )
{GUCEF_TRACE;

    m_morphs.Update( deltaSeconds );
    if ( GUCEF_NULL != camera )
        m_levels.Update( *camera, deltaSeconds );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::DestroyContent( Ogre::SceneNode& node )
{GUCEF_TRACE;

    while ( node.numAttachedObjects() > 0 )
    {
        Ogre::MovableObject* object = node.getAttachedObject( node.numAttachedObjects() - 1 );
        node.detachObject( object );
        m_sceneManager->destroyMovableObject( object );
    }
    while ( node.numChildren() > 0 )
    {
        Ogre::SceneNode* child = static_cast< Ogre::SceneNode* >( node.getChild( node.numChildren() - 1 ) );
        DestroyContent( *child );
        node.removeAndDestroyChild( child );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::Detach( void )
{GUCEF_TRACE;

    m_nodeData.clear();
    m_morphs.Clear();
    COgreNextHlmsPbs* hlms = GUCEF_NULL != Ogre::Root::getSingletonPtr() ? COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() ) : GUCEF_NULL;
    for ( size_t d=0; GUCEF_NULL != hlms && d<m_decals.size(); ++d )
        hlms->GetDecals().Remove( *m_decals[ d ] );
    m_decals.clear();
    for ( size_t i=0; GUCEF_NULL != hlms && i<m_refusingItems.size(); ++i )
    {
        const UInt32 record = COgreNextObjectDataBuffer::GetIndex( *m_refusingItems[ i ]->getSubItem( 0 ) );
        for ( size_t s=0; s<m_refusingItems[ i ]->getNumSubItems(); ++s )
            COgreNextObjectDataBuffer::Assign( *m_refusingItems[ i ]->getSubItem( s ), 0 );
        hlms->GetObjectData().Release( record );
    }
    m_refusingItems.clear();
    try
    {
        for ( size_t a=0; a<m_animations.size(); ++a )
        {
            if ( m_sceneManager->hasAnimationState( m_animations[ a ].STL_String() ) )
                m_sceneManager->destroyAnimationState( m_animations[ a ].STL_String() );
            if ( m_sceneManager->hasAnimation( m_animations[ a ].STL_String() ) )
                m_sceneManager->destroyAnimation( m_animations[ a ].STL_String() );
        }
        m_animations.clear();
        m_levels.Clear();
        // before the nodes of the instances, which would destroy them with their content
        for ( size_t p=0; p<m_particleSystems.size(); ++p )
            m_sceneManager->destroyParticleSystem( m_particleSystems[ p ] );
        m_particleSystems.clear();
        for ( size_t i=m_instances.size(); i>0; --i )
            DestroyContent( *m_instances[ i-1 ] );
        for ( TSceneMap::const_iterator s = m_scenes.begin(); s != m_scenes.end(); ++s )
        {
            CScene* scene = (*s).second;
            scene->importTried = false;
            scene->visibilityFlags.clear();
            scene->unknownObjects.Clear();
            if ( GUCEF_NULL == scene->dynamicRoot )
                continue;
            DestroyContent( *scene->dynamicRoot );
            DestroyContent( *scene->staticRoot );
            m_sceneManager->destroySceneNode( scene->dynamicRoot );
            m_sceneManager->destroySceneNode( scene->staticRoot );
            scene->dynamicRoot = GUCEF_NULL;
            scene->staticRoot = GUCEF_NULL;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneExtras: What was made for " << m_sceneName << " cannot be taken out of the scene: " << e.getDescription() );
    }
    m_particleSystems.clear();
    m_instances.clear();
    m_animations.clear();
    m_sceneManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneExtras::Clear( void )
{GUCEF_TRACE;

    Detach();
    try
    {
        // the items of the scene keep their mesh until they go
        for ( size_t m=0; m<m_importedMeshes.size() && GUCEF_NULL != Ogre::MeshManager::getSingletonPtr(); ++m )
        {
            Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( m_importedMeshes[ m ].STL_String(), m_meshGroup.STL_String() );
            if ( mesh )
                Ogre::MeshManager::getSingleton().remove( mesh );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneExtras: The meshes that were made for " << m_sceneName << " cannot be removed: " << e.getDescription() );
    }
    m_importedMeshes.clear();
    for ( TSceneMap::const_iterator s = m_scenes.begin(); s != m_scenes.end(); ++s )
        GUCEF_DELETE (*s).second;
    m_scenes.clear();
    m_group.Clear();
    m_meshGroup.Clear();
    m_sceneName.Clear();
    m_problems.clear();
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
COgreNextSceneExtras::GetDocument( void ) const
{GUCEF_TRACE;

    const TSceneMap::const_iterator scene = m_scenes.find( m_sceneName );
    return scene != m_scenes.end() && (*scene).second->hasDocument ? &(*scene).second->document : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const COgreNextSceneExtras::TNodeDataVector&
COgreNextSceneExtras::GetNodeData( void ) const
{GUCEF_TRACE;

    return m_nodeData;
}

/*-------------------------------------------------------------------------*/

COgreNextMorphPlayer&
COgreNextSceneExtras::GetMorphs( void )
{GUCEF_TRACE;

    return m_morphs;
}

/*-------------------------------------------------------------------------*/

const COgreNextLevelMeshes&
COgreNextSceneExtras::GetLevels( void ) const
{GUCEF_TRACE;

    return m_levels;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSceneExtras::GetImportedMeshCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_importedMeshes.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSceneExtras::GetParticleSystemCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_particleSystems.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSceneExtras::GetPrefabInstanceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_instances.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreNextSceneExtras::GetAnimationNames( void ) const
{GUCEF_TRACE;

    return m_animations;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreNextSceneExtras::GetProblems( void ) const
{GUCEF_TRACE;

    return m_problems;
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
