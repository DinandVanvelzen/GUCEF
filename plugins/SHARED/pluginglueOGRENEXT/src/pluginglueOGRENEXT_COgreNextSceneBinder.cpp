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

#include "OgreCamera.h"
#include "OgreHlms.h"
#include "OgreHlmsDatablock.h"
#include "OgreHlmsManager.h"
#include "OgreItem.h"
#include "OgreLight.h"
#include "OgreParticleSystemManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#include "gucefMATERIAL_CBakedLightingData.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#include "gucefMATERIAL_CBakedLightingDefinition.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#include "gucefMATERIAL_CMaterialParameterCollection.h"
#define GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#endif /* GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_SFX_CINSTANCEBATCHFILE_H
#include "gucefSFX_CInstanceBatchFile.h"
#define GUCEF_SFX_CINSTANCEBATCHFILE_H
#endif /* GUCEF_SFX_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#include "pluginglueOGRE_CLevelSequencePlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H
#include "pluginglueOGRENEXT_COgreNextLightProfiles.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEWARMUP_H
#include "pluginglueOGRENEXT_COgreNextSceneWarmUp.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEWARMUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEWARMUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H
#include "pluginglueOGRENEXT_COgreNextTerrainFactories.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#include "pluginglueOGRENEXT_COgreNextSceneBinder.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H ? */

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

/** The collection of the wind that material graphs read */
const char* const WindCollection = "gucef:wind";

/*-------------------------------------------------------------------------*/

/** Reads a resource whole; false with the reason */
bool
ReadResource( const CORE::CString& name, const CORE::CString& group, CORE::CDynamicBuffer& content, CORE::CString& problem )
{GUCEF_TRACE;

    try
    {
        const Ogre::String text = Ogre::ResourceGroupManager::getSingleton().openResource( name.STL_String(), group.STL_String() )->getAsString();
        content.CopyFrom( (UInt32) text.size(), text.c_str() );
        content.SetDataSize( (UInt32) text.size() );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getDescription();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetText( const CORE::CDataNode& userData, const CORE::CString& name )
{GUCEF_TRACE;

    return userData.GetAttributeValueOrChildValueByName( name ).AsString();
}

/*-------------------------------------------------------------------------*/

/** The first node of a name below 'root', NULL without one */
Ogre::SceneNode*
FindNode( Ogre::SceneNode& root, const CORE::CString& name )
{GUCEF_TRACE;

    Ogre::Node::NodeVecIterator children = root.getChildIterator();
    while ( children.hasMoreElements() )
    {
        Ogre::SceneNode* child = static_cast< Ogre::SceneNode* >( children.getNext() );
        if ( name == CORE::CString( child->getName() ) )
            return child;
        Ogre::SceneNode* found = FindNode( *child, name );
        if ( GUCEF_NULL != found )
            return found;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The name of the user data of the n-th entry of a node: "<name>", "<name>_2", ... */
CORE::CString
GetIndexedName( const char* name, UInt32 index )
{GUCEF_TRACE;

    return 0 == index ? CORE::CString( name ) : CORE::CString( name ) + "_" + CORE::UInt32ToString( index + 1 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextSceneBinder::COgreNextSceneBinder( void )
    : m_isWarm( false )
    , m_sceneName()
    , m_group()
    , m_target( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_shadowNode()
    , m_extras()
    , m_instances( GUCEF_NULL )
    , m_bakedLighting( GUCEF_NULL )
    , m_look()
    , m_sceneManager( GUCEF_NULL )
    , m_terrainFactory( GUCEF_NULL )
    , m_terrains()
    , m_terrainNodes()
    , m_terrainProblems()
    , m_virtualTextureVolumes()
    , m_virtualTextures()
    , m_checkedExtensions( 0 )
    , m_isSampled( false )
    , m_sequences()
    , m_profileLights()
    , m_windNode()
    , m_problems()
{GUCEF_TRACE;

    for ( UInt32 f=0; f<FEATURE_COUNT; ++f )
        m_features[ f ] = true;
}

/*-------------------------------------------------------------------------*/

COgreNextSceneBinder::~COgreNextSceneBinder()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::Enable( EFeature feature, bool enabled )
{GUCEF_TRACE;

    m_features[ feature ] = enabled;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneBinder::IsEnabled( EFeature feature ) const
{GUCEF_TRACE;

    return m_features[ feature ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::SetTarget( Ogre::TextureGpu* target, Ogre::Camera* camera, const CORE::CString& shadowNode )
{GUCEF_TRACE;

    m_target = target;
    m_camera = camera;
    m_shadowNode = shadowNode;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::AddProblem( const CORE::CString& problem )
{GUCEF_TRACE;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneBinder: " << m_sceneName << ": " << problem );
    m_problems.push_back( problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneBinder::Load( const CORE::CString& sceneName, const CORE::CString& group, const CORE::CString& meshGroup )
{GUCEF_TRACE;

    Clear();
    m_sceneName = sceneName;
    m_group = group;
    const bool isLoaded = m_extras.Load( sceneName, group, meshGroup );
    if ( !isLoaded )
        m_problems = m_extras.GetProblems();
    return isLoaded;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::Apply( Ogre::SceneManager& sceneManager, Ogre::SceneNode& dynamicRoot, Ogre::SceneNode* staticRoot, CIOgreNextSceneImporter* importer )
{GUCEF_TRACE;

    // each part owns what it made, which a second call would lose
    Detach();
    m_extras.Apply( sceneManager, dynamicRoot, staticRoot, importer );
    m_problems = m_extras.GetProblems();
    const CORE::CDataNode* document = m_extras.GetDocument();
    if ( GUCEF_NULL == document )
        return;
    const CORE::CDataNode none;
    const CORE::CDataNode* found = document->FindChild( "userData" );
    const CORE::CDataNode& userData = GUCEF_NULL != found ? *found : none;
    COgreNextHlmsPbs* hlms = COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
    try
    {
        // the derived places of the nodes, which the wind and the batches read
        dynamicRoot._getFullTransformUpdated();
        if ( GUCEF_NULL != hlms && m_features[ FEATURE_COLLECTIONS ] )
            ApplyCollections( *hlms );
        if ( GUCEF_NULL != hlms && m_features[ FEATURE_WIND ] )
            ApplyWind( *hlms );
        // the baked light has a place for each instance of a batch that it names, so it is read first
        const CORE::CString bakedLighting = GetText( userData, "sceneBakedLighting" );
        MATERIAL::CBakedLightingDefinition bakedDefinition;
        bool hasBakedLighting = false;
        if ( m_features[ FEATURE_BAKED_LIGHTING ] && !bakedLighting.IsNULLOrEmpty() )
        {
            if ( GUCEF_NULL != hlms )
                hasBakedLighting = ReadBakedLighting( bakedLighting, bakedDefinition );
            else
                AddProblem( "The baked lighting " + bakedLighting + " is left out: the PBS of GUCEF is not registered" );
        }
        if ( m_features[ FEATURE_INSTANCES ] )
            ApplyInstances( sceneManager, importer, bakedDefinition );
        if ( hasBakedLighting )
            ApplyBakedLighting( sceneManager, *hlms, bakedLighting, bakedDefinition );
        if ( GUCEF_NULL != hlms && m_features[ FEATURE_LIGHT_PROFILES ] )
            ApplyLightProfiles( *hlms );
        const CORE::CString sequences = GetText( userData, "sequences" );
        if ( m_features[ FEATURE_SEQUENCES ] && !sequences.IsNULLOrEmpty() )
            ApplySequences( sceneManager, sequences );
        m_sceneManager = &sceneManager;
        if ( m_features[ FEATURE_TERRAINS ] )
            ApplyTerrains( sceneManager );
        if ( GUCEF_NULL != hlms && m_features[ FEATURE_VIRTUAL_TEXTURES ] )
            ApplyVirtualTextures( *document, dynamicRoot, staticRoot );
        const CORE::CString look = GetText( userData, "sceneLook" );
        if ( m_features[ FEATURE_LOOK ] && !look.IsNULLOrEmpty() )
            ApplyLook( sceneManager, look );
    }
    catch ( const Ogre::Exception& e )
    {
        AddProblem( "Not all of the scene could be applied: " + CORE::CString( e.getFullDescription() ) );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::ApplyCollections( COgreNextHlmsPbs& hlms )
{GUCEF_TRACE;

    const Int32 slash = m_sceneName.HasChar( '/', false );
    const CORE::CString folder = slash < 0 ? CORE::CString::Empty : m_sceneName.SubstrToIndex( (UInt32) slash + 1, true );
    const Ogre::StringVectorPtr names = Ogre::ResourceGroupManager::getSingleton().findResourceNames( m_group.STL_String(), ( folder + "*.gupmpc.*" ).STL_String() );
    for ( size_t n=0; n<names->size(); ++n )
    {
        const CORE::CString name( (*names)[ n ] );
        CORE::CDataNode document;
        CORE::CString problem;
        MATERIAL::CMaterialParameterCollection collection;
        if ( !COgreNextSceneExtras::ReadDocument( name, m_group, document, problem ) || !collection.Deserialize( document ) || !collection.IsValid( problem ) )
            AddProblem( "The parameter collection " + name + " is left out: " + ( problem.IsNULLOrEmpty() ? CORE::CString( "it is not a parameter collection" ) : problem ) );
        else
            hlms.GetGraphMaterials().LoadCollection( name, collection );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::SetWind( COgreNextHlmsPbs& hlms, const Ogre::Vector3& direction, Float32 strength, Float32 speed, Float32 minGust, Float32 maxGust )
{GUCEF_TRACE;

    COgreNextGraphMaterials& materials = hlms.GetGraphMaterials();
    const Float32 vector[ 4 ] = { (Float32) direction.x, (Float32) direction.y, (Float32) direction.z, 0.0f };
    materials.SetCollectionValue( WindCollection, "direction", vector, 4 );
    materials.SetCollectionValue( WindCollection, "strength", &strength, 1 );
    materials.SetCollectionValue( WindCollection, "speed", &speed, 1 );
    materials.SetCollectionValue( WindCollection, "minGust", &minGust, 1 );
    materials.SetCollectionValue( WindCollection, "maxGust", &maxGust, 1 );
    hlms.GetGraphPassData().SetWind( direction, strength, speed );
    // the sources have one speed, which is also that of the gusts
    materials.SetCollectionValue( WindCollection, "gustFrequency", &speed, 1 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::ApplyWind( COgreNextHlmsPbs& hlms )
{GUCEF_TRACE;

    const COgreNextSceneExtras::TNodeDataVector& nodes = m_extras.GetNodeData();
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const CORE::CString text = GetText( *nodes[ n ].userData, "wind" );
        if ( text.IsNULLOrEmpty() )
            continue;
        const CORE::CString name( nodes[ n ].node->getName() );
        // strength, speed, lowest and highest gust, radius, point wind
        const CORE::CString::StringVector words = text.ParseElements( ' ', false );
        if ( 6 != words.size() )
            AddProblem( "The wind of the node " + name + " is left out: its user data is not six numbers" );
        else
        if ( CORE::StringToFloat( words[ 5 ] ) >= 0.5f )
            AddProblem( "The wind of the node " + name + " is left out: it is a point wind, and the materials read one wind for the whole scene" );
        else
        if ( !m_windNode.IsNULLOrEmpty() )
            AddProblem( "The wind of the node " + name + " is left out: the materials read one wind, that of the node " + m_windNode );
        else
        {
            const Ogre::Vector3 direction = nodes[ n ].node->_getDerivedOrientationUpdated() * Ogre::Vector3::NEGATIVE_UNIT_Z;
            SetWind( hlms, direction, CORE::StringToFloat( words[ 0 ] ), CORE::StringToFloat( words[ 1 ] ), CORE::StringToFloat( words[ 2 ] ), CORE::StringToFloat( words[ 3 ] ) );
            m_windNode = name;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::ApplyInstances( Ogre::SceneManager& sceneManager, CIOgreNextSceneImporter* importer, const MATERIAL::CBakedLightingDefinition& bakedLighting )
{GUCEF_TRACE;

    m_instances = GUCEF_NEW COgreNextInstanceBuilder( importer );
    for ( size_t b=0; b<bakedLighting.bindings.size(); ++b )
        if ( !bakedLighting.bindings[ b ].batch.IsNULLOrEmpty() )
            m_instances->KeepItems( bakedLighting.bindings[ b ].batch );
    typedef GUCEF::map< CORE::CString, SFX::CInstanceBatchFile > TFileMap;
    TFileMap files;
    const COgreNextSceneExtras::TNodeDataVector& nodes = m_extras.GetNodeData();
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const CORE::CDataNode& userData = *nodes[ n ].userData;
        for ( UInt32 b=0; ; ++b )
        {
            const CORE::CString file = GetText( userData, GetIndexedName( "instanceBatchFile", b ) );
            if ( file.IsNULLOrEmpty() )
                break;
            const CORE::CString subject = "The instances of the node " + CORE::CString( nodes[ n ].node->getName() ) + " in " + file + " are left out: ";
            CORE::CString problem;
            TFileMap::iterator known = files.find( file );
            if ( known == files.end() )
            {
                known = files.insert( TFileMap::value_type( file, SFX::CInstanceBatchFile() ) ).first;
                CORE::CDynamicBuffer content;
                CORE::CDynamicBufferAccess access( content );
                if ( !ReadResource( file, m_group, content, problem ) || !(*known).second.Load( access, problem ) )
                {
                    AddProblem( subject + problem );
                    continue;
                }
            }
            const SFX::CInstanceBatchFile& batches = (*known).second;
            const UInt32 index = userData.GetAttributeValueOrChildValueByName( GetIndexedName( "instanceBatch", b ) ).AsUInt32( 0 );
            if ( index >= batches.batches.size() )
            {
                if ( !batches.batches.empty() )
                    AddProblem( subject + "the file has no batch " + CORE::UInt32ToString( index ) );
                continue;
            }
            const SFX::CInstanceBatchFile::SBatch& batch = batches.batches[ index ];
            // the cooker can write the instances as nodes below this one as well
            if ( batch.GetInstanceCount() > 0 && nodes[ n ].node->numChildren() >= batch.GetInstanceCount() )
                continue;
            if ( !m_instances->Build( sceneManager, nodes[ n ].node, batch, m_group, problem ) )
                AddProblem( subject + problem );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneBinder::ReadBakedLighting( const CORE::CString& file, MATERIAL::CBakedLightingDefinition& definition )
{GUCEF_TRACE;

    CORE::CDataNode document;
    CORE::CString problem;
    if ( COgreNextSceneExtras::ReadDocument( file, m_group, document, problem ) && definition.Deserialize( document, CORE::CDataNodeSerializableSettings() ) )
        return true;
    AddProblem( "The baked lighting " + file + " is left out: " + ( problem.IsNULLOrEmpty() ? CORE::CString( "it is not a baked lighting document" ) : problem ) );
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::ApplyBakedLighting( Ogre::SceneManager& sceneManager, COgreNextHlmsPbs& hlms, const CORE::CString& file, const MATERIAL::CBakedLightingDefinition& definition )
{GUCEF_TRACE;

    const CORE::CString subject = "The baked lighting " + file;
    CORE::CString problem;
    MATERIAL::CBakedLightingData data;
    bool hasData = false;
    if ( !definition.probesFile.IsNULLOrEmpty() )
    {
        CORE::CDynamicBuffer content;
        CORE::CDynamicBufferAccess access( content );
        hasData = ReadResource( definition.probesFile, m_group, content, problem ) && data.Load( access, problem );
        if ( !hasData )
            AddProblem( subject + " has no light probes: the file " + definition.probesFile + " is not used: " + problem );
    }
    m_bakedLighting = GUCEF_NEW COgreNextBakedLighting( hlms );
    if ( m_bakedLighting->Apply( sceneManager, definition, m_group, problem, m_instances, hasData ? &data : GUCEF_NULL ) )
        return;
    AddProblem( subject + " is left out: " + problem );
    GUCEF_DELETE m_bakedLighting;
    m_bakedLighting = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::ApplyLightProfiles( COgreNextHlmsPbs& hlms )
{GUCEF_TRACE;

    COgreNextLightProfiles& profiles = hlms.GetLightProfiles();
    const COgreNextSceneExtras::TNodeDataVector& nodes = m_extras.GetNodeData();
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const CORE::CString profile = GetText( *nodes[ n ].userData, "lightProfile" );
        if ( profile.IsNULLOrEmpty() )
            continue;
        CORE::CString problem;
        const CORE::CString subject = "The light profile " + profile + " of the node " + CORE::CString( nodes[ n ].node->getName() ) + " is left out: ";
        if ( !profiles.Has( profile ) && !profiles.Load( profile, m_group, problem ) )
        {
            AddProblem( subject + problem );
            continue;
        }
        bool isAssigned = false;
        for ( size_t i=0; i<nodes[ n ].node->numAttachedObjects(); ++i )
        {
            Ogre::Light* light = dynamic_cast< Ogre::Light* >( nodes[ n ].node->getAttachedObject( i ) );
            if ( GUCEF_NULL == light || !profiles.Assign( *light, profile ) )
                continue;
            m_profileLights.push_back( light );
            isAssigned = true;
        }
        if ( !isAssigned )
            AddProblem( subject + "the node has no spot or point light, or too many lights have a profile" );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneBinder::ReadSubSequences( const SFX::CLevelSequenceDefinition& definition, UInt32 depth, CORE::CString::StringVector& known, CLevelSequencePlayer& player )
{GUCEF_TRACE;

    bool isComplete = true;
    for ( size_t s=0; s<definition.m_subSequences.size(); ++s )
    {
        const CORE::CString& file = definition.m_subSequences[ s ].file;
        bool isKnown = false;
        for ( size_t k=0; k<known.size() && !isKnown; ++k )
            isKnown = known[ k ] == file;
        if ( isKnown || depth >= MaxSequenceDepth )
            continue;
        known.push_back( file );
        CORE::CDataNode document;
        CORE::CString problem;
        SFX::CLevelSequenceDefinition sub;
        if ( !COgreNextSceneExtras::ReadDocument( file, m_group, document, problem ) || !sub.Deserialize( document, CORE::CDataNodeSerializableSettings() ) )
        {
            AddProblem( "The sub sequence " + file + " is left out: " + ( problem.IsNULLOrEmpty() ? CORE::CString( "it is not a level sequence" ) : problem ) );
            isComplete = false;
            continue;
        }
        player.SetSubSequenceDefinition( file, sub );
        isComplete = ReadSubSequences( sub, depth + 1, known, player ) && isComplete;
    }
    return isComplete;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::ApplySequences( Ogre::SceneManager& sceneManager, const CORE::CString& files )
{GUCEF_TRACE;

    const CORE::CString::StringVector names = files.ParseElements( ';', false );
    for ( size_t f=0; f<names.size(); ++f )
    {
        CORE::CDataNode document;
        CORE::CString problem;
        SFX::CLevelSequenceDefinition definition;
        if ( !COgreNextSceneExtras::ReadDocument( names[ f ], m_group, document, problem ) || !definition.Deserialize( document, CORE::CDataNodeSerializableSettings() ) )
        {
            AddProblem( "The sequence " + names[ f ] + " is left out: " + ( problem.IsNULLOrEmpty() ? CORE::CString( "it is not a level sequence" ) : problem ) );
            continue;
        }
        CLevelSequencePlayer* player = GUCEF_NEW CLevelSequencePlayer();
        CORE::CString::StringVector known;
        ReadSubSequences( definition, 0, known, *player );
        if ( !player->Bind( sceneManager, definition, CORE::CString::Empty ) )
        {
            AddProblem( "The sequence " + names[ f ] + " is left out: " + player->GetProblem() );
            GUCEF_DELETE player;
            continue;
        }
        for ( size_t u=0; u<player->GetUnresolvedNames().size(); ++u )
            AddProblem( "The sequence " + names[ f ] + " names what the scene does not have: " + player->GetUnresolvedNames()[ u ] );
        m_sequences.push_back( player );
        if ( definition.m_autoPlay )
            player->Play();
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::ApplyTerrains( Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

    const COgreNextSceneExtras::TNodeDataVector& nodes = m_extras.GetNodeData();
    for ( size_t n=0; n<nodes.size(); ++n )
    {
        const CORE::CDataNode& userData = *nodes[ n ].userData;
        const CORE::CString file = GetText( userData, "terrain" );
        if ( file.IsNULLOrEmpty() )
            continue;
        Ogre::SceneNode& node = *nodes[ n ].node;
        const CORE::CString subject = "The terrain " + file + " of the node " + CORE::CString( node.getName() );
        CORE::CString problem;
        CIOgreNextTerrain* terrain = GUCEF_NULL;
        if ( GUCEF_NULL == m_terrainFactory )
            m_terrainFactory = COgreNextTerrainFactories::Get();
        if ( GUCEF_NULL == m_terrainFactory )
            problem = "there is no plugin for terrains";
        else
        {
            CTerrainDefinition definition;
            try
            {
                const Ogre::String content = Ogre::ResourceGroupManager::getSingleton().openResource( file.STL_String(), m_group.STL_String() )->getAsString();
                CORE::CDynamicBuffer buffer( content.c_str(), (UInt32) content.size(), true );
                CORE::CDynamicBufferAccess access( buffer );
                if ( CTerrainDefinition::Load( access, file, definition, problem ) )
                {
                    if ( !node._getDerivedOrientationUpdated().equals( Ogre::Quaternion::IDENTITY, Ogre::Radian( 0.001f ) ) || !node._getDerivedScaleUpdated().positionEquals( Ogre::Vector3::UNIT_SCALE, 0.001f ) )
                        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneBinder: " << m_sceneName << ": the node " << node.getName() << " turns or scales its terrain, which is drawn without that" );
                    const Ogre::Vector3 origin = node._getDerivedPositionUpdated() + Ogre::Vector3( userData.GetAttributeValueOrChildValueByName( "terrainOffsetX" ).AsFloat32( 0.0f ), 0.0f,
                                                                                                    userData.GetAttributeValueOrChildValueByName( "terrainOffsetZ" ).AsFloat32( 0.0f ) );
                    terrain = m_terrainFactory->CreateTerrain( sceneManager, definition, m_group, origin, problem );
                }
            }
            catch ( const Ogre::Exception& e )
            {
                problem = CORE::CString( e.getDescription() );
            }
        }
        if ( GUCEF_NULL == terrain )
        {
            AddProblem( subject + " is left out: " + problem );
            m_terrainProblems.push_back( m_problems.back() );
            continue;
        }
        m_terrains.push_back( terrain );
        m_terrainNodes.push_back( &node );
        for ( size_t p=0; p<terrain->GetProblems().size(); ++p )
        {
            AddProblem( subject + ": " + terrain->GetProblems()[ p ] );
            m_terrainProblems.push_back( m_problems.back() );
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSceneBinder::GetTerrainCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_terrains.size();
}

/*-------------------------------------------------------------------------*/

CIOgreNextTerrain*
COgreNextSceneBinder::GetTerrain( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_terrains.size() ? m_terrains[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreNextSceneBinder::GetTerrainNode( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_terrainNodes.size() ? m_terrainNodes[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreNextSceneBinder::GetTerrainProblems( void ) const
{GUCEF_TRACE;

    return m_terrainProblems;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::ApplyVirtualTextures( const CORE::CDataNode& document, Ogre::SceneNode& dynamicRoot, Ogre::SceneNode* staticRoot )
{GUCEF_TRACE;

    const CORE::CDataNode* list = document.FindChild( "runtimeVirtualTextureVolumes" );
    if ( GUCEF_NULL == list )
        return;
    for ( CORE::CDataNode::const_iterator i=list->Begin(); i!=list->End(); ++i )
    {
        const CORE::CDataNode& entry = *(*i);
        CVirtualTexture texture;
        texture.name = GetText( entry, "name" );
        const CORE::CString subject = "The virtual texture volume " + texture.name + " is left out: ";
        const CORE::CString nodeName = GetText( entry, "node" );
        const CORE::CString kind = GetText( entry, "kind" );
        texture.hasSurface = kind.HasSubstr( "surface" ) >= 0;
        texture.hasHeight = kind.HasSubstr( "worldHeight" ) >= 0;
        Ogre::SceneNode* node = FindNode( dynamicRoot, nodeName );
        if ( GUCEF_NULL == node && GUCEF_NULL != staticRoot )
            node = FindNode( *staticRoot, nodeName );
        Ogre::Real size[ 3 ] = { 0.0f, 0.0f, 0.0f };
        UInt32 values = 0;
        const CORE::CDataNode* sizes = entry.FindChild( "worldSize" );
        if ( GUCEF_NULL != sizes )
            for ( CORE::CDataNode::const_iterator s=sizes->Begin(); s!=sizes->End() && values<3; ++s )
                size[ values++ ] = (*s)->GetValue().AsFloat32( 0.0f );
        if ( m_virtualTextureVolumes.size() >= COgreNextRuntimeVirtualTexture::MaxVolumes )
            AddProblem( subject + "there are " + CORE::UInt32ToString( COgreNextRuntimeVirtualTexture::MaxVolumes ) + " already" );
        else
        if ( FindVirtualTexture( texture.name ) >= 0 )
            AddProblem( subject + "there is another one of the name" );
        else
        if ( GUCEF_NULL == node )
            AddProblem( subject + "there is no node " + nodeName );
        else
        if ( !( size[ 0 ] > 0.0f ) || !( size[ 1 ] > 0.0f ) || !( size[ 2 ] > 0.0f ) )
            AddProblem( subject + "it has no size" );
        else
        if ( !texture.hasSurface && !texture.hasHeight )
            AddProblem( subject + "it has neither a surface nor a height" );
        else
        {
            const Ogre::Vector3 box( size[ 0 ], size[ 1 ], size[ 2 ] );
            const Ogre::Quaternion orientation = node->_getDerivedOrientationUpdated();
            texture.volume.SetBox( node->_getDerivedPositionUpdated() - orientation * ( box * 0.5f ), orientation, box );
            texture.volume.SetLevels( entry.GetAttributeValueOrChildValueByName( "levels" ).AsUInt32( DefaultVirtualTextureLevels ), entry.GetAttributeValueOrChildValueByName( "resolution" ).AsUInt32( DefaultVirtualTextureResolution ),
                                      entry.GetAttributeValueOrChildValueByName( "firstLevelSide" ).AsFloat32( 0.0f ) );
            texture.mipCount = entry.GetAttributeValueOrChildValueByName( "mips" ).AsUInt32( COgreNextRuntimeVirtualTexture::DefaultMipCount );
            texture.isCompressed = entry.GetAttributeValueOrChildValueByName( "compressed" ).AsBool( true );
            m_virtualTextureVolumes.push_back( texture );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneBinder::CreateVirtualTextures( COgreNextHlmsPbs& hlms, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_virtualTextures.Create( hlms, m_sceneManager, problem ) )
        return false;
    // all of them, so that their indices are those of the list
    for ( size_t v=0; v<m_virtualTextureVolumes.size(); ++v )
    {
        const CVirtualTexture& texture = m_virtualTextureVolumes[ v ];
        m_virtualTextures.SetMipCount( texture.mipCount );
        m_virtualTextures.SetCompressed( texture.isCompressed );
        if ( !m_virtualTextures.AddVolume( texture.name, texture.volume, texture.hasSurface, texture.hasHeight, problem ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::UpdateVirtualTextures( const Ogre::Camera& camera )
{GUCEF_TRACE;

    COgreNextHlmsPbs* hlms = COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
    if ( GUCEF_NULL == hlms )
        return;
    if ( m_checkedExtensions != hlms->GetExtensionChangeCount() )
    {
        m_checkedExtensions = hlms->GetExtensionChangeCount();
        m_isSampled = COgreNextRuntimeVirtualTexture::HasSamplers( *hlms );
    }
    if ( !m_isSampled )
        return;
    CORE::CString problem;
    if ( !m_virtualTextures.IsCreated() && !CreateVirtualTextures( *hlms, problem ) )
    {
        m_virtualTextures.Destroy();
        m_virtualTextureVolumes.clear();
        AddProblem( "The virtual textures are left out: " + problem );
        return;
    }
    m_virtualTextures.Update( camera.getDerivedPosition() );
}

/*-------------------------------------------------------------------------*/

COgreNextRuntimeVirtualTexture&
COgreNextSceneBinder::GetVirtualTextures( void )
{GUCEF_TRACE;

    return m_virtualTextures;
}

/*-------------------------------------------------------------------------*/

Int32
COgreNextSceneBinder::FindVirtualTexture( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t v=0; v<m_virtualTextureVolumes.size(); ++v )
        if ( m_virtualTextureVolumes[ v ].name == name )
            return (Int32) v;
    return -1;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::ApplyLook( Ogre::SceneManager& sceneManager, const CORE::CString& file )
{GUCEF_TRACE;

    CORE::CDataNode document;
    CORE::CString problem;
    MATERIAL::CSceneLookDefinition definition;
    if ( GUCEF_NULL == m_target || GUCEF_NULL == m_camera )
        problem = "the application gave no target and camera (SetTarget)";
    else
    if ( COgreNextSceneExtras::ReadDocument( file, m_group, document, problem ) )
    {
        if ( !definition.Deserialize( document, CORE::CDataNodeSerializableSettings() ) )
            problem = "it is not a scene look";
        else
        {
            m_look.SetShadowNode( m_shadowNode );
            m_look.SetBakedLight( GUCEF_NULL != m_bakedLighting );
            if ( m_look.Create( &sceneManager, m_target, m_camera, definition, m_group, problem ) )
                return;
        }
    }
    AddProblem( "The scene look " + file + " is left out: " + problem );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::Update( const Ogre::Camera* camera, Float32 deltaSeconds )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_sequences.size(); ++s )
        if ( m_sequences[ s ]->IsPlaying() )
            m_sequences[ s ]->Update( deltaSeconds );
    m_extras.Update( camera, deltaSeconds );
    for ( size_t t=0; GUCEF_NULL != camera && t<m_terrains.size(); ++t )
        m_terrains[ t ]->Update( *camera );
    if ( GUCEF_NULL != camera && !m_virtualTextureVolumes.empty() )
        UpdateVirtualTextures( *camera );
    if ( m_look.IsCreated() )
    {
        m_look.Update( deltaSeconds );
        if ( !m_isWarm && m_features[ FEATURE_WARM_UP ] && GUCEF_NULL != m_sceneManager && GUCEF_NULL != m_look.GetWorkspace() )
        {
            m_isWarm = true;        // one that fails is not tried at every frame
            CORE::CString problem;
            UInt32 objectCount = 0;
            if ( !COgreNextSceneWarmUp::Draw( *m_sceneManager, *m_look.GetWorkspace(), objectCount, problem ) )
                AddProblem( "The shaders are made when the objects come into view: " + problem );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::Detach( void )
{GUCEF_TRACE;

    m_look.Destroy();
    m_isWarm = false;
    m_virtualTextures.Destroy();
    m_virtualTextureVolumes.clear();
    for ( size_t t=0; t<m_terrains.size(); ++t )
        m_terrainFactory->DestroyTerrain( m_terrains[ t ] );
    m_terrains.clear();
    m_terrainNodes.clear();
    m_terrainProblems.clear();
    m_terrainFactory = GUCEF_NULL;
    m_isSampled = false;
    m_checkedExtensions = 0;
    m_sceneManager = GUCEF_NULL;
    for ( size_t s=0; s<m_sequences.size(); ++s )
        GUCEF_DELETE m_sequences[ s ];
    m_sequences.clear();
    COgreNextHlmsPbs* hlms = GUCEF_NULL != Ogre::Root::getSingletonPtr() ? COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() ) : GUCEF_NULL;
    for ( size_t l=0; GUCEF_NULL != hlms && l<m_profileLights.size(); ++l )
        hlms->GetLightProfiles().Assign( *m_profileLights[ l ], CORE::CString::Empty );
    m_profileLights.clear();
    // before the items of the instances, which have its records
    GUCEF_DELETE m_bakedLighting;
    m_bakedLighting = GUCEF_NULL;
    GUCEF_DELETE m_instances;
    m_instances = GUCEF_NULL;
    if ( GUCEF_NULL != hlms && !m_windNode.IsNULLOrEmpty() )
        SetWind( *hlms, Ogre::Vector3::UNIT_X, 0.0f, 0.0f, 0.0f, 0.0f );
    m_windNode.Clear();
    m_extras.Detach();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::Clear( void )
{GUCEF_TRACE;

    Detach();
    m_extras.Clear();
    m_sceneName.Clear();
    m_group.Clear();
    m_problems.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneBinder::DestroyResourceGroup( const CORE::CString& group )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root )
        return;
    const Ogre::String groupName = group.STL_String();
    for ( int type=Ogre::HLMS_LOW_LEVEL + 1; type<Ogre::HLMS_MAX; ++type )
    {
        Ogre::Hlms* hlms = root->getHlmsManager()->getHlms( (Ogre::HlmsTypes) type );
        if ( GUCEF_NULL == hlms )
            continue;
        GUCEF::vector< Ogre::IdString > unused;
        const Ogre::Hlms::HlmsDatablockMap& datablocks = hlms->getDatablockMap();
        for ( Ogre::Hlms::HlmsDatablockMap::const_iterator d=datablocks.begin(); d!=datablocks.end(); ++d )
        {
            if ( (*d).second.srcResourceGroup != groupName || (*d).second.datablock == hlms->getDefaultDatablock() )
                continue;
            if ( (*d).second.datablock->getLinkedRenderables().empty() )
                unused.push_back( (*d).first );
            else
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneBinder: The material " << (*d).second.name.c_str() << " of the resource group " << group << " is on an object: it stays" );
        }
        for ( size_t u=0; u<unused.size(); ++u )
            hlms->destroyDatablock( unused[ u ] );
    }
    if ( GUCEF_NULL != Ogre::ParticleSystemManager::getSingletonPtr() )
        Ogre::ParticleSystemManager::getSingleton().removeTemplatesByResourceGroup( groupName );
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    if ( groups.resourceGroupExists( groupName ) )
        groups.destroyResourceGroup( groupName );
}

/*-------------------------------------------------------------------------*/

COgreNextSceneExtras&
COgreNextSceneBinder::GetExtras( void )
{GUCEF_TRACE;

    return m_extras;
}

/*-------------------------------------------------------------------------*/

const COgreNextSceneExtras&
COgreNextSceneBinder::GetExtras( void ) const
{GUCEF_TRACE;

    return m_extras;
}

/*-------------------------------------------------------------------------*/

COgreNextSceneLook&
COgreNextSceneBinder::GetLook( void )
{GUCEF_TRACE;

    return m_look;
}

/*-------------------------------------------------------------------------*/

COgreNextBakedLighting*
COgreNextSceneBinder::GetBakedLighting( void )
{GUCEF_TRACE;

    return m_bakedLighting;
}

/*-------------------------------------------------------------------------*/

const COgreNextInstanceBuilder*
COgreNextSceneBinder::GetInstances( void ) const
{GUCEF_TRACE;

    return m_instances;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSceneBinder::GetSequenceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_sequences.size();
}

/*-------------------------------------------------------------------------*/

CLevelSequencePlayer*
COgreNextSceneBinder::GetSequencePlayer( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_sequences.size() ? m_sequences[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextSceneBinder::GetWindNode( void ) const
{GUCEF_TRACE;

    return m_windNode;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSceneBinder::GetProfileLightCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_profileLights.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
COgreNextSceneBinder::GetProblems( void ) const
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
