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

#ifndef TESTCURATIONSERVICE_H
#define TESTCURATIONSERVICE_H

/** The operations SetAssetTags and the curation of the catalogue as an older service refuses them; no database */
void PerformCurationServiceUnitTests( void );

/** The curation of the catalogue (metadata, classification, rules, reclassification, asset tags) of the local service and over loopback DRN, on vfstables */
void PerformCurationServiceVfsTablesTests( void );

/** The same on PostgreSQL, when GUCEF_TEST_POSTGRESQL names a test database; skipped with a notice otherwise */
void PerformCurationServicePostgreSqlTests( void );

#endif /* TESTCURATIONSERVICE_H ? */
