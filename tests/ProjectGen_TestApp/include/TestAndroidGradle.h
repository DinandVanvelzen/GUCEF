/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTANDROIDGRADLE_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTANDROIDGRADLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the Android element of the ModuleInfo.xml (reading, merging, writing), the CMake output for a module that is
 *  an executable on every platform but a shared library on Android, and the androidgradle generator: the Gradle
 *  project of an Android application with the Java sources, maven dependencies, permissions and data of the modules
 *  it depends on, and that it generates nothing without the versions file
 */
void
PerformAndroidGradleTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTANDROIDGRADLE_H ? */
