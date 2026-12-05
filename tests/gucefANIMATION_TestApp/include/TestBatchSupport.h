/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#ifndef GUCEF_ANIMATION_TESTAPP_TESTBATCHSUPPORT_H
#define GUCEF_ANIMATION_TESTAPP_TESTBATCHSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The scene of the batch, allocation and determinism tests: a humanoid with its rig mapping and the graph of the
 *  humanoid example (locomotion blend space of role space clips, so retargeting runs; jump, dodge and wave states;
 *  an upper-body shoot layer with events) with post modifiers (breathing, look-at, two-bone foot IK). The pure graph
 *  has no history dependent node: the locomotion blend space of role space clips under the shoot layer.
 */
struct STestBatchScene
{
    GUCEF::ANIMATION::TSkeletonDefinitionPtr skeleton;
    GUCEF::ANIMATION::TRigMappingPtr mapping;
    GUCEF::ANIMATION::TAnimationGraphDefinitionPtr graph;
    GUCEF::ANIMATION::TAnimationGraphDefinitionPtr pureGraph;
};

bool
MakeTestBatchScene( STestBatchScene& scene, GUCEF::CORE::CString& problem );

/**
 *  Sets the parameters of an instance of the scene graph for a character in a frame: a function of the two only, so
 *  that every run drives the instances alike. Allocates nothing.
 */
void
DriveTestBatchParameters( GUCEF::ANIMATION::CAnimationGraphInstance& instance, GUCEF::UInt32 character, GUCEF::UInt32 frame );

/** Whether the poses are the same bit for bit */
bool
TestPosesBitEqual( const GUCEF::ANIMATION::CPose& a, const GUCEF::ANIMATION::CPose& b );

/** The largest difference of a rotation component or translation component of the poses */
GUCEF::Float32
TestLargestPoseDifference( const GUCEF::ANIMATION::CPose& a, const GUCEF::ANIMATION::CPose& b );

/** Records the events of graph instances as text, "<character>:<kind>:<detail>", in the order they reach it */
class CTestBatchEventRecorder : public GUCEF::CORE::CObserver
{
    public:

    GUCEF::UInt32 events;
    bool record;
    GUCEF::CORE::CString::StringVector sequence;

    CTestBatchEventRecorder( void );

    virtual ~CTestBatchEventRecorder();

    /** Subscribes to every event of the instance, as character 'character' */
    void Attach( GUCEF::ANIMATION::CAnimationGraphInstance& instance, GUCEF::UInt32 character );

    virtual const GUCEF::CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< const GUCEF::CORE::CNotifier*, GUCEF::UInt32 > TCharacterMap;

    void OnEvent( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData );

    TCharacterMap m_characters;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_TESTAPP_TESTBATCHSUPPORT_H ? */
