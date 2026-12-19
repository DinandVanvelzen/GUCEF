/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CHLMSBLOCKTABLE_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CHLMSBLOCKTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

/**
 *  The state blocks of one kind (samplers, macroblocks or blendblocks) of an HLMS JSON document. Blocks with the same values are
 *  one block of the document, named "<prefix>/<number>" in the order of their first use.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CHlmsBlockTable
{
    public:

    /** @param memberName the member of the document that holds the blocks: "samplers", "macroblocks" or "blendblocks" */
    CHlmsBlockTable( const CORE::CString& memberName, const CORE::CString& prefix );

    /** The name of the block with these values, which is added when the table has none */
    CORE::CString GetName( const CORE::CDataNode& values );

    /** Adds the member with the blocks to the document; nothing when there are none */
    void AddTo( CORE::CDataNode& document ) const;

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString > TStringMap;

    CORE::CDataNode m_blocks;
    CORE::CString m_prefix;
    TStringMap m_nameOfValues;      /**< the JSON text of the values to the name of the block */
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CHLMSBLOCKTABLE_H ? */
