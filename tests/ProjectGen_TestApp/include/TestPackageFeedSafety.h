/*
 *  ProjectGen_TestApp: Tests of ProjectGen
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

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTPACKAGEFEEDSAFETY_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTPACKAGEFEEDSAFETY_H

/*-------------------------------------------------------------------------*/

/**
 *  Tests of what keeps package feeds and scratch generation from doing harm: the token of a feed only goes to the
 *  servers of the feed, a feed on a server gets no local paths, curl gets the URL as the value of an option, archive
 *  member names and rpm payloads are checked before they are unpacked, RPM metadata without a checksum is refused, the
 *  hash of a file of more than 4 GiB, CMake escaping of package paths, and the scratch dir of a scratch generation that
 *  is only emptied when it is one
 */
void
PerformPackageFeedSafetyTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTPACKAGEFEEDSAFETY_H ? */
