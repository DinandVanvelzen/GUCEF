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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H
#define GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H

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

/** Two nodes and one link between them, over "fuzz" channels */
class CFuzzDRNLinkPair
{
    public:

    CFuzzDRNLinkPair( void );
    ~CFuzzDRNLinkPair();

    /** Starts both nodes and the connect, without a step of the handshake */
    bool Start( bool secured, bool relay = false );

    void Stop( void );

    /** Time moves on, the nodes work and what was sent arrives, one direction of a handshake a step */
    void Step( UInt32 count = 1 );

    /** Steps until both ends are operational */
    bool WaitForLink( void );

    DRN::CDRNPeerLinkPtr GetLink( bool acceptor ) const;

    /** The channel of an end, NULL when it went */
    CFuzzDRNChannel* GetChannel( bool acceptor ) const;

    DRN::CDRNNode& GetNode( bool acceptor );

    bool IsOperational( void ) const;

    /** Whether a new connect to the accepting node still succeeds */
    bool CanStillConnect( void );

    private:

    CFuzzDRNLinkPair( const CFuzzDRNLinkPair& src );
    CFuzzDRNLinkPair& operator=( const CFuzzDRNLinkPair& src );

    DRN::CDRNNode* m_nodes[ 2 ];    /**< connecting, accepting */
    DRN::CDRNConnectorPtr m_connector;
};

}; /* namespace DRNFUZZ */

#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H ? */
