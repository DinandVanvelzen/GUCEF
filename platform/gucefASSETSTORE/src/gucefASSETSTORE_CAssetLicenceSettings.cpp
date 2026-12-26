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

#include "gucefASSETSTORE_CAssetLicenceSettings.h"

#ifndef GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#include "gucefASSETSTORE_CAssetVocabulary.h"
#define GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#endif /* GUCEF_ASSETSTORE_CASSETVOCABULARY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

const CORE::CString CAssetLicenceSettings::DefaultManualClass = "owned";

/*-------------------------------------------------------------------------*/

CAssetLicenceSettings::CAssetLicenceSettings( void )
    : CORE::CIDataNodeSerializable()
    , manualDefaultClass( "owned" )
    , bypassStoreRestrictions( false )
    , commercialAcquisitions( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetLicenceSettings::~CAssetLicenceSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetLicenceSettings::MakeBypassNote( const CORE::CString& reason )
{GUCEF_TRACE;

    return "licence restriction bypassed by setting: " + reason;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLicenceSettings::IsNonCommercialClass( const CORE::CString& licenceClass )
{GUCEF_TRACE;

    return licenceClass.IsNULLOrEmpty() || "noncommercial" == licenceClass || "editorial" == licenceClass || "unknown" == licenceClass;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLicenceSettings::ApplyAcquisitionTerms( CAssetLicence& licence, const CAssetVocabulary& vocabulary ) const
{GUCEF_TRACE;

    if ( !commercialAcquisitions || !IsNonCommercialClass( licence.m_licenceClass ) )
        return false;
    licence.m_licenceClass = "royalty-free";
    licence.m_restrictions.erase( "noCommercialUse" );
    licence.m_restrictions.erase( "editorialOnly" );
    licence.m_restrictions.erase( "licenceToReview" );
    const CORE::CString::StringSet classRestrictions = vocabulary.GetClassRestrictions( licence.m_licenceClass );
    licence.m_restrictions.insert( classRestrictions.begin(), classRestrictions.end() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLicenceSettings::Serialize( CORE::CDataNode& domRootNode                        ,
                                  const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = domRootNode.SetAttribute( "manualDefaultClass", manualDefaultClass );
    success = domRootNode.SetAttribute( "bypassStoreRestrictions", bypassStoreRestrictions ) && success;
    success = domRootNode.SetAttribute( "commercialAcquisitions", commercialAcquisitions ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetLicenceSettings::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                    const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    manualDefaultClass = domRootNode.GetAttributeValueOrChildValueByName( "manualDefaultClass" ).AsString( manualDefaultClass, true );
    bypassStoreRestrictions = domRootNode.GetAttributeValueOrChildValueByName( "bypassStoreRestrictions" ).AsBool( bypassStoreRestrictions, true );
    commercialAcquisitions = domRootNode.GetAttributeValueOrChildValueByName( "commercialAcquisitions" ).AsBool( commercialAcquisitions, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetLicenceSettings::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetLicenceSettings( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetLicenceSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetLicenceSettings";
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
