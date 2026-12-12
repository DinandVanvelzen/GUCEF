/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTCARGOPACKAGES_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTCARGOPACKAGES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the Cargo package provider plugin (ProjectGenCargoPackages) against a registry of static files with the
 *  layout of the sparse protocol: the index of crates with dependencies and yanked versions, the choice of versions,
 *  the checksum of the download, unpacking and what a crate offers to a C++ build, and the package set of a feed
 */
void
PerformCargoPackageTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTCARGOPACKAGES_H ? */
