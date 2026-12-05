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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#include "gucefPATCHER_CKeyStatement.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CKeyStatement::FormatName = "gucef-patcher-keystatement-v1";
const CORE::CString CKeyStatement::ActionRotate = "rotate";
const CORE::CString CKeyStatement::ActionRevoke = "revoke";

static const UInt32 KeyIdHexDigits = CTrustedKeySet::KeyIdSize * 2;
static const UInt32 PublicKeyHexDigits = CTrustedKeySet::PublicKeySize * 2;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CKeyStatement::CKeyStatement( void )
    : CORE::CIDataNodeSerializable()
    , format( FormatName )
    , action()
    , signerKeyId()
    , sequence( 0 )
    , createdUtc( 0 )
    , expiresUtc( 0 )
    , reason()
    , newPublicKeyHex()
    , newKeyId()
    , newKeyValidFromUtc( 0 )
    , newKeyValidToUtc( 0 )
    , retireSigner( false )
    , signerValidToUtc( 0 )
    , revokedKeyId()
    , revokedFromUtc( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKeyStatement::CKeyStatement( const CKeyStatement& src )
    : CORE::CIDataNodeSerializable( src )
    , format( src.format )
    , action( src.action )
    , signerKeyId( src.signerKeyId )
    , sequence( src.sequence )
    , createdUtc( src.createdUtc )
    , expiresUtc( src.expiresUtc )
    , reason( src.reason )
    , newPublicKeyHex( src.newPublicKeyHex )
    , newKeyId( src.newKeyId )
    , newKeyValidFromUtc( src.newKeyValidFromUtc )
    , newKeyValidToUtc( src.newKeyValidToUtc )
    , retireSigner( src.retireSigner )
    , signerValidToUtc( src.signerValidToUtc )
    , revokedKeyId( src.revokedKeyId )
    , revokedFromUtc( src.revokedFromUtc )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKeyStatement::~CKeyStatement()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CKeyStatement&
CKeyStatement::operator=( const CKeyStatement& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        format = src.format;
        action = src.action;
        signerKeyId = src.signerKeyId;
        sequence = src.sequence;
        createdUtc = src.createdUtc;
        expiresUtc = src.expiresUtc;
        reason = src.reason;
        newPublicKeyHex = src.newPublicKeyHex;
        newKeyId = src.newKeyId;
        newKeyValidFromUtc = src.newKeyValidFromUtc;
        newKeyValidToUtc = src.newKeyValidToUtc;
        retireSigner = src.retireSigner;
        signerValidToUtc = src.signerValidToUtc;
        revokedKeyId = src.revokedKeyId;
        revokedFromUtc = src.revokedFromUtc;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatement::operator==( const CKeyStatement& other ) const
{GUCEF_TRACE;

    return format == other.format                           &&
           action == other.action                           &&
           signerKeyId == other.signerKeyId                 &&
           sequence == other.sequence                       &&
           createdUtc == other.createdUtc                   &&
           expiresUtc == other.expiresUtc                   &&
           reason == other.reason                           &&
           newPublicKeyHex == other.newPublicKeyHex         &&
           newKeyId == other.newKeyId                       &&
           newKeyValidFromUtc == other.newKeyValidFromUtc   &&
           newKeyValidToUtc == other.newKeyValidToUtc       &&
           retireSigner == other.retireSigner               &&
           signerValidToUtc == other.signerValidToUtc       &&
           revokedKeyId == other.revokedKeyId               &&
           revokedFromUtc == other.revokedFromUtc           ;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatement::IsRotate( void ) const
{GUCEF_TRACE;

    return ActionRotate == action;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatement::IsRevoke( void ) const
{GUCEF_TRACE;

    return ActionRevoke == action;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatement::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( FormatName != format )
    {
        problem = "the format \"" + format + "\" is not " + FormatName;
        return false;
    }
    if ( !IsRotate() && !IsRevoke() )
    {
        problem = "the action \"" + action + "\" is neither rotate nor revoke";
        return false;
    }
    if ( !CORE::IsLowerHexDigest( signerKeyId, KeyIdHexDigits ) )
    {
        problem = "the signer key id is not 16 lower case hex digits";
        return false;
    }
    if ( 0 == sequence )
    {
        problem = "the sequence is 0: the first statement has sequence 1";
        return false;
    }
    if ( 0 == createdUtc )
    {
        problem = "the creation time is 0";
        return false;
    }
    if ( 0 != expiresUtc && expiresUtc <= createdUtc )
    {
        problem = "the expiry is not after the creation time";
        return false;
    }
    if ( !CReleaseDocumentRules::IsDisplayText( reason, CReleaseDocumentRules::MaxTextBytes, true ) )
    {
        problem = "the reason is not display text";
        return false;
    }

    if ( IsRotate() )
    {
        CORE::CString derived;
        if ( !CORE::IsLowerHexDigest( newPublicKeyHex, PublicKeyHexDigits ) || !CTrustedKeySet::ComputeKeyId( newPublicKeyHex, derived ) )
        {
            problem = "the new public key is not 64 lower case hex digits";
            return false;
        }
        if ( derived != newKeyId )
        {
            problem = "the key id of the new key is not the key id of its public key";
            return false;
        }
        if ( newKeyId == signerKeyId )
        {
            problem = "the new key is the signer";
            return false;
        }
        if ( 0 != newKeyValidToUtc && newKeyValidToUtc <= newKeyValidFromUtc )
        {
            problem = "the new key ends before it starts";
            return false;
        }
        if ( retireSigner && 0 == signerValidToUtc )
        {
            problem = "the signer is retired without a time";
            return false;
        }
        if ( !retireSigner && 0 != signerValidToUtc )
        {
            problem = "a time of retirement is given without retiring the signer";
            return false;
        }
        if ( !revokedKeyId.IsNULLOrEmpty() || 0 != revokedFromUtc )
        {
            problem = "a rotate statement revokes nothing";
            return false;
        }
    }
    else
    {
        if ( !CORE::IsLowerHexDigest( revokedKeyId, KeyIdHexDigits ) )
        {
            problem = "the revoked key id is not 16 lower case hex digits";
            return false;
        }
        if ( revokedKeyId == signerKeyId )
        {
            problem = "a key does not revoke itself: another trusted key signs the revocation";
            return false;
        }
        if ( !newPublicKeyHex.IsNULLOrEmpty() || !newKeyId.IsNULLOrEmpty() || retireSigner )
        {
            problem = "a revoke statement introduces no key";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatement::IsValid( void ) const
{GUCEF_TRACE;

    CORE::CString problem;
    return Validate( problem );
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatement::MakeRotate( const CORE::CString& signerKeyIdToUse ,
                           UInt64 statementSequence              ,
                           UInt64 created                        ,
                           const CORE::CString& newPublicKey     )
{GUCEF_TRACE;

    CORE::CString derived;
    if ( !CTrustedKeySet::ComputeKeyId( newPublicKey, derived ) )
        return false;
    *this = CKeyStatement();
    action = ActionRotate;
    signerKeyId = signerKeyIdToUse;
    sequence = statementSequence;
    createdUtc = created;
    newPublicKeyHex = newPublicKey.Lowercase();
    newKeyId = derived;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatement::MakeRevoke( const CORE::CString& signerKeyIdToUse ,
                           UInt64 statementSequence              ,
                           UInt64 created                        ,
                           const CORE::CString& keyToRevoke      ,
                           UInt64 fromUtc                        )
{GUCEF_TRACE;

    *this = CKeyStatement();
    action = ActionRevoke;
    signerKeyId = signerKeyIdToUse;
    sequence = statementSequence;
    createdUtc = created;
    revokedKeyId = keyToRevoke;
    revokedFromUtc = fromUtc;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatement::Serialize( CORE::CDataNode& domRootNode                        ,
                          const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "format", format );
    domRootNode.SetAttribute( "action", action );
    domRootNode.SetAttribute( "signerKeyId", signerKeyId );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "sequence", sequence );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "createdUtc", createdUtc );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "expiresUtc", expiresUtc );
    if ( !reason.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "reason", reason );
    if ( IsRotate() )
    {
        domRootNode.SetAttribute( "newPublicKey", newPublicKeyHex );
        domRootNode.SetAttribute( "newKeyId", newKeyId );
        CReleaseDocumentRules::WriteUInt64( domRootNode, "newKeyValidFromUtc", newKeyValidFromUtc );
        CReleaseDocumentRules::WriteUInt64( domRootNode, "newKeyValidToUtc", newKeyValidToUtc );
        domRootNode.SetAttribute( "retireSigner", retireSigner );
        CReleaseDocumentRules::WriteUInt64( domRootNode, "signerValidToUtc", signerValidToUtc );
    }
    else
    {
        domRootNode.SetAttribute( "revokedKeyId", revokedKeyId );
        CReleaseDocumentRules::WriteUInt64( domRootNode, "revokedFromUtc", revokedFromUtc );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CKeyStatement::Deserialize( const CORE::CDataNode& domRootNode                  ,
                            const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CKeyStatement statement;
    statement.format = CReleaseDocumentRules::ReadString( domRootNode, "format" );
    if ( FormatName != statement.format )
        return false;
    statement.action = CReleaseDocumentRules::ReadString( domRootNode, "action" );
    statement.signerKeyId = CReleaseDocumentRules::ReadString( domRootNode, "signerKeyId" );
    statement.reason = CReleaseDocumentRules::ReadString( domRootNode, "reason" );
    statement.newPublicKeyHex = CReleaseDocumentRules::ReadString( domRootNode, "newPublicKey" );
    statement.newKeyId = CReleaseDocumentRules::ReadString( domRootNode, "newKeyId" );
    statement.revokedKeyId = CReleaseDocumentRules::ReadString( domRootNode, "revokedKeyId" );
    if ( !CReleaseDocumentRules::ReadUInt64( domRootNode, "sequence", true, 0, statement.sequence )                    ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "createdUtc", true, 0, statement.createdUtc )                ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "expiresUtc", false, 0, statement.expiresUtc )               ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "newKeyValidFromUtc", false, 0, statement.newKeyValidFromUtc ) ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "newKeyValidToUtc", false, 0, statement.newKeyValidToUtc )   ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "signerValidToUtc", false, 0, statement.signerValidToUtc )   ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "revokedFromUtc", false, 0, statement.revokedFromUtc )       ||
         !CReleaseDocumentRules::ReadBool( domRootNode, "retireSigner", false, statement.retireSigner )                )
        return false;
    *this = statement;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CKeyStatement::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CKeyStatement( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CKeyStatement::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CKeyStatement";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
