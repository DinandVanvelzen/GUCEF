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

#ifndef GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H
#define GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#include "gucefPRODMAN_CTProviderRegistry.h"
#define GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#endif /* GUCEF_PRODMAN_CTPROVIDERREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#include "gucefPRODMAN_CProductDefinition.h"
#define GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#endif /* GUCEF_PRODMAN_CPRODUCTDEFINITION_H ? */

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
 *  Which repositories a player's machine updates a product from: the sources of an update
 *  target, as the VFS path prefixes of release views, for the product on the channel. The public default is
 *  CStaticRepositorySelector, the list of the catalogue (or the list the application's settings give); a plugin of the owner
 *  of the cloud infrastructure may choose by player, region and channel (a cloud-assigned hub, a nearer mirror) and registers
 *  itself in the CRepositorySelectorRegistry.
 *
 *  SelectSources() is called on the owner's thread when the update target of a product is made, so it has to be quick; a
 *  selector that has to ask a service answers from a cache that it refreshes on a pool. An empty answer falls back to the
 *  catalogue's own list, so a selector that is down never leaves a product without a source.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIRepositorySelector
{
    public:

    CIRepositorySelector( void );

    virtual ~CIRepositorySelector();

    /** The name the selector is registered under: an identifier, "static" for the built in one */
    virtual const CORE::CString& GetSelectorId( void ) const = 0;

    /**
     *  The sources for the product on the channel, best first
     *
     *  @return false when the selector has no opinion (the sources of the catalogue are used)
     */
    virtual bool SelectSources( const CProductDefinition& product, const CORE::CString& channel, CORE::CString::StringVector& sources ) = 0;

    private:

    CIRepositorySelector( const CIRepositorySelector& src );                /**< not implemented */
    CIRepositorySelector& operator=( const CIRepositorySelector& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIRepositorySelector, MT::CMutex > CRepositorySelectorPtr;

/** The providers by id and the one in use (default "static"), see CTProviderRegistry */
typedef CTProviderRegistry< CIRepositorySelector > CRepositorySelectorRegistry;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CIREPOSITORYSELECTOR_H ? */
