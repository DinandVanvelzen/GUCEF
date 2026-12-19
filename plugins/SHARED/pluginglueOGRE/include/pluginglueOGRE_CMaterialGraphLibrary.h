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

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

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
 *  Loads the material graphs that materials name ("gucef_transform graph <resource>") from the Ogre resource groups and
 *  keeps them by resource name. A resource is "<name>.gupmatgraph.<codec>": the codec of the data store codec registry is
 *  the last extension of the name (json, the binary data node codec of a guppack, ...), never assumed. A graph is checked
 *  with MATERIAL::CMaterialGraph::Validate() when it loads (stage legality included): a graph that fails is not kept, Get()
 *  gives NULL and the problem, and the problem is logged once. Owned by COgreGlobal; thread safe.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CMaterialGraphLibrary
{
    public:

    CMaterialGraphLibrary( void );

    ~CMaterialGraphLibrary();

    /**
     *  The graph of a resource, loaded on first use from the resource group (the empty name: every group). NULL with a
     *  problem when it cannot be read or is refused. The graph stays valid until Remove() or Clear().
     */
    const MATERIAL::CMaterialGraph* Get( const CORE::CString& resourceName, CORE::CString& problem, const CORE::CString& group = CORE::CString() );

    /** Adds a graph under a name (checked as a loaded one); false with a problem when it is refused */
    bool Add( const CORE::CString& resourceName, const MATERIAL::CMaterialGraph& graph, CORE::CString& problem );

    /** Whether a graph of that name is loaded */
    bool IsLoaded( const CORE::CString& resourceName ) const;

    void Remove( const CORE::CString& resourceName );

    void Clear( void );

    /**
     *  Reads a document of the Ogre resource groups with the data store codec named by the last extension of the
     *  resource name. False with a problem when the resource, the codec or the content is not there.
     */
    static bool LoadDocument( const CORE::CString& resourceName, const CORE::CString& group, CORE::CDataNode& document, CORE::CString& problem );

    private:

    CMaterialGraphLibrary( const CMaterialGraphLibrary& src );              /**< not implemented */
    CMaterialGraphLibrary& operator=( const CMaterialGraphLibrary& src );   /**< not implemented */

    typedef GUCEF::map< CORE::CString, MATERIAL::CMaterialGraph* > TGraphMap;

    TGraphMap m_graphs;
    CORE::CString::StringSet m_refused;
    MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */
