/**
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef CONFIG_H_
#define CONFIG_H_

/* DV edit: hand written equivalent of the config.h that the CMake build of upstream makes from cmake_config.h.in, since
   the build of this code base does not run it. Upstream ships no config.h. */

#define HAVE_GENERATED_ZOOKEEPER_JUTE_C 1
#define HAVE_GENERATED_ZOOKEEPER_JUTE_H 1
#define HAVE_FCNTL_H 1
#define HAVE_MEMMOVE 1
#define HAVE_MEMORY_H 1
#define HAVE_MEMSET 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRCHR 1
#define HAVE_STRDUP 1
#define HAVE_STRERROR 1
#define HAVE_STRING_H 1
#define HAVE_STRTOL 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_INTTYPES_H 1

/* IPv6 support */
#define ZOO_IPV6_ENABLED 1

#ifndef _WIN32

#define HAVE_ARPA_INET_H 1
#define HAVE_DLFCN_H 1
#define HAVE_GETCWD 1
#define HAVE_GETHOSTBYNAME 1
#define HAVE_GETHOSTNAME 1
#define HAVE_GETLOGIN 1
#define HAVE_GETPWUID_R 1
#define HAVE_GETTIMEOFDAY 1
#define HAVE_GETUID 1
#define HAVE_NETDB_H 1
#define HAVE_NETINET_IN_H 1
#define HAVE_POLL 1
#define HAVE_SOCKET 1
#define HAVE_STRINGS_H 1
#define HAVE_SYS_SOCKET_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_SYS_UTSNAME_H 1
#define HAVE_UNISTD_H 1

/* poll() second argument type */
#define POLL_NFDS_TYPE nfds_t

#endif /* _WIN32 ? */

/* SOCK_CLOEXEC is not available on macOS */
#if defined(__linux__)
#define SOCK_CLOEXEC_ENABLED 1
#endif

#define PACKAGE "zookeeper"
#define PACKAGE_BUGREPORT "user@zookeeper.apache.org"
#define PACKAGE_NAME "zookeeper C client"
#define PACKAGE_STRING "zookeeper C client 3.5.6"
#define PACKAGE_TARNAME "zookeeper"
#define PACKAGE_VERSION "3.5.6"
#define VERSION "3.5.6"

#endif
