/*
 *  pluginglueOGRE: builds the decal geometry of a loaded scene from its decal nodes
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H
#include "pluginglueOGRE_CDecalBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALBUILDER_H ? */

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

CDecalBuilder::CDecalBuilder( void )
    : m_sceneManager( GUCEF_NULL )
    , m_meshCache()
    , m_decalObjects()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDecalBuilder::~CDecalBuilder()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

bool
CDecalBuilder::BuildFromSceneNodes( Ogre::SceneManager* sceneManager, Ogre::SceneNode* root, const CORE::CString& resourceGroup,
                                    CInstanceBatchBuilder* instanceBuilder, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CDecalBuilder::BuildFromSceneNodes: not implemented yet (WS21f)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDecalBuilder::Clear( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_decalObjects.size(); ++i )
        delete m_decalObjects[ i ];
    m_decalObjects.clear();
    m_meshCache.Clear();
    m_sceneManager = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalBuilder::GetDecalObjectCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_decalObjects.size();
}

/*-------------------------------------------------------------------------*/

CDecalObject*
CDecalBuilder::GetDecalObject( UInt32 index ) const
{GUCEF_TRACE;

    if ( index < m_decalObjects.size() )
        return m_decalObjects[ index ];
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
