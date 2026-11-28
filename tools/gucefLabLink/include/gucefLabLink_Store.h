/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_LABLINK_STORE_H
#define GUCEF_LABLINK_STORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A machine that asked the cluster for access */
struct SApproval
{
    GUCEF::CORE::CString state;         /**< AccessPending, AccessApproved or AccessRefused */
    GUCEF::CORE::CString machineId;
    GUCEF::CORE::CString name;
    GUCEF::CORE::CString address;
    GUCEF::CORE::CString os;
    GUCEF::CORE::CString token;         /**< the token of an approved machine */
};

/** What a machine keeps about itself and the cluster it was approved by */
struct SIdentity
{
    GUCEF::CORE::CString machineId;
    GUCEF::CORE::CString token;         /**< from the approval, empty while there is none */
    GUCEF::CORE::CString clusterKey;    /**< the public key of the lab endpoint of the cluster that approved it */
    GUCEF::CORE::CString cluster;
};

/**
 *  The files of gucefLabLink in its state directory, each readable by its owner only: "secret" (the lab secret),
 *  "identity" (SIdentity as key=value lines), "approvals" (one tab separated SApproval per line), "users" (the users
 *  of the website) and "ci-gateway-tokens" (the gateway tokens of the CI, per machine id). Files are replaced
 *  atomically; a file that others can read is refused.
 */
class CStore
{
    public:

    explicit CStore( const GUCEF::CORE::CString& stateDir );

    const GUCEF::CORE::CString& GetStateDir( void ) const;

    /** @return false when there is none or it cannot be read; problem says which */
    bool ReadSecret( GUCEF::CORE::CString& secret, GUCEF::CORE::CString& problem ) const;
    bool WriteSecret( const GUCEF::CORE::CString& secret, GUCEF::CORE::CString& problem ) const;

    /** Reads the identity; a missing file gives a new one, with a new machine id, which is written */
    bool LoadIdentity( SIdentity& identity, GUCEF::CORE::CString& problem ) const;
    bool SaveIdentity( const SIdentity& identity, GUCEF::CORE::CString& problem ) const;

    /** The approvals, read again on every call: the command line changes them while the service runs */
    bool LoadApprovals( GUCEF::vector< SApproval >& approvals, GUCEF::CORE::CString& problem ) const;
    bool SaveApprovals( const GUCEF::vector< SApproval >& approvals, GUCEF::CORE::CString& problem ) const;

    /** The text of "users", the users of the website (see CWebUserStore); missing is set when there is no such file */
    bool ReadUsers( GUCEF::CORE::CString& content, bool& missing, GUCEF::CORE::CString& problem ) const;
    bool WriteUsers( const GUCEF::CORE::CString& content, GUCEF::CORE::CString& problem ) const;

    /** The text of "ci-gateway-tokens", the gateway tokens of the CI (see CCiGatewayTokens); missing is set when there is no such file */
    bool ReadCiGatewayTokens( GUCEF::CORE::CString& content, bool& missing, GUCEF::CORE::CString& problem ) const;
    bool WriteCiGatewayTokens( const GUCEF::CORE::CString& content, GUCEF::CORE::CString& problem ) const;

    /** A file of the state directory */
    GUCEF::CORE::CString GetPath( const char* fileName ) const;

    /**
     *  A file below the state directory by its relative path with '/' ("fleet/requests/x.request"), read with the
     *  checks of the other files; missing is set when there is no such file
     */
    bool ReadStateFile( const GUCEF::CORE::CString& relativePath, GUCEF::CORE::CString& content, bool& missing, GUCEF::CORE::CString& problem ) const;

    /** Writes such a file with the access of the other files, replaced atomically; its directory is made, with that access, when it is missing */
    bool WriteStateFile( const GUCEF::CORE::CString& relativePath, const GUCEF::CORE::CString& content, GUCEF::CORE::CString& problem ) const;

    /** Makes a directory below the state directory, with the access of the state directory, when it is missing */
    bool MakeStateDir( const GUCEF::CORE::CString& relativeDir, GUCEF::CORE::CString& problem ) const;

    /** Renames such a file within the state directory, replacing what is at the new path */
    bool MoveStateFile( const GUCEF::CORE::CString& relativePath, const GUCEF::CORE::CString& newRelativePath ) const;

    bool RemoveStateFile( const GUCEF::CORE::CString& relativePath ) const;

    /** The names of the files of a directory below the state directory whose names end in the suffix; none when it is missing */
    void ListStateFiles( const GUCEF::CORE::CString& relativeDir, const GUCEF::CORE::CString& suffix, GUCEF::CORE::CString::StringVector& names ) const;

    private:

    bool ReadFile( const GUCEF::CORE::CString& fileName, GUCEF::CORE::CString& content, bool& missing, GUCEF::CORE::CString& problem ) const;
    bool WriteFile( const GUCEF::CORE::CString& fileName, const GUCEF::CORE::CString& content, GUCEF::CORE::CString& problem ) const;
    bool MakeDirectory( const GUCEF::CORE::CString& directory, GUCEF::CORE::CString& problem ) const;

    GUCEF::CORE::CString m_stateDir;
    mutable GUCEF::MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_STORE_H ? */
