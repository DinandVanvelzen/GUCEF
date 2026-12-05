/*
 *  gucefASSETSTORE_TestApp: tests of the gucefASSETSTORE module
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

#ifndef TESTASSETTOOLSMCPREMOTE_H
#define TESTASSETTOOLSMCPREMOTE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      FUNCTIONS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The asset tool set on a service out of process (the fake): the tools follow the operations the service lists, with the list change */
void PerformAssetToolsMcpRemoteUnitTests( void );

/** The asset tool set on CRemoteAssetStoreService against the loopback DRN host, side by side with the in-process service, on vfstables */
void PerformAssetToolsMcpRemoteVfsTablesTests( void );

/** As PerformAssetToolsMcpRemoteVfsTablesTests() on a PostgreSQL test database (skipped without GUCEF_TEST_POSTGRESQL) */
void PerformAssetToolsMcpRemotePostgreSqlTests( void );

/*-------------------------------------------------------------------------*/

#endif /* TESTASSETTOOLSMCPREMOTE_H ? */
