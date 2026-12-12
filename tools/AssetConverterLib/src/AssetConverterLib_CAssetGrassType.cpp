/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#include "AssetConverterLib_CAssetGrassType.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetGrassType::CAssetGrassType( void )
    : name()
    , varieties()
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetGrassType::ConvertSpace( Float32 scale )
{GUCEF_TRACE;

    for ( size_t v=0; v<varieties.size(); ++v )
        varieties[ v ].ConvertSpace( scale );
}

/*-------------------------------------------------------------------------*/

bool
CAssetGrassType::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "name", name );
    CORE::CDataNode* list = node.AddChild( "varieties", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    for ( size_t v=0; v<varieties.size(); ++v )
    {
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == entry || !varieties[ v ].Serialize( *entry ) )
            return false;
    }
    CORE::CDataNode* extrasNode = node.AddChild( extras );
    if ( GUCEF_NULL == extrasNode )
        return false;
    extrasNode->SetName( "extras" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetGrassType::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CAssetGrassType grass;
    grass.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    const CORE::CDataNode* list = node.FindChild( "varieties" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CAssetFoliageType variety;
            if ( !variety.Deserialize( *entry ) )
                return false;
            grass.varieties.push_back( variety );
        }
    }
    const CORE::CDataNode* extrasNode = node.FindChild( "extras" );
    if ( GUCEF_NULL != extrasNode )
    {
        grass.extras = *extrasNode;
        grass.extras.SetName( "extras" );
    }
    *this = grass;
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
