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

#ifndef GUCEF_PATCHER_CINSTALLSTATE_H
#define GUCEF_PATCHER_CINSTALLSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <utility>

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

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
 *  What is installed (design sections 5.4 and 6.2): the identity of the installed manifest, one record per file the
 *  product installed, and the highest sequence accepted per product and channel, the anti-rollback key.
 *
 *  The file records are the ownership of the product: a file without a record is not the product's (user data, saves,
 *  configuration) and the planner never deletes it. A record carries the component the file was installed for and the
 *  executable bit and attributes it was given, so a later plan knows what it may touch and what changed. A check
 *  trusts a file whose size and modification time match its record (the verified digest stands); a repair rehashes.
 *
 *  The highest accepted sequence only rises: a manifest or pointer is acceptable only with a higher sequence
 *  (AcceptsSequence()); the same sequence is what is installed already.
 *
 *  A sequence whose apply the health gate rolled back is recorded as bad (RecordBadSequence()), so the engine does not
 *  try it again (IsSequenceBad()); a bad sequence is forgotten once a sequence at least as high is accepted, since the
 *  anti-rollback rule refuses it from then on anyway.
 */
class GUCEF_PATCHER_EXPORT_CPP CInstallState : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString FormatName;          /**< "gucef-patcher-installstate-v1" */
    static const UInt32 MaxAttributes = 32;

    enum TSequenceVerdict
    {
        SEQUENCE_NEWER = 0          ,   /**< higher than every accepted one: acceptable */
        SEQUENCE_ALREADY_INSTALLED  ,   /**< the highest accepted one */
        SEQUENCE_ROLLBACK               /**< lower: refused, a rollback is a new release with a higher sequence */
    };

    struct GUCEF_PATCHER_EXPORT_CPP SFileRecord
    {
        CORE::CString path;
        UInt64 size;
        UInt64 modifiedUtc;                         /**< as the file system reported it when the file was verified */
        CORE::CString sha256;                       /**< last verified digest, 64 hex digits; empty when never verified */
        UInt64 verifiedAtUtc;                       /**< when sha256 was verified, 0 for never */
        CORE::CString component;                    /**< the component the file was installed for */
        bool executable;
        CORE::CString::StringMap attributes;

        SFileRecord( void );
        bool operator==( const SFileRecord& other ) const;
    };
    typedef GUCEF::map< CORE::CString, SFileRecord, CReleaseDocumentRules::SPathLess > TFileRecordMap;

    typedef std::pair< CORE::CString, CORE::CString > TProductChannel;
    typedef GUCEF::map< TProductChannel, UInt64 > TSequenceMap;
    typedef GUCEF::set< UInt64 > TSequenceSet;
    typedef GUCEF::map< TProductChannel, TSequenceSet > TBadSequenceMap;

    /** The most bad sequences kept per product and channel; the oldest go first */
    static const UInt32 MaxBadSequences = 64;

    CORE::CString format;
    CORE::CString product;                          /**< of the installed manifest, empty when nothing is installed */
    CORE::CString channel;
    UInt64 sequence;                                /**< of the installed manifest, 0 when nothing is installed */
    CORE::CString version;
    CORE::CString manifestSha256;                   /**< of the installed manifest bytes, empty when nothing is installed */
    CORE::CString externalOrigin;                   /**< what the engine adopted but did not install: "link" or "directory"; empty for none */
    CORE::CString externalFingerprint;              /**< of the adopted install (SHA-256 hex of its listing), what a change by others shows in */

    CInstallState( void );

    CInstallState( const CInstallState& src );

    virtual ~CInstallState();

    CInstallState& operator=( const CInstallState& src );

    bool operator==( const CInstallState& other ) const;

    /** Whether a manifest is installed */
    bool HasInstalledRelease( void ) const;

    /**
     *  Whether the install is one the engine did not make (a package or a script installed it, as a symbolic link
     *  to a version directory or as a directory): the baseline is that install, its sequence is 0 and none of its
     *  files has a record, so the engine never touches what it did not install
     */
    bool IsExternal( void ) const;

    /**
     *  Makes the baseline an external install: no release, no file records, the origin and fingerprint given. The
     *  highest accepted sequences and the bad sequences stay: a release the engine accepted before is not accepted
     *  again over what others installed since
     */
    void SetExternal( const CORE::CString& origin, const CORE::CString& fingerprint );

    /** Forgets the installed release and the external baseline; accepted and bad sequences stay */
    void ClearInstalledRelease( void );

    /** Adds or replaces the record of the path */
    void SetFile( const SFileRecord& record );

    bool RemoveFile( const CORE::CString& path );

    const SFileRecord* FindFile( const CORE::CString& path ) const;

    const TFileRecordMap& GetFiles( void ) const;

    void ClearFiles( void );

    /** The highest sequence accepted for the product and channel, 0 when none was */
    UInt64 GetHighestAcceptedSequence( const CORE::CString& product, const CORE::CString& channel ) const;

    /** Records an accepted sequence; it only rises. False (and nothing changes) for a sequence below the recorded one */
    bool RecordAcceptedSequence( const CORE::CString& product, const CORE::CString& channel, UInt64 acceptedSequence );

    const TSequenceMap& GetAcceptedSequences( void ) const;

    /** The anti-rollback rule for a candidate of the product and channel: strictly higher than the highest accepted one */
    TSequenceVerdict AcceptsSequence( const CORE::CString& product, const CORE::CString& channel, UInt64 candidate ) const;

    /** AcceptsSequence() for the product and channel of the installed release */
    TSequenceVerdict AcceptsSequence( UInt64 candidate ) const;

    static const char* SequenceVerdictToString( TSequenceVerdict verdict );

    /**
     *  Records a sequence of the product and channel as bad: its apply was rolled back because the product was not
     *  healthy. Nothing is recorded for a sequence that is accepted already (it is installed or below what is)
     */
    bool RecordBadSequence( const CORE::CString& product, const CORE::CString& channel, UInt64 badSequence );

    /** Whether the sequence of the product and channel is recorded as bad */
    bool IsSequenceBad( const CORE::CString& product, const CORE::CString& channel, UInt64 candidate ) const;

    /** IsSequenceBad() for the product and channel of the installed release */
    bool IsSequenceBad( UInt64 candidate ) const;

    /** Forgets that the sequence of the product and channel is bad; false when it was not recorded */
    bool ClearBadSequence( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence );

    const TBadSequenceMap& GetBadSequences( void ) const;

    void Validate( CReleaseValidationReport& report ) const;

    bool IsValid( void ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    TFileRecordMap m_files;
    TSequenceMap m_acceptedSequences;
    TBadSequenceMap m_badSequences;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CINSTALLSTATE_H ? */
