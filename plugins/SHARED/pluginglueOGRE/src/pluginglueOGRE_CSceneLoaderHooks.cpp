/*
 *  pluginglueOGRE: The runtime hooks of a loaded cooked scene: parameter collections, wind, light profiles, instance expansion,
 *  level sequences, the mesh terrain path, grass and runtime virtual textures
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

#include <string>

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreResourceGroupManager.h"
#include "OgreDataStream.h"
#include "OgreTextureManager.h"
#include "OgreEntity.h"
#include "OgreLight.h"
#include "OgreViewport.h"
#include "OgreShaderGenerator.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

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

#ifndef GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#include "pluginglueOGRE_UserDataFunctions.h"
#define GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#include "pluginglueOGRE_CWindSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#include "pluginglueOGRE_CLightProfileBinder.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef GUCEF_SFX_CFOLIAGEDEFINITION_H
#include "gucefSFX_CFoliageDefinition.h"
#define GUCEF_SFX_CFOLIAGEDEFINITION_H
#endif /* GUCEF_SFX_CFOLIAGEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#include "pluginglueOGRE_CTerrainBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H
#include "pluginglueOGRE_CBakedLightingBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#include "pluginglueOGRE_CInstanceBatchBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H
#include "pluginglueOGRE_CSubMeshMaterials.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H ? */

#include "pluginglueOGRE_CSceneLoaderHooks.h"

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A terrain of the scene: what the hooks made for it and what a volume needs of it */
struct CSceneLoaderHooks::STerrain
{
    CORE::CString nodeName;
    Ogre::Vector3 origin;
    EBuiltPath path;
    Ogre::SceneNode* node;                  /**< the node of the grid that the mesh and the grass hang below; NULL when there is none */
    CTerrainMeshBuilder* mesh;
    CGrassField* grass;
    CTerrainDefinition definition;          /**< kept for a volume that names the terrain */
    GUCEF::vector< UInt16 > samples;        /**< kept for a volume that names the terrain */

    STerrain( void ) : nodeName(), origin( Ogre::Vector3::ZERO ), path( BUILTPATH_OGRE ), node( GUCEF_NULL ), mesh( GUCEF_NULL ), grass( GUCEF_NULL ), definition(), samples() {}
};

/** A level sequence of the scene with the sub sequences it names and its player */
struct CSceneLoaderHooks::SSequence
{
    CORE::CString file;
    SFX::CLevelSequenceDefinition definition;
    GUCEF::map< CORE::CString, SFX::CLevelSequenceDefinition > subSequences;
    CLevelSequencePlayer player;

    SSequence( void ) : file(), definition(), subSequences(), player() {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/**
 *  Makes a scene manager the active one of the shader generator for a scope: shaders that are made before the scene is drawn for the first time
 *  take its shadows and its fog, and without an active one the generator refuses to make them
 */
class CActiveSceneScope
{
    public:

    CActiveSceneScope( Ogre::SceneManager& sceneManager )
        : m_generator( Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
        , m_previous( GUCEF_NULL )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_generator )
            return;
        m_previous = m_generator->getActiveSceneManager();
        m_generator->_setActiveSceneManager( &sceneManager );
    }

    ~CActiveSceneScope()
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_generator )
            m_generator->_setActiveSceneManager( m_previous );
    }

    private:

    CActiveSceneScope( const CActiveSceneScope& src );              /**< not implemented */
    CActiveSceneScope& operator=( const CActiveSceneScope& src );   /**< not implemented */

    Ogre::RTShader::ShaderGenerator* m_generator;
    Ogre::SceneManager* m_previous;
};

/*-------------------------------------------------------------------------*/

/** The levels of a nested sequence file that are followed */
const UInt32 MaxSequenceDepth = 16;

/** The index of the last '/' or backslash of a text; -1 when there is none */
Int32
LastSeparatorOf( const CORE::CString& text )
{GUCEF_TRACE;

    const Int32 slash = text.HasChar( '/', false );
    const Int32 backslash = text.HasChar( '\\', false );
    return slash > backslash ? slash : backslash;
}

/** The folder of a resource name with the separator that ends it; empty for a name without folder */
CORE::CString
FolderPrefixOf( const CORE::CString& resourceName )
{GUCEF_TRACE;

    const Int32 separator = LastSeparatorOf( resourceName );
    return separator < 0 ? CORE::CString::Empty : resourceName.SubstrToIndex( (UInt32) separator + 1, true );
}

/** The name of a resource without folder and last extension */
CORE::CString
StemOf( const CORE::CString& resourceName )
{GUCEF_TRACE;

    const Int32 separator = LastSeparatorOf( resourceName );
    const CORE::CString name = separator < 0 ? resourceName : resourceName.SubstrToIndex( (UInt32) separator + 1, false );
    const CORE::CString lower = name.Lowercase();
    static const char* const compoundSuffixes[] = { ".gupscene.json", ".scene.json", ".gupprefab.json", GUCEF_NULL };
    for ( size_t i = 0; GUCEF_NULL != compoundSuffixes[ i ]; ++i )
    {
        const CORE::CString sfx( compoundSuffixes[ i ] );
        if ( lower.Length() > sfx.Length() && lower.EndsWith( sfx ) )
            return name.SubstrFromRange( 0, name.Length() - sfx.Length() );
    }
    const Int32 dot = name.HasChar( '.', false );
    return dot < 0 ? name : name.SubstrToIndex( (UInt32) dot, true );
}

/** The codec gives the document as the root, or the root as the only child of an unnamed node */
const CORE::CDataNode&
UnwrapDocument( const CORE::CDataNode& document )
{GUCEF_TRACE;

    if ( document.GetName().IsNULLOrEmpty() && 1 == document.GetNrOfChildNodes() && document.GetFirstChild()->HasChildren() )
        return *document.GetFirstChild();
    return document;
}

/** The names of the resources of a group that match a pattern; empty when the group cannot be listed */
void
FindResources( const CORE::CString& group, const CORE::CString& pattern, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    try
    {
        Ogre::StringVectorPtr found = Ogre::ResourceGroupManager::getSingleton().findResourceNames( group.STL_String(), pattern.STL_String() );
        if ( found )
            for ( size_t i=0; i<found->size(); ++i )
                names.push_back( CORE::CString( (*found)[ i ].c_str() ) );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSceneLoaderHooks: The resources " << pattern << " cannot be listed: " << e.getDescription() );
    }
}

/** The bytes of a resource of a resource group */
bool
ReadResource( const CORE::CString& resourceName, const CORE::CString& group, Ogre::String& content, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::DataStreamPtr stream;
    try
    {
        stream = Ogre::ResourceGroupManager::getSingleton().openResource( resourceName.C_String(), group.STL_String(), GUCEF_NULL, false );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the resource " + resourceName + " cannot be opened: " + CORE::CString( e.getDescription().c_str() );
        return false;
    }
    if ( !stream )
    {
        problem = "the resource " + resourceName + " is not in the resource group";
        return false;
    }
    content = stream->getAsString();
    return true;
}

/** A document of a resource group with the data store codec 'codecType' */
bool
ReadDocument( const CORE::CString& resourceName, const CORE::CString& group, const CORE::CString& codecType, CORE::CDataNode& document, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( codecType.IsNULLOrEmpty() || !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecType, codec, false ) || codec.IsNULL() )
    {
        problem = "there is no data store codec '" + codecType + "' for the resource " + resourceName;
        return false;
    }
    Ogre::String content;
    if ( !ReadResource( resourceName, group, content, problem ) )
        return false;
    CORE::CDynamicBuffer buffer( content.c_str(), (UInt32) content.size(), true );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !codec->BuildDataTree( &document, &access ) )
    {
        problem = "the resource " + resourceName + " cannot be read as " + codecType;
        return false;
    }
    return true;
}

/** The user data of a node as text; false when it has none */
bool
GetNodeText( const Ogre::SceneNode& node, const char* key, CORE::CString& text )
{GUCEF_TRACE;

    return GetUserDataText( node.getUserObjectBindings(), key, text );
}

void
FindNodesWithUserData( Ogre::SceneNode& node, const char* key, GUCEF::vector< Ogre::SceneNode* >& nodes )
{GUCEF_TRACE;

    if ( node.getUserObjectBindings().getUserAny( key ).has_value() )
        nodes.push_back( &node );
    const Ogre::Node::ChildNodeMap children = node.getChildren();
    for ( Ogre::Node::ChildNodeMap::const_iterator c = children.begin(); c != children.end(); ++c )
        FindNodesWithUserData( *static_cast< Ogre::SceneNode* >( *c ), key, nodes );
}

/** Whether a terrain has pages with a hole picture */
bool
HasHoles( const CTerrainDefinition& definition )
{GUCEF_TRACE;

    for ( size_t p=0; p<definition.pages.size(); ++p )
        if ( !definition.pages[ p ].GetHoles().IsNULLOrEmpty() )
            return true;
    return false;
}

void
AddUnique( CORE::CString::StringVector& list, const CORE::CString& value )
{GUCEF_TRACE;

    if ( value.IsNULLOrEmpty() )
        return;
    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ] == value )
            return;
    list.push_back( value );
}

/** Whether a texture is in the resource group or was made by hand */
bool
IsTextureAvailable( const CORE::CString& name, const CORE::CString& group )
{GUCEF_TRACE;

    try
    {
        return Ogre::ResourceGroupManager::getSingleton().resourceExists( group.STL_String(), name.STL_String() ) ||
               Ogre::TextureManager::getSingleton().resourceExists( name.STL_String(), group.STL_String() );
    }
    catch ( const Ogre::Exception& )
    {
        return false;
    }
}

Ogre::SceneNode*
FindSceneNode( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    return name.IsNULLOrEmpty() || !sceneManager.hasSceneNode( name.STL_String() ) ? GUCEF_NULL : sceneManager.getSceneNode( name.STL_String() );
}

Ogre::Entity*
FindEntity( Ogre::SceneNode& node )
{GUCEF_TRACE;

    const Ogre::SceneNode::ObjectMap& objects = node.getAttachedObjects();
    for ( size_t i=0; i<objects.size(); ++i )
        if ( objects[ i ]->getMovableType() == Ogre::MOT_ENTITY )
            return static_cast< Ogre::Entity* >( objects[ i ] );
    return GUCEF_NULL;
}

bool
HasLight( Ogre::SceneNode* node )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node )
        return false;
    const Ogre::SceneNode::ObjectMap& objects = node->getAttachedObjects();
    for ( size_t i=0; i<objects.size(); ++i )
        if ( objects[ i ]->getMovableType() == Ogre::MOT_LIGHT )
            return true;
    return false;
}

/** Whether a page holds shadow maps: those are the shadow map pages of bindings, not their lightmap pages */
bool
IsShadowEncoding( MATERIAL::CBakedLightingDefinition::ELightmapEncoding encoding )
{GUCEF_TRACE;

    return MATERIAL::CBakedLightingDefinition::LIGHTMAPENCODING_SHADOW_DISTANCE_FIELD == encoding || MATERIAL::CBakedLightingDefinition::LIGHTMAPENCODING_SHADOWMASK == encoding;
}

/** The number words of a key=value word: "a,b,c" */
bool
ParseNumberList( const CORE::CString& text, Float32* values, UInt32 count )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = text.ParseElements( ',', false );
    if ( parts.size() != count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( parts[ i ].IsNULLOrEmpty() || 0 != parts[ i ].GetNonMatchCharactersCount( "+-.0123456789eE", 15 ) )
            return false;
        values[ i ] = CORE::StringToFloat( parts[ i ] );
    }
    return true;
}

bool
ParseCount( const CORE::CString& text, UInt32& value )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() || 0 != text.GetNonMatchCharactersCount( "0123456789", 10 ) )
        return false;
    value = (UInt32) CORE::StringToInt32( text );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneLoaderHooks::SSettings::SSettings( void )
    : terrainPath( TERRAINPATH_AUTO )
    , holePath( HOLEPATH_SURFACE )
    , useGrass( true )
    , grass()
    , mesh()
    , virtualTextureLevels( 4 )
    , virtualTextureResolution( 1024 )
    , virtualTextureMips( CRuntimeVirtualTexture::DefaultMipCount )
    , useBakedLighting( true )
    , useLook( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneLoaderHooks::SVolumeSpec::SVolumeSpec( void )
    : name()
    , terrainNode()
    , hasWorldHeight( true )
    , hasSurface( false )
    , levels( 0 )
    , resolution( 0 )
    , firstLevelSide( 0.0f )
    , mips( 0 )
{GUCEF_TRACE;

    size[ 0 ] = size[ 1 ] = size[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CSceneLoaderHooks::CSceneLoaderHooks( void )
    : m_settings()
    , m_expansion()
    , m_expansionManifest()
    , m_problems()
    , m_collectionCount( 0 )
    , m_boundLights( 0 )
    , m_hasWind( false )
    , m_windNode()
    , m_terrains()
    , m_sequences()
    , m_volumes()
    , m_wantedTerrains()
    , m_viewport( GUCEF_NULL )
    , m_batches( GUCEF_NULL )
    , m_ownBatches( GUCEF_NULL )
    , m_bakedLighting( GUCEF_NULL )
    , m_bakedLightingFile()
    , m_bakedBindingCount( 0 )
    , m_look( GUCEF_NULL )
    , m_lookFile()
    , m_sceneManager( GUCEF_NULL )
    , m_sceneManagerName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneLoaderHooks::~CSceneLoaderHooks()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::SetSettings( const SSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
}

/*-------------------------------------------------------------------------*/

const CSceneLoaderHooks::SSettings&
CSceneLoaderHooks::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::AddProblem( const CORE::CString& text )
{GUCEF_TRACE;

    m_problems.push_back( text );
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLoaderHooks: " << text );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CSceneLoaderHooks::GetProblems( void ) const
{GUCEF_TRACE;

    return m_problems;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneLoaderHooks::GetParameterCollectionCount( void ) const
{GUCEF_TRACE;

    return m_collectionCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneLoaderHooks::GetBoundLightCount( void ) const
{GUCEF_TRACE;

    return m_boundLights;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLoaderHooks::HasWind( void ) const
{GUCEF_TRACE;

    return m_hasWind;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSceneLoaderHooks::GetWindNode( void ) const
{GUCEF_TRACE;

    return m_windNode;
}

/*-------------------------------------------------------------------------*/

const CInstanceExpansionLoader&
CSceneLoaderHooks::GetExpansion( void ) const
{GUCEF_TRACE;

    return m_expansion;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSceneLoaderHooks::GetExpansionManifest( void ) const
{GUCEF_TRACE;

    return m_expansionManifest;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneLoaderHooks::GetSequenceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sequences.size();
}

/*-------------------------------------------------------------------------*/

CLevelSequencePlayer*
CSceneLoaderHooks::GetSequencePlayer( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_sequences.size() ? &m_sequences[ index ]->player : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneLoaderHooks::GetTerrainCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_terrains.size();
}

/*-------------------------------------------------------------------------*/

bool
CSceneLoaderHooks::GetTerrainPath( UInt32 index, EBuiltPath& path ) const
{GUCEF_TRACE;

    if ( index >= m_terrains.size() )
        return false;
    path = m_terrains[ index ]->path;
    return true;
}

/*-------------------------------------------------------------------------*/

const CGrassField*
CSceneLoaderHooks::GetGrassField( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_terrains.size() ? m_terrains[ index ]->grass : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CTerrainMeshBuilder*
CSceneLoaderHooks::GetMeshTerrain( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_terrains.size() ? m_terrains[ index ]->mesh : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneLoaderHooks::GetVolumeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_volumes.size();
}

/*-------------------------------------------------------------------------*/

CRuntimeVirtualTexture*
CSceneLoaderHooks::GetVolume( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_volumes.size() ? m_volumes[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneLoaderHooks::FindExpansionManifest( const CORE::CString& group, const CORE::CString& sceneName )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    FindResources( group, FolderPrefixOf( sceneName ) + StemOf( sceneName ) + ".gupexp.*", names );
    return names.empty() ? CORE::CString::Empty : names[ 0 ];
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::FindParameterCollections( const CORE::CString& group, const CORE::CString& sceneName, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    FindResources( group, FolderPrefixOf( sceneName ) + "*.gupmpc.*", names );
}

/*-------------------------------------------------------------------------*/

bool
CSceneLoaderHooks::PrepareExpansion( Ogre::SceneManager& sceneManager, const CORE::CString& group, const CORE::CString& sceneName )
{GUCEF_TRACE;

    m_sceneManager = &sceneManager;
    m_sceneManagerName = sceneManager.getName().c_str();
    m_expansionManifest.Clear();
    const CORE::CString manifest = FindExpansionManifest( group, sceneName );
    if ( manifest.IsNULLOrEmpty() )
        return true;

    CORE::CDataNode document;
    CORE::CString problem;
    if ( !ReadDocument( manifest, group, CORE::ExtractFileExtention( manifest ), document, problem ) )
    {
        AddProblem( "The instance expansion manifest " + manifest + " is not used: " + problem );
        return false;
    }
    const CORE::CDataNode& root = UnwrapDocument( document );
    if ( root.GetAttributeValueOrChildValueByName( "output" ).AsString().Equals( "both", false ) )
    {
        // the batches of the same instances are drawn from their .gupinst files (CInstanceBatchBuilder): drawing the expansion as well would draw every instance twice
        AddProblem( "The instance expansion manifest " + manifest + " has the output \"both\": the instance batches of the scene draw the instances and the expansion is not loaded" );
        return true;
    }
    if ( !m_expansion.Prepare( sceneManager, root, group ) )
    {
        AddProblem( "The instance expansion manifest " + manifest + " cannot be prepared: " + m_expansion.GetProblem() );
        return false;
    }
    m_expansionManifest = manifest;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::LoadParameterCollections( const CORE::CString& group, const CORE::CString& sceneName )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    FindParameterCollections( group, sceneName, names );
    CMaterialParameterCollectionRegistry& registry = COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry();
    for ( size_t i=0; i<names.size(); ++i )
    {
        CORE::CString problem;
        if ( registry.Load( names[ i ], problem, group ) )
            ++m_collectionCount;
        else
            AddProblem( "The parameter collection " + names[ i ] + " cannot be loaded: " + problem );
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::ResetWind( void )
{GUCEF_TRACE;

    if ( !m_hasWind )
        return;
    m_hasWind = false;
    m_windNode.Clear();
    CWindSettings& wind = COgreGlobal::Instance()->GetWindSettings();
    wind.SetDirection( MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f ) );
    wind.SetSpeed( 0.0f );
    wind.SetStrength( 0.0f );
    wind.SetGusts( 0.0f, 0.0f, 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::ApplyWind( Ogre::SceneNode& root )
{GUCEF_TRACE;

    GUCEF::vector< Ogre::SceneNode* > nodes;
    FindNodesWithUserData( root, "wind", nodes );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        Ogre::SceneNode& node = *nodes[ n ];
        const CORE::CString name( node.getName().c_str() );
        Float32 values[ 6 ];
        if ( !GetUserDataNumbers( node.getUserObjectBindings(), "wind", values, 6 ) )
        {
            AddProblem( "The wind source of the node " + name + " is left out: its user data is not the six numbers \"strength speed minGust maxGust radius pointWind\"" );
            continue;
        }
        if ( values[ 5 ] >= 0.5f )
        {
            AddProblem( "The wind source of the node " + name + " is a point wind: it is left out, the wind of the runtime (gucef:wind) is one global direction without a radius or a falloff" );
            continue;
        }
        if ( m_hasWind )
        {
            AddProblem( "The wind source of the node " + name + " is left out: the runtime has one global wind and the node " + m_windNode + " set it" );
            continue;
        }
        const Ogre::Vector3 forward = node._getDerivedOrientation() * Ogre::Vector3::NEGATIVE_UNIT_Z;
        CWindSettings& wind = COgreGlobal::Instance()->GetWindSettings();
        wind.SetDirection( MATH::TFloat32Vector3D( forward.x, forward.y, forward.z ) );
        wind.SetStrength( values[ 0 ] );
        wind.SetSpeed( values[ 1 ] );
        wind.SetGusts( values[ 2 ], values[ 3 ], values[ 1 ] );
        m_hasWind = true;
        m_windNode = name;
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::ApplyLightProfiles( Ogre::SceneNode& root, const CORE::CString& group )
{GUCEF_TRACE;

    CLightProfileBinder binder( COgreGlobal::Instance()->GetLightProfileLibrary() );
    CORE::CString::StringVector problems;
    m_boundLights = binder.BindScene( root, problems, group );
    for ( size_t p=0; p<problems.size(); ++p )
        AddProblem( "A light profile cannot be bound: " + problems[ p ] );
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::LoadExpansionChunks( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group, const CORE::CString& namePrefix )
{GUCEF_TRACE;

    if ( !m_expansion.IsPrepared() )
        return;
    CORE::CString named;
    if ( GetNodeText( root, "instanceExpansion", named ) && !named.IsNULLOrEmpty() && named != m_expansionManifest )
        AddProblem( "The scene names the instance expansion manifest " + named + " and the manifest " + m_expansionManifest + " next to it was loaded" );
    if ( !m_expansion.LoadChunks( sceneManager, group, namePrefix ) || !m_expansion.Finish() )
    {
        AddProblem( "The instance expansion " + m_expansionManifest + " cannot be loaded: " + m_expansion.GetProblem() );
        return;
    }
    root._update( true, false );
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::CollectSubSequences( const SFX::CLevelSequenceDefinition& definition, const CORE::CString& group, UInt32 depth, SSequence& sequence )
{GUCEF_TRACE;

    for ( size_t s=0; s<definition.m_subSequences.size(); ++s )
    {
        const CORE::CString& file = definition.m_subSequences[ s ].file;
        if ( file.IsNULLOrEmpty() || sequence.subSequences.end() != sequence.subSequences.find( file ) )
            continue;
        if ( depth >= MaxSequenceDepth )
        {
            AddProblem( "The sub sequence " + file + " of the sequence " + sequence.file + " is nested too deep and is left out" );
            continue;
        }
        SFX::CLevelSequenceDefinition sub;
        CORE::CString problem;
        if ( !ReadSequence( file, group, sub, problem ) )
        {
            AddProblem( "The sub sequence " + file + " of the sequence " + sequence.file + " cannot be loaded: " + problem );
            continue;
        }
        sequence.subSequences[ file ] = sub;
        CollectSubSequences( sub, group, depth + 1, sequence );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneLoaderHooks::ReadSequence( const CORE::CString& resourceName, const CORE::CString& group, SFX::CLevelSequenceDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDataNode document;
    if ( !ReadDocument( resourceName, group, CORE::ExtractFileExtention( resourceName ), document, problem ) )
        return false;
    SFX::CLevelSequenceDefinition parsed;
    const CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( UnwrapDocument( document ), settings ) )
    {
        problem = "the resource " + resourceName + " is no valid level sequence";
        return false;
    }
    definition = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::LoadSequences( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group, const CORE::CString& namePrefix )
{GUCEF_TRACE;

    CORE::CString list;
    if ( !GetNodeText( root, "sequences", list ) || list.IsNULLOrEmpty() )
        return;
    const CORE::CString::StringVector files = list.ParseElements( ';', false );
    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( files[ f ].IsNULLOrEmpty() )
            continue;
        SSequence* sequence = GUCEF_NEW SSequence();
        sequence->file = files[ f ];
        CORE::CString problem;
        if ( !ReadSequence( files[ f ], group, sequence->definition, problem ) )
        {
            AddProblem( "The level sequence " + files[ f ] + " cannot be loaded: " + problem );
            GUCEF_DELETE sequence;
            continue;
        }
        CollectSubSequences( sequence->definition, group, 1, *sequence );
        for ( GUCEF::map< CORE::CString, SFX::CLevelSequenceDefinition >::const_iterator s = sequence->subSequences.begin(); s != sequence->subSequences.end(); ++s )
            sequence->player.SetSubSequenceDefinition( (*s).first, (*s).second );
        if ( !sequence->player.Bind( sceneManager, sequence->definition, namePrefix ) )
        {
            AddProblem( "The level sequence " + files[ f ] + " cannot be bound to the scene: " + sequence->player.GetProblem() );
            GUCEF_DELETE sequence;
            continue;
        }
        const CORE::CString::StringVector& unresolved = sequence->player.GetUnresolvedNames();
        if ( !unresolved.empty() )
        {
            CORE::CString names;
            for ( size_t u=0; u<unresolved.size() && u<8; ++u )
                names += ( 0 == u ? "" : ", " ) + unresolved[ u ];
            AddProblem( "The level sequence " + files[ f ] + " names " + CORE::UInt32ToString( (UInt32) unresolved.size() ) + " things that the scene does not have, they are skipped: " + names + ( unresolved.size() > 8 ? ", ..." : "" ) );
        }
        if ( sequence->definition.m_autoPlay )
            sequence->player.Play();
        m_sequences.push_back( sequence );
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::SetViewport( Ogre::Viewport* viewport )
{GUCEF_TRACE;

    m_viewport = viewport;
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::SetInstanceBatches( CInstanceBatchBuilder* batches )
{GUCEF_TRACE;

    m_batches = batches;
}

/*-------------------------------------------------------------------------*/

const CBakedLightingBuilder*
CSceneLoaderHooks::GetBakedLighting( void ) const
{GUCEF_TRACE;

    return m_bakedLighting;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSceneLoaderHooks::GetBakedLightingFile( void ) const
{GUCEF_TRACE;

    return m_bakedLightingFile;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneLoaderHooks::GetBakedBindingCount( void ) const
{GUCEF_TRACE;

    return m_bakedBindingCount;
}

/*-------------------------------------------------------------------------*/

CSceneLook*
CSceneLoaderHooks::GetLook( void ) const
{GUCEF_TRACE;

    return m_look;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSceneLoaderHooks::GetLookFile( void ) const
{GUCEF_TRACE;

    return m_lookFile;
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::SelectBakedLighting( Ogre::SceneManager& sceneManager, const CORE::CString& file, const CORE::CString& group, const CORE::CString& namePrefix,
                                        const MATERIAL::CBakedLightingData* data, MATERIAL::CBakedLightingDefinition& definition )
{GUCEF_TRACE;

    typedef MATERIAL::CBakedLightingDefinition TDefinition;
    const CORE::CString subject = "The baked lighting " + file + ": ";

    // the probes: the runtime samples one field
    for ( size_t f=1; f<definition.probeFields.size(); ++f )
        AddProblem( subject + "the probe field " + CORE::UInt32ToString( (UInt32) f ) + " is left out: the runtime samples the first probe field" );
    if ( definition.probeFields.size() > 1 )
        definition.probeFields.resize( 1 );
    if ( !definition.probeFields.empty() && ( GUCEF_NULL == data || data->FindFieldAt( definition.probeFields[ 0 ].offset ) < 0 ) )
    {
        AddProblem( subject + "the light probe field is left out: it is not in the probes file " + definition.probesFile );
        definition.probeFields.clear();
    }

    // the pages: every texture of a page must be there
    GUCEF::vector< UInt8 > pageUsable( definition.pages.size(), 1 );
    for ( size_t p=0; p<definition.pages.size(); ++p )
    {
        const TDefinition::CPage& page = definition.pages[ p ];
        const CORE::CString* textures[ 4 ] = { &page.texture, &page.direction, &page.skyOcclusion, &page.aoMask };
        for ( UInt32 t=0; t<4; ++t )
        {
            if ( !textures[ t ]->IsNULLOrEmpty() && !IsTextureAvailable( *textures[ t ], group ) )
            {
                if ( 0 != pageUsable[ p ] )
                    AddProblem( subject + "the page " + CORE::UInt32ToString( (UInt32) p ) + " is left out: the texture " + *textures[ t ] + " is not in the resource group" );
                pageUsable[ p ] = 0;
            }
        }
    }

    // the reflection probes
    TDefinition::TReflectionProbeVector probes;
    for ( size_t r=0; r<definition.reflectionProbes.size(); ++r )
    {
        TDefinition::CReflectionProbe probe = definition.reflectionProbes[ r ];
        if ( GUCEF_NULL == FindSceneNode( sceneManager, namePrefix + probe.node ) )
            AddProblem( subject + "the reflection probe of the node " + probe.node + " is left out: the node is not in the scene" );
        else
        if ( !IsTextureAvailable( probe.cube, group ) )
            AddProblem( subject + "the reflection probe of the node " + probe.node + " is left out: the cube " + probe.cube + " is not in the resource group" );
        else
        {
            probe.node = namePrefix + probe.node;
            probes.push_back( probe );
        }
    }
    definition.reflectionProbes = probes;

    // the lights
    TDefinition::TLightVector lights;
    for ( size_t l=0; l<definition.lights.size(); ++l )
    {
        TDefinition::CLight light = definition.lights[ l ];
        if ( !HasLight( FindSceneNode( sceneManager, namePrefix + light.node ) ) )
            AddProblem( subject + "the light " + light.node + " is left out: the node is not in the scene or has no light" );
        else
        {
            light.node = namePrefix + light.node;
            lights.push_back( light );
        }
    }
    definition.lights = lights;

    // the bindings
    TDefinition::TBindingVector bindings;
    for ( size_t b=0; b<definition.bindings.size(); ++b )
    {
        TDefinition::CBinding binding = definition.bindings[ b ];
        const bool isBatch = binding.node.IsNULLOrEmpty();
        const CORE::CString name = isBatch ? "the instance batch " + binding.batch : "the node " + binding.node;
        CORE::CString reason;

        if ( binding.page >= 0 && 0 == pageUsable[ (size_t) binding.page ] )
            reason = "its lightmap page " + CORE::UInt32ToString( (UInt32) binding.page ) + " is left out";
        else
        if ( binding.shadowPage >= 0 && 0 == pageUsable[ (size_t) binding.shadowPage ] )
            reason = "its shadow map page " + CORE::UInt32ToString( (UInt32) binding.shadowPage ) + " is left out";
        else
        if ( binding.page >= 0 && IsShadowEncoding( definition.pages[ (size_t) binding.page ].encoding ) )
            reason = "its lightmap page " + CORE::UInt32ToString( (UInt32) binding.page ) + " is a shadow map";
        else
        if ( binding.shadowPage >= 0 && !IsShadowEncoding( definition.pages[ (size_t) binding.shadowPage ].encoding ) )
            reason = "its shadow map page " + CORE::UInt32ToString( (UInt32) binding.shadowPage ) + " is not a shadow map";
        else
        if ( binding.usesProbes && definition.probeFields.empty() )
            reason = "it uses the light probes and the definition has no probe field the runtime can use";

        for ( UInt32 c=0; c<4 && reason.IsNULLOrEmpty(); ++c )
            if ( !binding.channelLights[ c ].IsNULLOrEmpty() )
            {
                if ( !HasLight( FindSceneNode( sceneManager, namePrefix + binding.channelLights[ c ] ) ) )
                    reason = "the light " + binding.channelLights[ c ] + " of its shadow map channel " + CORE::UInt32ToString( c ) + " is not in the scene";
                else
                    binding.channelLights[ c ] = namePrefix + binding.channelLights[ c ];
            }

        if ( reason.IsNULLOrEmpty() && !isBatch )
        {
            Ogre::SceneNode* node = FindSceneNode( sceneManager, namePrefix + binding.node );
            if ( GUCEF_NULL == node )
                reason = "the node is not in the scene";
            else
            {
                Ogre::Entity* entity = FindEntity( *node );
                if ( GUCEF_NULL == entity )
                    reason = "the node has no entity";
                else
                if ( binding.lod > entity->getNumManualLodLevels() )
                    reason = "the entity has " + CORE::UInt32ToString( (UInt32) entity->getNumManualLodLevels() ) + " manual levels of detail and the binding is that of level " + CORE::UInt32ToString( binding.lod );
                else
                    binding.node = namePrefix + binding.node;
            }
        }
        else
        if ( reason.IsNULLOrEmpty() )
        {
            const Int32 built = GUCEF_NULL == m_batches ? -1 : m_batches->FindBuiltBatch( binding.batch );
            if ( GUCEF_NULL == m_batches )
                reason = "the application gave the hooks no instance batches";
            else
            if ( built < 0 )
                reason = "the instance batch is not built";
            else
            if ( 0 != binding.instanceBiasesLength )
            {
                const Int32 block = GUCEF_NULL == data ? -1 : data->FindInstanceBiasesAt( binding.instanceBiasesOffset );
                Ogre::SceneNode* parent = GUCEF_NULL;
                const SFX::CInstanceBatchFile::SBatch* batch = GUCEF_NULL;
                if ( block < 0 )
                    reason = "its instance biases are not in the probes file";
                else
                if ( m_batches->GetBuiltBatch( (UInt32) built, parent, batch ) && GUCEF_NULL != batch &&
                     data->instanceBiases[ (size_t) block ].size() != (size_t) batch->GetInstanceCount() * 4 )
                    reason = "the batch has " + CORE::UInt32ToString( batch->GetInstanceCount() ) + " instances and the file has " +
                             CORE::UInt32ToString( (UInt32) ( data->instanceBiases[ (size_t) block ].size() / 4 ) ) + " instance biases";
            }
        }

        if ( reason.IsNULLOrEmpty() )
            bindings.push_back( binding );
        else
            AddProblem( subject + "the binding of " + name + " is left out: " + reason );
    }
    definition.bindings = bindings;
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::ApplyBakedLighting( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group, const CORE::CString& namePrefix )
{GUCEF_TRACE;

    CORE::CString file;
    if ( !m_settings.useBakedLighting || !GetNodeText( root, "sceneBakedLighting", file ) || file.IsNULLOrEmpty() )
        return;
    const CORE::CString subject = "The baked lighting " + file;

    if ( GUCEF_NULL != m_bakedLighting )
    {
        AddProblem( subject + " is left out: the baked lighting " + m_bakedLightingFile + " is applied already" );
        return;
    }
    if ( GUCEF_NULL == Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
    {
        AddProblem( subject + " is left out: the run time shader system is not started (COgreRootSetup::StartShaderGenerator)" );
        return;
    }

    CORE::CString problem;
    Ogre::String content;
    if ( !ReadResource( file, group, content, problem ) )
    {
        AddProblem( subject + " is left out: " + problem );
        return;
    }
    CORE::CDynamicBuffer buffer( content.c_str(), (UInt32) content.size(), true );
    CORE::CDynamicBufferAccess access( buffer );
    MATERIAL::CBakedLightingDefinition definition;
    if ( !MATERIAL::CBakedLightingDefinition::Load( access, file, definition, problem ) || !definition.Validate( problem ) )
    {
        AddProblem( subject + " is left out: " + problem );
        return;
    }

    MATERIAL::CBakedLightingData data;
    bool hasData = false;
    if ( !definition.probesFile.IsNULLOrEmpty() )
    {
        Ogre::String probes;
        if ( !ReadResource( definition.probesFile, group, probes, problem ) )
            AddProblem( subject + ": the probes file is not used: " + problem );
        else
        {
            CORE::CDynamicBuffer probeBuffer( probes.c_str(), (UInt32) probes.size(), true );
            CORE::CDynamicBufferAccess probeAccess( probeBuffer );
            if ( data.Load( probeAccess, problem ) )
                hasData = true;
            else
                AddProblem( subject + ": the probes file " + definition.probesFile + " is not used: " + problem );
        }
    }

    SelectBakedLighting( sceneManager, file, group, namePrefix, hasData ? &data : GUCEF_NULL, definition );
    if ( definition.bindings.empty() && definition.reflectionProbes.empty() && definition.probeFields.empty() )
    {
        // the baked and mixed lights would be masked from every object without anything baked to take their place
        AddProblem( subject + " is left out: nothing of it can be applied" );
        return;
    }

    CBakedLightingBuilder* builder = GUCEF_NEW CBakedLightingBuilder();
    builder->SetInstanceBatches( m_batches );
    if ( !builder->Apply( &sceneManager, definition, hasData ? &data : GUCEF_NULL, group, problem ) )
    {
        GUCEF_DELETE builder;
        AddProblem( subject + " cannot be applied: " + problem );
        return;
    }
    m_bakedLighting = builder;
    m_bakedLightingFile = file;
    m_bakedBindingCount = (UInt32) definition.bindings.size();
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::BuildInstanceBatches( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_batches && m_batches != m_ownBatches )
        return;
    GUCEF::vector< Ogre::SceneNode* > nodes;
    FindNodesWithUserData( root, "instanceBatchFile", nodes );
    if ( nodes.empty() )
        return;
    if ( GUCEF_NULL == m_ownBatches )
        m_ownBatches = GUCEF_NEW CInstanceBatchBuilder();
    m_batches = m_ownBatches;
    CORE::CString problem;
    m_ownBatches->BuildFromSceneNodes( sceneManager, root, group, problem );
    if ( !problem.IsNULLOrEmpty() )
        AddProblem( "An instance batch of the scene is left out: " + problem );
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::ApplyLook( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group, const CORE::CString& namePrefix )
{GUCEF_TRACE;

    CORE::CString file;
    if ( !m_settings.useLook || !GetNodeText( root, "sceneLook", file ) || file.IsNULLOrEmpty() )
        return;
    const CORE::CString subject = "The scene look " + file + " is left out: ";

    if ( GUCEF_NULL != m_look )
    {
        AddProblem( subject + "the scene look " + m_lookFile + " is made already" );
        return;
    }
    if ( GUCEF_NULL == m_viewport )
    {
        AddProblem( subject + "the application gave the hooks no viewport (SetViewport)" );
        return;
    }
    if ( !namePrefix.IsNULLOrEmpty() )
    {
        AddProblem( subject + "the names the look refers to are those of the scene file and the scene has the name prefix " + namePrefix );
        return;
    }

    CORE::CString problem;
    CORE::CDataNode document;
    if ( !ReadDocument( file, group, CORE::ExtractFileExtention( file ), document, problem ) )
    {
        AddProblem( subject + problem );
        return;
    }
    MATERIAL::CSceneLookDefinition definition;
    const CORE::CDataNodeSerializableSettings settings;
    if ( !definition.Deserialize( UnwrapDocument( document ), settings ) )
    {
        AddProblem( subject + "it is no valid scene look" );
        return;
    }
    CSceneLook* look = GUCEF_NEW CSceneLook();
    if ( !look->Create( &sceneManager, m_viewport, definition, group, problem ) )
    {
        GUCEF_DELETE look;
        AddProblem( subject + problem );
        return;
    }
    m_look = look;
    m_lookFile = file;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
CSceneLoaderHooks::ParseVolumeSpec( const CORE::CString& text, SVolumeSpec& spec, CORE::CString& problem )
{GUCEF_TRACE;

    SVolumeSpec parsed;
    const CORE::CString::StringVector words = text.ParseElements( ' ', false );
    UInt32 used = 0;
    bool hasSize = false;
    for ( size_t w=0; w<words.size(); ++w )
    {
        const CORE::CString& word = words[ w ];
        if ( word.IsNULLOrEmpty() )
            continue;
        const Int32 equals = word.HasChar( '=', true );
        if ( 0 == used++ )
        {
            if ( equals >= 0 )
            {
                problem = "the volume has no name: the text starts with " + word;
                return false;
            }
            parsed.name = word;
            continue;
        }
        if ( equals < 1 )
        {
            problem = "the word \"" + word + "\" is no key=value";
            return false;
        }
        const CORE::CString key = word.SubstrToIndex( (UInt32) equals, true );
        const CORE::CString value = word.SubstrToIndex( (UInt32) equals + 1, false );
        if ( key == "size" )
        {
            if ( !ParseNumberList( value, parsed.size, 3 ) || !( parsed.size[ 0 ] > 0.0f ) || !( parsed.size[ 1 ] > 0.0f ) || !( parsed.size[ 2 ] > 0.0f ) )
            {
                problem = "size= is not three numbers above 0 (\"x,y,z\")";
                return false;
            }
            hasSize = true;
        }
        else
        if ( key == "terrain" )
            parsed.terrainNode = value;
        else
        if ( key == "type" )
        {
            parsed.hasWorldHeight = parsed.hasSurface = false;
            const CORE::CString::StringVector types = value.ParseElements( '+', false );
            for ( size_t t=0; t<types.size(); ++t )
            {
                if ( types[ t ] == "worldHeight" )
                    parsed.hasWorldHeight = true;
                else
                if ( types[ t ] == "surface" )
                    parsed.hasSurface = true;
                else
                {
                    problem = "type=" + value + " has the unknown type \"" + types[ t ] + "\" (worldHeight, surface)";
                    return false;
                }
            }
            if ( !parsed.hasWorldHeight && !parsed.hasSurface )
            {
                problem = "type= names no type (worldHeight, surface)";
                return false;
            }
        }
        else
        if ( key == "levels" || key == "resolution" || key == "mips" )
        {
            UInt32 number = 0;
            if ( !ParseCount( value, number ) || 0 == number )
            {
                problem = key + "= is not a number above 0";
                return false;
            }
            ( key == "levels" ? parsed.levels : key == "mips" ? parsed.mips : parsed.resolution ) = number;
        }
        else
        if ( key == "firstLevelSide" )
        {
            Float32 side = 0.0f;
            if ( !ParseNumberList( value, &side, 1 ) || !( side > 0.0f ) )
            {
                problem = "firstLevelSide= is not a number above 0";
                return false;
            }
            parsed.firstLevelSide = side;
        }
        else
        {
            problem = "the key \"" + key + "\" is unknown (size, terrain, type, levels, resolution, firstLevelSide, mips)";
            return false;
        }
    }
    if ( 0 == used )
    {
        problem = "the text is empty";
        return false;
    }
    if ( !hasSize )
    {
        problem = "the volume " + parsed.name + " has no size=";
        return false;
    }
    spec = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::ApplyScene( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group, const CORE::CString& sceneName, const CORE::CString& namePrefix )
{GUCEF_TRACE;

    m_sceneManager = &sceneManager;
    m_sceneManagerName = sceneManager.getName().c_str();
    m_collectionCount = 0;
    m_boundLights = 0;
    ResetWind();
    CActiveSceneScope activeScene( sceneManager );

    LoadParameterCollections( group, sceneName );
    BuildInstanceBatches( sceneManager, root, group );
    ApplyWind( root );
    ApplyLightProfiles( root, group );
    LoadExpansionChunks( sceneManager, root, group, namePrefix );
    CORE::CString::StringVector problems;
    CSubMeshMaterials::ApplyScene( root, group, problems );
    for ( size_t p=0; p<problems.size(); ++p )
        AddProblem( problems[ p ] );
    LoadSequences( sceneManager, root, group, namePrefix );
    ApplyBakedLighting( sceneManager, root, group, namePrefix );
    ApplyLook( sceneManager, root, group, namePrefix );

    // the terrains that a world height volume names keep their heights
    m_wantedTerrains.clear();
    GUCEF::vector< Ogre::SceneNode* > volumes;
    FindNodesWithUserData( root, "rvt", volumes );
    for ( size_t v=0; v<volumes.size(); ++v )
    {
        CORE::CString text, problem;
        SVolumeSpec spec;
        if ( GetNodeText( *volumes[ v ], "rvt", text ) && ParseVolumeSpec( text, spec, problem ) )
            AddUnique( m_wantedTerrains, spec.terrainNode );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneLoaderHooks::HasGrass( const CTerrainDefinition& definition )
{GUCEF_TRACE;

    if ( !definition.grassMaps.empty() || !definition.details.empty() )
        return true;
    for ( size_t l=0; l<definition.layers.size(); ++l )
        if ( !definition.layers[ l ].GetGrass().empty() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CSceneLoaderHooks::EBuiltPath
CSceneLoaderHooks::ChooseTerrainPath( const SSettings& settings, const CTerrainDefinition& definition, bool isTerrainSupported )
{GUCEF_TRACE;

    if ( !isTerrainSupported || TERRAINPATH_MESH == settings.terrainPath )
        return BUILTPATH_MESH;
    if ( TERRAINPATH_AUTO == settings.terrainPath && HOLEPATH_MESH == settings.holePath && HasHoles( definition ) )
        return BUILTPATH_MESH;
    return BUILTPATH_OGRE;
}

/*-------------------------------------------------------------------------*/

CSceneLoaderHooks::EBuiltPath
CSceneLoaderHooks::ChooseTerrainPath( const CTerrainDefinition& definition ) const
{GUCEF_TRACE;

    return ChooseTerrainPath( m_settings, definition, CTerrainBuilder::IsSupported() );
}

/*-------------------------------------------------------------------------*/

CSceneLoaderHooks::STerrain*
CSceneLoaderHooks::FindTerrain( const CORE::CString& nodeName ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<m_terrains.size(); ++t )
        if ( m_terrains[ t ]->nodeName == nodeName )
            return m_terrains[ t ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLoaderHooks::BuildMeshTerrain( Ogre::SceneManager& sceneManager, const CORE::CString& nodeName, const Ogre::Vector3& origin, const CTerrainDefinition& definition,
                                     const GUCEF::vector< UInt16 >& samples, const CORE::CString& group, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL != FindTerrain( nodeName ) )
    {
        problem = "the terrain of the node " + nodeName + " is built already";
        return false;
    }
    m_sceneManager = &sceneManager;
    m_sceneManagerName = sceneManager.getName().c_str();

    STerrain* terrain = GUCEF_NEW STerrain();
    terrain->nodeName = nodeName;
    terrain->origin = origin;
    terrain->path = BUILTPATH_MESH;
    terrain->node = sceneManager.getRootSceneNode()->createChildSceneNode( origin );
    terrain->mesh = GUCEF_NEW CTerrainMeshBuilder();
    terrain->mesh->SetOptions( m_settings.mesh );
    if ( !terrain->mesh->Build( definition, samples, group, sceneManager, *terrain->node, problem ) )
    {
        terrain->mesh->Destroy();
        GUCEF_DELETE terrain->mesh;
        sceneManager.getRootSceneNode()->removeAndDestroyChild( terrain->node );
        GUCEF_DELETE terrain;
        return false;
    }
    m_terrains.push_back( terrain );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::LoadFoliage( const CTerrainDefinition& definition, const CORE::CString& group, CGrassField& field )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    AddUnique( names, definition.foliageFile );
    for ( size_t m=0; m<definition.grassMaps.size(); ++m )
        AddUnique( names, definition.grassMaps[ m ].GetGrass().GetFoliage() );
    for ( size_t l=0; l<definition.layers.size(); ++l )
        for ( size_t g=0; g<definition.layers[ l ].GetGrass().size(); ++g )
            AddUnique( names, definition.layers[ l ].GetGrass()[ g ].GetFoliage() );

    for ( size_t n=0; n<names.size(); ++n )
    {
        // the data store codec of a foliage definition is the last extension of its name, as SFX::CFoliageDefinition::Load() has it
        CORE::CDataNode document;
        CORE::CString problem;
        SFX::CFoliageDefinition foliage;
        const CORE::CDataNodeSerializableSettings settings;
        if ( !ReadDocument( names[ n ], group, SFX::CFoliageDefinition::GetCodecOfFileName( names[ n ] ), document, problem ) )
            AddProblem( "The foliage definition " + names[ n ] + " of the terrain " + definition.name + " cannot be read: " + problem );
        else
        if ( !foliage.Deserialize( UnwrapDocument( document ), settings ) )
            AddProblem( "The foliage definition " + names[ n ] + " of the terrain " + definition.name + " is no valid foliage definition" );
        else
            field.AddFoliage( names[ n ], foliage );
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::RegisterTerrain( Ogre::SceneManager& sceneManager, const CORE::CString& nodeName, const Ogre::Vector3& origin, const CTerrainDefinition& definition,
                                    const GUCEF::vector< UInt16 >& samples, const CORE::CString& group, EBuiltPath path )
{GUCEF_TRACE;

    m_sceneManager = &sceneManager;
    m_sceneManagerName = sceneManager.getName().c_str();

    STerrain* terrain = FindTerrain( nodeName );
    if ( GUCEF_NULL == terrain )
    {
        terrain = GUCEF_NEW STerrain();
        terrain->nodeName = nodeName;
        terrain->origin = origin;
        terrain->path = path;
        m_terrains.push_back( terrain );
    }

    bool wanted = false;
    for ( size_t w=0; w<m_wantedTerrains.size() && !wanted; ++w )
        wanted = m_wantedTerrains[ w ] == nodeName;
    if ( wanted )
    {
        terrain->definition = definition;
        terrain->samples = samples;
    }

    if ( m_settings.useGrass && HasGrass( definition ) )
    {
        if ( GUCEF_NULL == terrain->node )
            terrain->node = sceneManager.getRootSceneNode()->createChildSceneNode( origin );
        CGrassField* field = GUCEF_NEW CGrassField();
        field->SetSettings( m_settings.grass );
        LoadFoliage( definition, group, *field );
        CORE::CString problem;
        if ( field->Attach( sceneManager, *terrain->node, definition, samples, group, problem ) )
        {
            terrain->grass = field;
            const CORE::CString::StringVector& refusals = field->GetRefusals();
            for ( size_t r=0; r<refusals.size(); ++r )
                AddProblem( "Grass of the terrain " + definition.name + ": " + refusals[ r ] );
        }
        else
        {
            AddProblem( "The grass of the terrain " + definition.name + " cannot be attached: " + problem );
            GUCEF_DELETE field;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::ApplyVolumes( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group )
{GUCEF_TRACE;

    GUCEF::vector< Ogre::SceneNode* > nodes;
    FindNodesWithUserData( root, "rvt", nodes );
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        Ogre::SceneNode& node = *nodes[ n ];
        const CORE::CString nodeName( node.getName().c_str() );
        CORE::CString text, problem;
        SVolumeSpec spec;
        if ( !GetNodeText( node, "rvt", text ) || !ParseVolumeSpec( text, spec, problem ) )
        {
            AddProblem( "The runtime virtual texture volume of the node " + nodeName + " is left out: " + ( problem.IsNULLOrEmpty() ? CORE::CString( "its user data is no text" ) : problem ) );
            continue;
        }
        if ( GUCEF_NULL != CRuntimeVirtualTexture::Find( spec.name ) )
        {
            AddProblem( "The runtime virtual texture volume " + spec.name + " of the node " + nodeName + " is left out: a volume of that name exists" );
            continue;
        }

        CRuntimeVirtualTexture* volume = GUCEF_NEW CRuntimeVirtualTexture( spec.name );
        volume->SetVolume( node._getDerivedPosition(), node._getDerivedOrientation(), Ogre::Vector3( spec.size[ 0 ], spec.size[ 1 ], spec.size[ 2 ] ) );
        bool made = false;
        if ( spec.hasWorldHeight )
        {
            const STerrain* terrain = spec.terrainNode.IsNULLOrEmpty() ? GUCEF_NULL : FindTerrain( spec.terrainNode );
            if ( spec.terrainNode.IsNULLOrEmpty() )
                AddProblem( "The world height of the volume " + spec.name + " is left out: it has no terrain=" );
            else
            if ( GUCEF_NULL == terrain || terrain->samples.empty() )
                AddProblem( "The world height of the volume " + spec.name + " is left out: the scene has no built terrain on the node " + spec.terrainNode );
            else
            if ( volume->BuildWorldHeight( terrain->definition, terrain->samples, terrain->origin, group, problem ) )
                made = true;
            else
                AddProblem( "The world height of the volume " + spec.name + " cannot be built: " + problem );
        }
        if ( spec.hasSurface )
        {
            volume->SetMipCount( 0 != spec.mips ? spec.mips : m_settings.virtualTextureMips );
            if ( !CRuntimeVirtualTexture::IsClipmapSupported() )
                AddProblem( "The surface of the volume " + spec.name + " is left out: the render system has fewer than 2 multiple render targets" );
            else
            if ( volume->CreateClipmap( sceneManager, 0 != spec.levels ? spec.levels : m_settings.virtualTextureLevels, 0 != spec.resolution ? spec.resolution : m_settings.virtualTextureResolution,
                                        spec.firstLevelSide, group, problem ) )
                made = true;
            else
                AddProblem( "The surface of the volume " + spec.name + " cannot be made: " + problem );
        }
        if ( made )
            m_volumes.push_back( volume );
        else
            GUCEF_DELETE volume;
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_look )
        m_look->Update( deltaSeconds, GUCEF_NULL != m_viewport ? m_viewport->getCamera() : GUCEF_NULL );
    for ( size_t s=0; s<m_sequences.size(); ++s )
        if ( m_sequences[ s ]->player.IsPlaying() )
            m_sequences[ s ]->player.Update( deltaSeconds );
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::Update( const Ogre::Camera& camera, Float32 deltaSeconds )
{GUCEF_TRACE;

    const Ogre::Vector3 position = camera.getDerivedPosition();
    for ( size_t t=0; t<m_terrains.size(); ++t )
    {
        if ( GUCEF_NULL != m_terrains[ t ]->mesh )
            m_terrains[ t ]->mesh->Update( camera );
        if ( GUCEF_NULL != m_terrains[ t ]->grass )
            m_terrains[ t ]->grass->Update( position );
    }
    for ( size_t v=0; v<m_volumes.size(); ++v )
        if ( m_volumes[ v ]->HasClipmap() )
            m_volumes[ v ]->Update( position );
    Update( deltaSeconds );
}

/*-------------------------------------------------------------------------*/

void
CSceneLoaderHooks::Clear( void )
{GUCEF_TRACE;

    // after the shutdown of Ogre, or of the scene manager, there is nothing left to take things out of
    bool live = GUCEF_NULL != m_sceneManager && GUCEF_NULL != Ogre::Root::getSingletonPtr();
    if ( live )
    {
        try
        {
            live = Ogre::Root::getSingleton().hasSceneManager( m_sceneManagerName.STL_String() ) && Ogre::Root::getSingleton().getSceneManager( m_sceneManagerName.STL_String() ) == m_sceneManager;
        }
        catch ( const Ogre::Exception& )
        {
            live = false;
        }
    }

    // the look was made after the baked lighting
    if ( GUCEF_NULL != m_look )
    {
        // without the Ogre objects it works on, the look is only memory: it is not destroyed, as that would touch them
        if ( live )
            GUCEF_DELETE m_look;
        m_look = GUCEF_NULL;
    }
    m_lookFile.Clear();
    if ( GUCEF_NULL != m_bakedLighting )
    {
        if ( live )
        {
            m_bakedLighting->Remove();
            GUCEF_DELETE m_bakedLighting;
        }
        m_bakedLighting = GUCEF_NULL;
    }
    m_bakedLightingFile.Clear();
    m_bakedBindingCount = 0;
    if ( GUCEF_NULL != m_ownBatches )
    {
        // without the scene manager the batches are only memory: the builder would touch the scene when it goes
        if ( live )
            GUCEF_DELETE m_ownBatches;
        if ( m_batches == m_ownBatches )
            m_batches = GUCEF_NULL;
        m_ownBatches = GUCEF_NULL;
    }

    for ( size_t s=0; s<m_sequences.size(); ++s )
    {
        if ( live )
            m_sequences[ s ]->player.Unbind();
        GUCEF_DELETE m_sequences[ s ];
    }
    m_sequences.clear();

    for ( size_t v=0; v<m_volumes.size(); ++v )
    {
        if ( live )
            GUCEF_DELETE m_volumes[ v ];
    }
    m_volumes.clear();

    for ( size_t t=0; t<m_terrains.size(); ++t )
    {
        STerrain* terrain = m_terrains[ t ];
        if ( live )
        {
            if ( GUCEF_NULL != terrain->grass )
            {
                terrain->grass->Detach();
                GUCEF_DELETE terrain->grass;
            }
            if ( GUCEF_NULL != terrain->mesh )
            {
                terrain->mesh->Destroy();
                GUCEF_DELETE terrain->mesh;
            }
            if ( GUCEF_NULL != terrain->node )
            {
                terrain->node->removeAndDestroyAllChildren();
                m_sceneManager->getRootSceneNode()->removeAndDestroyChild( terrain->node );
            }
        }
        GUCEF_DELETE terrain;
    }
    m_terrains.clear();
    m_wantedTerrains.clear();

    if ( live )
        m_expansion.Clear();
    m_expansionManifest.Clear();

    if ( live || GUCEF_NULL != Ogre::Root::getSingletonPtr() )
        ResetWind();
    m_hasWind = false;
    m_windNode.Clear();
    m_collectionCount = 0;
    m_boundLights = 0;
    m_problems.clear();
    m_sceneManager = GUCEF_NULL;
    m_sceneManagerName.Clear();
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
