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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H
#define GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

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

/**
 *  One adjustment file of an asset revision: its kind (a row of CAssetAdjustmentKindTable), the tier it is materialised in
 *  ("intermediate", or "target" with the id of a row of CAssetTargetTable), its path relative to the place of the asset in that
 *  tier, and the SHA-256 and size of its content, which names its object in the revision store. An entry with 'removes' set
 *  takes away an adjustment file of an earlier revision and has no content.
 *
 *  Target entries also hold the cooker that made the cooked file they replace (id and version), the SHA-256 of that cooked
 *  file when the entry was made ('baseDigest', empty for a file the cook does not write) and whether the entry is applied
 *  on the cooked files now ("applied") or withheld because the cooked base changed ("needs-review").
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRevisionEntry : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString TierIntermediate;    /**< "intermediate" */
    static const CORE::CString TierTarget;          /**< "target" */
    static const CORE::CString OverlayApplied;      /**< "applied" */
    static const CORE::CString OverlayNeedsReview;  /**< "needs-review" */

    CORE::CString kind;
    CORE::CString tier;
    CORE::CString targetId;                      /**< empty for the intermediate tier */
    CORE::CString relativePath;                  /**< below the place of the asset in its tier, '/' separated */
    CORE::CString sha256;                        /**< lower case hexadecimal; empty for an entry that removes */
    UInt64 sizeBytes;
    bool removes;
    CORE::CString cookerId;
    Int64 cookerVersion;
    CORE::CString baseDigest;
    CORE::CString overlayState;

    CAssetRevisionEntry( void );
    virtual ~CAssetRevisionEntry() GUCEF_VIRTUAL_OVERRIDE;

    /** Every member back to its default */
    void Clear( void );

    bool IsTargetEntry( void ) const;

    /** The key of the entry within its revision: "intermediate/<relativePath>" or "target/<targetId>/<relativePath>" */
    CORE::CString GetEntryKey( void ) const;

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

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H ? */
