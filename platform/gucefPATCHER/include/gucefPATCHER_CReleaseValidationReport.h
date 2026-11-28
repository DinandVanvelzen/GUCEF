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

#ifndef GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H
#define GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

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
 *  The outcome of the validation of a release document (manifest, channel pointer, install state): the errors that
 *  make the document unusable and the warnings that do not. Each issue names the rule it breaks, the path or field it
 *  is about and a few words of detail. The number of issues kept is capped (MaxKeptIssues), so a hostile document
 *  cannot make the report grow without bound; the counts keep counting.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleaseValidationReport
{
    public:

    /** The rules of the documents. Errors make the document invalid, warnings (WARNING_*) do not */
    enum TIssueCode
    {
        ISSUE_NONE = 0                      ,

        ISSUE_UNKNOWN_FORMAT                ,   /**< the format field is not the one of this document type */
        ISSUE_BAD_IDENTIFIER                ,   /**< product, channel, component, os or arch: empty, too long or not [A-Za-z0-9._-] */
        ISSUE_BAD_TEXT                      ,   /**< version or other display text: too long, control characters or invalid UTF-8 */
        ISSUE_BAD_SEQUENCE                  ,   /**< sequence 0: the first release has sequence 1 */
        ISSUE_BAD_TIMES                     ,   /**< createdUtc 0, or an expiry that is not after the creation */
        ISSUE_BAD_OWNERSHIP                 ,   /**< a component ownership other than "store" or "launcher" */
        ISSUE_DUPLICATE_COMPONENT           ,
        ISSUE_TOO_MANY_COMPONENTS           ,
        ISSUE_TOO_MANY_PLATFORMS            ,

        ISSUE_PATH_EMPTY                    ,
        ISSUE_PATH_TOO_LONG                 ,
        ISSUE_PATH_ABSOLUTE                 ,   /**< begins with '/' */
        ISSUE_PATH_DRIVE_LETTER             ,   /**< begins with a drive letter such as "C:" */
        ISSUE_PATH_BACKSLASH                ,   /**< '\' is a separator on Windows: only '/' separates */
        ISSUE_PATH_INVALID_CHARACTER        ,   /**< ':' (drive letters, alternate data streams) */
        ISSUE_PATH_CONTROL_CHARACTER        ,   /**< NUL or another byte below 0x20, or 0x7F */
        ISSUE_PATH_INVALID_UTF8             ,
        ISSUE_PATH_EMPTY_SEGMENT            ,   /**< "a//b", a trailing '/' */
        ISSUE_PATH_DOT_SEGMENT              ,   /**< a "." or ".." segment */
        ISSUE_PATH_SEGMENT_TOO_LONG         ,
        ISSUE_PATH_RESERVED                 ,   /**< the first segment is the engine's own ".patch" */
        ISSUE_DUPLICATE_PATH                ,   /**< the same path twice (byte for byte) */
        ISSUE_FILE_DIRECTORY_CLASH          ,   /**< a path that is a file and also the directory of another file */

        ISSUE_BAD_DIGEST                    ,   /**< sha256: not 64 lower case hex digits */
        ISSUE_BAD_MERKLE_ROOT               ,
        ISSUE_BAD_BLOB                      ,
        ISSUE_BLOB_DIGEST_MISMATCH          ,   /**< the blob id is not the sha256 of the content (section 5.1 of the design) */
        ISSUE_BAD_BTV2_ROOT                 ,
        ISSUE_UNKNOWN_ENCODING              ,   /**< an encoding other than "identity" or "zlib" */
        ISSUE_STORED_SIZE_MISMATCH          ,   /**< identity with a stored size other than the size, zlib with stored size 0 */
        ISSUE_EMPTY_FILE_DIGEST             ,   /**< a file of size 0 whose sha256 is not that of no bytes */
        ISSUE_BLOB_INCONSISTENT             ,   /**< two entries of one blob that disagree on size, encoding or stored size */
        ISSUE_BAD_ATTRIBUTE                 ,   /**< an attribute name or value that is not allowed, or too many */
        ISSUE_SIZE_ROLLUP_MISMATCH          ,   /**< a stated component or total size that is not the sum of the files */
        ISSUE_FILE_TOO_LARGE                ,
        ISSUE_TOO_MANY_FILES                ,
        ISSUE_TOTAL_TOO_LARGE               ,

        ISSUE_BAD_MANIFEST_NAME             ,   /**< channel pointer: the manifest name is not a safe relative path */
        ISSUE_BAD_PACK                      ,   /**< a pack of a component: its target, kind or version is wrong */
        ISSUE_BAD_PACK_DELTA                ,   /**< a link of the delta chain of a pack is wrong */
        ISSUE_TOO_MANY_PACKS                ,
        ISSUE_UNSUPPORTED_REQUIRED_KIND     ,   /**< a pack that is required whose kind this reader does not know */

        WARNING_CASE_COLLISION              ,   /**< two paths that differ only in case: one file on Windows and macOS */
        WARNING_UNPORTABLE_NAME                 /**< a segment Windows cannot store: <>"|?*, a trailing dot or space, a device name */
    };

    struct GUCEF_PATCHER_EXPORT_CPP SIssue
    {
        TIssueCode code;
        CORE::CString subject;      /**< the path, component or field the issue is about */
        CORE::CString detail;

        SIssue( void );
        SIssue( TIssueCode code, const CORE::CString& subject, const CORE::CString& detail );
    };
    typedef GUCEF::vector< SIssue > TIssueVector;

    static const UInt32 MaxKeptIssues = 256;

    CReleaseValidationReport( void );

    void Clear( void );

    /** Adds an error, or a warning for the WARNING_* codes */
    void Add( TIssueCode code, const CORE::CString& subject, const CORE::CString& detail = CORE::CString::Empty );

    /** No errors; warnings do not count */
    bool IsValid( void ) const;

    bool HasError( TIssueCode code ) const;

    bool HasWarning( TIssueCode code ) const;

    /** Whether two paths differ only in case, which is one file on a case insensitive file system */
    bool HasCaseCollisions( void ) const;

    /** All errors found, also those beyond the kept ones */
    UInt32 GetErrorCount( void ) const;

    UInt32 GetWarningCount( void ) const;

    const TIssueVector& GetErrors( void ) const;

    const TIssueVector& GetWarnings( void ) const;

    /** The first error in words, empty when there is none */
    CORE::CString GetFirstErrorDescription( void ) const;

    static bool IsWarningCode( TIssueCode code );

    static const char* IssueCodeToString( TIssueCode code );

    private:

    TIssueVector m_errors;
    TIssueVector m_warnings;
    UInt32 m_errorCount;
    UInt32 m_warningCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H ? */
