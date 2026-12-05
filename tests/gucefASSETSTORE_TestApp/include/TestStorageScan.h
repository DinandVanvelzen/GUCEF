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

#ifndef TESTSTORAGESCAN_H
#define TESTSTORAGESCAN_H

/** The storage scan (adopting what is placed on the storage, its licence rules, the job, its triggers) on vfstables, with the store alone, in process and over the remote service */
void PerformStorageScanVfsTablesTests( void );

/** The store and service cases of the storage scan on PostgreSQL, when GUCEF_TEST_POSTGRESQL names a test database; skipped with a notice otherwise */
void PerformStorageScanPostgreSqlTests( void );

#endif /* TESTSTORAGESCAN_H ? */
