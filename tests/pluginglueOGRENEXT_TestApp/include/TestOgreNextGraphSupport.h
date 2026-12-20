/*
 *  pluginglueOGRENEXT_TestApp: helpers that make material graphs for the tests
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTGRAPHSUPPORT_H
#define GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTGRAPHSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#include "pluginglueOGRENEXT_CGraphMaterialBinding.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H ? */

#include "TestOgreNextMaterialScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GRAPHTEST {

typedef GUCEF::MATERIAL::CMaterialGraph                     TGraph;
typedef GUCEF::PLUGINGLUE::OGRENEXT::CGraphMaterialBinding  TBinding;

/** The materials of a test, each with a datablock of its own */
class CGraphTestMaterials
{
    public:

    CGraphTestMaterials( CMaterialTestPbs& hlms );

    ~CGraphTestMaterials();

    /** NULL with an error in the log when the graph cannot be drawn. 'known' is the texture "Known" */
    TBinding* Add( const TGraph& graph, Ogre::TextureGpu* known = GUCEF_NULL, const char* resourceGroup = GUCEF_NULL );

    /** A material with a datablock 'name' and textures of its own */
    TBinding* Add( const TGraph& graph, const GUCEF::CORE::CString& name, const TBinding::TTextureMap& textures, const char* resourceGroup = "General" );

    /** The datablock of the last material */
    const char* GetName( void ) const;

    private:

    CGraphTestMaterials( const CGraphTestMaterials& src );              /**< not implemented */
    CGraphTestMaterials& operator=( const CGraphTestMaterials& src );   /**< not implemented */

    CMaterialTestPbs& m_hlms;
    GUCEF::vector< TBinding* > m_bindings;
    GUCEF::CORE::CString::StringVector m_names;
};

/** Adds a node with the width that follows from its operands */
GUCEF::Int32
Op( TGraph& graph, const char* op, GUCEF::Int32 a = -1, GUCEF::Int32 b = -1, GUCEF::Int32 c = -1, GUCEF::Int32 d = -1, const GUCEF::CORE::CDataNode* attributes = GUCEF_NULL );

/** Adds a node without operands, with one attribute or none */
GUCEF::Int32
Input( TGraph& graph, const char* op, const char* attribute = GUCEF_NULL, const char* value = GUCEF_NULL );

GUCEF::Int32
Swizzle( TGraph& graph, GUCEF::Int32 node, const char* mask );

GUCEF::Int32
Constant( TGraph& graph, GUCEF::Float32 a );

GUCEF::Int32
Constant( TGraph& graph, GUCEF::Float32 a, GUCEF::Float32 b, GUCEF::Float32 c );

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTGRAPHSUPPORT_H ? */
