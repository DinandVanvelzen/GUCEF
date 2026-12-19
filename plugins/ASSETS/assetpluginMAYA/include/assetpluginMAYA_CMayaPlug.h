/*
 *  assetpluginMAYA: CMayaPlug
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The name of a plug, "node.attribute": the node and the attribute with its indices. Long attribute names of the common
 *  attributes are given their short names, so that every part of the importer uses the short ones. The key is the text of the
 *  attribute with the indices of every segment but the last one ("uvst[0].uvsp", "wl[3].w"); the index or range of the last
 *  segment is kept apart.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaPlug
{
    public:

    CMayaPlug( void );

    ~CMayaPlug();

    /** Splits the text; false for a text without a node or attribute part when 'requireNode' is set, or with a bad index */
    bool Parse( const CORE::CString& text, bool requireNode );

    /** The node part, empty for an attribute path that starts with a dot */
    const CORE::CString& GetNodeName( void ) const;

    const CORE::CString& GetKey( void ) const;

    /** Whether the last segment has an index or a range */
    bool HasIndex( void ) const;

    UInt32 GetFirstIndex( void ) const;

    UInt32 GetLastIndex( void ) const;

    /** The number of elements of the index range, 1 without an index */
    UInt32 GetElementCount( void ) const;

    /** The short name of an attribute name that may be a long one */
    static CORE::CString ToShortName( const CORE::CString& name );

    private:

    CORE::CString m_node;
    CORE::CString m_key;
    bool m_hasIndex;
    UInt32 m_first;
    UInt32 m_last;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAPLUG_H ? */
