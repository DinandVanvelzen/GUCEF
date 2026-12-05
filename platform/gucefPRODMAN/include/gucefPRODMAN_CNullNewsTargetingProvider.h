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

#ifndef GUCEF_PRODMAN_CNULLNEWSTARGETINGPROVIDER_H
#define GUCEF_PRODMAN_CNULLNEWSTARGETINGPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H
#include "gucefPRODMAN_CINewsTargetingProvider.h"
#define GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H
#endif /* GUCEF_PRODMAN_CINEWSTARGETINGPROVIDER_H ? */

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
 *  The news targeting of the public repository: no targeting, every player gets the news as selected. Registered as "null" by CProdManGlobal.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CNullNewsTargetingProvider : public CINewsTargetingProvider
{
    public:

    CNullNewsTargetingProvider( void );

    virtual ~CNullNewsTargetingProvider();

    virtual const CORE::CString& GetProviderId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void Target( const CContentSelectionRequest& request, CResolvedNewsItem::TVector& items ) GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CNULLNEWSTARGETINGPROVIDER_H ? */
