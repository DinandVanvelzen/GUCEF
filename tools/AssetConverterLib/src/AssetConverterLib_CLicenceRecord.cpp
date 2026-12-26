/*
 *  AssetConverterLib: the licence record of a pack, checked before conversion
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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "AssetConverterLib_CLicenceRecord.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CLicenceRecord::NoMachineLearning = "noMachineLearning";
const CORE::CString CLicenceRecord::AttributionRequired = "attributionRequired";
const CORE::CString CLicenceRecord::NoCommercialUse = "noCommercialUse";
const CORE::CString CLicenceRecord::NoRedistribution = "noRedistribution";
const CORE::CString CLicenceRecord::EditorialOnly = "editorialOnly";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLicenceRecord::CLicenceRecord( void )
    : m_id()
    , m_store()
    , m_product()
    , m_orderReference()
    , m_purchaser()
    , m_licenceName()
    , m_licenceUrl()
    , m_checked()
    , m_seats( 0 )
    , m_ueOnly( false )
    , m_referenceOnly( false )
    , m_restrictedOrNonStandard( false )
    , m_humbleOneSeat( false )
    , m_reviewed( false )
    , m_notes()
    , m_restrictions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLicenceRecord::Load( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CDataNode node;
    if ( !CCanonicalJson::Load( vfsPath, node ) )
        return false;
    return Deserialize( node );
}

/*-------------------------------------------------------------------------*/

bool
CLicenceRecord::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "id", m_id );
    node.SetAttribute( "store", m_store );
    node.SetAttribute( "product", m_product );
    node.SetAttribute( "order", m_orderReference );
    node.SetAttribute( "purchaser", m_purchaser );
    node.SetAttribute( "licence", m_licenceName );
    node.SetAttribute( "licenceUrl", m_licenceUrl );
    node.SetAttribute( "checked", m_checked );
    node.SetAttribute( "seats", m_seats );
    node.SetAttribute( "ueOnly", m_ueOnly );
    node.SetAttribute( "referenceOnly", m_referenceOnly );
    node.SetAttribute( "restrictedOrNonStandard", m_restrictedOrNonStandard );
    node.SetAttribute( "humbleOneSeat", m_humbleOneSeat );
    node.SetAttribute( "reviewed", m_reviewed );
    node.SetAttribute( "notes", m_notes );
    if ( !m_restrictions.empty() )
        node.SetValuesOfChildByName( "restrictions", m_restrictions );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLicenceRecord::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CLicenceRecord record;
    record.m_id = node.GetAttributeValueOrChildValueByName( "id" ).AsString();
    if ( record.m_id.IsNULLOrEmpty() )
        return false;
    record.m_store = node.GetAttributeValueOrChildValueByName( "store" ).AsString();
    record.m_product = node.GetAttributeValueOrChildValueByName( "product" ).AsString();
    record.m_orderReference = node.GetAttributeValueOrChildValueByName( "order" ).AsString();
    record.m_purchaser = node.GetAttributeValueOrChildValueByName( "purchaser" ).AsString();
    record.m_licenceName = node.GetAttributeValueOrChildValueByName( "licence" ).AsString();
    record.m_licenceUrl = node.GetAttributeValueOrChildValueByName( "licenceUrl" ).AsString();
    record.m_checked = node.GetAttributeValueOrChildValueByName( "checked" ).AsString();
    record.m_seats = node.GetAttributeValueOrChildValueByName( "seats" ).AsUInt32( 0 );
    record.m_ueOnly = node.GetAttributeValueOrChildValueByName( "ueOnly" ).AsBool( false );
    record.m_referenceOnly = node.GetAttributeValueOrChildValueByName( "referenceOnly" ).AsBool( false );
    record.m_restrictedOrNonStandard = node.GetAttributeValueOrChildValueByName( "restrictedOrNonStandard" ).AsBool( false );
    record.m_humbleOneSeat = node.GetAttributeValueOrChildValueByName( "humbleOneSeat" ).AsBool( false );
    record.m_reviewed = node.GetAttributeValueOrChildValueByName( "reviewed" ).AsBool( false );
    record.m_notes = node.GetAttributeValueOrChildValueByName( "notes" ).AsString();
    node.GetValuesOfChildByName( "restrictions", record.m_restrictions );
    *this = record;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLicenceRecord::HasRestriction( const CORE::CString& flag ) const
{GUCEF_TRACE;

    return m_restrictions.end() != m_restrictions.find( flag );
}

/*-------------------------------------------------------------------------*/

bool
CLicenceRecord::AllowsConversion( CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( m_ueOnly )
    {
        reason = "the licence record " + m_id + " marks the pack ueOnly: its content may only be used in Unreal Engine products";
        return false;
    }
    if ( m_referenceOnly )
    {
        reason = "the licence record " + m_id + " marks the pack referenceOnly: it gives no source format to convert";
        return false;
    }
    if ( m_restrictedOrNonStandard && !m_reviewed )
    {
        reason = "the licence record " + m_id + " marks the licence restricted or non-standard and it is not reviewed (reviewed: true)";
        return false;
    }
    reason.Clear();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
