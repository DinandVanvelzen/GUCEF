/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MT_MACROS_H
#include "gucefMT_macros.h"
#define GUCEF_MT_MACROS_H
#endif /* GUCEF_MT_MACROS_H ? */

#include "gucefASSETSTORE_CAssetStorageScanSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Trimmed( const CORE::CString& text )
{
    return text.Trim( true ).Trim( false );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

const CORE::CString CAssetStorageScanSettings::DefaultSchedule = "0 * * * *";

/*-------------------------------------------------------------------------*/

CAssetStorageScanSettings::CAssetStorageScanSettings( void )
    : CORE::CIDataNodeSerializable()
    , settleSeconds( 60 )
    , schedule( "0 * * * *" )
    , atStart( true )
    , vendorLicences()
    , lockWaitMs( GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS )
    , lockRetries( 5 )
    , lockRetryDelayMs( 2000 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetStorageScanSettings::~CAssetStorageScanSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanSettings::ParseVendorLicences( const CORE::CString& text, TVendorLicenceMap& entries, CORE::CString& problem )
{GUCEF_TRACE;

    entries.clear();
    problem.Clear();
    const CORE::CString::StringVector parts = text.ParseElements( ';', false );
    for ( size_t p=0; p<parts.size(); ++p )
    {
        const CORE::CString part = Trimmed( parts[ p ] );
        if ( part.IsNULLOrEmpty() )
            continue;
        const Int32 equals = part.HasChar( '=', true );
        const CORE::CString vendor = equals > 0 ? Trimmed( part.SubstrToIndex( (UInt32) equals, true ) ) : CORE::CString::Empty;
        CORE::CString value = equals > 0 ? Trimmed( part.CutChars( (UInt32) equals + 1, true ) ) : CORE::CString::Empty;
        CORE::CString restrictions;
        const Int32 colon = value.HasChar( ':', true );
        if ( colon >= 0 )
        {
            restrictions = value.CutChars( (UInt32) colon + 1, true );
            value = Trimmed( value.SubstrToIndex( (UInt32) colon, true ) );
        }
        if ( vendor.IsNULLOrEmpty() || value.IsNULLOrEmpty() )
        {
            if ( problem.IsNULLOrEmpty() )
                problem = "the vendor licence \"" + part + "\" is not of the form vendor=class or vendor=class:restriction,restriction";
            continue;
        }
        CAssetLicence licence;
        licence.m_licenceClass = value;
        const CORE::CString::StringVector flags = restrictions.ParseElements( ',', false );
        for ( size_t f=0; f<flags.size(); ++f )
        {
            const CORE::CString flag = Trimmed( flags[ f ] );
            if ( !flag.IsNULLOrEmpty() )
                licence.m_restrictions.insert( flag );
        }
        entries[ vendor.Lowercase() ] = licence;
    }
    return problem.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanSettings::Serialize( CORE::CDataNode& domRootNode                        ,
                                      const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = domRootNode.SetAttribute( "settleSeconds", settleSeconds );
    success = domRootNode.SetAttribute( "schedule", schedule ) && success;
    success = domRootNode.SetAttribute( "atStart", atStart ) && success;
    success = domRootNode.SetAttribute( "vendorLicences", vendorLicences ) && success;
    success = domRootNode.SetAttribute( "lockWaitMs", lockWaitMs ) && success;
    success = domRootNode.SetAttribute( "lockRetries", lockRetries ) && success;
    success = domRootNode.SetAttribute( "lockRetryDelayMs", lockRetryDelayMs ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanSettings::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    settleSeconds = domRootNode.GetAttributeValueOrChildValueByName( "settleSeconds" ).AsUInt32( settleSeconds, true );
    atStart = domRootNode.GetAttributeValueOrChildValueByName( "atStart" ).AsBool( atStart, true );
    lockWaitMs = domRootNode.GetAttributeValueOrChildValueByName( "lockWaitMs" ).AsUInt32( lockWaitMs, true );
    lockRetries = domRootNode.GetAttributeValueOrChildValueByName( "lockRetries" ).AsUInt32( lockRetries, true );
    lockRetryDelayMs = domRootNode.GetAttributeValueOrChildValueByName( "lockRetryDelayMs" ).AsUInt32( lockRetryDelayMs, true );
    if ( GUCEF_NULL != domRootNode.GetAttribute( "schedule" ) || GUCEF_NULL != domRootNode.FindChild( "schedule" ) )
        schedule = domRootNode.GetAttributeValueOrChildValueByName( "schedule" ).AsString( CORE::CString::Empty, true );
    const CORE::CDataNode* vendors = domRootNode.FindChild( "vendorLicences" );
    if ( GUCEF_NULL != vendors && ( vendors->GetAttCount() > 0 || vendors->ConstBegin() != vendors->ConstEnd() ) )
    {
        // the object form of the settings file: a member per vendor folder
        CORE::CString text;
        for ( UInt32 a=0; a<vendors->GetAttCount(); ++a )
        {
            const CORE::CDataNode::TKeyValuePair* pair = vendors->GetAttribute( a );
            text += pair->first + "=" + pair->second.AsString() + ";";
        }
        CORE::CDataNode::const_iterator i = vendors->ConstBegin();
        for ( ; i != vendors->ConstEnd(); ++i )
        {
            const CORE::CString licenceClass = (*i)->GetAttributeValueOrChildValueByName( "class" ).AsString( (*i)->GetValue().AsString(), true );
            CORE::CString::StringVector flags;
            (*i)->GetValuesOfChildByName( "restrictions", flags );
            CORE::CString joined;
            for ( size_t f=0; f<flags.size(); ++f )
                joined += ( joined.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( "," ) ) + flags[ f ];
            text += (*i)->GetName() + "=" + licenceClass + ( joined.IsNULLOrEmpty() ? CORE::CString::Empty : ":" + joined ) + ";";
        }
        vendorLicences = text;
    }
    else
        vendorLicences = domRootNode.GetAttributeValueOrChildValueByName( "vendorLicences" ).AsString( vendorLicences, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetStorageScanSettings::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetStorageScanSettings( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetStorageScanSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetStorageScanSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
