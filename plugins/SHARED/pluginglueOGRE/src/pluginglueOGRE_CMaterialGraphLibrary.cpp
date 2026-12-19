/*
 *  pluginglueOGRE: the material graphs (".gupmatgraph") of the Ogre resource groups, loaded once and kept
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

#include "OgreResourceGroupManager.h"

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#include "pluginglueOGRE_CSceneTextureCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static void NoteSceneTextures( const MATERIAL::CMaterialGraph& graph );

/*-------------------------------------------------------------------------*/

CMaterialGraphLibrary::CMaterialGraphLibrary( void )
    : m_graphs()
    , m_refused()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphLibrary::~CMaterialGraphLibrary()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphLibrary::LoadDocument( const CORE::CString& resourceName, const CORE::CString& group, CORE::CDataNode& document, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString codecType = CORE::ExtractFileExtention( resourceName );
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( codecType.IsNULLOrEmpty() || !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecType, codec, false ) || codec.IsNULL() )
    {
        problem = "there is no data store codec '" + codecType + "' for the resource " + resourceName;
        return false;
    }
    Ogre::DataStreamPtr stream;
    try
    {
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        const Ogre::String groupName = group.IsNULLOrEmpty() ? Ogre::String( Ogre::RGN_AUTODETECT ) : Ogre::String( group.C_String() );
        stream = groups.openResource( resourceName.C_String(), groupName, GUCEF_NULL, false );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the resource " + resourceName + " cannot be opened: " + CORE::CString( e.getDescription() );
        return false;
    }
    if ( !stream )
    {
        problem = "the resource " + resourceName + " is not in the resource groups";
        return false;
    }
    const Ogre::String content = stream->getAsString();
    CORE::CDynamicBuffer buffer( content.c_str(), (UInt32) content.size(), true );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !codec->BuildDataTree( &document, &access ) )
    {
        problem = "the resource " + resourceName + " cannot be read as " + codecType;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const MATERIAL::CMaterialGraph*
CMaterialGraphLibrary::Get( const CORE::CString& resourceName, CORE::CString& problem, const CORE::CString& group )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TGraphMap::const_iterator found = m_graphs.find( resourceName );
    if ( found != m_graphs.end() )
        return (*found).second;

    CORE::CDataNode document;
    if ( !LoadDocument( resourceName, group, document, problem ) )
        return GUCEF_NULL;
    // the codec gives the document as the root, or the root as the only child of an unnamed node
    const CORE::CDataNode* root = &document;
    if ( root->GetName().IsNULLOrEmpty() && 1 == root->GetNrOfChildNodes() && root->GetFirstChild()->HasChildren() )
        root = root->GetFirstChild();
    MATERIAL::CMaterialGraph* graph = GUCEF_NEW MATERIAL::CMaterialGraph();
    if ( !graph->Deserialize( *root ) )
    {
        problem = "the resource " + resourceName + " is no material graph";
        GUCEF_DELETE graph;
        return GUCEF_NULL;
    }
    CORE::CString validation;
    if ( !graph->Validate( validation ) )
    {
        problem = "the material graph " + resourceName + " is refused: " + validation;
        GUCEF_DELETE graph;
        if ( m_refused.insert( resourceName ).second )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMaterialGraphLibrary: " << problem );
        return GUCEF_NULL;
    }
    m_graphs[ resourceName ] = graph;
    NoteSceneTextures( *graph );
    return graph;
}

/*-------------------------------------------------------------------------*/

/** A graph that reads the scene textures: the compositor of the scene textures runs from the next frame on, before a pass of the graph is drawn */
static void
NoteSceneTextures( const MATERIAL::CMaterialGraph& graph )
{GUCEF_TRACE;

    UInt32 needs = 0, sceneTextures = 0;
    CORE::CString::StringSet textures;
    CORE::CString problem;
    if ( CMaterialGraphCompiler::GetPixelStageNeeds( graph, needs, textures, problem, &sceneTextures ) && 0 != sceneTextures )
        CSceneTextureCompositor::NoteSceneTextureMaterial();
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphLibrary::Add( const CORE::CString& resourceName, const MATERIAL::CMaterialGraph& graph, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString validation;
    if ( !graph.Validate( validation ) )
    {
        problem = "the material graph " + resourceName + " is refused: " + validation;
        return false;
    }
    NoteSceneTextures( graph );
    MT::CScopeMutex lock( m_lock );
    TGraphMap::iterator found = m_graphs.find( resourceName );
    if ( found != m_graphs.end() )
    {
        *(*found).second = graph;
        return true;
    }
    m_graphs[ resourceName ] = GUCEF_NEW MATERIAL::CMaterialGraph( graph );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphLibrary::IsLoaded( const CORE::CString& resourceName ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_graphs.end() != m_graphs.find( resourceName );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphLibrary::Remove( const CORE::CString& resourceName )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TGraphMap::iterator found = m_graphs.find( resourceName );
    if ( found == m_graphs.end() )
        return;
    GUCEF_DELETE (*found).second;
    m_graphs.erase( found );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphLibrary::Clear( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( TGraphMap::iterator i = m_graphs.begin(); i != m_graphs.end(); ++i )
        GUCEF_DELETE (*i).second;
    m_graphs.clear();
    m_refused.clear();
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
