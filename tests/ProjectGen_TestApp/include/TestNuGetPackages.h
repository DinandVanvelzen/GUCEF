/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTNUGETPACKAGES_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTNUGETPACKAGES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the NuGet package provider (plugins/PROJECTGEN/ProjectGenNuGetPackages): the JSON reader, the version rules,
 *  the reading of the service index and the registration resources, the safety checks of an archive, and the whole
 *  path of resolving, fetching, verifying, unpacking and describing packages of a feed that is a dir tree of fixtures
 */
void
PerformNuGetPackagesTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTNUGETPACKAGES_H ? */
