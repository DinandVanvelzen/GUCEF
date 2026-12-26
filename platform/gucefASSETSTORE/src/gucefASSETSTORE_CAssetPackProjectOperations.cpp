/*
 *  gucefASSETSTORE: the names of the operations on pack projects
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

#include "gucefASSETSTORE_CAssetPackProjectOperations.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetPackProjectOperations::List = "packproject_list";
const CORE::CString CAssetPackProjectOperations::Get = "packproject_get";
const CORE::CString CAssetPackProjectOperations::Create = "packproject_create";
const CORE::CString CAssetPackProjectOperations::Edit = "packproject_edit";
const CORE::CString CAssetPackProjectOperations::Items = "packproject_items";
const CORE::CString CAssetPackProjectOperations::ItemsEdit = "packproject_items_edit";
const CORE::CString CAssetPackProjectOperations::CsvImport = "packproject_csv_import";
const CORE::CString CAssetPackProjectOperations::CsvExport = "packproject_csv_export";
const CORE::CString CAssetPackProjectOperations::IndexImport = "packproject_index_import";
const CORE::CString CAssetPackProjectOperations::References = "packproject_references";
const CORE::CString CAssetPackProjectOperations::SuggestSources = "packproject_suggest_sources";
const CORE::CString CAssetPackProjectOperations::Saved = "packproject_saved";
const CORE::CString CAssetPackProjectOperations::WorkflowUpdate = "packproject_workflow_update";
const CORE::CString CAssetPackProjectOperations::KeyCreate = "packproject_key_create";
const CORE::CString CAssetPackProjectOperations::ProfileList = "platformprofile_list";
const CORE::CString CAssetPackProjectOperations::ProfileGet = "platformprofile_get";
const CORE::CString CAssetPackProjectOperations::Plan = "packproject_plan";
const CORE::CString CAssetPackProjectOperations::Flow = "packproject_flow";
const CORE::CString CAssetPackProjectOperations::Tree = "packproject_tree";
const CORE::CString CAssetPackProjectOperations::Build = "packproject_build";
const CORE::CString CAssetPackProjectOperations::Verify = "packproject_verify";
const CORE::CString CAssetPackProjectOperations::Publish = "packproject_publish";
const CORE::CString CAssetPackProjectOperations::Records = "packproject_records";
const CORE::CString CAssetPackProjectOperations::Compare = "packproject_compare";
const CORE::CString CAssetPackProjectOperations::Receive = "packproject_receive";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CAssetPackProjectOperations::GetNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    static const CORE::CString* const operations[] = { &List, &Get, &Create, &Edit, &Items, &ItemsEdit, &CsvImport, &CsvExport, &IndexImport, &References,
                                                       &SuggestSources, &Saved, &WorkflowUpdate, &KeyCreate, &ProfileList, &ProfileGet, &Plan, &Flow, &Tree, &Build, &Verify, &Publish, &Records, &Compare };
    for ( size_t i=0; i<sizeof( operations ) / sizeof( operations[ 0 ] ); ++i )
        names.push_back( *operations[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackProjectOperations::IsKnown( const CORE::CString& operation )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    GetNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == operation )
            return true;
    return operation == Receive;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackProjectOperations::IsWrite( const CORE::CString& operation )
{GUCEF_TRACE;

    return operation == Create || operation == Edit || operation == ItemsEdit || operation == CsvImport || operation == IndexImport || operation == Saved || operation == WorkflowUpdate || operation == KeyCreate;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackProjectOperations::IsJob( const CORE::CString& operation )
{GUCEF_TRACE;

    return operation == Build || operation == Verify || operation == Publish || operation == Receive;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackProjectOperations::WritesFiles( const CORE::CString& operation, const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    if ( IsWrite( operation ) )
        return arguments.GetAttributeValueOrChildValueByName( "apply" ).AsBool( false, true );
    if ( operation == CsvExport )
        return !arguments.GetAttributeValueOrChildValueByName( "file" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty();
    if ( operation == Flow )
        return !arguments.GetAttributeValueOrChildValueByName( "picture" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty();
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
