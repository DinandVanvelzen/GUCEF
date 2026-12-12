/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTINCREMENTALPROJECTINFO_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTINCREMENTALPROJECTINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests CIncrementalProjectInfo: that only the module dirs that changed are read again, that the result is the same
 *  as that of a full gathering, that changes which do not alter the inputs cause nothing, that modules appearing and
 *  going are noticed and that changes missed by the notes are found by a verification.
 *  Tests CScratchGeneration: that generated files are compared with the tree without writing to it.
 */
void
PerformIncrementalProjectInfoTests( void );

/*-------------------------------------------------------------------------*/

/**
 *  Tests the robustness of CIncrementalProjectInfo in a program that runs for a long time: a refresh that fails keeps
 *  its changes pending and the stored information as it was, a change noted during a refresh in a module dir that is new
 *  in it is not lost, changes noted from another thread during refreshes end in the result of a full gathering, and
 *  the reading of module dirs waits only for its own tasks and does not wait for the thread pool it runs in.
 */
void
PerformIncrementalProjectInfoRobustnessTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTINCREMENTALPROJECTINFO_H ? */
