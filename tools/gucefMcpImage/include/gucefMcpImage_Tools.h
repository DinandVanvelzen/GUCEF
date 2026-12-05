/*
 *  gucefMcpImage: MCP server with a tool that makes pictures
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

#ifndef GUCEF_MCPIMAGE_TOOLS_H
#define GUCEF_MCPIMAGE_TOOLS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#include "gucefMcpImage_CIImageGenerator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpImage {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SImageToolSettings
{
    GUCEF::UInt32 maxWaiting;           /**< pictures that may be asked for at once; one more is refused as busy */

    SImageToolSettings( void ) : maxWaiting( 4 ) {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      FUNCTIONS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The size of a picture of a shape: square (1024 x 1024), portrait and landscape (about 3:4), tall and wide (about
 *  9:16), all multiples of 64 of about one megapixel. False for another shape.
 */
bool SizeOfShape( const GUCEF::CORE::CString& shape, GUCEF::UInt32& width, GUCEF::UInt32& height );

/**
 *  Gives the server the tool image_generate, which makes a picture with the generator and returns it as image content.
 *  It changes nothing outside the conversation, so it is marked read only. The generator has to outlive the server.
 */
bool RegisterImageTools( GUCEF::COM::CMcpServer& server, CIImageGenerator& generator, const SImageToolSettings& settings, GUCEF::CORE::CString& error );

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpImage */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MCPIMAGE_TOOLS_H ? */
