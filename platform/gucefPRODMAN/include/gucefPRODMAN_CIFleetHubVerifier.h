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

#ifndef GUCEF_PRODMAN_CIFLEETHUBVERIFIER_H
#define GUCEF_PRODMAN_CIFLEETHUBVERIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_CRPCPRINCIPAL_H
#include "gucefCOMCORE_CRpcPrincipal.h"
#define GUCEF_COMCORE_CRPCPRINCIPAL_H
#endif /* GUCEF_COMCORE_CRPCPRINCIPAL_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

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
 *  The check of a node that a command comes from the hub it pinned. The transport authenticates the session (the
 *  node pins the key of the hub's endpoint before the link comes up), so a node that has no further check needs none;
 *  an application with one gives it to CFleetNodeService, which then refuses every call of another principal.
 *
 *  Called from the RPC handler thread: an implementation is thread safe and answers fast.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIFleetHubVerifier
{
    public:

    CIFleetHubVerifier( void );

    virtual ~CIFleetHubVerifier();

    /** Whether the principal of the calling session is the hub this node takes commands from */
    virtual bool IsExpectedHub( const COMCORE::CRpcPrincipal& principal ) const = 0;

    private:

    CIFleetHubVerifier( const CIFleetHubVerifier& src );                /**< not implemented */
    CIFleetHubVerifier& operator=( const CIFleetHubVerifier& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CIFLEETHUBVERIFIER_H ? */
