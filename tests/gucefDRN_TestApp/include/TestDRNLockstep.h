/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEP_H
#define GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The first argument that makes the test application one member of a run and nothing else, see RunDRNLockstepMemberOnly() */
#define GUCEF_DRN_TESTAPP_LOCKSTEPMEMBER_ONLY_ARG "--lockstep-member"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The parts without a network: settings, turns, the ordering of the host, logs and replays, malformed data */
void
PerformDRNLockstepTests( void );

/** Runs over DRN sessions on loopback: stalls, votes, joining again, states that differ, hostile members and hosts */
void
PerformDRNLockstepNetworkTests( void );

/** The run as a part of its session: who has to take part, one run after the other, closing and coming back, settings */
void
PerformDRNLockstepSessionTests( void );

/** 2, 3 and 4 members over 10,000 turns with delay, jitter and loss, in one process and in processes of their own */
void
PerformDRNLockstepSoakTests( void );

/** What the soak test starts for the members in processes of their own: this test application, from the first argument of main() */
void
SetDRNLockstepMemberExecutable( const char* argv0 );

/**
 *  The process of one member of the soak test: joins (or hosts) the run at the endpoint, plays it, replays its log
 *  and writes what it got to into a file.
 *  @param args     "host" or "join", the endpoint, the number of members, the number of turns, the result file
 */
int
RunDRNLockstepMemberOnly( int argCount, char** args );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNLOCKSTEP_H ? */
