/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H
#include "FuzzDRNChannel.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** Accepts "fuzz" channels on an address */
class CFuzzDRNListener : public DRN::CIDRNChannelListener
{
    public:

    CFuzzDRNListener( void );
    virtual ~CFuzzDRNListener();

    virtual bool Listen( const DRN::CDRNEndpoint& local ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void StopListening( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsListening( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual DRN::CDRNEndpoint GetListenEndpoint( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE;

    CFuzzDRNChannel* AcceptFrom( CFuzzDRNChannel* connecting );

    /** Announces the channels that arrived */
    void Pump( void );

    private:

    DRN::CDRNEndpoint m_listenEndpoint;
    CORE::PulseGeneratorPtr m_pulseGenerator;
    GUCEF::vector< DRN::CIDRNChannelPtr > m_pending;
    bool m_listening;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H ? */
