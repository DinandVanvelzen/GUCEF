/*
 *  gupProjectGeneratorSvc: always-on ProjectGen with the project information in memory and an MCP interface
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

#ifndef GUP_PROJECTGENERATORSVC_TOOLS_H
#define GUP_PROJECTGENERATORSVC_TOOLS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUPProjectGeneratorSvc {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

extern const char* ToolNameProjectStatus;
extern const char* ToolNameRefresh;
extern const char* ToolNameListModules;
extern const char* ToolNameModuleInfo;
extern const char* ToolNameDependencyClosure;
extern const char* ToolNameDependentsOf;
extern const char* ToolNameWhichModuleHasFile;
extern const char* ToolNameGeneratedFilesStale;
extern const char* ToolNameDiffSinceCommit;
extern const char* ToolNameRegenerate;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CService;

/**
 *  Registers the tools of the service with the server. All tools but regenerate only read. regenerate makes the build
 *  files in the scratch dir and reports how they differ from the tree; it writes to the tree only when the settings of
 *  the service say so (allowTreeWrites), and is described as destructive only then.
 */
bool RegisterTools( GUCEF::COM::CMcpServer& server, CService& service, GUCEF::CORE::CString& problem );

void UnregisterTools( GUCEF::COM::CMcpServer& server );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPProjectGeneratorSvc */

/*-------------------------------------------------------------------------*/

#endif /* GUP_PROJECTGENERATORSVC_TOOLS_H ? */
