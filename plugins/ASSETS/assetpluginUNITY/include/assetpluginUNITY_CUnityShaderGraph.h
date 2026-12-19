/*
 *  assetpluginUNITY: the objects of a Shader Graph file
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPH_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A Shader Graph (.shadergraph) or a sub graph (.shadersubgraph) of Unity 2020.2 and later: a sequence of JSON objects
 *  of which the first is the graph (m_Type ends in "GraphData") and the others are its properties, keywords, nodes,
 *  slots and targets, each with an "m_ObjectId" that the others refer to as { "m_Id": "<object id>" }. The objects are
 *  kept as they are read; the lowering (CUnityShaderGraphLowering) reads their members. A sub graph is the same
 *  sequence with an output node (m_Type ends in "SubGraphOutputNode") and its properties as inputs.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityShaderGraph
{
    public:

    typedef GUCEF::map< CORE::CString, CORE::CDataNode > TObjectMap;

    CORE::CString name;
    bool isSubGraph;
    TObjectMap objects;                 /**< by "m_ObjectId" */
    CORE::CString rootId;               /**< the object id of the GraphData */

    CUnityShaderGraph( void );

    /** The object with the id; NULL when the file has none */
    const CORE::CDataNode* Find( const CORE::CString& objectId ) const;

    /** The GraphData object; NULL when the file has none */
    const CORE::CDataNode* GetRoot( void ) const;

    /** The last segment of the "m_Type" of an object: "MultiplyNode", "Vector1ShaderProperty", "UniversalTarget" */
    static CORE::CString GetTypeName( const CORE::CDataNode& object );

    /** The object ids a list member of an object holds: [ { "m_Id": "a" }, ... ] */
    static void GetIds( const CORE::CDataNode& object, const CORE::CString& listName, CORE::CString::StringVector& ids );

    /** The object id of a reference member: { "m_Id": "a" } */
    static CORE::CString GetId( const CORE::CDataNode& object, const CORE::CString& referenceName );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPH_H ? */
