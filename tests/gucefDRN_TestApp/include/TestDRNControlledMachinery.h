/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDMACHINERY_H
#define GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDMACHINERY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDLINKRECEIVER_H
#include "TestDRNControlledLinkReceiver.h"
#define GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDLINKRECEIVER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDLINKRECEIVER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDLINKSENDER_H
#include "TestDRNControlledLinkSender.h"
#define GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDLINKSENDER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDLINKSENDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/**
 *  A machinery of an application: that of the module, with the same values and stores, but with the halves
 *  CControlledLinkSender and CControlledLinkReceiver. Named "controlled " and the name of that of the module.
 */
template< class TMachinery >
class CTControlledMachinery : public TMachinery
{
    public:

    CTControlledMachinery( void )
        : TMachinery()
        , m_name( "controlled " + TMachinery::MachineryName )
    {GUCEF_TRACE;

    }

    virtual const CORE::CString& GetMachineryName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_name;
    }

    virtual DRN::CIDRNLinkSenderPtr CreateLinkSender( const DRN::CDRNLinkPlan& /* plan */ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return DRN::CIDRNLinkSenderPtr( GUCEF_NEW CControlledLinkSender() );
    }

    virtual DRN::CIDRNLinkReceiverPtr CreateLinkReceiver( const DRN::CDRNLinkPlan& /* plan */ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return DRN::CIDRNLinkReceiverPtr( GUCEF_NEW CControlledLinkReceiver() );
    }

    private:

    CORE::CString m_name;
};

/*-------------------------------------------------------------------------*/

/** Adds the three machineries to the factory of the module; a second call changes nothing */
void RegisterControlledMachineries( void );

/*-------------------------------------------------------------------------*/

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDMACHINERY_H ? */
