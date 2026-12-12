/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTPACKAGEDEFINITIONS_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTPACKAGEDEFINITIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the binary packages that come from a package feed: the Package element of a BinaryPackage definition
 *  (reading, merging, writing), the fetching of the packages that definitions name and the paths that dependent
 *  modules get from them
 */
void
PerformPackageDefinitionTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTPACKAGEDEFINITIONS_H ? */
