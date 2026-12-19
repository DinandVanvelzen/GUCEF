/*
 *  assetpluginABC: CAbcMetaData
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H
#define GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H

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

#ifndef GUCEF_ASSETPLUGIN_ABC_MACROS_H
#include "assetpluginABC_macros.h"
#define GUCEF_ASSETPLUGIN_ABC_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ABC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The meta data of an object or a property: text of the form key=value;key=value. When a key occurs more than once the
 *  first value is kept, and parsing stops at a part that has no "=".
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcMetaData
{
    public:

    CAbcMetaData( void );

    ~CAbcMetaData();

    /** Replaces the content with the pairs of the text */
    void Parse( const char* text, UInt32 length );

    bool Has( const CORE::CString& key ) const;

    /** The value of a key, the empty text when there is none */
    CORE::CString Get( const CORE::CString& key ) const;

    UInt32 GetCount( void ) const;

    /** Whether the meta data is the empty set */
    bool IsEmpty( void ) const;

    /** The pairs as attributes of a node, for the extras of the model */
    void CopyTo( CORE::CDataNode& node ) const;

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString > TPairMap;

    TPairMap m_pairs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H ? */
