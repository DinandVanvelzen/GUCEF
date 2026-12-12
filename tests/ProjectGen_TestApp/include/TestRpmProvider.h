/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTRPMPROVIDER_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTRPMPROVIDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the RPM package provider: the rpm version order, reading repomd.xml and primary.xml (architectures, epochs,
 *  dependencies, module names, the newest of several versions), and, on Linux, resolving, fetching and verifying
 *  against a repository in a local dir and resolving from a package set manifest
 */
void
PerformRpmProviderTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTRPMPROVIDER_H ? */
