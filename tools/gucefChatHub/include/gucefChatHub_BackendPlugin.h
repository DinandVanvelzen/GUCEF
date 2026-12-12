/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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
#ifndef GUCEF_CHATHUB_BACKENDPLUGIN_H
#define GUCEF_CHATHUB_BACKENDPLUGIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefChatHub_IChatBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A chat system that comes as a shared library next to the hub: "backend": "plugin" and "backendPlugin": { "library":
 *  "name or path of the shared library", ... } in the configuration. The library exports the function named
 *  ChatBackendPluginEntryPoint, which returns the plugin; the hub gives the object "backendPlugin" to Open() as it is,
 *  so the plugin reads its own settings from it. The plugin is built against the headers of the hub and of GUCEF with
 *  the same compiler, as the other libraries of GUCEF are.
 */
class IChatBackendPlugin
{
    public:

    virtual ~IChatBackendPlugin() {}

    /** Reads the settings and prepares what all backends of the plugin share (a listening socket, a store). False with the reason */
    virtual bool Open( const GUCEF::CORE::CDataNode& config, GUCEF::CORE::CString& error ) = 0;

    /** The backend of the bot with that nick. The bot owns it from then on. Called after a successful Open() */
    virtual IChatBackend* CreateBackend( const GUCEF::CORE::CString& botNick                              ,
                                         const GUCEF::CORE::CString::StringVector& otherBotNicks   ,
                                         const GUCEF::CORE::CString& threadPoolName                ) = 0;

    /** The hub stops: the backends are done with, release what Open() made. The plugin is deleted after this */
    virtual void Close( void ) = 0;
};

/*-------------------------------------------------------------------------*/

/** The type of the function a plugin exports with the name ChatBackendPluginEntryPoint: gives a new plugin, or NULL for an api version it does not speak */
typedef IChatBackendPlugin* ( *TChatBackendPluginFactory )( GUCEF::UInt32 apiVersion );

static const char* const ChatBackendPluginEntryPoint = "GucefChatHubCreateBackendPlugin";
/**
 *  The version of everything a plugin and the hub share in memory: IChatBackendPlugin, the vtable of IChatBackend and
 *  IChatBackendSink, and the layout of SChatMessage, SChatCall and SChatAudio. Any change to one of those changes it.
 *  2: IChatBackend::SendReply() and SendImage() take the account they answer; IChatBackend::GetVolatileAccountsByConfiguration()
 */
static const GUCEF::UInt32 ChatBackendPluginApiVersion = 2;

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_BACKENDPLUGIN_H ? */
