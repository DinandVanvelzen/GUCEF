/*
 *  pluginglueOGRE: Prepares the scene manager for the instance expansion of a cooked scene and loads its chunks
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H
#include "pluginglueOGRE_CInstanceExpansionLoader.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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

CInstanceExpansionLoader::CInstanceExpansionLoader( void )
    : m_sceneManager( GUCEF_NULL )
    , m_problem()
    , m_staticGeometryCount( 0 )
    , m_instanceManagerCount( 0 )
    , m_chunkCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstanceExpansionLoader::~CInstanceExpansionLoader()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionLoader::Prepare( Ogre::SceneManager& sceneManager, const CORE::CDataNode& gupexp )
{GUCEF_TRACE;

    (void) sceneManager;
    (void) gupexp;
    m_problem = "CInstanceExpansionLoader::Prepare: not implemented yet (WS22h1)";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionLoader::LoadChunks( Ogre::SceneManager& sceneManager, const CORE::CString& resourceGroup )
{GUCEF_TRACE;

    (void) sceneManager;
    (void) resourceGroup;
    m_problem = "CInstanceExpansionLoader::LoadChunks: not implemented yet (WS22h1)";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionLoader::Finish( void )
{GUCEF_TRACE;

    m_problem = "CInstanceExpansionLoader::Finish: not implemented yet (WS22h1)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CInstanceExpansionLoader::Clear( void )
{GUCEF_TRACE;

    m_sceneManager = GUCEF_NULL;
    m_staticGeometryCount = 0;
    m_instanceManagerCount = 0;
    m_chunkCount = 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceExpansionLoader::GetStaticGeometryCount( void ) const
{GUCEF_TRACE;

    return m_staticGeometryCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceExpansionLoader::GetInstanceManagerCount( void ) const
{GUCEF_TRACE;

    return m_instanceManagerCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstanceExpansionLoader::GetChunkCount( void ) const
{GUCEF_TRACE;

    return m_chunkCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstanceExpansionLoader::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
