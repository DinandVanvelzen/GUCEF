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

#ifndef TESTFILESEARCH_H
#define TESTFILESEARCH_H

/** The search for files: the query, the collector, and the search over a catalogue written by the test, on vfstables */
void PerformFileSearchTests( void );

/** The search over a catalogue on PostgreSQL; skipped without GUCEF_TEST_POSTGRESQL */
void PerformFileSearchPostgreSqlTests( void );

/** The search for files through the remote service: the roles, saved searches and a service that does not know files */
void PerformFileSearchRemoteTests( void );

#endif /* TESTFILESEARCH_H ? */
