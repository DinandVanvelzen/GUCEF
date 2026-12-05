/*
 *  GUPPatchingService_TestApp: Test application for the GUPPatchingService tool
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

#ifndef GUPPATCHINGSERVICE_TESTAPP_TESTPACKDELTADELIVERY_H
#define GUPPATCHINGSERVICE_TESTAPP_TESTPACKDELTADELIVERY_H

/**
 *  Tests the delivery of a guppack by deltas end to end with the pack library: releases of a signed pack published with their
 *  deltas by the strategy of the tool, the built tool installing v1, reaching v3 by the chain of deltas and v4 by the base when a
 *  delta blob is damaged, a delta signed by another pack key or a pack key that is not trusted ending in the base, and a cut update
 *  of a pack (in the work area of the engine and in the installed pack) recovered, with the installed pack equal to the published
 *  pack byte for byte
 */
void
PerformPackDeltaDeliveryTests( void );

#endif /* GUPPATCHINGSERVICE_TESTAPP_TESTPACKDELTADELIVERY_H ? */
