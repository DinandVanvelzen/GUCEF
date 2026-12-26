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

#ifndef GUCEF_ASSETSTORE_CASSETLICENCESETTINGS_H
#define GUCEF_ASSETSTORE_CASSETLICENCESETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLICENCE_H
#include "gucefASSETSTORE_CAssetLicence.h"
#define GUCEF_ASSETSTORE_CASSETLICENCE_H
#endif /* GUCEF_ASSETSTORE_CASSETLICENCE_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAssetVocabulary;

/*-------------------------------------------------------------------------*/

/**
 *  The licence settings of the primary store (the section "licence" of the settings of the service):
 *
 *  - "manualDefaultClass": the licence class of content that was placed by hand or ingested from disk, when neither a
 *    licence file with the content nor the setting of its vendor folder states one. Default "owned": all rights are
 *    taken to be owned and everything is allowed.
 *  - "bypassStoreRestrictions": content from online stores keeps its licence data and the rules that follow from it;
 *    with this setting an operation the owner asks for is not refused for a licence reason, and each such case is
 *    logged and noted. What other callers are given (the machine role, learning roles) is not affected. Default off.
 *  - "commercialAcquisitions": everything in the store was made by the owner or bought by the owner with a licence for
 *    commercial use. A licence that would be noncommercial, editorial or unknown, whatever it was judged from (the
 *    name or price tier of a store, a licence file with the content, a stated class), is royalty-free; the flags
 *    noCommercialUse, editorialOnly and licenceToReview go, the others (model training, engine) stay. Default off.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetLicenceSettings : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString DefaultManualClass;      /**< "owned" */

    CORE::CString manualDefaultClass;
    bool bypassStoreRestrictions;
    bool commercialAcquisitions;

    CAssetLicenceSettings( void );
    virtual ~CAssetLicenceSettings() GUCEF_VIRTUAL_OVERRIDE;

    /** The note of an operation that went on although the licence refused it, with the reason of the refusal */
    static CORE::CString MakeBypassNote( const CORE::CString& reason );

    /** Whether the class does not allow commercial use of content as it is: noncommercial, editorial or unknown */
    static bool IsNonCommercialClass( const CORE::CString& licenceClass );

    /** The licence as "commercialAcquisitions" has it; false when that is off or the licence allows commercial use already */
    bool ApplyAcquisitionTerms( CAssetLicence& licence, const CAssetVocabulary& vocabulary ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETLICENCESETTINGS_H ? */
