/*
 *  vfspluginPATCHER: GUCEF VFS plugin that presents a release of gucefPATCHER as an archive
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H
#include "vfspluginPATCHER_CPatcherViewUriReader.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWURIREADER_H ? */

#include "vfspluginPATCHER_CPatcherViewKeyStatementSource.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatcherViewKeyStatementSource::CPatcherViewKeyStatementSource( const CORE::CString& repositoryRoot, UInt32 maxDocumentBytes )
    : PATCHER::IKeyStatementSource()   ,
      m_repositoryRoot( repositoryRoot ) ,
      m_maxDocumentBytes( maxDocumentBytes )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewKeyStatementSource::~CPatcherViewKeyStatementSource()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

PATCHER::IKeyStatementSource::TFetchResult
CPatcherViewKeyStatementSource::FetchStatement( const CORE::CString& repositoryPath ,
                                                PATCHER::CSignedDocument& statement ,
                                                CORE::CString& error                )
{GUCEF_TRACE;

    statement = PATCHER::CSignedDocument();

    const CORE::CString documentUri = m_repositoryRoot + repositoryPath;
    CORE::CDynamicBuffer bytes;
    bool tooLarge = false;
    VFS::CVfsCallResult read = CPatcherViewUriReader::ReadWhole( documentUri, m_maxDocumentBytes, bytes, tooLarge );
    if ( tooLarge )
    {
        error = "the statement \"" + documentUri + "\" is larger than the " + CORE::ToString( m_maxDocumentBytes ) + " bytes allowed";
        return FETCH_FAILED;
    }
    if ( !read.IsSuccess() )
        return FETCH_NOT_FOUND;

    statement.SetDocument( bytes );

    // without a readable signature file the statement stays unsigned and the resolver refuses it
    CORE::CDynamicBuffer signatureFile;
    bool signatureTooLarge = false;
    const CORE::CString signatureUri = PATCHER::CRepositoryLayout::GetSignaturePath( documentUri );
    read = CPatcherViewUriReader::ReadWhole( signatureUri, PATCHER::CSignedDocument::MaxSignatureFileSize, signatureFile, signatureTooLarge );
    if ( read.IsSuccess() && !signatureTooLarge )
    {
        if ( !statement.DeserializeSignatureFile( signatureFile.GetConstBufferPtr(), signatureFile.GetDataSize() ) )
        {
            error = "the signature file \"" + signatureUri + "\" of the statement is malformed";
            return FETCH_FAILED;
        }
    }
    return FETCH_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
