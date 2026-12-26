/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H
#define GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CCOMMANDIDEMPOTENCYCACHE_H
#include "gucefCORE_CCommandIdempotencyCache.h"
#define GUCEF_CORE_CCOMMANDIDEMPOTENCYCACHE_H
#endif /* GUCEF_CORE_CCOMMANDIDEMPOTENCYCACHE_H ? */

#ifndef GUCEF_COM_CMCPCALLGATE_H
#include "gucefCOM_CMcpCallGate.h"
#define GUCEF_COM_CMCPCALLGATE_H
#endif /* GUCEF_COM_CMCPCALLGATE_H ? */

#ifndef GUCEF_COM_CMCPJOBBRIDGE_H
#include "gucefCOM_CMcpJobBridge.h"
#define GUCEF_COM_CMCPJOBBRIDGE_H
#endif /* GUCEF_COM_CMCPJOBBRIDGE_H ? */

#ifndef GUCEF_COM_CMCPREQUESTCONTEXT_H
#include "gucefCOM_CMcpRequestContext.h"
#define GUCEF_COM_CMCPREQUESTCONTEXT_H
#endif /* GUCEF_COM_CMCPREQUESTCONTEXT_H ? */

#ifndef GUCEF_COM_CMCPTOOLRESULT_H
#include "gucefCOM_CMcpToolResult.h"
#define GUCEF_COM_CMCPTOOLRESULT_H
#endif /* GUCEF_COM_CMCPTOOLRESULT_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSETSETTINGS_H
#include "gucefASSETSTORE_CAssetToolSetSettings.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSETSETTINGS_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSETSETTINGS_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETTOOLCONFIRMATION_H
#include "gucefASSETSTORE_CIAssetToolConfirmation.h"
#define GUCEF_ASSETSTORE_CIASSETTOOLCONFIRMATION_H
#endif /* GUCEF_ASSETSTORE_CIASSETTOOLCONFIRMATION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSEXPOSURECONTROL_H
#include "gucefASSETSTORE_CAssetToolsExposureControl.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSEXPOSURECONTROL_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSEXPOSURECONTROL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSREDACTION_H
#include "gucefASSETSTORE_CAssetToolsRedaction.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSREDACTION_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSREDACTION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCONTENTEXPOSUREGATE_H
#include "gucefASSETSTORE_CAssetContentExposureGate.h"
#define GUCEF_ASSETSTORE_CASSETCONTENTEXPOSUREGATE_H
#endif /* GUCEF_ASSETSTORE_CASSETCONTENTEXPOSUREGATE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM { class CMcpServer; }
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the tools, resources and the policy of one asset tool set share (CAssetToolSet owns it): the service they
 *  work on (CIAssetStoreService, nothing else), the settings, the exposure in force, the output filter, the content
 *  gate, the call gate, the job bridge, the outcomes of writes by request key, the quotas of writes and jobs per
 *  principal, the previews the tool layer keeps itself (store_classify, store_edit_rules), and the server for the
 *  resource update notifications. Thread safe.
 *
 *  FinishResult() is the fixed end of every result: the content blocks (images, audio, embedded
 *  resources) without a tag of the pack they show are dropped and logged as a defect, tagged blocks pass the gate
 *  again, every text is redacted, the structured result is bounded at maxResultBytes (lists cut with truncated) and
 *  its serialized JSON is put in front as the text block.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetToolContext
{
    public:

    /** The pack a content block shows, for the final filter */
    class GUCEF_ASSETSTORE_PUBLIC_CPP SContentTag
    {
        public:

        UInt32 contentIndex;
        CORE::CString converterPackId;
        CORE::CString storePackId;
        CORE::CString storeAssetId;
        CORE::CString stage;
        bool isDiagram;             /**< drawn from names and states only: it shows no content of a pack, so there is no licence to ask */

        SContentTag( void );
    };
    typedef GUCEF::vector< SContentTag > TContentTagVector;

    /** What a contact sheet that was given out was made of: enough to ask the licence and the renderer for it again */
    class GUCEF_ASSETSTORE_PUBLIC_CPP SSheetTarget
    {
        public:

        CORE::CString packId;
        CORE::CString assetPath;
        CORE::CString stage;
        CORE::CString profile;
        CORE::CString storeAssetId;
        CORE::CString cookTarget;       /**< empty: the renderer's choice */
        UInt32 tile;

        SSheetTarget( void );
    };
    typedef GUCEF::vector< SSheetTarget > TSheetTargetVector;

    static const UInt32 MaxKeptSheets = 256;            /**< the sheets whose resource can be read; the oldest go first */
    static const UInt32 MaxTargetsPerSheet = 8;         /**< targets that gave the same picture */

    CAssetToolContext( const TAssetStoreServicePtr& service, const CAssetToolSetSettings& settings );

    ~CAssetToolContext();

    CIAssetStoreService& GetService( void );

    const TAssetStoreServicePtr& GetServicePtr( void ) const;

    const CAssetToolSetSettings& GetSettings( void ) const;

    CAssetToolsExposureControl& GetExposureControl( void );

    /** The exposure in force, with the profile of the settings when they name one */
    CAssetToolsExposure GetExposure( void ) const;

    /** The bound of a result: maxResultBytes of the settings, capped by the budget of the profile in force */
    UInt32 GetMaxResultBytes( void ) const;

    CAssetToolsRedaction& GetRedaction( void );

    const CAssetContentExposureGate& GetGate( void ) const;

    COM::CMcpCallGate& GetCallGate( void );

    /** The host that decides about writes (not owned, GUCEF_NULL for none); it has to outlive every call. Thread safe */
    void SetConfirmation( CIAssetToolConfirmation* confirmation );

    CIAssetToolConfirmation* GetConfirmation( void ) const;

    void SetJobBridge( COM::CMcpJobBridge* bridge );

    COM::CMcpJobBridge* GetJobBridge( void ) const;

    void SetServer( COM::CMcpServer* server );

    COM::CMcpServer* GetServer( void ) const;

    /** Whether the text can be the id of a sheet: 1 to 128 letters, digits, '-' and '_' */
    static bool IsValidSheetId( const CORE::CString& captureId );

    /**
     *  Keeps what a sheet was made of, for the resource of the sheet. Targets with the same picture share its id: all of them
     *  are kept, and the licence of every one of them decides about a read
     */
    void RememberSheet( const CORE::CString& captureId, const SSheetTarget& target );

    /** The targets that gave the sheet; false when no sheet of that id was given out (or it is forgotten) */
    bool GetSheetTargets( const CORE::CString& captureId, TSheetTargetVector& targets ) const;

    /** Tells subscribers that a resource changed (manifest, report, job result); nothing without a server */
    void NotifyResourceUpdated( const CORE::CString& uri );

    /** The entries of a page: the limit asked for, the default when none (capped by the budget of the profile), capped by the settings and the exposure */
    UInt32 GetPageLimit( UInt32 asked ) const;

    UInt32 GetUntrustedTextChars( void ) const;

    /** The command id of the service for a request key of a principal and a tool: stable, does not show the subject */
    static CORE::CString MakeCommandId( const CORE::CString& subject, const CORE::CString& tool, const CORE::CString& requestKey );

    /** A digest of the arguments of a call, without the members that do not change what it does */
    static CORE::CString DigestArguments( const CORE::CDataNode& arguments );

    /** The hex SHA-256 of a text */
    static CORE::CString Sha256Hex( const CORE::CString& text );

    /** An opaque handle: 22 characters of base64url over 128 random bits; empty when no random bytes are there */
    static CORE::CString MakeHandle( void );

    /** The outcome of an earlier write with the request key: HIT gives it, CONFLICT when the key came with other arguments */
    CORE::TCommandIdempotencyLookup FindWrite( const CORE::CString& subject, const CORE::CString& tool, const CORE::CString& requestKey,
                                               const CORE::CString& digest, CORE::CDataNode& outcome );

    void StoreWrite( const CORE::CString& subject, const CORE::CString& tool, const CORE::CString& requestKey,
                     const CORE::CString& digest, const CORE::CDataNode& outcome );

    /** Takes one applied write of the hourly quota of the principal; false with the time the next one is allowed */
    bool TakeWriteQuota( const CORE::CString& subject, CORE::CString& nextAllowed );

    /** Takes one job of the daily quota of the principal */
    bool TakeJobQuota( const CORE::CString& subject, CORE::CString& nextAllowed );

    /** Takes one publication (revision_publish, revision_make_current) of the daily quota of the principal (maxPublishesPerDay) */
    bool TakePublishQuota( const CORE::CString& subject, CORE::CString& nextAllowed );

    /**
     *  A pack as a question to a person names it: its title (as text from outside, cut at 60 characters), the number of
     *  its assets and its id; the id alone when the service does not give it
     */
    CORE::CString DescribePackForPerson( const CORE::CString& packId );

    /** An asset as a question to a person names it: its name, the title of its pack and its id; the id alone when not known */
    CORE::CString DescribeAssetForPerson( const CORE::CString& assetId );

    /** Whether TakePublishQuota() would succeed now; nothing is taken */
    bool HasPublishQuota( const CORE::CString& subject, CORE::CString& nextAllowed );

    /** Takes one import of the daily quota of the principal (maxImportsPerDay) */
    bool TakeImportQuota( const CORE::CString& subject, CORE::CString& nextAllowed );

    /** Takes one session edit of the hourly quota of the principal (maxSessionEditsPerHour) */
    bool TakeSessionEditQuota( const CORE::CString& subject, CORE::CString& nextAllowed );

    /** Takes one capture of the quota per minute of the principal (maxCapturesPerMinute) */
    bool TakeCaptureQuota( const CORE::CString& subject, CORE::CString& nextAllowed );

    /**
     *  A fact of a call for its audit record (packIds, setId, jobId, elicitationOutcome, ...): kept by the channel and the request
     *  id of the call until CAssetToolsAuditAnnotator takes it with the record of the request; bounded
     */
    void AddAuditNote( const COM::CMcpRequestContext& request, const CORE::CString& name, const CORE::CString& value );

    /** Takes the facts kept for a request; false when there are none */
    bool TakeAuditNotes( UInt64 channelId, const CORE::CString& requestId, CORE::CString::StringMap& notes );

    /** A preview the tool layer keeps (single use, bound to the principal, the tool and the arguments digest) */
    CORE::CString AddPendingChange( const CORE::CString& subject, const CORE::CString& tool, const CORE::CString& digest,
                                    const CORE::CDataNode& payload, Int64& expiresUtcMs );

    /** Takes a preview for its apply; false (and the preview stays, unless it expired) with why */
    bool TakePendingChange( const CORE::CString& token, const CORE::CString& subject, const CORE::CString& tool,
                            const CORE::CString& digest, CORE::CDataNode& payload, CORE::CString& problem );

    /** The pack of a job of the bridge, for the job objects (kept in memory, bounded) */
    void RememberJobPack( const CORE::CString& jobId, const CORE::CString& packId );

    CORE::CString GetJobPack( const CORE::CString& jobId ) const;

    /** A nonce of a confirmation form may be used once; false when it was used */
    bool UseConfirmationNonce( const CORE::CString& nonce );

    /**
     *  The tools whose listed operation the service does not carry out (CAssetToolCatalogue::GetListedServiceOperation()),
     *  each with the refusal of the service information; they are hidden and the refusal is their hidden reason
     *  @return whether the set differs from the one before
     */
    bool SetUnavailableTools( const CORE::CString::StringMap& refusals );

    /** Whether the tool is unavailable at the service, with the refusal */
    bool IsToolUnavailable( const CORE::CString& name, CORE::CString& refusal ) const;

    /**
     *  Cuts the entries of a page from their end until the document fits the result budget, and returns how many stay (at
     *  least one of those there are). A paged tool calls this before it makes its cursor: the next page then starts at the
     *  first entry that was not shown
     */
    UInt32 FitPage( CORE::CDataNode& structured, CORE::CDataNode& items );

    /** The fixed end of a result, see the class description */
    void FinishResult( COM::CMcpToolResult& result, const TContentTagVector& tags );

    /** A tool execution error { "error": { code, message, retryable } } with the message redacted */
    void SetError( COM::CMcpToolResult& result, const CORE::CString& code, const CORE::CString& message, bool retryable );

    /**
     *  The error of a service answer: the errorCode of the document when it has one, else one made from the status
     *  (NOT_FOUND: not-found, INVALID_ARGUMENT: invalid-arguments, UNSUPPORTED: unsupported, UNAVAILABLE and the
     *  network statuses: backend-unavailable, REFUSED: licence-refused, NO_SPACE: no-space, NOT_SIGNED_IN: not-signed-in, ...)
     */
    void SetServiceError( COM::CMcpToolResult& result, TAssetStoreStatus status, const CORE::CString& message,
                          const CORE::CDataNode* document );

    static CORE::CString GetErrorCodeOfStatus( TAssetStoreStatus status );

    static Int64 NowUtcMs( void );

    private:

    CAssetToolContext( const CAssetToolContext& src );              /**< not implemented */
    CAssetToolContext& operator=( const CAssetToolContext& src );   /**< not implemented */

    class SPending
    {
        public:

        CORE::CString subject;
        CORE::CString tool;
        CORE::CString digest;
        CORE::CDataNode payload;
        Int64 expiresUtcMs;
    
        SPending( void ) : subject(), tool(), digest(), payload(), expiresUtcMs( 0 ) {}
    };
    typedef GUCEF::map< CORE::CString, SPending > TPendingMap;
    typedef GUCEF::vector< Int64 > TTimeVector;
    typedef GUCEF::map< CORE::CString, TTimeVector > TQuotaMap;

    bool TakeQuota( TQuotaMap& quotas, const CORE::CString& subject, UInt32 maximum, Int64 windowMs, CORE::CString& nextAllowed, bool take = true );

    void BoundResult( CORE::CDataNode& structured ) const;

    TAssetStoreServicePtr m_service;
    CAssetToolSetSettings m_settings;
    CAssetToolsExposureControl m_exposure;
    CAssetToolsRedaction m_redaction;
    CAssetContentExposureGate m_gate;
    COM::CMcpCallGate m_callGate;
    COM::CMcpJobBridge* m_bridge;
    COM::CMcpServer* m_server;
    mutable MT::CMutex m_lock;
    CORE::CCommandIdempotencyCache m_writes;
    TQuotaMap m_writeQuotas;
    TQuotaMap m_jobQuotas;
    TQuotaMap m_publishQuotas;
    TQuotaMap m_importQuotas;
    TQuotaMap m_sessionEditQuotas;
    TQuotaMap m_captureQuotas;
    typedef GUCEF::map< CORE::CString, CORE::CString::StringMap > TNoteMap;
    TNoteMap m_auditNotes;
    CORE::CString::StringVector m_auditNoteOrder;
    TPendingMap m_pending;
    CORE::CString::StringMap m_jobPacks;
    CORE::CString::StringVector m_jobPackOrder;
    CORE::CString::StringSet m_usedNonces;
    CORE::CString::StringVector m_nonceOrder;
    CORE::CString::StringMap m_unavailableTools;
    CIAssetToolConfirmation* m_confirmation;
    typedef GUCEF::map< CORE::CString, TSheetTargetVector > TSheetMap;
    TSheetMap m_sheets;
    CORE::CString::StringVector m_sheetOrder;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETTOOLCONTEXT_H ? */
