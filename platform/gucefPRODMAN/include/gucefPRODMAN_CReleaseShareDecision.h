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

#ifndef GUCEF_PRODMAN_CRELEASESHAREDECISION_H
#define GUCEF_PRODMAN_CRELEASESHAREDECISION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_DRNUTILS_CIREMOTESHAREDECISION_H
#include "gucefDRNUTILS_CIRemoteShareDecision.h"
#define GUCEF_DRNUTILS_CIREMOTESHAREDECISION_H
#endif /* GUCEF_DRNUTILS_CIREMOTESHAREDECISION_H ? */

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
 *  What the paired devices may read of a shared release repository (CReleaseShareProvider): every file. The host
 *  (DRNUTILS::CRemoteServiceHost) has resolved the device to an ACTIVE record of the registry with a role of the share
 *  (for a fleet hub: CFleetHubLink::FleetNodeRole) before it asks, and the share is read only, so there is nothing
 *  left to decide; the releases are signed, and a reader verifies what it reads. Called on the thread of the DRN node:
 *  no waiting, no input or output.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CReleaseShareDecision : public DRNUTILS::CIRemoteShareDecision
{
    public:

    CReleaseShareDecision( void );

    virtual ~CReleaseShareDecision() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MayRead( const DRNUTILS::CDeviceRecord& device, const CORE::CString& share, const CORE::CString& name,
                          CORE::CString& refusal ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads allowed since this object was made */
    UInt64 GetReadCount( void ) const;

    private:

    CReleaseShareDecision( const CReleaseShareDecision& src );
    CReleaseShareDecision& operator=( const CReleaseShareDecision& src );

    MT::CTAtomic< UInt64 > m_reads;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CRELEASESHAREDECISION_H ? */
