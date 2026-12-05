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

#ifndef GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#define GUCEF_PATCHER_CKEYSTATEMENTSTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CKEYSTATEMENT_H
#include "gucefPATCHER_CKeyStatement.h"
#define GUCEF_PATCHER_CKEYSTATEMENT_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENT_H ? */

#ifndef GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H
#include "gucefPATCHER_IKeyStatementSource.h"
#define GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H
#endif /* GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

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
 *  The key statements of a release repository (CRepositoryLayout): the directory keys/ with one signed statement per
 *  slot. The slot of a rotate statement is the key that signs it (keys/<keyId>.rotate.json: one key introduces one
 *  successor), the slot of a revoke statement is the key that it revokes (keys/<keyId>.revoke.json). A client that
 *  knows a key id therefore finds what is said about the key without listing a directory, which a web server does not
 *  give. A slot is written once: a statement is immutable, the same statement written again changes nothing, another
 *  one for the same slot is refused.
 *
 *  This is the publisher side (write, list, read, the sequence of the next statement) and the source of the resolver
 *  of the client side (IKeyStatementSource) over a directory of the VFS.
 */
class GUCEF_PATCHER_EXPORT_CPP CKeyStatementStore : public IKeyStatementSource
{
    public:

    CKeyStatementStore( const CReleaseRepository& repository                                         ,
                        const CORE::CString& documentCodec = "json"                                  );

    virtual ~CKeyStatementStore();

    /**
     *  Validates, signs and writes a statement: the signature file first, then the statement, each atomically. The key
     *  of the seed has to be the signer the statement names
     *
     *  @param path   receives the path of the statement in the repository
     *  @return false with the reason in the error; nothing is written for a statement that is not valid
     */
    bool WriteStatement( const CKeyStatement& statement ,
                         const UInt8* privateKeySeed    ,
                         CORE::CString& path            ,
                         CORE::CString& error           ) const;

    /** The paths of the statements of the repository, in the order of their names */
    bool ListStatementPaths( CORE::CString::StringVector& paths ) const;

    /** Reads and parses a statement, without verifying anything; false when it is not there or not a valid statement */
    bool ReadStatement( const CORE::CString& path, CKeyStatement& statement ) const;

    /**
     *  The sequence of the next statement of a signer: one above the statement that introduced the signer, 1 for a key
     *  that no statement of the repository introduced. As the repository says it, without verifying the statements
     */
    UInt64 GetNextSequence( const CORE::CString& signerKeyId ) const;

    virtual TFetchResult FetchStatement( const CORE::CString& repositoryPath ,
                                         CSignedDocument& statement          ,
                                         CORE::CString& error                ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CKeyStatementStore( const CKeyStatementStore& src );                /**< not implemented */
    CKeyStatementStore& operator=( const CKeyStatementStore& src );     /**< not implemented */

    CReleaseRepository m_repository;
    CORE::CString m_documentCodec;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CKEYSTATEMENTSTORE_H ? */
