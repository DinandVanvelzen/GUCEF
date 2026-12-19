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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "assetcookerOGRENEXT_CHlmsBlockTable.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHlmsBlockTable::CHlmsBlockTable( const CORE::CString& memberName, const CORE::CString& prefix )
    : m_blocks( memberName, GUCEF_DATATYPE_OBJECT )
    , m_prefix( prefix )
    , m_nameOfValues()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CHlmsBlockTable::GetName( const CORE::CDataNode& values )
{GUCEF_TRACE;

    const CORE::CString key = ASSETCONVERTER::CCanonicalJson::ToJson( values );
    TStringMap::const_iterator known = m_nameOfValues.find( key );
    if ( known != m_nameOfValues.end() )
        return (*known).second;
    const CORE::CString name = m_prefix + "/" + CORE::UInt32ToString( (UInt32) m_nameOfValues.size() );
    CORE::CDataNode* block = m_blocks.AddChild( values );
    if ( GUCEF_NULL != block )
        block->SetName( name );
    m_nameOfValues[ key ] = name;
    return name;
}

/*-------------------------------------------------------------------------*/

void
CHlmsBlockTable::AddTo( CORE::CDataNode& document ) const
{GUCEF_TRACE;

    if ( !m_nameOfValues.empty() )
        document.AddChild( m_blocks );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
