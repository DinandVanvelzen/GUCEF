/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H
#define GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H
#include "gucefPRODMAN_CIRepositorySelector.h"
#define GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H
#endif /* GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The repository selector of the public repository: the repositories the catalogue lists for the product, best first, unless the
 *  application has set sources of its own for the product (from its settings). Registered as "static" by CProdManGlobal.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CStaticRepositorySelector : public CIRepositorySelector
{
    public:

    CStaticRepositorySelector( void );

    virtual ~CStaticRepositorySelector();

    /** The sources to use for the product instead of the ones of the catalogue; an empty list removes the override */
    void SetSources( const CORE::CString& productId, const CORE::CString::StringVector& sources );

    virtual const CORE::CString& GetSelectorId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SelectSources( const CProductDefinition& product, const CORE::CString& channel, CORE::CString::StringVector& sources ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString::StringVector > TSourceMap;

    TSourceMap m_sources;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CSTATICREPOSITORYSELECTOR_H ? */
