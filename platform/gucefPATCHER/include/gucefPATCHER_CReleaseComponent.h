/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_CRELEASECOMPONENT_H
#define GUCEF_PATCHER_CRELEASECOMPONENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CRELEASEFILEENTRY_H
#include "gucefPATCHER_CReleaseFileEntry.h"
#define GUCEF_PATCHER_CRELEASEFILEENTRY_H
#endif /* GUCEF_PATCHER_CRELEASEFILEENTRY_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPACK_H
#include "gucefPATCHER_CReleasePack.h"
#define GUCEF_PATCHER_CRELEASEPACK_H
#endif /* GUCEF_PATCHER_CRELEASEPACK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A component of a release (design section 5.2): a named set of files with one owner. A component owned by the
 *  "store" is installed and changed by a store such as Steam or Epic; on a store-managed install the engine never
 *  touches it (owner decision 7). A component owned by the "launcher" is the engine's to install. An optional
 *  component is installed only when it is selected.
 *
 *  The size roll-up is written with the component; a document read back keeps the stated size apart
 *  (hasDeclaredSize, declaredSize) so validation can check it against the files.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleaseComponent : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString OwnershipStore;      /**< "store" */
    static const CORE::CString OwnershipLauncher;   /**< "launcher" */

    CORE::CString name;                             /**< identifier, unique in the manifest */
    CORE::CString ownership;                        /**< OwnershipStore or OwnershipLauncher */
    bool optional;
    TReleaseFileEntryVector files;
    TReleasePackVector packs;                       /**< files of the component that can also be reached by deltas; every target is in files */
    bool hasDeclaredSize;                           /**< whether the document read stated a size */
    UInt64 declaredSize;                            /**< the size the document read stated */

    CReleaseComponent( void );

    CReleaseComponent( const CReleaseComponent& src );

    virtual ~CReleaseComponent();

    CReleaseComponent& operator=( const CReleaseComponent& src );

    bool IsStoreOwned( void ) const;

    /** The sum of the sizes of the files; false when it passes the limit of a total */
    bool GetTotalSize( UInt64& totalSize, UInt64 limit = CReleaseDocumentRules::MaxTotalSize ) const;

    /** The pack of the target path, GUCEF_NULL when the file is no pack */
    const CReleasePack* FindPack( const CORE::CString& target ) const;

    /** The sum of the sizes of the files, the limit when it passes it */
    UInt64 GetTotalSize( void ) const;

    /** The sum of the stored sizes of the blobs of the files (what a full download transfers, without deduplication) */
    UInt64 GetTotalStoredSize( void ) const;

    /** The rules of the component itself and of each of its files; across components see CReleaseManifest::Validate() */
    void Validate( CReleaseValidationReport& report ) const;

    void Validate( CReleaseValidationReport& report, const CReleaseDocumentRules::SLimits& limits ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CReleaseComponent > TReleaseComponentVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASECOMPONENT_H ? */
