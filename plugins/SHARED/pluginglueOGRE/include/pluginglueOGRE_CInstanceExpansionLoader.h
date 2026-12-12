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

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

namespace Ogre { class SceneManager; }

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Loads the expansion of the instance batches of a cooked scene (the cooker setting instanceBatchOutput "expanded" or "both", see
 *  CInstanceExpansionCook): the manifest ".gupexp" names the static geometry groups, the instance managers and the chunk files whose
 *  root nodes are cells of instances relative to a node of the scene. The sequence for an application is Prepare() before the
 *  scene loads (creates the groups and managers), then the scene, then LoadChunks() (loads every chunk below its parent node) and
 *  Finish() (builds every static geometry). Clear() destroys what Prepare() made. The GUCEF runtime draws the instance batches
 *  from the .gupinst and does not need this class when the scene has the .gupinst of the batch.
 *
 *  STUB: filled in by the sub work package WS22h1. Until then every function but GetProblem() and the counters fails or does nothing.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CInstanceExpansionLoader
{
    public:

    CInstanceExpansionLoader( void );

    ~CInstanceExpansionLoader();

    /** Creates the static geometry groups and the instance managers the manifest names; false with GetProblem() set when the manifest is not one */
    bool Prepare( Ogre::SceneManager& sceneManager, const CORE::CDataNode& gupexp );

    /** Loads the chunk files of the manifest from a resource group below the node each names; the number of chunks loaded is GetChunkCount() */
    bool LoadChunks( Ogre::SceneManager& sceneManager, const CORE::CString& resourceGroup );

    /** Builds the static geometry groups; call once all chunks are loaded */
    bool Finish( void );

    /** Destroys the groups and managers that Prepare() created and detaches what the chunks loaded */
    void Clear( void );

    UInt32 GetStaticGeometryCount( void ) const;

    UInt32 GetInstanceManagerCount( void ) const;

    /** The number of chunk files LoadChunks() loaded */
    UInt32 GetChunkCount( void ) const;

    const CORE::CString& GetProblem( void ) const;

    private:

    CInstanceExpansionLoader( const CInstanceExpansionLoader& src );            /**< not implemented */
    CInstanceExpansionLoader& operator=( const CInstanceExpansionLoader& src ); /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
    CORE::CString m_problem;
    UInt32 m_staticGeometryCount;
    UInt32 m_instanceManagerCount;
    UInt32 m_chunkCount;
};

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

#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H ? */
