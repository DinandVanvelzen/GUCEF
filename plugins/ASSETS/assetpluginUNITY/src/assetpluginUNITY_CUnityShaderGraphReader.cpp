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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#include "assetpluginUNITY_CUnityShaderGraphReader.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CUnityShaderGraphReader::SplitObjects( const CORE::CString& text, CORE::CString::StringVector& objects )
{GUCEF_TRACE;

    objects.clear();
    const char* begin = text.C_String();
    if ( GUCEF_NULL == begin )
        return;
    const char* end = begin + strlen( begin );
    const char* start = GUCEF_NULL;
    UInt32 depth = 0;
    bool inString = false;
    for ( const char* p = begin; p < end; ++p )
    {
        const char c = *p;
        if ( inString )
        {
            if ( '\\' == c )
                ++p;
            else
            if ( '"' == c )
                inString = false;
            continue;
        }
        if ( '"' == c )
            inString = true;
        else
        if ( '{' == c )
        {
            if ( 0 == depth )
                start = p;
            ++depth;
        }
        else
        if ( '}' == c && depth > 0 )
        {
            --depth;
            if ( 0 == depth && GUCEF_NULL != start )
            {
                objects.push_back( CORE::CString( start, (UInt32) ( p + 1 - start ) ) );
                start = GUCEF_NULL;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityShaderGraphReader::Read( const CORE::CString& text, const CORE::CString& assetName, bool subGraph, CUnityShaderGraph& graph, CORE::CString& problem )
{GUCEF_TRACE;

    graph = CUnityShaderGraph();
    graph.name = assetName;
    graph.isSubGraph = subGraph;
    problem.Clear();

    CORE::CString::StringVector pieces;
    SplitObjects( text, pieces );
    if ( pieces.empty() )
    {
        problem = "the file has no JSON object";
        return false;
    }
    for ( size_t p=0; p<pieces.size(); ++p )
    {
        CORE::CDynamicBuffer bytes;
        const UInt32 byteCount = GUCEF_NULL != pieces[ p ].C_String() ? (UInt32) strlen( pieces[ p ].C_String() ) : 0;     // Length() counts code points
        bytes.CopyFrom( byteCount, pieces[ p ].C_String() );
        CORE::CDataNode tree;
        if ( !ASSETCONVERTER::CDataFileCodec::FromBuffer( bytes, "object.json", tree ) )
        {
            problem = "a JSON object of the file cannot be decoded (the JSON codec is not available or the object is malformed)";
            return false;
        }
        const CORE::CString id = tree.GetAttributeValueOrChildValueByName( "m_ObjectId" ).AsString();
        const CORE::CString type = CUnityShaderGraph::GetTypeName( tree );
        if ( id.IsNULLOrEmpty() )
        {
            // the first object of a file of the generation before 2020.2 holds the nodes as strings
            if ( 0 == p && GUCEF_NULL != tree.FindChild( "m_SerializableNodes" ) )
                problem = "the file is a Shader Graph of the generation before Unity 2020.2 (m_SerializableNodes): it is not read";
            else
                problem = "an object of the file has no m_ObjectId";
            return false;
        }
        if ( type == "GraphData" && graph.rootId.IsNULLOrEmpty() )
            graph.rootId = id;
        graph.objects[ id ] = tree;
    }
    if ( graph.rootId.IsNULLOrEmpty() )
    {
        problem = "the file has no GraphData object";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
