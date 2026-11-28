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

#ifndef GUCEF_PATCHER_CRELEASEPACKDELTA_H
#define GUCEF_PATCHER_CRELEASEPACKDELTA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CRELEASEFILEENTRY_H
#include "gucefPATCHER_CReleaseFileEntry.h"
#define GUCEF_PATCHER_CRELEASEFILEENTRY_H
#endif /* GUCEF_PATCHER_CRELEASEFILEENTRY_H ? */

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
 *  One link of the delta chain of a pack (notes of the delta packs, section 12.1): a file that, applied to the version
 *  "from" of the pack, gives the version "to". The file is described as any file of a release (size, SHA-256, hash tree
 *  root, blob, encoding, stored size), so it is verified, fetched and stored like one; its path is a name in the release
 *  view below ViewDirectory, derived from the blob, and never a path of the install.
 *
 *  The versions are the logical version digests of the pack (64 lower case hex digits) as the strategy of the kind
 *  gives them; this class does not know what they are digests of.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleasePackDelta : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString ViewDirectory;       /**< ".release/deltas": where the release view serves the delta files */

    CORE::CString fromVersion;                      /**< the version of the pack that the delta applies to */
    CORE::CString toVersion;                        /**< the version that it makes */
    CReleaseFileEntry file;                         /**< the delta file as a file of the release view */

    CReleasePackDelta( void );
    CReleasePackDelta( const CReleasePackDelta& src );
    virtual ~CReleasePackDelta();

    CReleasePackDelta& operator=( const CReleasePackDelta& src );
    bool operator==( const CReleasePackDelta& other ) const;

    /** The path in the release view of the delta file of a blob: ViewDirectory, '/', the blob */
    static CORE::CString MakeViewPath( const CORE::CString& blob );

    /** The bytes that fetching the delta transfers */
    UInt64 GetFetchBytes( void ) const;

    /** The rules of one link; the rules across the links of a pack are those of CReleasePack::Validate() */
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

typedef GUCEF::vector< CReleasePackDelta > TReleasePackDeltaVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEPACKDELTA_H ? */
