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

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWKEYSTATEMENTSOURCE_H
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWKEYSTATEMENTSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H
#include "gucefPATCHER_IKeyStatementSource.h"
#define GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H
#endif /* GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H ? */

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
 *  The key statements of a repository (keys/<keyId>.rotate.json and keys/<keyId>.revoke.json with their signature
 *  files) read through the URI layer, so that a mount of a release extends its trusted keys with what the repository
 *  says about them before it verifies a pointer or a manifest.
 *
 *  A static host answers a statement that does not exist like any other resource that cannot be read, and most keys
 *  have no statement. A statement that cannot be read is therefore reported as not found. The source is used after the
 *  channel pointer of the same repository was read, so the repository is known to be reachable; a client that must not
 *  miss a revocation relies on the expiry of the pointer, which bounds how long a blocked statement can matter.
 */
class GUCEF_VFSPLUGIN_PATCHER_EXPORT_CPP CPatcherViewKeyStatementSource : public PATCHER::IKeyStatementSource
{
    public:

    /**
     *  @param repositoryRoot   the URI of the repository, ending with '/'
     *  @param maxDocumentBytes the largest statement that is read
     */
    CPatcherViewKeyStatementSource( const CORE::CString& repositoryRoot, UInt32 maxDocumentBytes );

    virtual ~CPatcherViewKeyStatementSource();

    virtual TFetchResult FetchStatement( const CORE::CString& repositoryPath ,
                                         PATCHER::CSignedDocument& statement ,
                                         CORE::CString& error                ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPatcherViewKeyStatementSource( const CPatcherViewKeyStatementSource& src );
    CPatcherViewKeyStatementSource& operator=( const CPatcherViewKeyStatementSource& src );

    private:

    CORE::CString m_repositoryRoot;
    UInt32 m_maxDocumentBytes;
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

#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWKEYSTATEMENTSOURCE_H ? */
