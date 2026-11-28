/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWLOADRESULT_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWLOADRESULT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_MACROS_H
#include "vfspluginPATCHER_macros.h"
#define GUCEF_VFSPLUGIN_PATCHER_MACROS_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Why a release view was or was not mounted, or why a refresh did not switch to another release: a code for programs
 *  and a reason in words for people. A mount that fails has mounted nothing.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewLoadResult
{
    public:

    enum TCode
    {
        LOADRESULT_OK = 0                   ,   /**< the release was verified and is served */
        LOADRESULT_UNCHANGED                ,   /**< a refresh found the release that is served already */
        LOADRESULT_BAD_SETTINGS             ,   /**< the settings do not say what to mount, or say it in a way that cannot be used */
        LOADRESULT_NO_TRUSTED_KEYS          ,   /**< no key is trusted, or a key given is malformed */
        LOADRESULT_NO_CODEC                 ,   /**< the data store codec of the documents is not there */
        LOADRESULT_FETCH_FAILED             ,   /**< a document could not be read from its URI */
        LOADRESULT_SIGNATURE_MISSING        ,   /**< the signature file of a document could not be read */
        LOADRESULT_DOCUMENT_TOO_LARGE       ,   /**< a document has more bytes than maxDocumentBytes */
        LOADRESULT_SIGNATURE_REFUSED        ,   /**< a signature is malformed, of an unknown or invalid key, or not one over the bytes */
        LOADRESULT_MALFORMED_DOCUMENT       ,   /**< a verified document cannot be read as the document it should be */
        LOADRESULT_INVALID_DOCUMENT         ,   /**< a verified document breaks a rule of the documents */
        LOADRESULT_POINTER_MISMATCH         ,   /**< the pointer does not point at the manifest found, or not at the product and channel asked for */
        LOADRESULT_ROLLBACK                 ,   /**< the sequence is below the floor: the minimum, or the release a refresh started from */
        LOADRESULT_EXPIRED                  ,   /**< the manifest has expired */
        LOADRESULT_RESERVED_PATH            ,   /**< a file of the manifest is in the reserved directory ".release" */
        LOADRESULT_WOULD_BLOCK              ,   /**< a refresh was asked on a thread that must not wait */
        LOADRESULT_NOT_SUPPORTED            ,   /**< a refresh of a mount of a fixed manifest, or of a mount that is not loaded */
        LOADRESULT_FAILED                       /**< anything else; the reason says what */
    };

    TCode code;
    CORE::CString reason;
    ::GUCEF::PATCHER::CSignedDocument::TVerifyResult verifyResult;     /**< for LOADRESULT_SIGNATURE_REFUSED, else VERIFY_OK */

    CPatcherViewLoadResult( void );
    CPatcherViewLoadResult( TCode resultCode, const CORE::CString& resultReason );
    CPatcherViewLoadResult( const CPatcherViewLoadResult& src );
    CPatcherViewLoadResult& operator=( const CPatcherViewLoadResult& src );

    /** LOADRESULT_OK or LOADRESULT_UNCHANGED: what is served is a verified release */
    bool IsOk( void ) const;

    /** The name of the code with the reason, for a log line */
    CORE::CString ToString( void ) const;

    /** "LOADRESULT_OK", ... */
    static const char* CodeToString( TCode resultCode );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWLOADRESULT_H ? */
