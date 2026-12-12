/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTPACKAGEPROVIDERMANAGER_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTPACKAGEPROVIDERMANAGER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests CPackageProviderManager: providers are handed out as leases, unregistering a provider waits until its leases
 *  ended, and registering, unregistering and looking up from several threads at once never hands out a provider
 *  that was unregistered.
 */
void
PerformPackageProviderManagerTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTPACKAGEPROVIDERMANAGER_H ? */
