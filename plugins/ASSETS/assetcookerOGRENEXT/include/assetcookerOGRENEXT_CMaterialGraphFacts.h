/*
 *  assetcookerOGRENEXT: What a material graph asks of the meshes that are drawn with it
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a material graph asks of the meshes that are drawn with it, and what the PBS of pluginglueOGRENEXT leaves out of it */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CMaterialGraphFacts
{
    public:

    CMaterialGraphFacts( void );

    /** False with the reason when COgreNextHlmsPbs cannot draw the graph: the refused nodes are in it by name */
    bool Build( const MATERIAL::CMaterialGraph& graph, CORE::CString& problem );

    /** The number of UV sets that the meshes need at least */
    UInt32 GetUvSetCount( void ) const;

    /** Whether the meshes need tangents, which follow the first UV set */
    bool NeedsTangents( void ) const;

    bool ReadsVertexColours( void ) const;

    /** The textures that some output reads */
    const CORE::CString::StringVector& GetTextureNames( void ) const;

    /** The outputs that the graph has and the surface does not */
    const CORE::CString::StringVector& GetIgnoredOutputs( void ) const;

    private:

    UInt32 m_uvSetCount;
    bool m_needsTangents;
    bool m_readsVertexColours;
    CORE::CString::StringVector m_textureNames;
    CORE::CString::StringVector m_ignoredOutputs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHFACTS_H ? */
