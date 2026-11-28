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

#ifndef GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#define GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#ifndef GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H
#include "gucefPATCHER_IKeyStatementSource.h"
#define GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H
#endif /* GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H ? */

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
 *  The client side of the rotation of keys (design section 5.4): extends a set of trusted keys with what a repository
 *  says about them. For every key of the set, and for every key that the statements add, the resolver asks the source
 *  for the statement by which that key introduces a successor (keys/<keyId>.rotate.json) and for the statement that
 *  revokes it (keys/<keyId>.revoke.json), and applies each one with CTrustedKeySet::ApplyStatement(), which verifies
 *  it against the keys trusted so far. It repeats until a round changes nothing, so a chain of rotations is followed to
 *  its end whatever the order the statements were found in, and a revocation signed by a key that a rotation
 *  introduced is found too. A statement that is refused is reported and has no effect; it never stops the others.
 *
 *  The chain is at most MaxRounds statements long.
 *
 *  A client that holds only the key from its installer calls this with the source of the repository before it
 *  verifies the pointer and the manifest of a release: a release signed by a later key of the chain then verifies.
 *  What the client keeps of the result between runs is its own choice: the statements are in the repository, so
 *  the resolution can be repeated at every start.
 */
class GUCEF_PATCHER_EXPORT_CPP CKeyStatementResolver
{
    public:

    static const UInt32 MaxRounds = 64;

    struct GUCEF_PATCHER_EXPORT_CPP SOutcome
    {
        CORE::CString path;                                     /**< of the statement in the repository */
        CTrustedKeySet::TStatementVerdict verdict;
        CORE::CString detail;

        SOutcome( void );
    };
    typedef GUCEF::vector< SOutcome > TOutcomeVector;

    struct GUCEF_PATCHER_EXPORT_CPP SReport
    {
        TOutcomeVector outcomes;                                /**< one per statement found, in the order they were tried last */
        UInt32 statementsFound;
        UInt32 statementsApplied;                               /**< changed the set */
        UInt32 statementsRefused;                               /**< found, and not applied: signature, expiry, sequence and the other refusals */
        UInt32 fetchFailures;                                   /**< a statement that may be there and could not be read */
        UInt32 keysAdded;
        UInt32 keysRevoked;

        SReport( void );
        void Clear( void );

        /** Whether a statement of the path was refused */
        bool IsRefused( const CORE::CString& path ) const;
    };

    /**
     *  Extends the set from the statements the source holds
     *
     *  @param atUtc    the time the statements and the keys must be valid at; 0: now
     *  @return whether every statement that was found was applied or known, and none could not be read
     */
    static bool Resolve( IKeyStatementSource& source                    ,
                         CTrustedKeySet& keys                           ,
                         UInt64 atUtc                                   ,
                         SReport& report                                ,
                         const CORE::CString& documentCodec = "json"    );

    private:

    CKeyStatementResolver( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H ? */
