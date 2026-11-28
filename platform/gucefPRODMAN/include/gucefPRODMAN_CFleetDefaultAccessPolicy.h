/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CFLEETDEFAULTACCESSPOLICY_H
#define GUCEF_PRODMAN_CFLEETDEFAULTACCESSPOLICY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H
#include "gucefPRODMAN_CIFleetAccessPolicy.h"
#define GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H
#endif /* GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The access policy that takes the transport's verification as it is: a principal that is authenticated and whose
 *  subject has the form "<prefix><machineId>" ("drn:<machineId>", the form of a DRN token of an approved machine) is
 *  that machine. Optionally the principal must also hold a role (for LabLink "approved": a token the hub issued, not
 *  one the machine made itself), and machines can be revoked.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetDefaultAccessPolicy : public CIFleetAccessPolicy
{
    public:

    static const char* DrnSubjectPrefix;        /**< "drn:" */

    CFleetDefaultAccessPolicy( void );

    virtual ~CFleetDefaultAccessPolicy() GUCEF_VIRTUAL_OVERRIDE;

    /** The prefix of the subject before the machine id, "drn:" by default */
    void SetSubjectPrefix( const CORE::CString& prefix );

    /** A role the principal must hold to be approved; empty (the default) for none */
    void SetRequiredRole( const CORE::CString& role );

    /** A machine that is not approved any more, whatever its principal says; Restore() takes that back */
    void Revoke( const CORE::CString& machineId );
    void Restore( const CORE::CString& machineId );

    virtual bool GetVerifiedMachineId( const COMCORE::CRpcPrincipal& principal, CORE::CString& machineId ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsApprovedMachine( const COMCORE::CRpcPrincipal& principal, const CORE::CString& machineId ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    mutable MT::CMutex m_lock;
    CORE::CString m_prefix;
    CORE::CString m_requiredRole;
    CORE::CString::StringSet m_revoked;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETDEFAULTACCESSPOLICY_H ? */
