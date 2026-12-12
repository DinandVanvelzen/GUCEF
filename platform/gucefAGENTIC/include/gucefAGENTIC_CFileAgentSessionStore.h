/*
 *  gucefAGENTIC: GUCEF module providing agents that use language models and tools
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

#ifndef GUCEF_AGENTIC_CFILEAGENTSESSIONSTORE_H
#define GUCEF_AGENTIC_CFILEAGENTSESSIONSTORE_H

#include "gucefAGENTIC_CIAgentSessionStore.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AGENTIC {

/**
 *  A JSON file per session in a directory only the user of the process can read. A file is replaced in one step: it
 *  holds the session as it was before or after a Save(), never half of it.
 */
class GUCEF_AGENTIC_EXPORT_CPP CFileAgentSessionStore : public CIAgentSessionStore
{
    public:

    explicit CFileAgentSessionStore( const CORE::CString& directory );
    virtual ~CFileAgentSessionStore();

    virtual bool Load( const CORE::CString& sessionKey, TChatMessageVector& messages ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Save( const CORE::CString& sessionKey, const TChatMessageVector& messages ) GUCEF_VIRTUAL_OVERRIDE;

    /** The keys of the session files of the directory, as each file records its own key */
    virtual bool ListKeys( CORE::CString::StringVector& sessionKeys ) GUCEF_VIRTUAL_OVERRIDE;

    /** The file of a session: named after a hash of its key, which may hold any character */
    CORE::CString PathOf( const CORE::CString& sessionKey ) const;

    private:

    CFileAgentSessionStore( const CFileAgentSessionStore& src );              /**< not implemented */
    CFileAgentSessionStore& operator=( const CFileAgentSessionStore& src );   /**< not implemented */

    MT::CMutex m_lock;
    CORE::CString m_directory;
};

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTIC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_CFILEAGENTSESSIONSTORE_H ? */
