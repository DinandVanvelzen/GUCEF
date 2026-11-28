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

#ifndef GUCEF_PATCHER_CRELEASEPACK_H
#define GUCEF_PATCHER_CRELEASEPACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CRELEASEPACKDELTA_H
#include "gucefPATCHER_CReleasePackDelta.h"
#define GUCEF_PATCHER_CRELEASEPACKDELTA_H
#endif /* GUCEF_PATCHER_CRELEASEPACKDELTA_H ? */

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
 *  A file of a component that can also be reached by deltas (notes of the delta packs, section 12.1): the target path
 *  (a file of the same component, whose entry is the base: the full pack of this release), the kind that names the
 *  strategy that handles it, the logical version digest of the pack of this release and the links that lead to it.
 *
 *  The list of packs is part of the manifest, so the release signature covers every version and every digest of every
 *  delta. A reader that does not know the list installs the pack by its base; a pack that is "required" is refused by a
 *  reader that knows the list but not the kind (Validate()), and by an engine that has no strategy of the kind.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleasePack : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString KindGupPack;         /**< "guppack": the kind of the pack library of GUCEF */
    static const UInt32 MaxDeltas = 64;             /**< links of one pack */
    static const UInt32 MaxPacksPerComponent = 64;

    CORE::CString target;                           /**< the relative path of a file of the component: its entry is the base */
    CORE::CString kind;                             /**< an identifier: the strategy that handles the pack */
    CORE::CString version;                          /**< the logical version digest of the pack of this release, 64 lower case hex digits */
    bool required;                                  /**< a reader that does not know the kind refuses the release */
    TReleasePackDeltaVector deltas;                 /**< the links that lead to the version, in no particular order */

    CReleasePack( void );
    CReleasePack( const CReleasePack& src );
    virtual ~CReleasePack();

    CReleasePack& operator=( const CReleasePack& src );
    bool operator==( const CReleasePack& other ) const;

    /** Whether this reader knows the kind: the kinds that the engine can be given a strategy for */
    static bool IsKnownKind( const CORE::CString& kind );

    /** The link with the versions, GUCEF_NULL for none */
    const CReleasePackDelta* FindDelta( const CORE::CString& fromVersion, const CORE::CString& toVersion ) const;

    /** The sum of the bytes that fetching every link transfers */
    UInt64 GetTotalFetchBytes( void ) const;

    /**
     *  The rules of one pack and its links against the files of its component: the target is one of them, the kind is
     *  an identifier that the reader knows or that is not required, the version is a digest, the links are valid, unique
     *  by their versions, and lead to the version (the newest ends at it)
     */
    void Validate( CReleaseValidationReport& report, const TReleaseFileEntryVector& componentFiles, const CReleaseDocumentRules::SLimits& limits ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CReleasePack > TReleasePackVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEPACK_H ? */
