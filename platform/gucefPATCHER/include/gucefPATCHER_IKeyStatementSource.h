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

#ifndef GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H
#define GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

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
 *  Where the key statements of a repository are read from. The resolver (CKeyStatementResolver) asks for the statement
 *  of one key by the path it has in the repository (CKeyStatementStore::GetStatementPath()), one at a time, so a source
 *  needs no directory listing: a repository on a web server is a source as well as a directory of the VFS. The source
 *  returns the document bytes and the envelope of its signature file as they were published and checks nothing of them.
 *
 *  An implementation over a VFS directory is CKeyStatementStore; one over the URI layer fetches <base>/<path> and
 *  <base>/<path>.sig.
 */
class GUCEF_PATCHER_EXPORT_CPP IKeyStatementSource
{
    public:

    enum TFetchResult
    {
        FETCH_OK = 0        ,   /**< the document is there; the envelope is set when the signature file was there and well formed */
        FETCH_NOT_FOUND     ,   /**< the repository holds no such statement: nothing is wrong */
        FETCH_FAILED            /**< it may be there, but it cannot be read now */
    };

    IKeyStatementSource( void );

    virtual ~IKeyStatementSource();

    /**
     *  @param repositoryPath   the path of the statement in the repository, '/' separated, such as "keys/<keyid>.rotate.json"
     *  @param statement        receives the document and the envelope of its signature
     *  @param error            why a fetch failed
     */
    virtual TFetchResult FetchStatement( const CORE::CString& repositoryPath ,
                                         CSignedDocument& statement          ,
                                         CORE::CString& error                ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H ? */
