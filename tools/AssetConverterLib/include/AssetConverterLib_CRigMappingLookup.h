/*
 *  AssetConverterLib: the rig mapping of a skeleton of an asset: the mapping files and the proposals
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

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace ANIMATION {
    class CSkeletonDefinition;
    class CRigMapping;
    class CRigMappingProposal;
    class CRigProfileRegistry;
}

namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The rig mappings of an asset of an intermediate. A mapping that a person
 *  made or accepted is "<intermediate>/<asset path without its extension>.rigmap.json"; an asset with several
 *  skeletons has further ones as "<...>.<anything>.rigmap.json". A skeleton takes the first of these files whose
 *  skeleton hash is its own and that is valid for it.
 *
 *  Without one the auto mapper proposes a mapping. A proposal is written as "<...>[.<skeleton>].rigmap.proposed.json",
 *  in the form of a mapping file with the further member "proposal" (the confidence and reasons per role, the bones
 *  left over and the warnings), so that a reviewed proposal becomes a mapping by renaming it. The converter never
 *  writes or changes a mapping file.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CRigMappingLookup
{
    public:

    static const CORE::CString FileSuffix;          /**< ".rigmap.json" */
    static const CORE::CString ProposalSuffix;      /**< ".rigmap.proposed.json" */

    /** The VFS path of a mapping file; 'skeletonKey' may be empty */
    static CORE::CString GetMappingPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& skeletonKey = CORE::CString::Empty );

    static CORE::CString GetProposalPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString& skeletonKey = CORE::CString::Empty );

    /** The mapping files of an asset, as VFS paths: the one named after the asset first, then the others, sorted */
    static void ListDocuments( const CORE::CString& intermediateDir, const CORE::CString& assetPath, CORE::CString::StringVector& paths );

    /** All mapping files below the intermediate folder, as paths relative to it, sorted */
    static void ListAllDocuments( const CORE::CString& intermediateDir, CORE::CString::StringVector& relativePaths );

    /**
     *  The first of the files that is a mapping of this skeleton (its hash) and valid for it.
     *
     *  @param problems     receives why a file could not be read or why a file of this skeleton is not valid
     */
    static bool FindMapping( const CORE::CString::StringVector& paths                 ,
                             const ANIMATION::CSkeletonDefinition& skeleton           ,
                             const ANIMATION::CRigProfileRegistry& profiles           ,
                             ANIMATION::CRigMapping& mapping                          ,
                             CORE::CString& path                                      ,
                             CORE::CString::StringVector& problems                    );

    /** The proposal of the auto mapper, with the reference corrections solved. False when no profile fits the skeleton */
    static bool Propose( const ANIMATION::CSkeletonDefinition& skeleton     ,
                         const ANIMATION::CRigProfileRegistry& profiles     ,
                         ANIMATION::CRigMappingProposal& proposal           );

    /**
     *  The mapping of the proposal that is good enough to convert with. The first binding needs a bone with at least the
     *  confidence of the threshold for every required role of its profile (for every role it maps when the profile
     *  requires none); a further binding of a composite is taken when every role it maps is that sure, else it is left
     *  out.
     *
     *  @param confidence   receives the lowest confidence of a required role of the first binding, 0 when one has no bone
     *  @param reason       receives why the proposal is not accepted
     */
    static bool Accept( const ANIMATION::CRigMappingProposal& proposal     ,
                        const ANIMATION::CRigProfileRegistry& profiles     ,
                        Float32 threshold                                  ,
                        ANIMATION::CRigMapping& mapping                    ,
                        Float32& confidence                                ,
                        CORE::CString& reason                              );

    static bool WriteProposal( const CORE::CString& path                          ,
                               const ANIMATION::CRigMappingProposal& proposal     ,
                               bool accepted                                      ,
                               Float32 threshold                                  );

    private:

    CRigMappingLookup( void );
    ~CRigMappingLookup();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */
