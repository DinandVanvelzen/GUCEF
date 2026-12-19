/*
 *  assetpluginUNITY: reads the JSON objects of a Shader Graph file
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPHREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPHREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPH_H
#include "assetpluginUNITY_CUnityShaderGraph.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPH_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPH_H ? */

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
 *  Splits the text of a Shader Graph file into its top level JSON objects (braces outside strings) and decodes each with
 *  the JSON codec of the data store registry. A file of the generation before 2020.2 (one object that holds its
 *  nodes as strings in "m_SerializableNodes") is refused by name: it has no "m_ObjectId" members.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityShaderGraphReader
{
    public:

    /**
     *  Reads the text; 'assetName' is the file name without extension and 'subGraph' tells whether it is a .shadersubgraph.
     *  False with 'problem' set for a file without a GraphData object, with a JSON object that does not decode or of the
     *  older generation.
     */
    static bool Read( const CORE::CString& text, const CORE::CString& assetName, bool subGraph, CUnityShaderGraph& graph, CORE::CString& problem );

    /** The text of each top level { } object, in order */
    static void SplitObjects( const CORE::CString& text, CORE::CString::StringVector& objects );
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSHADERGRAPHREADER_H ? */
