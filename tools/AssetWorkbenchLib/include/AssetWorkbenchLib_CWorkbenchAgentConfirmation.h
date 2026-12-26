/*
 *  AssetWorkbenchLib: the decisions of the person about the writes of the asset tools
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMATION_H
#define ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETTOOLCONFIRMATION_H
#include "gucefASSETSTORE_CIAssetToolConfirmation.h"
#define GUCEF_ASSETSTORE_CIASSETTOOLCONFIRMATION_H
#endif /* GUCEF_ASSETSTORE_CIASSETTOOLCONFIRMATION_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The confirmation provider of the GUI host: the calls of the asset tools of the store, and the publication tools of the
 *  session, ask it on their pool threads, and the main thread (CWorkbenchAgentAccess) answers with the person.
 *
 *  Admit() holds writes while the main thread says they are held (SetHoldReason(): the agent is paused, or the person has
 *  a modal dialog open). Confirm() always asks the person. Both answer LATER and keep the call until it was handed to
 *  Defer(); the main thread takes it (TakeDeferred()), decides (Decide()) and runs the call again, which then gets the
 *  decision. The tools of the session that run through the inbox of the main thread are admitted here: the inbox applies
 *  the turn rules to them. Thread safe.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAgentConfirmation : public ASSETSTORE::CIAssetToolConfirmation
{
    public:

    enum EKind
    {
        KIND_HOLD = 0   ,   /**< held by Admit() */
        KIND_CONFIRM        /**< asked by Confirm() */
    };

    class ASSETWORKBENCHLIB_PUBLIC_CPP SRequest
    {
        public:

        EKind kind;
        COM::CMcpRequestContextPtr context;
        CORE::CString tool;
        CORE::CString what;                 /**< of KIND_CONFIRM: the change; of KIND_HOLD: why it is held */
        CORE::CDataNode arguments;
        UInt64 startedMs;
        bool deferred;                      /**< Defer() handed the call over: it can be run again */

        SRequest( void );
    };

    CWorkbenchAgentConfirmation( void );

    virtual ~CWorkbenchAgentConfirmation() GUCEF_VIRTUAL_OVERRIDE;

    /** Whether a call of a tool writes something: not a read only tool, and for a tool with previews only its apply */
    static bool IsWriteCall( const CORE::CString& toolName, const CORE::CDataNode& arguments );

    virtual EVerdict Admit( const COM::CMcpRequestContext& context, const CORE::CString& toolName, const CORE::CDataNode& arguments,
                            CORE::CString& code, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual EVerdict Confirm( const COM::CMcpRequestContext& context, const CORE::CString& toolName, const CORE::CString& what,
                              CORE::CString& code, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Defer( const COM::CMcpRequestContextPtr& context, const CORE::CString& toolName, const CORE::CDataNode& arguments ) GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Main thread
     */

    /** Why writes are held now; empty when they are not */
    void SetHoldReason( const CORE::CString& reason );

    /** Takes the oldest deferred call that was not taken yet */
    bool TakeDeferred( SRequest& request );

    /** Takes the oldest call of the pool that began (context and tool), for the list of the calls that run */
    bool TakeStarted( COM::CMcpRequestContextPtr& context, CORE::CString& tool );

    /** The answer of a call that was taken: the question gives it when the call runs again */
    void Decide( const SRequest& request, EVerdict verdict, const CORE::CString& code, const CORE::CString& reason );

    /** Forgets every call and decision */
    void Clear( void );

    private:

    struct SDecision
    {
        EKind kind;
        COM::CMcpRequestContextPtr context;
        EVerdict verdict;
        CORE::CString code;
        CORE::CString reason;
    };
    typedef GUCEF::vector< SDecision > TDecisionVector;
    typedef GUCEF::vector< SRequest > TRequestVector;
    typedef std::pair< COM::CMcpRequestContextPtr, CORE::CString > TStartedCall;
    typedef GUCEF::vector< TStartedCall > TStartedCallVector;

    /** Takes the decision of a call, false when there is none */
    bool TakeDecision( const COM::CMcpRequestContext& context, EKind kind, EVerdict& verdict, CORE::CString& code, CORE::CString& reason );

    void Add( const COM::CMcpRequestContext& context, EKind kind, const CORE::CString& toolName, const CORE::CString& what );

    CWorkbenchAgentConfirmation( const CWorkbenchAgentConfirmation& src );
    CWorkbenchAgentConfirmation& operator=( const CWorkbenchAgentConfirmation& src );

    mutable MT::CMutex m_lock;
    CORE::CString m_holdReason;
    TRequestVector m_requests;
    TDecisionVector m_decisions;
    TStartedCallVector m_started;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHAGENTCONFIRMATION_H ? */
