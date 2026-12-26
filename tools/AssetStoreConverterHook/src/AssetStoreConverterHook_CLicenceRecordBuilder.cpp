/*
 *  AssetStoreConverterHook: the converter pipeline as the conversion step of the primary asset store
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

#include "AssetStoreConverterHook_CLicenceRecordBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CLicenceRecordBuilder::GetRecordId( const ASSETSTORE::CAssetPackRecord& pack )
{GUCEF_TRACE;

    return pack.m_licence.m_licenceId.IsNULLOrEmpty() ? pack.m_licence.MakeLicenceId() : pack.m_licence.m_licenceId;
}

/*-------------------------------------------------------------------------*/

bool
CLicenceRecordBuilder::Build( const ASSETSTORE::CAssetPackRecord& pack, const CConverterHookSettings& settings ,
                              ASSETCONVERTER::CLicenceRecord& record, CORE::CString& problem                     )
{GUCEF_TRACE;

    record = ASSETCONVERTER::CLicenceRecord();
    const ASSETSTORE::CAssetLicence& licence = pack.m_licence;
    const bool unknownWithoutDetails = "unknown" == licence.m_licenceClass && licence.m_name.IsNULLOrEmpty() && licence.m_url.IsNULLOrEmpty() && licence.m_text.IsNULLOrEmpty();
    if ( licence.m_licenceClass.IsNULLOrEmpty() || unknownWithoutDetails )
    {
        problem = "the pack has no licence record in the catalogue";
        return false;
    }

    record.m_id = GetRecordId( pack );
    record.m_store = pack.m_sourceId;
    record.m_product = pack.m_title;
    record.m_licenceName = licence.m_name.IsNULLOrEmpty() ? licence.m_licenceClass : licence.m_name;
    record.m_licenceUrl = licence.m_url;
    record.m_seats = 1;
    record.m_ueOnly = licence.HasRestriction( "ueOnly" );
    record.m_referenceOnly = licence.HasRestriction( "referenceOnly" );
    record.m_humbleOneSeat = licence.HasRestriction( "humbleOneSeat" );
    record.m_reviewed = licence.HasRestriction( "reviewed" );
    record.m_restrictedOrNonStandard = licence.HasRestriction( "restrictedOrNonStandard" ) ||
                                     settings.nonStandardLicenceClasses.end() != settings.nonStandardLicenceClasses.find( licence.m_licenceClass );
    record.m_notes = "made from the licence of the pack in the catalogue of the primary store (licence class " + licence.m_licenceClass + ")";

    // the other restriction flags (noMachineLearning, attributionRequired, ...) carry over by name
    CORE::CString::StringSet::const_iterator r = licence.m_restrictions.begin();
    while ( r != licence.m_restrictions.end() )
    {
        const CORE::CString& flag = (*r);
        if ( "ueOnly" != flag && "referenceOnly" != flag && "humbleOneSeat" != flag && "reviewed" != flag && "restrictedOrNonStandard" != flag )
            record.m_restrictions.insert( flag );
        ++r;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
