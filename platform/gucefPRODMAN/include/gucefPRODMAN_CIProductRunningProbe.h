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

#ifndef GUCEF_PRODMAN_CIPRODUCTRUNNINGPROBE_H
#define GUCEF_PRODMAN_CIPRODUCTRUNNINGPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#include "gucefPRODMAN_CProductDefinition.h"
#define GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#endif /* GUCEF_PRODMAN_CPRODUCTDEFINITION_H ? */

#ifndef GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#include "gucefPRODMAN_CInstalledProduct.h"
#define GUCEF_PRODMAN_CINSTALLEDPRODUCT_H
#endif /* GUCEF_PRODMAN_CINSTALLEDPRODUCT_H ? */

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
 *  Tells whether a product runs (gucefPRODMAN design sections 3.3 and 6): the state RUNNING of the model and the rule that
 *  an install is not patched while its executable runs. The default is CSystemProductRunningProbe, which looks at the
 *  processes of the system; a test, or a platform that knows better (a store client that knows what it started), gives
 *  another one to the product manager.
 *
 *  IsRunning() is called on the owner's thread at an interval (CProductManager::SetRunningCheckIntervalMs()), so it
 *  should take no longer than a look at the process list.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIProductRunningProbe
{
    public:

    CIProductRunningProbe( void );

    virtual ~CIProductRunningProbe();

    /** Whether the product, installed as the record says, runs now */
    virtual bool IsRunning( const CProductDefinition& product, const CInstalledProduct& install ) = 0;

    private:

    CIProductRunningProbe( const CIProductRunningProbe& src );                  /**< not implemented */
    CIProductRunningProbe& operator=( const CIProductRunningProbe& src );       /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CIPRODUCTRUNNINGPROBE_H ? */
