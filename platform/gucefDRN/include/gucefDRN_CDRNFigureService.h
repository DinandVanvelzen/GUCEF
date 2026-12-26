/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNFIGURESERVICE_H
#define GUCEF_DRN_CDRNFIGURESERVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNSESSIONPART_H
#include "gucefDRN_CIDRNSessionPart.h"
#define GUCEF_DRN_CIDRNSESSIONPART_H
#endif /* GUCEF_DRN_CIDRNSESSIONPART_H ? */

#ifndef GUCEF_DRN_CDRNCONNECTOR_H
#include "gucefDRN_CDRNConnector.h"
#define GUCEF_DRN_CDRNCONNECTOR_H
#endif /* GUCEF_DRN_CDRNCONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNLEADERFIGURES_H
#include "gucefDRN_CDRNLeaderFigures.h"
#define GUCEF_DRN_CDRNLEADERFIGURES_H
#endif /* GUCEF_DRN_CDRNLEADERFIGURES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CDRNPeerLink;
class CDRNSession;

/**
 *  The figures of the members for the ranking of who becomes leader: measures those of this node and tells the others
 *  (message FIGURES), and keeps theirs. It has the links with the members measure with a probe, whose result does not
 *  rest on the word of the other end.
 *
 *  Who made a link says nothing of who can be reached: the one that joined later makes it. So the end that accepted a
 *  direct link tries once to connect to the other one, closes that connection and reports whether there was one.
 */
class GUCEF_DRN_EXPORT_CPP CDRNFigureService : public CIDRNSessionPart
{
    public:

    explicit CDRNFigureService( CDRNSession& session );

    virtual ~CDRNFigureService();

    /** The figures of the application about this node, NULL for none. Not owned */
    void SetFigureSource( CIDRNLeaderFigureSource* source );

    /** The figures of this node as they are now, for its VIEW */
    void GetLocalFigures( CDRNLeaderFigures& figures ) const;

    /** The figures a member sent last, false when there are none */
    bool GetFigures( UInt32 peerId, CDRNLeaderFigures& figures ) const;

    /** Of every member there are figures of, this one included, in ascending order of peer id */
    void GetAllFigures( TDRNLeaderFiguresVector& figures ) const;

    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartTick( UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberJoined( UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberRemoved( UInt32 peerId, UInt32 reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberLinkUp( UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< UInt32, CDRNLeaderFigures > TFiguresMap;

    /** The one attempt to connect to a member whose link was accepted here */
    class CReachTry
    {
        public:

        CDRNConnectorPtr connector;     /**< NULL when it is over */
        bool isReachable;

        CReachTry( void );
    };

    typedef GUCEF::map< UInt32, CReachTry > TReachTryMap;

    /** What the kernel tells of the machine. It does not change and is read once */
    void ReadMachine( void );
    void AddLink( UInt32 peerId, const CDRNPeerLink& link, CDRNLeaderFigures& figures ) const;
    void AddFiguresOfApplication( CDRNLeaderFigures& figures ) const;
    void StartProbe( UInt32 peerId );

    void CheckTries( void );
    void StartTry( UInt32 peerId, CReachTry& reachTry );
    static void EndTry( CReachTry& reachTry );

    /** Whether they can be the figures of that member */
    static bool AreValid( UInt32 fromPeerId, const CDRNLeaderFigures& figures );

    CDRNFigureService( const CDRNFigureService& src );
    CDRNFigureService& operator=( const CDRNFigureService& src );

    CDRNSession* m_session;
    CIDRNLeaderFigureSource* m_figureSource;
    TFiguresMap m_figures;                  /**< of the other members */
    TReachTryMap m_tries;                   /**< by member */
    UInt32 m_ramMiB;
    UInt32 m_cores;
    UInt32 m_slowMHz;
    UInt32 m_fastMHz;
    UInt64 m_nextSend;                      /**< node clock */
    CORE::CDynamicBuffer m_lastSent;        /**< empty = the next tick that is due sends in any case */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNFIGURESERVICE_H ? */
