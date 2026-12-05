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

#ifndef GUCEF_PRODMAN_CCONTENTFEEDREGISTRY_H
#define GUCEF_PRODMAN_CCONTENTFEEDREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#include "gucefPRODMAN_CTProviderRegistry.h"
#define GUCEF_PRODMAN_CTPROVIDERREGISTRY_H
#endif /* GUCEF_PRODMAN_CTPROVIDERREGISTRY_H ? */

#ifndef GUCEF_PRODMAN_CICONTENTFEED_H
#include "gucefPRODMAN_CIContentFeed.h"
#define GUCEF_PRODMAN_CICONTENTFEED_H
#endif /* GUCEF_PRODMAN_CICONTENTFEED_H ? */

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
 *  The content feeds by id and the one in use. "pack" (CPackContentFeed: the signed pack of the art mount) is
 *  registered by CProdManGlobal and is in use until the application selects another one after the plugins have
 *  loaded (a feed with per-player targeting in a private plugin). A feed that is unregistered while it is in use is
 *  replaced by "pack" again, so the GUI always has a feed.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CContentFeedRegistry : public CTProviderRegistry< CIContentFeed >
{
    public:

    static const CORE::CString PackFeedId;      /**< "pack" */

    CContentFeedRegistry( void );

    virtual ~CContentFeedRegistry();

    /** SetActiveProvider() under the name that fits */
    bool SetActiveFeed( const CORE::CString& feedId );

    CORE::CString GetActiveFeedId( void ) const;

    /** The feed in use; an empty pointer only when not even "pack" is registered */
    CContentFeedPtr GetActiveFeed( void ) const;

    private:

    CContentFeedRegistry( const CContentFeedRegistry& src );                /**< not implemented */
    CContentFeedRegistry& operator=( const CContentFeedRegistry& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CCONTENTFEEDREGISTRY_H ? */
