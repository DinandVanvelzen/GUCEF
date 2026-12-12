/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTMAVENPACKAGES_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTMAVENPACKAGES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the Maven package provider (plugins/PROJECTGEN/ProjectGenMavenPackages): the naming rules, the checksum
 *  files of a repository, and the whole path of a BinaryPackage definition that names an artifact of a repository
 *  that is a dir tree of fixtures: lock, fetch, check, unpack the prefab package and describe it to ProjectGen
 */
void
PerformMavenPackagesTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTMAVENPACKAGES_H ? */
