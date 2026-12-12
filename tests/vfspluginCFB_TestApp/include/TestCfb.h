/*
 *  vfspluginCFB_TestApp: tests of the compound file VFS plugin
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


#ifndef GUCEF_VFSPLUGIN_CFB_TESTAPP_TESTCFB_H
#define GUCEF_VFSPLUGIN_CFB_TESTAPP_TESTCFB_H

/**
 *  Tests vfspluginCFB: compound files of version 3 and 4 written by CTestCfbWriter are mounted via the VFS
 *  as a file, as a resource and as an entry of a zip archive, and damaged files are refused.
 */
void
PerformCfbTests( void );

#endif /* GUCEF_VFSPLUGIN_CFB_TESTAPP_TESTCFB_H ? */
