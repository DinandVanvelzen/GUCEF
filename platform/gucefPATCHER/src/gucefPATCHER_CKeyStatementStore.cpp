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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#include "gucefPATCHER_CKeyStatementStore.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CKeyStatementStore::CKeyStatementStore( const CReleaseRepository& repository, const CORE::CString& documentCodec )
    : IKeyStatementSource()
    , m_repository( repository )
    , m_documentCodec( documentCodec )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKeyStatementStore::~CKeyStatementStore()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CKeyStatementStore::WriteStatement( const CKeyStatement& statement ,
                                    const UInt8* privateKeySeed    ,
                                    CORE::CString& path            ,
                                    CORE::CString& error           ) const
{GUCEF_TRACE;

    path.Clear();
    if ( GUCEF_NULL == privateKeySeed )
    {
        error = "no private key is given";
        return false;
    }
    if ( !statement.Validate( error ) )
        return false;

    UInt8 publicKey[ CTrustedKeySet::PublicKeySize ];
    if ( !DRN::CDRNCrypto::GetSignaturePublicKey( privateKeySeed, publicKey ) )
    {
        error = "there is no ed25519 signature codec (codecspluginMONOCYPHER): the statement cannot be signed";
        return false;
    }
    if ( CTrustedKeySet::ComputeKeyId( publicKey ) != statement.signerKeyId )
    {
        error = "the private key is not the key " + statement.signerKeyId + " that the statement names as its signer";
        return false;
    }

    const CORE::CString& slotKey = statement.IsRotate() ? statement.signerKeyId : statement.revokedKeyId;
    if ( !CRepositoryLayout::GetKeyStatementPath( slotKey, statement.action, path ) )
    {
        error = "the statement has no place in the repository";
        return false;
    }
    if ( !m_repository.IsWriteable() )
    {
        error = "the repository \"" + m_repository.GetRepositoryVfsPath() + "\" is not on a writeable mount of the VFS";
        return false;
    }

    CORE::CDynamicBuffer bytes;
    if ( !CReleaseRepository::DocumentToBytes( statement, m_documentCodec, bytes ) )
    {
        error = "the statement cannot be written with the codec \"" + m_documentCodec + "\"";
        return false;
    }

    // a slot is written once: the same statement again is no change, another one is refused
    if ( m_repository.FileExists( path ) )
    {
        CORE::CDynamicBuffer existing;
        CORE::CString readError;
        if ( m_repository.ReadDocument( path, existing, readError ) && existing.GetDataSize() == bytes.GetDataSize() &&
             0 == memcmp( existing.GetConstBufferPtr(), bytes.GetConstBufferPtr(), bytes.GetDataSize() ) )
            return true;
        error = "the repository holds another statement at \"" + path + "\": a statement is never replaced";
        return false;
    }

    CSignedDocument signedStatement;
    signedStatement.SetDocument( bytes );
    if ( !signedStatement.Sign( CSignedDocument::DOCUMENTKIND_KEYSTATEMENT, privateKeySeed ) )
    {
        error = "the statement cannot be signed";
        return false;
    }
    if ( !m_repository.WriteSignedDocument( path, signedStatement, error ) )
        return false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "KeyStatementStore: wrote " << path << ", sequence " << statement.sequence );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatementStore::ListStatementPaths( CORE::CString::StringVector& paths ) const
{GUCEF_TRACE;

    paths.clear();
    CORE::CString::StringVector names;
    if ( !m_repository.ListFileNames( CRepositoryLayout::GetKeysDirectory(), names ) )
        return false;
    for ( size_t i=0; i<names.size(); ++i )
    {
        // <16 hex>.rotate.json or <16 hex>.revoke.json
        const CORE::CString& name = names[ i ];
        const UInt32 nameBytes = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
        if ( nameBytes < CTrustedKeySet::KeyIdSize * 2 + 1 )
            continue;
        const CORE::CString keyId = name.SubstrToIndex( CTrustedKeySet::KeyIdSize * 2, true );
        const CORE::CString rest = name.CutChars( CTrustedKeySet::KeyIdSize * 2, true );
        CORE::CString path;
        if ( ( rest == ".rotate.json" && CRepositoryLayout::GetKeyStatementPath( keyId, "rotate", path ) ) ||
             ( rest == ".revoke.json" && CRepositoryLayout::GetKeyStatementPath( keyId, "revoke", path ) ) )
            paths.push_back( path );
    }
    std::sort( paths.begin(), paths.end() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatementStore::ReadStatement( const CORE::CString& path, CKeyStatement& statement ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    CORE::CString error;
    CORE::CString problem;
    return m_repository.ReadDocument( path, bytes, error )                              &&
           CReleaseRepository::DocumentFromBytes( bytes, m_documentCodec, statement )   &&
           statement.Validate( problem );
}

/*-------------------------------------------------------------------------*/

UInt64
CKeyStatementStore::GetNextSequence( const CORE::CString& signerKeyId ) const
{GUCEF_TRACE;

    UInt64 introduced = 0;
    CORE::CString::StringVector paths;
    ListStatementPaths( paths );
    for ( size_t i=0; i<paths.size(); ++i )
    {
        CKeyStatement statement;
        if ( ReadStatement( paths[ i ], statement ) && statement.IsRotate() && statement.newKeyId == signerKeyId && statement.sequence > introduced )
            introduced = statement.sequence;
    }
    return introduced + 1;
}

/*-------------------------------------------------------------------------*/

IKeyStatementSource::TFetchResult
CKeyStatementStore::FetchStatement( const CORE::CString& repositoryPath ,
                                    CSignedDocument& statement          ,
                                    CORE::CString& error                )
{GUCEF_TRACE;

    statement = CSignedDocument();
    if ( !m_repository.FileExists( repositoryPath ) )
        return FETCH_NOT_FOUND;
    bool hasSignature = false;
    if ( !m_repository.ReadSignedDocument( repositoryPath, statement, hasSignature, error ) )
        return FETCH_FAILED;
    return FETCH_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
