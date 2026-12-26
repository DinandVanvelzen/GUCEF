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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNGRIDLOAD_H
#define GUCEF_DRN_TESTAPP_TESTDRNGRIDLOAD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A server with one grid of Float32 values and many members that have it, every node on a pulse generator of its own:
 *  the processor time of the server is that of its writes and its pulses. A value is the number of the frame that wrote
 *  it, so that a member knows how old its values are.
 */
class CGridLoad
{
    public:

    CORE::CString channel;          /**< of the links, default udp */
    CORE::CString channelParams;
    UInt32 memberCount;             /**< without the server */
    UInt32 keyCount;
    UInt32 changedPercent;          /**< of the keys, each frame others */
    UInt32 maxBytesPerTick;
    UInt32 sendRateHz;
    UInt32 features;                /**< DRN_FEATURE_* the nodes have, without effect where grids do not know any */
    bool isTyped;                   /**< the settings of the grid declare the type of the values */
    bool isPlainMessage;            /**< the changed values go as one array in application messages instead, without a grid */

    // results of Run()

    Float64 serverUsPerFrame;       /**< median */
    Float64 bytesPerFrame;          /**< of the deltas or messages, per member */
    UInt32 allocations;             /**< of the server, in all frames that were measured */
    UInt32 medianAge;               /**< in frames, of the values of the first member after each frame */
    UInt32 highAge;                 /**< same, 99 % are not older */
    UInt32 longestWait;             /**< frames between two arrivals of a key at the first member */

    CGridLoad( void );
    ~CGridLoad();

    /** Makes the members, all of which have the whole grid then */
    bool Setup( void );

    /**
     *  @param frameTimeUs a frame takes at least that long
     *  @param withAges looks at the values of the first member after each frame, which takes time of its own
     */
    bool Run( UInt32 warmUpFrames, UInt32 frames, UInt32 frameTimeUs, bool withAges );

    /** After the last frame: every member gets the values of the server */
    bool Settle( UInt32 timeoutInMs );

    DRN::CDRNDataGrid* GetGrid( void ) const { return m_grid; }

    private:

    typedef GUCEF::vector< UInt32 > TNumberVector;

    CGridLoad( const CGridLoad& src );
    CGridLoad& operator=( const CGridLoad& src );

    bool AddNode( void );
    void PulseMembers( void );
    void WriteFrame( UInt32 frame );
    bool SendMessages( void );

    GUCEF::vector< CORE::PulseGeneratorPtr > m_pulses;
    GUCEF::vector< DRN::CDRNNode* > m_nodes;
    GUCEF::vector< DRN::CDRNSession* > m_sessions;
    GUCEF::vector< DRN::CDRNDataGrid* > m_replicas;
    DRN::CDRNDataGrid* m_grid;
    TNumberVector m_written;        /**< per key the frame that wrote it last */
    GUCEF::vector< Float32 > m_message;
    UInt32 m_nextKey;
    UInt32 m_frame;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNGRIDLOAD_H ? */
