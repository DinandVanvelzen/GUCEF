/*
 *  vfspluginGIT_TestApp: tests of the git VFS plugin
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
#ifndef GUCEF_VFSPLUGIN_GIT_TESTAPP_TESTGITGROUPS_H
#define GUCEF_VFSPLUGIN_GIT_TESTAPP_TESTGITGROUPS_H

/** Mounting a local repository at refs, reading, versions, refresh, the read only rule, credential handling */
void PerformGitArchiveTests( void );

/** Remote repositories: a file:// clone, a git daemon, and an http smart server with basic authentication */
void PerformGitRemoteTests( void );

/** The archive conformance suite of gucefVFS over the tree of a commit */
void PerformGitConformanceTests( void );

/** Writing: commits on a branch, commit modes, concurrent writers, pushes, credentials, large blobs, clone and read back, for every backend of the build */
void PerformGitWriteTests( void );

/** Threads against each other: unload while reading and submitting, writes against readers and refreshes, create-only races, unload while committing */
void PerformGitStressTests( void );

#endif /* GUCEF_VFSPLUGIN_GIT_TESTAPP_TESTGITGROUPS_H ? */
