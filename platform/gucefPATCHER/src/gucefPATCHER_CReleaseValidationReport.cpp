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

#include "gucefPATCHER_CReleaseValidationReport.h"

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

const UInt32 CReleaseValidationReport::MaxKeptIssues;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleaseValidationReport::SIssue::SIssue( void )
    : code( ISSUE_NONE )
    , subject()
    , detail()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseValidationReport::SIssue::SIssue( TIssueCode issueCode, const CORE::CString& issueSubject, const CORE::CString& issueDetail )
    : code( issueCode )
    , subject( issueSubject )
    , detail( issueDetail )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseValidationReport::CReleaseValidationReport( void )
    : m_errors()
    , m_warnings()
    , m_errorCount( 0 )
    , m_warningCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CReleaseValidationReport::Clear( void )
{GUCEF_TRACE;

    m_errors.clear();
    m_warnings.clear();
    m_errorCount = 0;
    m_warningCount = 0;
}

/*-------------------------------------------------------------------------*/

void
CReleaseValidationReport::Add( TIssueCode code, const CORE::CString& subject, const CORE::CString& detail )
{GUCEF_TRACE;

    if ( ISSUE_NONE == code )
        return;
    if ( IsWarningCode( code ) )
    {
        ++m_warningCount;
        if ( m_warnings.size() < MaxKeptIssues )
            m_warnings.push_back( SIssue( code, subject, detail ) );
    }
    else
    {
        ++m_errorCount;
        if ( m_errors.size() < MaxKeptIssues )
            m_errors.push_back( SIssue( code, subject, detail ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CReleaseValidationReport::IsValid( void ) const
{GUCEF_TRACE;

    return 0 == m_errorCount;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseValidationReport::HasError( TIssueCode code ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_errors.size(); ++i )
        if ( code == m_errors[ i ].code )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseValidationReport::HasWarning( TIssueCode code ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_warnings.size(); ++i )
        if ( code == m_warnings[ i ].code )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseValidationReport::HasCaseCollisions( void ) const
{GUCEF_TRACE;

    return HasWarning( WARNING_CASE_COLLISION );
}

/*-------------------------------------------------------------------------*/

UInt32
CReleaseValidationReport::GetErrorCount( void ) const
{GUCEF_TRACE;

    return m_errorCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CReleaseValidationReport::GetWarningCount( void ) const
{GUCEF_TRACE;

    return m_warningCount;
}

/*-------------------------------------------------------------------------*/

const CReleaseValidationReport::TIssueVector&
CReleaseValidationReport::GetErrors( void ) const
{GUCEF_TRACE;

    return m_errors;
}

/*-------------------------------------------------------------------------*/

const CReleaseValidationReport::TIssueVector&
CReleaseValidationReport::GetWarnings( void ) const
{GUCEF_TRACE;

    return m_warnings;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleaseValidationReport::GetFirstErrorDescription( void ) const
{GUCEF_TRACE;

    if ( m_errors.empty() )
        return CORE::CString::Empty;
    CORE::CString text = IssueCodeToString( m_errors[ 0 ].code );
    if ( !m_errors[ 0 ].subject.IsNULLOrEmpty() )
        text += " (" + m_errors[ 0 ].subject + ")";
    if ( !m_errors[ 0 ].detail.IsNULLOrEmpty() )
        text += ": " + m_errors[ 0 ].detail;
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseValidationReport::IsWarningCode( TIssueCode code )
{GUCEF_TRACE;

    return WARNING_CASE_COLLISION == code || WARNING_UNPORTABLE_NAME == code;
}

/*-------------------------------------------------------------------------*/

const char*
CReleaseValidationReport::IssueCodeToString( TIssueCode code )
{GUCEF_TRACE;

    switch ( code )
    {
        case ISSUE_NONE:                    return "none";
        case ISSUE_UNKNOWN_FORMAT:          return "unknown format";
        case ISSUE_BAD_IDENTIFIER:          return "bad identifier";
        case ISSUE_BAD_TEXT:                return "bad text";
        case ISSUE_BAD_SEQUENCE:            return "bad sequence";
        case ISSUE_BAD_TIMES:               return "bad times";
        case ISSUE_BAD_OWNERSHIP:           return "bad ownership";
        case ISSUE_DUPLICATE_COMPONENT:     return "duplicate component";
        case ISSUE_TOO_MANY_COMPONENTS:     return "too many components";
        case ISSUE_TOO_MANY_PLATFORMS:      return "too many platforms";
        case ISSUE_PATH_EMPTY:              return "empty path";
        case ISSUE_PATH_TOO_LONG:           return "path too long";
        case ISSUE_PATH_ABSOLUTE:           return "absolute path";
        case ISSUE_PATH_DRIVE_LETTER:       return "path with a drive letter";
        case ISSUE_PATH_BACKSLASH:          return "path with a backslash";
        case ISSUE_PATH_INVALID_CHARACTER:  return "path with an invalid character";
        case ISSUE_PATH_CONTROL_CHARACTER:  return "path with a control character";
        case ISSUE_PATH_INVALID_UTF8:       return "path that is not valid UTF-8";
        case ISSUE_PATH_EMPTY_SEGMENT:      return "path with an empty segment";
        case ISSUE_PATH_DOT_SEGMENT:        return "path with a dot segment";
        case ISSUE_PATH_SEGMENT_TOO_LONG:   return "path segment too long";
        case ISSUE_PATH_RESERVED:           return "reserved path";
        case ISSUE_DUPLICATE_PATH:          return "duplicate path";
        case ISSUE_FILE_DIRECTORY_CLASH:    return "path is a file and a directory";
        case ISSUE_BAD_DIGEST:              return "bad sha256";
        case ISSUE_BAD_MERKLE_ROOT:         return "bad merkle root";
        case ISSUE_BAD_BLOB:                return "bad blob id";
        case ISSUE_BLOB_DIGEST_MISMATCH:    return "blob id is not the content digest";
        case ISSUE_BAD_BTV2_ROOT:           return "bad BitTorrent v2 root";
        case ISSUE_UNKNOWN_ENCODING:        return "unknown encoding";
        case ISSUE_STORED_SIZE_MISMATCH:    return "stored size does not fit the encoding";
        case ISSUE_EMPTY_FILE_DIGEST:       return "empty file with a digest of content";
        case ISSUE_BLOB_INCONSISTENT:       return "inconsistent entries of one blob";
        case ISSUE_BAD_ATTRIBUTE:           return "bad attribute";
        case ISSUE_SIZE_ROLLUP_MISMATCH:    return "size roll-up mismatch";
        case ISSUE_FILE_TOO_LARGE:          return "file too large";
        case ISSUE_TOO_MANY_FILES:          return "too many files";
        case ISSUE_TOTAL_TOO_LARGE:         return "total size too large";
        case ISSUE_BAD_MANIFEST_NAME:       return "bad manifest name";
        case ISSUE_BAD_PACK:                return "bad pack";
        case ISSUE_BAD_PACK_DELTA:          return "bad delta of a pack";
        case ISSUE_TOO_MANY_PACKS:          return "too many packs";
        case ISSUE_UNSUPPORTED_REQUIRED_KIND: return "required pack of a kind this reader does not know";
        case WARNING_CASE_COLLISION:        return "paths that differ only in case";
        case WARNING_UNPORTABLE_NAME:       return "name Windows cannot store";
        default:                            return "unknown issue";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
