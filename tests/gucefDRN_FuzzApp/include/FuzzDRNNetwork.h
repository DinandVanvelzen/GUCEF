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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNPACKETRECORD_H
#include "FuzzDRNPacketRecord.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNPACKETRECORD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNPACKETRECORD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H
#include "FuzzDRNChannel.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNCHANNEL_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H
#include "FuzzDRNListener.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLISTENER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

/** The channels and listeners there are, in the order they were made: the order in which Pump() serves them */
class CFuzzDRNNetwork
{
    public:

    static void RegisterFactories( void );

    static void Add( CFuzzDRNChannel* channel );
    static void Remove( CFuzzDRNChannel* channel );
    static void Add( CFuzzDRNListener* listener );
    static void Remove( CFuzzDRNListener* listener );

    static CFuzzDRNListener* FindListener( const CORE::CString& address );

    static void Pump( void );

    /** The two ends of the connection made last, NULL for one that went */
    static void SetLastConnected( CFuzzDRNChannel* connecting, CFuzzDRNChannel* accepted );
    static CFuzzDRNChannel* GetLastConnecting( void );
    static CFuzzDRNChannel* GetLastAccepted( void );

    /** Every packet any channel sends from now on is added to the vector; NULL ends that */
    static void SetCapture( TFuzzDRNPacketRecordVector* packets );
    static void OnPacketSent( const CFuzzDRNChannel& channel, const void* data, UInt32 size );

    private:

    CFuzzDRNNetwork( void );
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H ? */
